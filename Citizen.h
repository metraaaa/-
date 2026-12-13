#pragma once
#include <iostream>
#include <fstream>
#include "String.h"
#include "InputValidator.h"
#include "FileException.h"

class Citizen {
private:
    String passportId;
    String fullName;
    String birthDate;
    String address;
    bool hasLicense;
    String licenseNumber;
    bool isDeprived;

public:
    Citizen() : hasLicense(false), licenseNumber("-"), isDeprived(false) {}

    Citizen(const String& passId, const String& name, const String& bDate,
        const String& addr, bool hasLic, const String& licNo, bool deprived)
        : hasLicense(false), licenseNumber("-"), isDeprived(false) {
        setPassportId(passId);
        setFullName(name);
        setBirthDate(bDate);
        setAddress(addr);
        setHasLicense(hasLic);
        setLicenseNumber(hasLic ? licNo : String("-"));
        setIsDeprived(hasLic ? deprived : false);
    }

    ~Citizen() = default;

    const String& getPassportId() const;
    const String& getFullName() const;
    const String& getBirthDate() const;
    const String& getAddress() const;
    bool getHasLicense() const;
    const String& getLicenseNumber() const;
    bool getIsDeprived() const;

    void setPassportId(const String& val);
    void setFullName(const String& val);
    void setBirthDate(const String& val);
    void setAddress(const String& val);
    void setHasLicense(bool val);
    void setLicenseNumber(const String& val);
    void setIsDeprived(bool val);

    bool operator<(const Citizen& other) const;
    bool operator>(const Citizen& other) const;
    bool operator==(const Citizen& other) const;
    bool operator!=(const Citizen& other) const;

    // Консольный поток
    friend std::ostream& operator<<(std::ostream& os, const Citizen& c);
    friend std::istream& operator>>(std::istream& is, Citizen& c);

    // Текстовый файл
    friend std::ofstream& operator<<(std::ofstream& ofs, const Citizen& c);
    friend std::ifstream& operator>>(std::ifstream& ifs, Citizen& c);

    // Бинарный файл
    friend std::fstream& operator<<(std::fstream& fs, const Citizen& c);
    friend std::fstream& operator>>(std::fstream& fs, Citizen& c);
};
