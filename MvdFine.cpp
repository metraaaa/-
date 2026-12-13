#include "MvdFine.h"
#include <iomanip>

double MvdFine::getAmount() const { return amount; }

void MvdFine::setAmount(double val) {
    if (val <= 0.0) {
        throw InputException(23, "Сумма штрафа", "Сумма должна быть больше 0.");
    }
    amount = val;
}

uint8_t MvdFine::getTypeTag() const { return 2; }
String MvdFine::getTypeName() const { return "Штраф МВД"; }
double MvdFine::getDebt() const { return paid ? 0.0 : amount; }
bool MvdFine::isPaid() const { return paid; }
void MvdFine::setPaid(bool status) { paid = status; }
Violation* MvdFine::clone() const { return new MvdFine(*this); }

void MvdFine::printConsole(std::ostream& os) const {
    MvdViolation::printConsole(os);
    os << " | Сумма: " << std::fixed << std::setprecision(2) << amount << " BYN"
        << " | Статус: " << (paid ? "Оплачен" : "НЕ ОПЛАЧЕН");
}

void MvdFine::readConsole(std::istream& is) {
    MvdViolation::readConsole(is);
    setAmount(InputValidator::readDouble("Сумма штрафа (BYN): ", "Сумма штрафа", 0.01, 100000.0));
    setPaid(InputValidator::readBool("Оплачен (1 - да, 0 - нет): ", "Статус оплаты"));
}

void MvdFine::writeText(std::ofstream& ofs) const {
    MvdViolation::writeText(ofs);
    ofs << ";" << std::fixed << std::setprecision(2) << amount << ";" << (paid ? 1 : 0);
}

void MvdFine::readText(std::ifstream& ifs) {
    String line;
    if (!(ifs >> line) || line.empty()) return;
    auto parts = line.split(';');
    if (parts.size() != 9) {
        throw FileException(104, "violations.txt", "Неверное число полей в записи MvdFine.");
    }
    setProtocolId(parts[1]);
    setDate(parts[2]);
    setPassportId(parts[3]);
    setArticleCode(parts[4]);
    setLocation(parts[5]);
    setDescription(parts[6]);
    setAmount(InputValidator::parseDouble(parts[7], "Сумма штрафа", 0.01, 100000.0));
    setPaid(InputValidator::parseInt(parts[8], "Статус оплаты", 0, 1) == 1);
}

void MvdFine::writeBinary(std::fstream& fs) const {
    MvdViolation::writeBinary(fs);
    fs.write(reinterpret_cast<const char*>(&amount), sizeof(amount));
    fs.write(reinterpret_cast<const char*>(&paid), sizeof(paid));
}

void MvdFine::readBinary(std::fstream& fs) {
    MvdViolation::readBinary(fs);
    fs.read(reinterpret_cast<char*>(&amount), sizeof(amount));
    fs.read(reinterpret_cast<char*>(&paid), sizeof(paid));
    if (!fs) {
        throw FileException(105, "violations.bin", "Ошибка чтения данных штрафа МВД.");
    }
}

std::ostream& operator<<(std::ostream& os, const MvdFine& v) { v.printConsole(os); return os; }
std::istream& operator>>(std::istream& is, MvdFine& v) { v.readConsole(is); return is; }
std::ofstream& operator<<(std::ofstream& ofs, const MvdFine& v) { v.writeText(ofs); ofs << "\n"; return ofs; }
std::ifstream& operator>>(std::ifstream& ifs, MvdFine& v) { v.readText(ifs); return ifs; }
std::fstream& operator<<(std::fstream& fs, const MvdFine& v) {
    uint8_t tag = v.getTypeTag();
    fs.write(reinterpret_cast<const char*>(&tag), sizeof(tag));
    v.writeBinary(fs);
    return fs;
}
std::fstream& operator>>(std::fstream& fs, MvdFine& v) { v.readBinary(fs); return fs; }
