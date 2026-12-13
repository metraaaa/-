#include "BinaryFile.h"
#include "TrafficFine.h"
#include "MvdFine.h"
#include "CourtTrafficCase.h"
#include "LicenseDeprivation.h"

Violation* BinaryFile::createByTag(uint8_t tag) const {
    switch (tag) {
    case 1: return new TrafficFine();
    case 2: return new MvdFine();
    case 3: return new CourtTrafficCase();
    case 4: return new LicenseDeprivation();
    default:
        throw FileException(106, fileName.c_str(), "Неизвестный тег типа в бинарном файле.");
    }
}

void BinaryFile::loadViolations(BinarySearchTree<Violation*, ViolationPtrLess>& violations) const {
    std::fstream fs(fileName.c_str(), std::ios::in | std::ios::binary);
    checkStreamOpen(fs, 101, "Не удалось открыть бинарный файл правонарушений.");

    for (auto it = violations.begin(); it != violations.end(); ++it) {
        delete* it;
    }
    violations.clear();

    while (fs.peek() != EOF) {
        uint8_t tag = 0;
        fs.read(reinterpret_cast<char*>(&tag), sizeof(tag));
        if (fs.eof()) break;
        if (!fs) {
            throw FileException(105, fileName.c_str(), "Ошибка чтения тега записи.");
        }

        Violation* obj = createByTag(tag);
        try {
            fs >> *obj;
            violations.insert(obj);
        }
        catch (...) {
            delete obj;
            throw;
        }
    }
}

void BinaryFile::saveViolations(const BinarySearchTree<Violation*, ViolationPtrLess>& violations) const {
    std::fstream fs(fileName.c_str(), std::ios::out | std::ios::binary | std::ios::trunc);
    checkStreamOpen(fs, 102, "Не удалось открыть бинарный файл для записи.");

    for (auto it = violations.begin(); it != violations.end(); ++it) {
        fs << *(*it);
    }
}
