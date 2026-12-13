#include "Violation.h"

const String& Violation::getProtocolId() const { return protocolId; }
const String& Violation::getDate() const { return date; }
const String& Violation::getPassportId() const { return passportId; }
const String& Violation::getArticleCode() const { return articleCode; }

void Violation::setProtocolId(const String& val) {
    protocolId = InputValidator::validateNonEmpty(val, "Номер протокола");
}

void Violation::setDate(const String& val) {
    date = InputValidator::validateDate(val, "Дата нарушения");
}

void Violation::setPassportId(const String& val) {
    passportId = InputValidator::validateNonEmpty(val, "Личный номер");
}

void Violation::setArticleCode(const String& val) {
    articleCode = InputValidator::validateNonEmpty(val, "Статья КоАП");
}

void Violation::printConsole(std::ostream& os) const {
    os << "[" << getTypeName() << "] Протокол: " << protocolId
        << " | Дата: " << date
        << " | Паспорт: " << passportId
        << " | Статья: " << articleCode;
}

void Violation::readConsole(std::istream& is) {
    (void)is;
    setProtocolId(InputValidator::readNonEmpty("Номер протокола: ", "Номер протокола"));
    setDate(InputValidator::readDate("Дата нарушения (ГГГГ-ММ-ДД): ", "Дата нарушения"));
    setPassportId(InputValidator::readNonEmpty("Личный номер гражданина: ", "Личный номер"));
    setArticleCode(InputValidator::readNonEmpty("Статья КоАП: ", "Статья КоАП"));
}

void Violation::writeText(std::ofstream& ofs) const {
    ofs << static_cast<int>(getTypeTag()) << ";"
        << protocolId << ";" << date << ";"
        << passportId << ";" << articleCode;
}

void Violation::readText(std::ifstream& ifs) 
{
    String line;
    if (!(ifs >> line) || line.empty()) return;
    auto parts = line.split(';');
    if (parts.size() < 5) {
        throw FileException(104, "violations.txt", "Недостаточно полей в текстовой записи нарушения.");
    }
    setProtocolId(parts[1]);
    setDate(parts[2]);
    setPassportId(parts[3]);
    setArticleCode(parts[4]);
}

void Violation::writeBinary(std::fstream& fs) const 
{
    protocolId.writeBinary(fs); 
    date.writeBinary(fs);
    passportId.writeBinary(fs);
    articleCode.writeBinary(fs);
}


void Violation::readBinary(std::fstream& fs) {
    fs >> protocolId >> date >> passportId >> articleCode; 
}


bool Violation::operator<(const Violation& other) const { return protocolId < other.protocolId; }
bool Violation::operator>(const Violation& other) const { return protocolId > other.protocolId; }
bool Violation::operator==(const Violation& other) const { return protocolId == other.protocolId; }
bool Violation::operator!=(const Violation& other) const { return protocolId != other.protocolId; }

std::ostream& operator<<(std::ostream& os, const Violation& v) { v.printConsole(os); return os; }
std::istream& operator>>(std::istream& is, Violation& v) { v.readConsole(is); return is; }

std::ofstream& operator<<(std::ofstream& ofs, const Violation& v) { v.writeText(ofs); ofs << "\n"; return ofs; }
std::ifstream& operator>>(std::ifstream& ifs, Violation& v) { v.readText(ifs); return ifs; }

std::fstream& operator<<(std::fstream& fs, const Violation& v) {
    uint8_t tag = v.getTypeTag();
    fs.write(reinterpret_cast<const char*>(&tag), sizeof(tag));
    v.writeBinary(fs);
    return fs;
}
std::fstream& operator>>(std::fstream& fs, Violation& v) { v.readBinary(fs); return fs; }

bool ViolationPtrLess::operator()(const Violation* a, const Violation* b) const {
    return a->getProtocolId() < b->getProtocolId();
}
