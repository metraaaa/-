#include "Article.h"
#include <iomanip>

const String& Article::getCode() const { return code; }
double Article::getMinFine() const { return minFine; }
double Article::getMaxFine() const { return maxFine; }
const String& Article::getDescription() const { return description; }

void Article::setCode(const String& val) {
    code = InputValidator::validateNonEmpty(val, "Код статьи");
}

void Article::setMinFine(double val) {
    if (val < 0.0) {
        throw InputException(20, "Мин. штраф", "Штраф не может быть отрицательным.");
    }
    minFine = val;
}

void Article::setMaxFine(double val) {
    if (val < minFine) {
        throw InputException(21, "Макс. штраф", "Макс. штраф не может быть меньше минимального.");
    }
    maxFine = val;
}

void Article::setDescription(const String& val) {
    description = InputValidator::validateNonEmpty(val, "Описание статьи");
}

bool Article::isAmountValid(double amount) const {
    return amount >= minFine && amount <= maxFine;
}

bool Article::operator<(const Article& other) const { return code < other.code; }
bool Article::operator>(const Article& other) const { return code > other.code; }
bool Article::operator==(const Article& other) const { return code == other.code; }
bool Article::operator!=(const Article& other) const { return code != other.code; }

std::ostream& operator<<(std::ostream& os, const Article& a) {
    os << std::left << std::setw(12) << a.code
        << " | " << std::setw(8) << std::fixed << std::setprecision(2) << a.minFine
        << " - " << std::setw(8) << a.maxFine << " BYN"
        << " | " << a.description;
    return os;
}

std::istream& operator>>(std::istream& is, Article& a) 
{
    (void)is;
    a.setCode(InputValidator::readNonEmpty("Код статьи КоАП: ", "Код статьи"));
    double minF = InputValidator::readDouble("Мин. штраф (BYN): ", "Мин. штраф", 0.0, 100000.0);
    double maxF = InputValidator::readDouble("Макс. штраф (BYN): ", "Макс. штраф", minF, 100000.0);
    a.setMinFine(minF);
    a.setMaxFine(maxF);
    a.setDescription(InputValidator::readNonEmpty("Описание: ", "Описание статьи"));
    return is;
}

std::ofstream& operator<<(std::ofstream& ofs, const Article& a) 
{
    ofs << a.code << ";" << std::fixed << std::setprecision(2) << a.minFine << ";"
        << a.maxFine << ";" << a.description << "\n";
    return ofs;
}

std::ifstream& operator>>(std::ifstream& ifs, Article& a) {
    String line;
    if (!(ifs >> line) || line.empty()) return ifs;
    auto parts = line.split(';'); 
    if (parts.size() != 4) {
        throw FileException(103, "articles.txt", "Неверное количество полей в строке статьи.");
    }
    a.setCode(parts[0]);
    a.setMinFine(InputValidator::parseDouble(parts[1], "Мин. штраф", 0.0, 100000.0));
    a.setMaxFine(InputValidator::parseDouble(parts[2], "Макс. штраф", a.getMinFine(), 100000.0));
    a.setDescription(parts[3]);
    return ifs;
}

std::fstream& operator<<(std::fstream& fs, const Article& a) {
    a.code.writeBinary(fs);
    fs.write(reinterpret_cast<const char*>(&a.minFine), sizeof(a.minFine));
    fs.write(reinterpret_cast<const char*>(&a.maxFine), sizeof(a.maxFine));
    a.description.writeBinary(fs);
    return fs;
}

std::fstream& operator>>(std::fstream& fs, Article& a) {
    fs >> a.code; 
    fs.read(reinterpret_cast<char*>(&a.minFine), sizeof(a.minFine));
    fs.read(reinterpret_cast<char*>(&a.maxFine), sizeof(a.maxFine));
    fs >> a.description; 
    if (!fs) {
        throw FileException(105, "articles.bin", "Ошибка чтения бинарной записи статьи.");
    }
    return fs;
}

