#pragma once
#include <cstddef>
#include <functional>
#include <vector>
#include "BSTIterator.h"
#include "Citizen.h"
#include "Violation.h"

class Algorithms {
public:
    static BSTIterator<Citizen> findIf(BSTIterator<Citizen> first, BSTIterator<Citizen> last,
        std::function<bool(const Citizen&)> pred);

    static std::vector<Citizen> copyIf(BSTIterator<Citizen> first, BSTIterator<Citizen> last,
        std::function<bool(const Citizen&)> pred);

    static std::vector<Violation*> copyIf(BSTIterator<Violation*> first, BSTIterator<Violation*> last,
        std::function<bool(Violation*)> pred);

    static std::size_t countIf(BSTIterator<Violation*> first, BSTIterator<Violation*> last,
        std::function<bool(Violation*)> pred);

    static double sumBy(BSTIterator<Violation*> first, BSTIterator<Violation*> last,
        std::function<double(Violation*)> func);
};
