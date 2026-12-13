#include "Algorithms.h"

BSTIterator<Citizen> Algorithms::findIf(BSTIterator<Citizen> first, BSTIterator<Citizen> last,
    std::function<bool(const Citizen&)> pred) {
    for (; first != last; ++first) {
        if (pred(*first)) return first;
    }
    return last;
}

std::vector<Citizen> Algorithms::copyIf(BSTIterator<Citizen> first, BSTIterator<Citizen> last,
    std::function<bool(const Citizen&)> pred) {
    std::vector<Citizen> result;
    for (; first != last; ++first) {
        if (pred(*first)) result.push_back(*first);
    }
    return result;
}

std::vector<Violation*> Algorithms::copyIf(BSTIterator<Violation*> first, BSTIterator<Violation*> last,
    std::function<bool(Violation*)> pred) {
    std::vector<Violation*> result;
    for (; first != last; ++first) {
        if (pred(*first)) result.push_back(*first);
    }
    return result;
}

std::size_t Algorithms::countIf(BSTIterator<Violation*> first, BSTIterator<Violation*> last,
    std::function<bool(Violation*)> pred) {
    std::size_t cnt = 0;
    for (; first != last; ++first) {
        if (pred(*first)) ++cnt;
    }
    return cnt;
}

double Algorithms::sumBy(BSTIterator<Violation*> first, BSTIterator<Violation*> last,
    std::function<double(Violation*)> func) {
    double total = 0.0;
    for (; first != last; ++first) {
        total += func(*first);
    }
    return total;
}
