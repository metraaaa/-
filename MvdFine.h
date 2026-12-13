#pragma once
#include "MvdViolation.h"

class MvdFine : public MvdViolation {
private:
    double amount;
    bool paid;

public:
    MvdFine() : amount(0.0), paid(false) {}

    MvdFine(const String& protId, const String& dt, const String& passId,
        const String& artCode, const String& loc, const String& desc,
        double amt, bool isPaidFlag)
        : MvdViolation(protId, dt, passId, artCode, loc, desc),
        amount(0.0), paid(isPaidFlag) {
        setAmount(amt);
    }

    ~MvdFine() override = default;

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

    friend std::ostream& operator<<(std::ostream& os, const MvdFine& v);
    friend std::istream& operator>>(std::istream& is, MvdFine& v);
    friend std::ofstream& operator<<(std::ofstream& ofs, const MvdFine& v);
    friend std::ifstream& operator>>(std::ifstream& ifs, MvdFine& v);
    friend std::fstream& operator<<(std::fstream& fs, const MvdFine& v);
    friend std::fstream& operator>>(std::fstream& fs, MvdFine& v);
};
