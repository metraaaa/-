#include "CourtTrafficCase.h"
#include <iomanip>

const String& CourtTrafficCase::getCourtName() const { return courtName; }
const String& CourtTrafficCase::getCaseNumber() const { return caseNumber; }
double CourtTrafficCase::getFineAmount() const { return fineAmount; }

void CourtTrafficCase::setCourtName(const String& val) {
    courtName = InputValidator::validateNonEmpty(val, "Наименование суда");
}

void CourtTrafficCase::setCaseNumber(const String& val) {
    caseNumber = InputValidator::validateNonEmpty(val, "Номер дела");
}

void CourtTrafficCase::setFineAmount(double val) {
    if (val <= 0.0) {
        throw InputException(23, "Судебный штраф", "Сумма должна быть больше 0.");
    }
    fineAmount = val;
}

uint8_t CourtTrafficCase::getTypeTag() const { return 3; }
String CourtTrafficCase::getTypeName() const { return "Суд ГАИ (штраф)"; }
double CourtTrafficCase::getDebt() const { return paid ? 0.0 : fineAmount; }
bool CourtTrafficCase::isPaid() const { return paid; }
void CourtTrafficCase::setPaid(bool status) { paid = status; }
Violation* CourtTrafficCase::clone() const { return new CourtTrafficCase(*this); }

void CourtTrafficCase::printConsole(std::ostream& os) const {
    TrafficViolation::printConsole(os);
    os << " | Суд: " << courtName << " (Дело № " << caseNumber << ")"
        << " | Штраф: " << std::fixed << std::setprecision(2) << fineAmount << " BYN"
        << " | Статус: " << (paid ? "Оплачен" : "НЕ ОПЛАЧЕН");
}

void CourtTrafficCase::readConsole(std::istream& is) {
    TrafficViolation::readConsole(is);
    setCourtName(InputValidator::readNonEmpty("Наименование суда: ", "Наименование суда"));
    setCaseNumber(InputValidator::readNonEmpty("Номер дела: ", "Номер дела"));
    setFineAmount(InputValidator::readDouble("Сумма судебного штрафа (BYN): ", "Судебный штраф", 0.01, 100000.0));
    setPaid(InputValidator::readBool("Оплачен (1 - да, 0 - нет): ", "Статус оплаты"));
}

void CourtTrafficCase::writeText(std::ofstream& ofs) const {
    TrafficViolation::writeText(ofs);
    ofs << ";" << courtName << ";" << caseNumber << ";"
        << std::fixed << std::setprecision(2) << fineAmount << ";" << (paid ? 1 : 0);
}

void CourtTrafficCase::readText(std::ifstream& ifs) {
    String line;
    if (!(ifs >> line) || line.empty()) return;
    auto parts = line.split(';');
    if (parts.size() != 11) {
        throw FileException(104, "violations.txt", "Неверное число полей в записи CourtTrafficCase.");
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
}

void CourtTrafficCase::writeBinary(std::fstream& fs) const {
    TrafficViolation::writeBinary(fs);
    courtName.writeBinary(fs); 
    caseNumber.writeBinary(fs);
    fs.write(reinterpret_cast<const char*>(&fineAmount), sizeof(fineAmount));
    fs.write(reinterpret_cast<const char*>(&paid), sizeof(paid));
}


void CourtTrafficCase::readBinary(std::fstream& fs) {
    TrafficViolation::readBinary(fs);
    fs >> courtName >> caseNumber; 
    fs.read(reinterpret_cast<char*>(&fineAmount), sizeof(fineAmount));
    fs.read(reinterpret_cast<char*>(&paid), sizeof(paid));
    if (!fs) {
        throw FileException(105, "violations.bin", "Ошибка чтения судебного постановления.");
    }
}

std::ostream& operator<<(std::ostream& os, const CourtTrafficCase& v) { v.printConsole(os); return os; }
std::istream& operator>>(std::istream& is, CourtTrafficCase& v) { v.readConsole(is); return is; }
std::ofstream& operator<<(std::ofstream& ofs, const CourtTrafficCase& v) { v.writeText(ofs); ofs << "\n"; return ofs; }
std::ifstream& operator>>(std::ifstream& ifs, CourtTrafficCase& v) { v.readText(ifs); return ifs; }
std::fstream& operator<<(std::fstream& fs, const CourtTrafficCase& v) {
    uint8_t tag = v.getTypeTag();
    fs.write(reinterpret_cast<const char*>(&tag), sizeof(tag));
    v.writeBinary(fs);
    return fs;
}
std::fstream& operator>>(std::fstream& fs, CourtTrafficCase& v) { v.readBinary(fs); return fs; }
