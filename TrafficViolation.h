#pragma once
#include "Violation.h"

class TrafficViolation : public Violation {
protected:
    String plateNumber;
    String licenseNumber;

public:
    TrafficViolation() = default;

    TrafficViolation(const String& protId, const String& dt, const String& passId,
        const String& artCode, const String& plate, const String& licNo)
        : Violation(protId, dt, passId, artCode) {
        setPlateNumber(plate);
        setLicenseNumber(licNo);
    }

    virtual ~TrafficViolation() = default;

    const String& getPlateNumber() const;
    const String& getLicenseNumber() const;
    void setPlateNumber(const String& val);
    void setLicenseNumber(const String& val);

    void printConsole(std::ostream& os) const override;
    void readConsole(std::istream& is) override;
    void writeText(std::ofstream& ofs) const override;
    void writeBinary(std::fstream& fs) const override;
    void readBinary(std::fstream& fs) override;

    friend std::ostream& operator<<(std::ostream& os, const TrafficViolation& v);
    friend std::istream& operator>>(std::istream& is, TrafficViolation& v);
    friend std::ofstream& operator<<(std::ofstream& ofs, const TrafficViolation& v);
    friend std::ifstream& operator>>(std::ifstream& ifs, TrafficViolation& v);
    friend std::fstream& operator<<(std::fstream& fs, const TrafficViolation& v);
    friend std::fstream& operator>>(std::fstream& fs, TrafficViolation& v);
};
