#pragma once
#include "Violation.h"

class MvdViolation : public Violation {
protected:
    String location;
    String description;

public:
    MvdViolation() = default;

    MvdViolation(const String& protId, const String& dt, const String& passId,
        const String& artCode, const String& loc, const String& desc)
        : Violation(protId, dt, passId, artCode) {
        setLocation(loc);
        setDescription(desc);
    }

    virtual ~MvdViolation() = default;

    const String& getLocation() const;
    const String& getDescription() const;
    void setLocation(const String& val);
    void setDescription(const String& val);

    void printConsole(std::ostream& os) const override;
    void readConsole(std::istream& is) override;
    void writeText(std::ofstream& ofs) const override;
    void writeBinary(std::fstream& fs) const override;
    void readBinary(std::fstream& fs) override;

    friend std::ostream& operator<<(std::ostream& os, const MvdViolation& v);
    friend std::istream& operator>>(std::istream& is, MvdViolation& v);
    friend std::ofstream& operator<<(std::ofstream& ofs, const MvdViolation& v);
    friend std::ifstream& operator>>(std::ifstream& ifs, MvdViolation& v);
    friend std::fstream& operator<<(std::fstream& fs, const MvdViolation& v);
    friend std::fstream& operator>>(std::fstream& fs, MvdViolation& v);
};
