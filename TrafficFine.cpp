#include "TrafficFine.h"
#include <iomanip>

double TrafficFine::getAmount() const { return amount; }

void TrafficFine::setAmount(double val) {
    if (val <= 0.0) {
        throw InputException(23, "Сумма штрафа", "Сумма должна быть больше 0.");
    }
    amount = val;
}

uint8_t TrafficFine::getTypeTag() const { return 1; }
String TrafficFine::getTypeName() const { return "Штраф ГАИ"; }
double TrafficFine::getDebt() const { return paid ? 0.0 : amount; }
bool TrafficFine::isPaid() const { return paid; }
void TrafficFine::setPaid(bool status) { paid = status; }
Violation* TrafficFine::clone() const { return new TrafficFine(*this); }

void TrafficFine::printConsole(std::ostream& os) const {
    TrafficViolation::printConsole(os);
    os << " | Сумма: " << std::fixed << std::setprecision(2) << amount << " BYN"
        << " | Статус: " << (paid ? "Оплачен" : "НЕ ОПЛАЧЕН");
}

void TrafficFine::readConsole(std::istream& is) {
    TrafficViolation::readConsole(is);
    setAmount(InputValidator::readDouble("Сумма штрафа (BYN): ", "Сумма штрафа", 0.01, 100000.0));
    setPaid(InputValidator::readBool("Оплачен (1 - да, 0 - нет): ", "Статус оплаты"));
}

void TrafficFine::writeText(std::ofstream& ofs) const {
    TrafficViolation::writeText(ofs);
    ofs << ";" << std::fixed << std::setprecision(2) << amount << ";" << (paid ? 1 : 0);
}

void TrafficFine::readText(std::ifstream& ifs) {
    String line;
    if (!(ifs >> line) || line.empty()) return;
    auto parts = line.split(';');
    if (parts.size() != 9) {
        throw FileException(104, "violations.txt", "Неверное число полей в записи TrafficFine.");
    }
    setProtocolId(parts[1]);
    setDate(parts[2]);
    setPassportId(parts[3]);
    setArticleCode(parts[4]);
    setPlateNumber(parts[5]);
    setLicenseNumber(parts[6]);
    setAmount(InputValidator::parseDouble(parts[7], "Сумма штрафа", 0.01, 100000.0));
    setPaid(InputValidator::parseInt(parts[8], "Статус оплаты", 0, 1) == 1);
}

void TrafficFine::writeBinary(std::fstream& fs) const {
    TrafficViolation::writeBinary(fs);
    fs.write(reinterpret_cast<const char*>(&amount), sizeof(amount));
    fs.write(reinterpret_cast<const char*>(&paid), sizeof(paid));
}

void TrafficFine::readBinary(std::fstream& fs) {
    TrafficViolation::readBinary(fs);
    fs.read(reinterpret_cast<char*>(&amount), sizeof(amount));
    fs.read(reinterpret_cast<char*>(&paid), sizeof(paid));
    if (!fs) {
        throw FileException(105, "violations.bin", "Ошибка чтения данных штрафа ГАИ.");
    }
}

std::ostream& operator<<(std::ostream& os, const TrafficFine& v) { v.printConsole(os); return os; }
std::istream& operator>>(std::istream& is, TrafficFine& v) { v.readConsole(is); return is; }
std::ofstream& operator<<(std::ofstream& ofs, const TrafficFine& v) { v.writeText(ofs); ofs << "\n"; return ofs; }
std::ifstream& operator>>(std::ifstream& ifs, TrafficFine& v) { v.readText(ifs); return ifs; }
std::fstream& operator<<(std::fstream& fs, const TrafficFine& v) {
    uint8_t tag = v.getTypeTag();
    fs.write(reinterpret_cast<const char*>(&tag), sizeof(tag));
    v.writeBinary(fs);
    return fs;
}
std::fstream& operator>>(std::fstream& fs, TrafficFine& v) { v.readBinary(fs); return fs; }
