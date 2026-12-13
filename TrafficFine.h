#pragma once
#include "TrafficViolation.h"

class TrafficFine : public TrafficViolation {
private:
    double amount;
    bool paid;

public:
    TrafficFine() : amount(0.0), paid(false) {}

    TrafficFine(const String& protId, const String& dt, const String& passId,
        const String& artCode, const String& plate, const String& licNo,
        double amt, bool isPaidFlag)
        : TrafficViolation(protId, dt, passId, artCode, plate, licNo),
        amount(0.0), paid(isPaidFlag) {
        setAmount(amt);
    }

    ~TrafficFine() override = default;

    double getAmount() const;
    void setAmount(double val);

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

    friend std::ostream& operator<<(std::ostream& os, const TrafficFine& v);
    friend std::istream& operator>>(std::istream& is, TrafficFine& v);
    friend std::ofstream& operator<<(std::ofstream& ofs, const TrafficFine& v);
    friend std::ifstream& operator>>(std::ifstream& ifs, TrafficFine& v);
    friend std::fstream& operator<<(std::fstream& fs, const TrafficFine& v);
    friend std::fstream& operator>>(std::fstream& fs, TrafficFine& v);
};
