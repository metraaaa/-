#include "TrafficViolation.h"

const String& TrafficViolation::getPlateNumber() const { return plateNumber; }
const String& TrafficViolation::getLicenseNumber() const { return licenseNumber; }

void TrafficViolation::setPlateNumber(const String& val) {
    plateNumber = InputValidator::validateNonEmpty(val, "Госномер ТС");
}

void TrafficViolation::setLicenseNumber(const String& val) {
    licenseNumber = InputValidator::validateNonEmpty(val, "Номер ВУ");
}

void TrafficViolation::printConsole(std::ostream& os) const {
    Violation::printConsole(os);
    os << " | ТС: " << plateNumber << " | ВУ: " << licenseNumber;
}

void TrafficViolation::readConsole(std::istream& is) {
    Violation::readConsole(is);
    setPlateNumber(InputValidator::readNonEmpty("Госномер ТС: ", "Госномер ТС"));
    setLicenseNumber(InputValidator::readNonEmpty("Номер ВУ: ", "Номер ВУ"));
}

void TrafficViolation::writeText(std::ofstream& ofs) const {
    Violation::writeText(ofs);
    ofs << ";" << plateNumber << ";" << licenseNumber;
}

void TrafficViolation::writeBinary(std::fstream& fs) const {
    Violation::writeBinary(fs);
    plateNumber.writeBinary(fs); 
    licenseNumber.writeBinary(fs);
}


void TrafficViolation::readBinary(std::fstream& fs) {
    Violation::readBinary(fs);
    fs >> plateNumber >> licenseNumber;
}


std::ostream& operator<<(std::ostream& os, const TrafficViolation& v) { v.printConsole(os); return os; }
std::istream& operator>>(std::istream& is, TrafficViolation& v) { v.readConsole(is); return is; }
std::ofstream& operator<<(std::ofstream& ofs, const TrafficViolation& v) { v.writeText(ofs); ofs << "\n"; return ofs; }
std::ifstream& operator>>(std::ifstream& ifs, TrafficViolation& v) { v.readText(ifs); return ifs; }
std::fstream& operator<<(std::fstream& fs, const TrafficViolation& v) {
    uint8_t tag = v.getTypeTag();
    fs.write(reinterpret_cast<const char*>(&tag), sizeof(tag));
    v.writeBinary(fs);
    return fs;
}
std::fstream& operator>>(std::fstream& fs, TrafficViolation& v) { v.readBinary(fs); return fs; }
