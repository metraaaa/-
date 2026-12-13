#pragma once
#include "TrafficViolation.h"

class CourtTrafficCase : public TrafficViolation {
protected:
    String courtName;
    String caseNumber;
    double fineAmount;
    bool paid;

public:
    CourtTrafficCase() : fineAmount(0.0), paid(false) {}

    CourtTrafficCase(const String& protId, const String& dt, const String& passId,
        const String& artCode, const String& plate, const String& licNo,
        const String& court, const String& caseNo, double amt, bool isPaidFlag)
        : TrafficViolation(protId, dt, passId, artCode, plate, licNo),
        fineAmount(0.0), paid(isPaidFlag) {
        setCourtName(court);
        setCaseNumber(caseNo);
        setFineAmount(amt);
    }

    virtual ~CourtTrafficCase() = default;

    const String& getCourtName() const;
    const String& getCaseNumber() const;
    double getFineAmount() const;

    void setCourtName(const String& val);
    void setCaseNumber(const String& val);
    void setFineAmount(double val);

    uint8_t getTypeTag() const override;
    String getTypeName() const override;
    double getDebt() const override;
    bool isPaid() const override;
    void setPaid(bool status) override;
    Violation* clone() const override;

    void printConsole(std::ostream& os) const override;
    void readConsole(std::istream& is) override;
    void writeText(std::ofstream& ofs) const override;
    void readText(std::ifstream& ifs) override;
    void writeBinary(std::fstream& fs) const override;
    void readBinary(std::fstream& fs) override;

    friend std::ostream& operator<<(std::ostream& os, const CourtTrafficCase& v);
    friend std::istream& operator>>(std::istream& is, CourtTrafficCase& v);
    friend std::ofstream& operator<<(std::ofstream& ofs, const CourtTrafficCase& v);
    friend std::ifstream& operator>>(std::ifstream& ifs, CourtTrafficCase& v);
    friend std::fstream& operator<<(std::fstream& fs, const CourtTrafficCase& v);
    friend std::fstream& operator>>(std::fstream& fs, CourtTrafficCase& v);
};
