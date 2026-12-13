#include "FineSystem.h"
#include "Algorithms.h"
#include "TrafficViolation.h"
#include "TrafficFine.h"
#include "MvdFine.h"
#include "CourtTrafficCase.h"
#include "LicenseDeprivation.h"

const Article* FineSystem::findArticle(const String& code) const {
    for (std::size_t i = 0; i < articles.size(); ++i) {
        if (articles[i].getCode() == code) {
            return &articles[i];
        }
    }
    return nullptr;
}

void FineSystem::validateViolationBusinessRules(const Violation* v) const {
    Citizen* cit = findCitizenByPassport(v->getPassportId());
    if (cit == nullptr) {
        throw InputException(30, "Личный номер", "Гражданин с таким паспортом не найден в реестре.");
    }

    if (const auto* tv = dynamic_cast<const TrafficViolation*>(v)) {
        if (!cit->getHasLicense()) {
            throw InputException(33, "Номер ВУ", "Нарушение ГАИ нельзя оформить на гражданина без ВУ.");
        }
        if (cit->getLicenseNumber() != tv->getLicenseNumber()) {
            throw InputException(34, "Номер ВУ", "Номер ВУ не совпадает с карточкой водителя.");
        }
    }

    const Article* art = findArticle(v->getArticleCode());
    if (art == nullptr) {
        throw InputException(31, "Статья КоАП", "Указанная статья отсутствует в справочнике КоАП.");
    }

    double sumToCheck = 0.0;
    if (const auto* tf = dynamic_cast<const TrafficFine*>(v)) sumToCheck = tf->getAmount();
    else if (const auto* mf = dynamic_cast<const MvdFine*>(v)) sumToCheck = mf->getAmount();
    else if (const auto* ct = dynamic_cast<const CourtTrafficCase*>(v)) sumToCheck = ct->getFineAmount();

    if (!art->isAmountValid(sumToCheck)) {
        throw InputException(32, "Сумма штрафа", "Сумма выходит за пределы санкции по данной статье КоАП.");
    }
}

void FineSystem::syncDeprivationOnAdd(const Violation* v, bool& outSynced, bool& outPrevState) {
    outSynced = false;
    outPrevState = false;
    if (v->getTypeTag() == 4) {
        Citizen* cit = findCitizenByPassport(v->getPassportId());
        if (cit != nullptr) {
            outSynced = true;
            outPrevState = cit->getIsDeprived();
            cit->setIsDeprived(true);
        }
    }
}

void FineSystem::loadAll() {
    articlesFile.loadArticles(articles);
    citizensFile.loadCitizens(citizens);
    violationsFile.loadViolations(violations);
    undoStack.clear();
}

void FineSystem::saveAll() const {
    articlesFile.saveArticles(articles);
    citizensFile.saveCitizens(citizens);
    violationsFile.saveViolations(violations);
    auditLogFile.appendLog("SAVE", "ALL", "Сохранение всех изменений в файлы данных");
}

const std::vector<Article>& FineSystem::getArticles() const {
    return articles;
}

std::vector<Citizen> FineSystem::getAllCitizens() const {
    std::vector<Citizen> result;
    for (auto it = citizens.begin(); it != citizens.end(); ++it) {
        result.push_back(*it);
    }
    return result;
}

std::vector<Citizen> FineSystem::getDrivers(bool onlyDeprived) const {
    return Algorithms::copyIf(citizens.begin(), citizens.end(),
        [onlyDeprived](const Citizen& c) {
            if (!c.getHasLicense()) return false;
            return onlyDeprived ? c.getIsDeprived() : true;
        });
}

std::vector<Violation*> FineSystem::getAllViolations() const {
    std::vector<Violation*> result;
    for (auto it = violations.begin(); it != violations.end(); ++it) {
        result.push_back(*it);
    }
    return result;
}

Citizen* FineSystem::findCitizenByPassport(const String& passportId) const {
    Citizen key;
    key.setPassportId(passportId);
    return citizens.find(key);
}

Violation* FineSystem::searchByProtocol(const String& protocolId) const {
    TrafficFine key;
    key.setProtocolId(protocolId);
    Violation** found = violations.find(&key);
    return found ? *found : nullptr;
}

void FineSystem::addCitizen(const Citizen& c) {
    citizens.insert(c);
    undoStack.push(ActionCommand(ActionType::ADD_CITIZEN, c.getPassportId(), nullptr, c));
    auditLogFile.appendLog("ADD_CITIZEN", c.getPassportId(), c.getFullName());
}

void FineSystem::editCitizen(const String& passportId, const Citizen& updated) {
    Citizen* existing = findCitizenByPassport(passportId);
    if (existing == nullptr) {
        throw ContainerException(206, "BinarySearchTree", "Гражданин для редактирования не найден.");
    }
    Citizen backup = *existing;
    *existing = updated;
    undoStack.push(ActionCommand(ActionType::EDIT_CITIZEN, passportId, nullptr, backup));
    auditLogFile.appendLog("EDIT_CITIZEN", passportId, "Обновлены данные гражданина");
}

void FineSystem::removeCitizen(const String& passportId) {
    Citizen* existing = findCitizenByPassport(passportId);
    if (existing == nullptr) {
        throw ContainerException(205, "BinarySearchTree", "Гражданин для удаления не найден.");
    }

    auto linked = getViolationsByPassport(passportId);
    if (!linked.empty()) {
        throw InputException(35, "Личный номер", "Нельзя удалить гражданина: имеются зарегистрированные нарушения.");
    }

    Citizen backup = *existing;
    citizens.remove(backup);
    undoStack.push(ActionCommand(ActionType::DELETE_CITIZEN, passportId, nullptr, backup));
    auditLogFile.appendLog("DEL_CITIZEN", passportId, backup.getFullName());
}

void FineSystem::addViolation(Violation* v) {
    try {
        validateViolationBusinessRules(v);
        if (searchByProtocol(v->getProtocolId()) != nullptr) {
            throw ContainerException(204, "BinarySearchTree", "Протокол с таким номером уже существует.");
        }
        violations.insert(v);
    }
    catch (...) {
        delete v;
        throw;
    }

    bool synced = false;
    bool prevDeprived = false;
    syncDeprivationOnAdd(v, synced, prevDeprived);

    undoStack.push(ActionCommand(ActionType::ADD_VIOLATION, v->getProtocolId(), v, Citizen(), synced, prevDeprived));
    auditLogFile.appendLog("ADD_VIOL", v->getProtocolId(), v->getTypeName());
}

void FineSystem::editViolation(const String& protocolId, Violation* updated) {
    Violation* existing = searchByProtocol(protocolId);
    if (existing == nullptr) {
        delete updated;
        throw ContainerException(206, "BinarySearchTree", "Протокол для редактирования не найден.");
    }

    try {
        validateViolationBusinessRules(updated);
    }
    catch (...) {
        delete updated;
        throw;
    }

    Violation* backup = existing->clone();
    violations.remove(existing);
    delete existing;

    violations.insert(updated);
    bool synced = false;
    bool prevDeprived = false;
    syncDeprivationOnAdd(updated, synced, prevDeprived);

    undoStack.push(ActionCommand(ActionType::EDIT_VIOLATION, protocolId, backup, Citizen(), synced, prevDeprived));
    delete backup;
    auditLogFile.appendLog("EDIT_VIOL", protocolId, "Редактирование протокола");
}

void FineSystem::markViolationPaid(const String& protocolId, bool paidStatus) {
    Violation* existing = searchByProtocol(protocolId);
    if (existing == nullptr) {
        throw ContainerException(206, "BinarySearchTree", "Протокол не найден.");
    }
    Violation* backup = existing->clone();
    existing->setPaid(paidStatus);
    undoStack.push(ActionCommand(ActionType::EDIT_VIOLATION, protocolId, backup, Citizen()));
    delete backup;
    auditLogFile.appendLog("PAY_VIOL", protocolId, paidStatus ? "Отмечен как оплаченный" : "Оплата отменена");
}

void FineSystem::removeViolation(const String& protocolId) {
    Violation* existing = searchByProtocol(protocolId);
    if (existing == nullptr) {
        throw ContainerException(205, "BinarySearchTree", "Протокол для удаления не найден.");
    }

    Violation* backup = existing->clone();
    violations.remove(existing);
    delete existing;

    undoStack.push(ActionCommand(ActionType::DELETE_VIOLATION, protocolId, backup, Citizen()));
    delete backup;
    auditLogFile.appendLog("DEL_VIOL", protocolId, "Удаление протокола");
}

std::vector<Violation*> FineSystem::searchByFio(const String& fioPart) const {
    std::vector<String> matchingPassports;
    for (auto it = citizens.begin(); it != citizens.end(); ++it) {
        if (it->getFullName().contains(fioPart)) {
            matchingPassports.push_back(it->getPassportId());
        }
    }

    return Algorithms::copyIf(violations.begin(), violations.end(),
        [&matchingPassports](Violation* v) {
            for (std::size_t i = 0; i < matchingPassports.size(); ++i) {
                if (v->getPassportId() == matchingPassports[i]) return true;
            }
            return false;
        });
}

std::vector<Violation*> FineSystem::searchByArticle(const String& articleCode) const {
    return Algorithms::copyIf(violations.begin(), violations.end(),
        [&articleCode](Violation* v) {
            return v->getArticleCode() == articleCode;
        });
}

std::vector<Violation*> FineSystem::getViolationsByPassport(const String& passportId) const {
    return Algorithms::copyIf(violations.begin(), violations.end(),
        [&passportId](Violation* v) {
            return v->getPassportId() == passportId;
        });
}

double FineSystem::calcCitizenDebt(const String& passportId) const {
    if (findCitizenByPassport(passportId) == nullptr) {
        throw InputException(30, "Личный номер", "Гражданин не найден в реестре.");
    }
    return Algorithms::sumBy(violations.begin(), violations.end(),
        [&passportId](Violation* v) {
            return (v->getPassportId() == passportId) ? v->getDebt() : 0.0;
        });
}

double FineSystem::calcTotalSystemDebt() const {
    return Algorithms::sumBy(violations.begin(), violations.end(),
        [](Violation* v) {
            return v->getDebt();
        });
}

void FineSystem::exportDebtReport(const String& passportId, const String& outFileName) const {
    Citizen* cit = findCitizenByPassport(passportId);
    if (cit == nullptr) {
        throw InputException(30, "Личный номер", "Гражданин не найден в реестре.");
    }
    auto list = getViolationsByPassport(passportId);
    double debt = calcCitizenDebt(passportId);
    TextFile reportFile(outFileName);
    reportFile.saveDebtReport(*cit, list, debt);
    auditLogFile.appendLog("REPORT", passportId, String("Сформирована выписка: ") + outFileName);
}
bool FineSystem::canUndo() const {
    return !undoStack.empty();
}
void FineSystem::undo() {
    if (undoStack.empty()) {
        throw ContainerException(201, "CustomStack", "История действий пуста, отмена невозможна.");
    }
    ActionCommand cmd = undoStack.top();
    undoStack.pop();
    switch (cmd.getType()) {
    case ActionType::ADD_VIOLATION: {
        Violation* cur = searchByProtocol(cmd.getTargetKey());
        if (cur != nullptr) {
            violations.remove(cur);
            delete cur;
        }
        if (cmd.getHasCitizenSync() && cmd.getViolationBackup() != nullptr) {
            Citizen* cit = findCitizenByPassport(cmd.getViolationBackup()->getPassportId());
            if (cit != nullptr) cit->setIsDeprived(cmd.getPrevDeprivedState());
        }
        break;
    }
    case ActionType::EDIT_VIOLATION: {
        Violation* cur = searchByProtocol(cmd.getTargetKey());
        if (cur != nullptr) {
            violations.remove(cur);
            delete cur;
        }
        if (cmd.getViolationBackup() != nullptr) {
            violations.insert(cmd.getViolationBackup()->clone());
        }
        if (cmd.getHasCitizenSync() && cmd.getViolationBackup() != nullptr) {
            Citizen* cit = findCitizenByPassport(cmd.getViolationBackup()->getPassportId());
            if (cit != nullptr) cit->setIsDeprived(cmd.getPrevDeprivedState());
        }
        break;
    }
    case ActionType::DELETE_VIOLATION: {
        if (cmd.getViolationBackup() != nullptr) {
            violations.insert(cmd.getViolationBackup()->clone());
        }
        break;
    }
    case ActionType::ADD_CITIZEN: {
        citizens.remove(cmd.getCitizenBackup());
        break;
    }
    case ActionType::EDIT_CITIZEN: {
        Citizen* cur = findCitizenByPassport(cmd.getTargetKey());
        if (cur != nullptr) *cur = cmd.getCitizenBackup();
        break;
    }
    case ActionType::DELETE_CITIZEN: {
        citizens.insert(cmd.getCitizenBackup());
        break;
    }
    }
    auditLogFile.appendLog("UNDO", cmd.getTargetKey(), "Выполнена отмена последнего действия");
}