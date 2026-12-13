#include "Citizen.h"
#include <iomanip>

const String& Citizen::getPassportId() const { return passportId; }
const String& Citizen::getFullName() const { return fullName; }
const String& Citizen::getBirthDate() const { return birthDate; }
const String& Citizen::getAddress() const { return address; }
bool Citizen::getHasLicense() const { return hasLicense; }
const String& Citizen::getLicenseNumber() const { return licenseNumber; }
bool Citizen::getIsDeprived() const { return isDeprived; }

void Citizen::setPassportId(const String& val) {
    passportId = InputValidator::validateNonEmpty(val, "Личный номер");
}

void Citizen::setFullName(const String& val) {
    fullName = InputValidator::validateLettersOnly(val, "ФИО", true);
}

void Citizen::setBirthDate(const String& val) {
    birthDate = InputValidator::validateDate(val, "Дата рождения");
}

void Citizen::setAddress(const String& val) {
    address = InputValidator::validateNonEmpty(val, "Адрес");
}

void Citizen::setHasLicense(bool val) {
    hasLicense = val;
    if (!hasLicense) {
        licenseNumber = "-";
        isDeprived = false;
    }
}

void Citizen::setLicenseNumber(const String& val) {
    if (!hasLicense) {
        licenseNumber = "-";
    }
    else {
        licenseNumber = InputValidator::validateNonEmpty(val, "Номер ВУ");
    }
}

void Citizen::setIsDeprived(bool val) {
    if (!hasLicense && val) {
        throw InputException(22, "Статус лишения", "Нельзя лишить прав гражданина без ВУ.");
    }
    isDeprived = val;
}

bool Citizen::operator<(const Citizen& other) const { return passportId < other.passportId; }
bool Citizen::operator>(const Citizen& other) const { return passportId > other.passportId; }
bool Citizen::operator==(const Citizen& other) const { return passportId == other.passportId; }
bool Citizen::operator!=(const Citizen& other) const { return passportId != other.passportId; }

std::ostream& operator<<(std::ostream& os, const Citizen& c) {
    os << std::left << std::setw(15) << c.passportId
        << " | " << std::setw(26) << c.fullName
        << " | " << std::setw(10) << c.birthDate
        << " | " << std::setw(10) << (c.hasLicense ? c.licenseNumber : String("Нет ВУ"))
        << " | " << (c.isDeprived ? "ЛИШЕН" : "Активен");
    return os;
}

std::istream& operator>>(std::istream& is, Citizen& c) {
    (void)is;
    c.setPassportId(InputValidator::readNonEmpty("Личный номер паспорта: ", "Личный номер"));
    c.setFullName(InputValidator::readLettersOnly("ФИО гражданина: ", "ФИО", true));
    c.setBirthDate(InputValidator::readDate("Дата рождения (ГГГГ-ММ-ДД): ", "Дата рождения"));
    c.setAddress(InputValidator::readNonEmpty("Адрес регистрации: ", "Адрес"));
    bool hasLic = InputValidator::readBool("Наличие ВУ (1 - да, 0 - нет): ", "Наличие ВУ");
    c.setHasLicense(hasLic);
    if (hasLic) {
        c.setLicenseNumber(InputValidator::readNonEmpty("Номер ВУ: ", "Номер ВУ"));
        c.setIsDeprived(InputValidator::readBool("Лишен прав (1 - да, 0 - нет): ", "Статус лишения"));
    }
    return is;
}

std::ofstream& operator<<(std::ofstream& ofs, const Citizen& c) {
    ofs << c.passportId << ";" << c.fullName << ";" << c.birthDate << ";"
        << c.address << ";" << (c.hasLicense ? 1 : 0) << ";"
        << c.licenseNumber << ";" << (c.isDeprived ? 1 : 0) << "\n";
    return ofs;
}

std::ifstream& operator>>(std::ifstream& ifs, Citizen& c) {
    String line;
    if (!(ifs >> line) || line.empty()) return ifs;
    auto parts = line.split(';');
    if (parts.size() != 7) {
        throw FileException(104, "citizens.txt", "Неверное количество полей в записи гражданина.");
    }
    c.setPassportId(parts[0]);
    c.setFullName(parts[1]);
    c.setBirthDate(parts[2]);
    c.setAddress(parts[3]);
    bool hasLic = (InputValidator::parseInt(parts[4], "Наличие ВУ", 0, 1) == 1);
    c.setHasLicense(hasLic);
    c.setLicenseNumber(parts[5]);
    bool deprived = (InputValidator::parseInt(parts[6], "Лишение ВУ", 0, 1) == 1);
    c.setIsDeprived(deprived);
    return ifs;
}

std::fstream& operator<<(std::fstream& fs, const Citizen& c) {
    c.passportId.writeBinary(fs);
    c.fullName.writeBinary(fs);
    c.birthDate.writeBinary(fs);
    c.address.writeBinary(fs);
    fs.write(reinterpret_cast<const char*>(&c.hasLicense), sizeof(c.hasLicense));
    c.licenseNumber.writeBinary(fs); 
    fs.write(reinterpret_cast<const char*>(&c.isDeprived), sizeof(c.isDeprived));
    return fs;
}

std::fstream& operator>>(std::fstream& fs, Citizen& c) {
    fs >> c.passportId >> c.fullName >> c.birthDate >> c.address;
    fs.read(reinterpret_cast<char*>(&c.hasLicense), sizeof(c.hasLicense));
    fs >> c.licenseNumber;
    fs.read(reinterpret_cast<char*>(&c.isDeprived), sizeof(c.isDeprived));
    if (!fs) {
        throw FileException(105, "citizens.bin", "Ошибка чтения бинарной записи гражданина.");
    }
    return fs;
}

