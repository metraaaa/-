#include "LicenseDeprivation.h"
#include <iomanip>

int LicenseDeprivation::getDeprivationMonths() const { return deprivationMonths; }
const String& LicenseDeprivation::getStartDate() const { return startDate; }
bool LicenseDeprivation::isSurrendered() const { return surrendered; }

void LicenseDeprivation::setDeprivationMonths(int val) {
    if (val < 1 || val > 60) {
        throw InputException(24, "Срок лишения", "Срок должен быть от 1 до 60 мес.");
    }
    deprivationMonths = val;
}

void LicenseDeprivation::setStartDate(const String& val) {
    startDate = InputValidator::validateDate(val, "Дата начала лишения");
}

void LicenseDeprivation::setSurrendered(bool val) { surrendered = val; }

uint8_t LicenseDeprivation::getTypeTag() const { return 4; }
String LicenseDeprivation::getTypeName() const { return "Лишение ВУ (Суд)"; }
Violation* LicenseDeprivation::clone() const { return new LicenseDeprivation(*this); }

void LicenseDeprivation::printConsole(std::ostream& os) const {
    CourtTrafficCase::printConsole(os);
    os << " | Лишение: " << deprivationMonths << " мес. с " << startDate
        << " | ВУ: " << (surrendered ? "Сдано" : "Не сдано");
}

void LicenseDeprivation::readConsole(std::istream& is) {
    CourtTrafficCase::readConsole(is);
    setDeprivationMonths(InputValidator::readInt("Срок лишения (мес., 1-60): ", "Срок лишения", 1, 60));
    setStartDate(InputValidator::readDate("Дата начала лишения (ГГГГ-ММ-ДД): ", "Дата начала лишения"));
    setSurrendered(InputValidator::readBool("ВУ сдано/изъято (1 - да, 0 - нет): ", "Статус сдачи ВУ"));
}

void LicenseDeprivation::writeText(std::ofstream& ofs) const {
    CourtTrafficCase::writeText(ofs);
    ofs << ";" << deprivationMonths << ";" << startDate << ";" << (surrendered ? 1 : 0);
}

void LicenseDeprivation::readText(std::ifstream& ifs) {
    String line;
    if (!(ifs >> line) || line.empty()) return;
    auto parts = line.split(';');
    if (parts.size() != 14) {
        throw FileException(104, "violations.txt", "Неверное число полей в записи LicenseDeprivation.");
    }
    setProtocolId(parts[1]);
    setDate(parts[2]);
    setPassportId(parts[3]);
    setArticleCode(parts[4]);
    setPlateNumber(parts[5]);
    setLicenseNumber(parts[6]);
    setCourtName(parts[7]);
    setCaseNumber(parts[8]);
    setFineAmount(InputValidator::parseDouble(parts[9], "Судебный штраф", 0.01, 100000.0));
    setPaid(InputValidator::parseInt(parts[10], "Статус оплаты", 0, 1) == 1);
    setDeprivationMonths(InputValidator::parseInt(parts[11], "Срок лишения", 1, 60));
    setStartDate(parts[12]);
    setSurrendered(InputValidator::parseInt(parts[13], "Статус сдачи ВУ", 0, 1) == 1);
}

void LicenseDeprivation::writeBinary(std::fstream& fs) const {
    CourtTrafficCase::writeBinary(fs);
    fs.write(reinterpret_cast<const char*>(&deprivationMonths), sizeof(deprivationMonths));
    startDate.writeBinary(fs);
    fs.write(reinterpret_cast<const char*>(&surrendered), sizeof(surrendered));
}


void LicenseDeprivation::readBinary(std::fstream& fs) {
    CourtTrafficCase::readBinary(fs);
    fs.read(reinterpret_cast<char*>(&deprivationMonths), sizeof(deprivationMonths));
    fs >> startDate;
    fs.read(reinterpret_cast<char*>(&surrendered), sizeof(surrendered));
    if (!fs) {
        throw FileException(105, "violations.bin", "Ошибка чтения данных о лишении прав.");
    }
}

std::ostream& operator<<(std::ostream& os, const LicenseDeprivation& v) { v.printConsole(os); return os; }
std::istream& operator>>(std::istream& is, LicenseDeprivation& v) { v.readConsole(is); return is; }
std::ofstream& operator<<(std::ofstream& ofs, const LicenseDeprivation& v) { v.writeText(ofs); ofs << "\n"; return ofs; }
std::ifstream& operator>>(std::ifstream& ifs, LicenseDeprivation& v) { v.readText(ifs); return ifs; }
std::fstream& operator<<(std::fstream& fs, const LicenseDeprivation& v) {
    uint8_t tag = v.getTypeTag();
    fs.write(reinterpret_cast<const char*>(&tag), sizeof(tag));
    v.writeBinary(fs);
    return fs;
}
std::fstream& operator>>(std::fstream& fs, LicenseDeprivation& v) { v.readBinary(fs); return fs; }
