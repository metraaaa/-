#pragma once
#include <vector>
#include "String.h"
#include "Article.h"
#include "Citizen.h"
#include "Violation.h"
#include "BinarySearchTree.h"
#include "CustomStack.h"
#include "ActionCommand.h"
#include "TextFile.h"
#include "BinaryFile.h"
#include "ContainerException.h"

class FineSystem {
private:
    BinarySearchTree<Violation*, ViolationPtrLess> violations;
    BinarySearchTree<Citizen> citizens;
    std::vector<Article> articles;
    CustomStack<ActionCommand> undoStack;

    TextFile articlesFile;
    TextFile citizensFile;
    BinaryFile violationsFile;
    TextFile auditLogFile;

    const Article* findArticle(const String& code) const;
    void validateViolationBusinessRules(const Violation* v) const;
    void syncDeprivationOnAdd(const Violation* v, bool& outSynced, bool& outPrevState);

public:
    FineSystem()
        : articlesFile("articles.txt"),
        citizensFile("citizens.txt"),
        violationsFile("violations.bin"),
        auditLogFile("audit_log.txt") {
    }

    ~FineSystem() {
        for (auto it = violations.begin(); it != violations.end(); ++it) {
            delete* it;
        }
        violations.clear();
    }

    FineSystem(const FineSystem&) = delete;
    FineSystem& operator=(const FineSystem&) = delete;

    // Файловые операции
    void loadAll();
    void saveAll() const;

    // Доступ к справочникам и коллекциям
    const std::vector<Article>& getArticles() const;
    std::vector<Citizen> getAllCitizens() const;
    std::vector<Citizen> getDrivers(bool onlyDeprived) const;
    std::vector<Violation*> getAllViolations() const;
    Citizen* findCitizenByPassport(const String& passportId) const;
    Violation* searchByProtocol(const String& protocolId) const;

    // Управление гражданами
    void addCitizen(const Citizen& c);
    void editCitizen(const String& passportId, const Citizen& updated);
    void removeCitizen(const String& passportId);

    // Управление правонарушениями
    void addViolation(Violation* v);
    void editViolation(const String& protocolId, Violation* updated);
    void markViolationPaid(const String& protocolId, bool paidStatus);
    void removeViolation(const String& protocolId);

    // Поиск и аналитика
    std::vector<Violation*> searchByFio(const String& fioPart) const;
    std::vector<Violation*> searchByArticle(const String& articleCode) const;
    std::vector<Violation*> getViolationsByPassport(const String& passportId) const;
    double calcCitizenDebt(const String& passportId) const;
    double calcTotalSystemDebt() const;
    void exportDebtReport(const String& passportId, const String& outFileName) const;

    // Механизм отмены действий (Undo)
    bool canUndo() const;
    void undo();
};
