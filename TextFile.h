#pragma once
#include <vector>
#include "BaseFile.h"
#include "Article.h"
#include "Citizen.h"
#include "Violation.h"
#include "BinarySearchTree.h"

class TextFile : public BaseFile {
private:
    static String getCurrentTimestamp();

public:
    explicit TextFile(const String& fName) : BaseFile(fName) {}
    ~TextFile() override = default;

    void loadArticles(std::vector<Article>& articles) const;
    void saveArticles(const std::vector<Article>& articles) const;

    void loadCitizens(BinarySearchTree<Citizen>& citizens) const;
    void saveCitizens(const BinarySearchTree<Citizen>& citizens) const;

    void appendLog(const String& opType, const String& key, const String& details) const;
    void saveDebtReport(const Citizen& citizen, const std::vector<Violation*>& items, double totalDebt) const;
};
