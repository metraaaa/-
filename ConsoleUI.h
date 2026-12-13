#pragma once
#include <vector>
#include "FineSystem.h"

class ConsoleUI {
private:
    FineSystem& system;

    void clearScreen() const;
    void pauseScreen() const;

    void showMainMenu();
    void handleCitizensMenu();
    void handleViolationsMenu();
    void handleSearchMenu();
    void handleReportsMenu();

    void printCitizensTable(const std::vector<Citizen>& list) const;
    void printViolationsTable(const std::vector<Violation*>& list) const;
    void printArticlesTable() const;

    void uiAddCitizen();
    void uiEditCitizen();
    void uiDeleteCitizen();

    void uiAddViolation();
    void uiEditViolation();
    void uiMarkPaid();
    void uiDeleteViolation();

public:
    explicit ConsoleUI(FineSystem& sys) : system(sys) {}
    ~ConsoleUI() = default;

    void run();
};
