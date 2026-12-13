#include "TextFile.h"
#include <ctime>
#include <cstdio>
#include <iomanip>

String TextFile::getCurrentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm tmInfo{};
    localtime_s(&tmInfo, &now);
    char buf[32];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d",
        tmInfo.tm_year + 1900, tmInfo.tm_mon + 1, tmInfo.tm_mday,
        tmInfo.tm_hour, tmInfo.tm_min, tmInfo.tm_sec);
    return String(buf);
}

void TextFile::loadArticles(std::vector<Article>& articles) const {
    std::ifstream ifs(fileName.c_str());
    checkStreamOpen(ifs, 101, "Не удалось открыть файл справочника статей.");

    articles.clear();
    while (ifs.peek() != EOF) {
        Article art;
        ifs >> art;
        if (!art.getCode().empty()) {
            articles.push_back(art);
        }
    }
}

void TextFile::saveArticles(const std::vector<Article>& articles) const {
    std::ofstream ofs(fileName.c_str(), std::ios::trunc);
    checkStreamOpen(ofs, 102, "Не удалось открыть файл статей для записи.");

    for (std::size_t i = 0; i < articles.size(); ++i) {
        ofs << articles[i];
    }
}

void TextFile::loadCitizens(BinarySearchTree<Citizen>& citizens) const {
    std::ifstream ifs(fileName.c_str());
    checkStreamOpen(ifs, 101, "Не удалось открыть файл реестра граждан.");

    citizens.clear();
    while (ifs.peek() != EOF) {
        Citizen c;
        ifs >> c;
        if (!c.getPassportId().empty()) {
            citizens.insert(c);
        }
    }
}

void TextFile::saveCitizens(const BinarySearchTree<Citizen>& citizens) const {
    std::ofstream ofs(fileName.c_str(), std::ios::trunc);
    checkStreamOpen(ofs, 102, "Не удалось открыть файл граждан для записи.");

    for (auto it = citizens.begin(); it != citizens.end(); ++it) {
        ofs << *it;
    }
}

void TextFile::appendLog(const String& opType, const String& key, const String& details) const {
    std::ofstream ofs(fileName.c_str(), std::ios::app);
    checkStreamOpen(ofs, 102, "Не удалось открыть журнал аудита для записи.");

    ofs << getCurrentTimestamp() << ";" << opType << ";" << key << ";" << details << "\n";
}

void TextFile::saveDebtReport(const Citizen& citizen, const std::vector<Violation*>& items, double totalDebt) const {
    std::ofstream ofs(fileName.c_str(), std::ios::trunc);
    checkStreamOpen(ofs, 102, "Не удалось создать файл выписки о задолженности.");

    ofs << "======================================================================\n";
    ofs << "ВЫПИСКА О ЗАДОЛЖЕННОСТИ ПО АДМИНИСТРАТИВНЫМ ПРАВОНАРУШЕНИЯМ\n";
    ofs << "Дата формирования: " << getCurrentTimestamp() << "\n";
    ofs << "======================================================================\n";
    ofs << "Гражданин: " << citizen.getFullName()
        << " (Личный номер: " << citizen.getPassportId() << ")\n";
    ofs << "Водительское удостоверение: "
        << (citizen.getHasLicense() ? citizen.getLicenseNumber() : String("Отсутствует"))
        << " | Статус: " << (citizen.getIsDeprived() ? "ЛИШЕН ПРАВА УПРАВЛЕНИЯ" : "Активен") << "\n";
    ofs << "----------------------------------------------------------------------\n";

    if (items.empty()) {
        ofs << "Зарегистрированные правонарушения отсутствуют.\n";
    }
    else {
        for (std::size_t i = 0; i < items.size(); ++i) {
            items[i]->printConsole(ofs);
            ofs << "\n";
        }
    }

    ofs << "----------------------------------------------------------------------\n";
    ofs << "ИТОГО СУММА НЕОПЛАЧЕННОЙ ЗАДОЛЖЕННОСТИ: "
        << std::fixed << std::setprecision(2) << totalDebt << " BYN\n";
    ofs << "======================================================================\n";
}
