#include "MvdViolation.h"

const String& MvdViolation::getLocation() const { return location; }
const String& MvdViolation::getDescription() const { return description; }

void MvdViolation::setLocation(const String& val) {
    location = InputValidator::validateNonEmpty(val, "Место нарушения");
}

void MvdViolation::setDescription(const String& val) {
    description = InputValidator::validateNonEmpty(val, "Фабула нарушения");
}

void MvdViolation::printConsole(std::ostream& os) const {
    Violation::printConsole(os);
    os << " | Место: " << location << " | Фабула: " << description;
}

void MvdViolation::readConsole(std::istream& is) {
    Violation::readConsole(is);
    setLocation(InputValidator::readNonEmpty("Место нарушения: ", "Место нарушения"));
    setDescription(InputValidator::readNonEmpty("Фабула (описание): ", "Фабула нарушения"));
}

void MvdViolation::writeText(std::ofstream& ofs) const {
    Violation::writeText(ofs);
    ofs << ";" << location << ";" << description;
}

void MvdViolation::writeBinary(std::fstream& fs) const {
    Violation::writeBinary(fs);
    location.writeBinary(fs); 
    description.writeBinary(fs);
}


void MvdViolation::readBinary(std::fstream& fs) {
    Violation::readBinary(fs);
    fs >> location >> description; 
}


std::ostream& operator<<(std::ostream& os, const MvdViolation& v) { v.printConsole(os); return os; }
std::istream& operator>>(std::istream& is, MvdViolation& v) { v.readConsole(is); return is; }
std::ofstream& operator<<(std::ofstream& ofs, const MvdViolation& v) { v.writeText(ofs); ofs << "\n"; return ofs; }
std::ifstream& operator>>(std::ifstream& ifs, MvdViolation& v) { v.readText(ifs); return ifs; }
std::fstream& operator<<(std::fstream& fs, const MvdViolation& v) {
    uint8_t tag = v.getTypeTag();
    fs.write(reinterpret_cast<const char*>(&tag), sizeof(tag));
    v.writeBinary(fs);
    return fs;
}
std::fstream& operator>>(std::fstream& fs, MvdViolation& v) { v.readBinary(fs); return fs; }
