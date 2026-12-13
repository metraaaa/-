#pragma once
#include <cstdint>
#include "BaseFile.h"
#include "Violation.h"
#include "BinarySearchTree.h"

class BinaryFile : public BaseFile {
private:
    Violation* createByTag(uint8_t tag) const;

public:
    explicit BinaryFile(const String& fName) : BaseFile(fName) {}
    ~BinaryFile() override = default;

    void loadViolations(BinarySearchTree<Violation*, ViolationPtrLess>& violations) const;
    void saveViolations(const BinarySearchTree<Violation*, ViolationPtrLess>& violations) const;
};
