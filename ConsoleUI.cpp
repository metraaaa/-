#include "ConsoleUI.h"
#include "TrafficFine.h"
#include "MvdFine.h"
#include "CourtTrafficCase.h"
#include "LicenseDeprivation.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cstdlib>

void ConsoleUI::clearScreen() const {
    std::system("cls");
}

void ConsoleUI::pauseScreen() const {
    std::cout << "\nНажмите Enter для продолжения...";
    String dummy;
    std::cin >> dummy;
}

void ConsoleUI::printCitizensTable(const std::vector<Citizen>& list) const {
    if (list.empty()) {
        std::cout << "Список граждан пуст.\n";
        return;
    }
    std::cout << "---------------------------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(15) << "Личный номер"
        << " | " << std::setw(26) << "ФИО"
        << " | " << std::setw(10) << "Дата рожд."
        << " | " << std::setw(10) << "Номер ВУ"
        << " | Статус ВУ\n";
    std::cout << "---------------------------------------------------------------------------------------\n";
    for (std::size_t i = 0; i < list.size(); ++i) {
        std::cout << list[i] << "\n";
    }
    std::cout << "---------------------------------------------------------------------------------------\n";
}

void ConsoleUI::printViolationsTable(const std::vector<Violation*>& list) const {
    if (list.empty()) {
        std::cout << "Записи о правонарушениях не найдены.\n";
        return;
    }

    while (true) {
        clearScreen();
        std::cout << "=====================================================================================\n";
        std::cout << std::left << std::setw(4) << "№"
            << " | " << std::setw(12) << "Протокол"
            << " | " << std::setw(28) << "ФИО нарушителя"
            << " | " << std::setw(18) << "Вид взыскания"
            << " | Сумма\n";
        std::cout << "-------------------------------------------------------------------------------------\n";

        for (std::size_t i = 0; i < list.size(); ++i) {
            Citizen* cit = system.findCitizenByPassport(list[i]->getPassportId());
            String fio = (cit != nullptr) ? cit->getFullName() : String("Неизвестно");

            std::cout << std::left << std::setw(4) << (i + 1)
                << " | " << std::setw(12) << list[i]->getProtocolId()
                << " | " << std::setw(28) << fio
                << " | " << std::setw(18) << list[i]->getTypeName()
                << " | " << std::fixed << std::setprecision(2) << list[i]->getDebt() << " BYN\n";
        }
        std::cout << "=====================================================================================\n";

        int maxIdx = static_cast<int>(list.size());
        int choice = InputValidator::readInt(
            "Введите номер записи для просмотра подробностей (0 - назад): ",
            "Номер записи", 0, maxIdx);

        if (choice == 0) {
            break;
        }

        clearScreen();
        Violation* selected = list[choice - 1];
        Citizen* cit = system.findCitizenByPassport(selected->getPassportId());

        std::cout << "==================== ПОДРОБНАЯ ИНФОРМАЦИЯ ПО ПРОТОКОЛУ ====================\n";
        if (cit != nullptr) {
            std::cout << "Нарушитель : " << cit->getFullName()
                << " (Паспорт: " << cit->getPassportId() << ")\n";
            std::cout << "Адрес      : " << cit->getAddress() << "\n";
        }
        std::cout << "Постановление:\n" << *selected << "\n";
        std::cout << "===========================================================================\n";
        pauseScreen();
    }
}

void ConsoleUI::printArticlesTable() const {
    const auto& arts = system.getArticles();
    std::cout << "---------------------------------------------------------------------------------------\n";
    for (std::size_t i = 0; i < arts.size(); ++i) {
        std::cout << arts[i] << "\n";
    }
    std::cout << "---------------------------------------------------------------------------------------\n";
}

void ConsoleUI::uiAddCitizen() {
    Citizen c;
    std::cin >> c;
    system.addCitizen(c);
    std::cout << "Гражданин успешно добавлен в реестр.\n";
}

void ConsoleUI::uiEditCitizen() {
    String passId = InputValidator::readNonEmpty("Введите личный номер паспорта для редактирования: ", "Личный номер");
    Citizen* existing = system.findCitizenByPassport(passId);
    if (existing == nullptr) {
        throw InputException(30, "Личный номер", "Гражданин не найден в реестре.");
    }
    std::cout << "Текущие данные:\n" << *existing << "\n";
    Citizen updated = *existing;
    updated.setFullName(InputValidator::readLettersOnly("Новое ФИО: ", "ФИО", true));
    updated.setBirthDate(InputValidator::readDate("Новая дата рождения (ГГГГ-ММ-ДД): ", "Дата рождения"));
    updated.setAddress(InputValidator::readNonEmpty("Новый адрес: ", "Адрес"));
    bool hasLic = InputValidator::readBool("Наличие ВУ (1 - да, 0 - нет): ", "Наличие ВУ");
    updated.setHasLicense(hasLic);
    if (hasLic) {
        updated.setLicenseNumber(InputValidator::readNonEmpty("Новый номер ВУ: ", "Номер ВУ"));
        updated.setIsDeprived(InputValidator::readBool("Лишен прав (1 - да, 0 - нет): ", "Статус лишения"));
    }
    system.editCitizen(passId, updated);
    std::cout << "Данные гражданина обновлены.\n";
}

void ConsoleUI::uiDeleteCitizen() {
    String passId = InputValidator::readNonEmpty("Введите личный номер паспорта для удаления: ", "Личный номер");
    system.removeCitizen(passId);
    std::cout << "Запись гражданина удалена.\n";
}

void ConsoleUI::uiAddViolation() {
    std::cout << "\nВыберите тип правонарушения:\n"
        << "1. Штраф ГАИ\n"
        << "2. Штраф МВД\n"
        << "3. Судебное постановление ГАИ (штраф)\n"
        << "4. Судебное решение о лишении права управления ТС\n";
    int type = InputValidator::readInt("Ваш выбор (1-4): ", "Тип нарушения", 1, 4);

    printArticlesTable();

    Violation* obj = nullptr;
    if (type == 1) obj = new TrafficFine();
    else if (type == 2) obj = new MvdFine();
    else if (type == 3) obj = new CourtTrafficCase();
    else obj = new LicenseDeprivation();

    try {
        std::cin >> *obj;
    }
    catch (...) {
        delete obj;
        throw;
    }

    system.addViolation(obj);
    std::cout << "Правонарушение успешно зарегистрировано!\n";
}

void ConsoleUI::uiEditViolation() {
    String protId = InputValidator::readNonEmpty("Введите номер протокола для редактирования: ", "Номер протокола");
    Violation* existing = system.searchByProtocol(protId);
    if (existing == nullptr) {
        throw InputException(36, "Номер протокола", "Протокол не найден.");
    }
    std::cout << "Текущая запись:\n" << *existing << "\n";

    Violation* updated = existing->clone();
    try {
        updated->setDate(InputValidator::readDate("Новая дата (ГГГГ-ММ-ДД): ", "Дата нарушения"));
        updated->setArticleCode(InputValidator::readNonEmpty("Новая статья КоАП: ", "Статья КоАП"));
        if (auto* tf = dynamic_cast<TrafficFine*>(updated)) {
            tf->setPlateNumber(InputValidator::readNonEmpty("Новый госномер ТС: ", "Госномер ТС"));
            tf->setAmount(InputValidator::readDouble("Новая сумма (BYN): ", "Сумма штрафа", 0.01, 100000.0));
            tf->setPaid(InputValidator::readBool("Оплачен (1 - да, 0 - нет): ", "Статус оплаты"));
        }
        else if (auto* mf = dynamic_cast<MvdFine*>(updated)) {
            mf->setLocation(InputValidator::readNonEmpty("Новое место: ", "Место нарушения"));
            mf->setDescription(InputValidator::readNonEmpty("Новая фабула: ", "Фабула нарушения"));
            mf->setAmount(InputValidator::readDouble("Новая сумма (BYN): ", "Сумма штрафа", 0.01, 100000.0));
            mf->setPaid(InputValidator::readBool("Оплачен (1 - да, 0 - нет): ", "Статус оплаты"));
        }
        else if (auto* ct = dynamic_cast<CourtTrafficCase*>(updated)) {
            ct->setCourtName(InputValidator::readNonEmpty("Новый суд: ", "Наименование суда"));
            ct->setFineAmount(InputValidator::readDouble("Новая сумма штрафа (BYN): ", "Судебный штраф", 0.01, 100000.0));
            ct->setPaid(InputValidator::readBool("Оплачен (1 - да, 0 - нет): ", "Статус оплаты"));
            if (auto* ld = dynamic_cast<LicenseDeprivation*>(updated)) {
                ld->setDeprivationMonths(InputValidator::readInt("Новый срок лишения (1-60 мес.): ", "Срок лишения", 1, 60));
                ld->setSurrendered(InputValidator::readBool("ВУ сдано (1 - да, 0 - нет): ", "Статус сдачи ВУ"));
            }
        }
    }
    catch (...) {
        delete updated;
        throw;
    }

    system.editViolation(protId, updated);
    std::cout << "Протокол успешно обновлен.\n";
}

void ConsoleUI::uiMarkPaid() {
    String protId = InputValidator::readNonEmpty("Введите номер протокола: ", "Номер протокола");
    bool status = InputValidator::readBool("Установить статус (1 - оплачен, 0 - не оплачен): ", "Статус оплаты");
    system.markViolationPaid(protId, status);
    std::cout << "Статус оплаты обновлен.\n";
}

void ConsoleUI::uiDeleteViolation() {
    String protId = InputValidator::readNonEmpty("Введите номер протокола для удаления: ", "Номер протокола");
    system.removeViolation(protId);
    std::cout << "Протокол удален из картотеки.\n";
}

void ConsoleUI::handleCitizensMenu() {
    while (true) {
        clearScreen();
        std::cout << "======================================================\n"
            << "        УПРАВЛЕНИЕ ГРАЖДАНАМИ И ВОДИТЕЛЯМИ            \n"
            << "======================================================\n"
            << "1. Просмотр всех граждан\n"
            << "2. Список граждан, имеющих ВУ\n"
            << "3. Список лиц, лишенных права управления ТС\n"
            << "4. Добавить гражданина\n"
            << "5. Редактировать данные гражданина\n"
            << "6. Удалить гражданина\n"
            << "0. Назад в главное меню\n";
        int choice = InputValidator::readInt("Выберите пункт: ", "Пункт меню", 0, 6);
        if (choice == 0) return;

        clearScreen();
        switch (choice) {
        case 1: printCitizensTable(system.getAllCitizens()); break;
        case 2: printCitizensTable(system.getDrivers(false)); break;
        case 3: printCitizensTable(system.getDrivers(true)); break;
        case 4: uiAddCitizen(); break;
        case 5: uiEditCitizen(); break;
        case 6: uiDeleteCitizen(); break;
        }
        pauseScreen();
    }
}

void ConsoleUI::handleViolationsMenu() {
    while (true) {
        clearScreen();
        std::cout << "======================================================\n"
            << "      УПРАВЛЕНИЕ ПРАВОНАРУШЕНИЯМИ И СУДАМИ            \n"
            << "======================================================\n"
            << "1. Просмотр всех правонарушений\n"
            << "2. Зарегистрировать правонарушение / решение суда\n"
            << "3. Редактировать протокол\n"
            << "4. Изменить статус оплаты штрафа\n"
            << "5. Удалить протокол\n"
            << "0. Назад в главное меню\n";
        int choice = InputValidator::readInt("Выберите пункт: ", "Пункт меню", 0, 5);
        if (choice == 0) return;

        clearScreen();
        switch (choice) {
        case 1: printViolationsTable(system.getAllViolations()); break;
        case 2: uiAddViolation(); break;
        case 3: uiEditViolation(); break;
        case 4: uiMarkPaid(); break;
        case 5: uiDeleteViolation(); break;
        }
        pauseScreen();
    }
}

void ConsoleUI::handleSearchMenu() {
    while (true) {
        clearScreen();
        std::cout << "======================================================\n"
            << "                 ПОИСК И ФИЛЬТРАЦИЯ                   \n"
            << "======================================================\n"
            << "1. Поиск по номеру протокола\n"
            << "2. Поиск всех нарушений по ФИО (или фрагменту ФИО)\n"
            << "3. Фильтрация по статье КоАП\n"
            << "4. Просмотр всех нарушений (сортировка по убыванию долга)\n"
            << "0. Назад в главное меню\n";
        int choice = InputValidator::readInt("Выберите пункт: ", "Пункт меню", 0, 4);
        if (choice == 0) return;
        clearScreen();
        if (choice == 1) {
            String protId = InputValidator::readNonEmpty("Введите номер протокола: ", "Номер протокола");
            Violation* v = system.searchByProtocol(protId);
            if (v == nullptr) std::cout << "Протокол не найден.\n";
            else std::cout << "Найдено:\n" << v << "\n";
        }
        else if (choice == 2) {
            String fio = InputValidator::readLettersOnly("Введите ФИО или часть ФИО: ", "ФИО", true);
            printViolationsTable(system.searchByFio(fio));
        }
        else if (choice == 3) {
            String art = InputValidator::readNonEmpty("Введите код статьи КоАП: ", "Статья КоАП");
            printViolationsTable(system.searchByArticle(art));
        }
        else if (choice == 4) {
            auto list = system.getAllViolations();
            std::sort(list.begin(), list.end(), [](const Violation* a, const Violation* b) {
                return a->getDebt() > b->getDebt();
                });
            printViolationsTable(list);
        }
        pauseScreen();
    }
}
void ConsoleUI::handleReportsMenu() {
    while (true) {
        clearScreen();
        std::cout << "======================================================\n"
            << "            АНАЛИТИКА И ФОРМИРОВАНИЕ ОТЧЕТОВ          \n"
            << "======================================================\n"
            << "1. Расчет задолженности конкретного гражданина\n"
            << "2. Общая сумма неоплаченных штрафов по всей картотеке\n"
            << "3. Экспорт выписки о задолженности в файл debt_report.txt\n"
            << "4. Просмотр справочника статей КоАП\n"
            << "0. Назад в главное меню\n";
        int choice = InputValidator::readInt("Выберите пункт: ", "Пункт меню", 0, 4);
        if (choice == 0) return;
        clearScreen();
        if (choice == 1) {
            String passId = InputValidator::readNonEmpty("Введите личный номер паспорта: ", "Личный номер");
            double debt = system.calcCitizenDebt(passId);
            std::cout << "Суммарная неоплаченная задолженность гражданина: "
                << std::fixed << std::setprecision(2) << debt << " BYN\n";
        }
        else if (choice == 2) {
            std::cout << "Общий долг по всем активным протоколам в системе: "
                << std::fixed << std::setprecision(2) << system.calcTotalSystemDebt() << " BYN\n";
        }
        else if (choice == 3) {
            String passId = InputValidator::readNonEmpty("Введите личный номер паспорта: ", "Личный номер");
            system.exportDebtReport(passId, "debt_report.txt");
            std::cout << "Выписка успешно сохранена в файл debt_report.txt!\n";
        }
        else if (choice == 4) {
            printArticlesTable();
        }
        pauseScreen();
    }
}
void ConsoleUI::showMainMenu() {
    clearScreen();
    std::cout << "======================================================\n"
        << "   ИНФОРМАЦИОННАЯ СИСТЕМА «ШТРАФЫ»  \n"
        << "======================================================\n"
        << "1. Граждане и водительский состав\n"
        << "2. Правонарушения и судебные решения\n"
        << "3. Поиск и сортировка\n"
        << "4. Аналитика и формирование отчетов\n"
        << "5. Отменить последнее действие (Undo)\n"
        << "6. Сохранить все изменения в файлы\n"
        << "0. Сохранить и выйти\n";
}
void ConsoleUI::run() {
    try {
        system.loadAll();
        std::cout << "Файлы данных успешно загружены.\n";
        pauseScreen();
    }
    catch (const AppException& ex) {
        std::cout << "Критическая ошибка инициализации: " << ex.what() << "\n";
        return;
    }
    while (true) {
        try {
            showMainMenu();
            int choice = InputValidator::readInt("Выберите раздел меню: ", "Главное меню", 0, 6);
            switch (choice) {
            case 1: handleCitizensMenu(); break;
            case 2: handleViolationsMenu(); break;
            case 3: handleSearchMenu(); break;
            case 4: handleReportsMenu(); break;
            case 5:
                system.undo();
                std::cout << "Последнее действие успешно отменено!\n";
                pauseScreen();
                break;
            case 6:
                system.saveAll();
                std::cout << "Все данные сохранены в файлы.\n";
                pauseScreen();
                break;
            case 0:
                system.saveAll();
                std::cout << "Данные сохранены. Завершение работы.\n";
                return;
            }
        }
        catch (const AppException& ex) {
            std::cout << "\n" << ex.what() << "\n";
            pauseScreen();
        }
        catch (const std::exception& ex) {
            std::cout << "\n[Системная ошибка]: " << ex.what() << "\n";
            pauseScreen();
        }
    }
}