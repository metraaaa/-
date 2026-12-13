#pragma once
#include "CourtTrafficCase.h"

class LicenseDeprivation : public CourtTrafficCase {
private:
    int deprivationMonths;
    String startDate;
    bool surrendered;

public:
    LicenseDeprivation() : deprivationMonths(1), surrendered(false) {}

    LicenseDeprivation(const String& protId, const String& dt, const String& passId,
        const String& artCode, const String& plate, const String& licNo,
        const String& court, const String& caseNo, double amt, bool isPaidFlag,
        int months, const String& sDate, bool isSurrendered)
        : CourtTrafficCase(protId, dt, passId, artCode, plate, licNo, court, caseNo, amt, isPaidFlag),
        deprivationMonths(1), surrendered(isSurrendered) {
        setDeprivationMonths(months);
        setStartDate(sDate);
    }

    ~LicenseDeprivation() override = default;

    int getDeprivationMonths() const;
    const String& getStartDate() const;
    bool isSurrendered() const;

    void setDeprivationMonths(int val);
    void setStartDate(const String& val);
    void setSurrendered(bool val);

    uint8_t getTypeTag() const override;
    String getTypeName() const override;
    Violation* clone() const override;

    void printConsole(std::ostream& os) const override;
    void readConsole(std::istream& is) override;
    void writeText(std::ofstream& ofs) const override;
    void readText(std::ifstream& ifs) override;
    void writeBinary(std::fstream& fs) const override;
    void readBinary(std::fstream& fs) override;

    friend std::ostream& operator<<(std::ostream& os, const LicenseDeprivation& v);
    friend std::istream& operator>>(std::istream& is, LicenseDeprivation& v);
    friend std::ofstream& operator<<(std::ofstream& ofs, const LicenseDeprivation& v);
    friend std::ifstream& operator>>(std::ifstream& ifs, LicenseDeprivation& v);
    friend std::fstream& operator<<(std::fstream& fs, const LicenseDeprivation& v);
    friend std::fstream& operator>>(std::fstream& fs, LicenseDeprivation& v);
};
