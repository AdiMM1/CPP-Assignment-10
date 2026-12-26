#include "SetOperations.hpp"

#include <algorithm>
#include <iterator>
#include <utility>

namespace datatools {
namespace {

// TODO (completed): Sort both copies before invoking a set algorithm.
template <typename T, typename Operation>
std::vector<T> combine(std::vector<T> first, std::vector<T> second, Operation operation) {
    std::sort(first.begin(), first.end());
    std::sort(second.begin(), second.end());
    std::vector<T> result;
    operation(first.begin(), first.end(), second.begin(), second.end(), std::back_inserter(result));
    return result;
}

template <typename T>
std::vector<T> unionOf(std::vector<T> first, std::vector<T> second) {
    return combine(std::move(first), std::move(second),
                   [](auto first1, auto last1, auto first2, auto last2, auto output) {
                       std::set_union(first1, last1, first2, last2, output);
                   });
}

template <typename T>
std::vector<T> intersectionOf(std::vector<T> first, std::vector<T> second) {
    return combine(std::move(first), std::move(second),
                   [](auto first1, auto last1, auto first2, auto last2, auto output) {
                       std::set_intersection(first1, last1, first2, last2, output);
                   });
}

} // namespace

// TODO (completed): Set operations for integer and string sequences.
std::vector<int> setUnion(std::vector<int> first, std::vector<int> second) {
    return unionOf(std::move(first), std::move(second));
}

std::vector<int> setIntersection(std::vector<int> first, std::vector<int> second) {
    return intersectionOf(std::move(first), std::move(second));
}

std::vector<int> setDifference(std::vector<int> first, std::vector<int> second) {
    return combine(std::move(first), std::move(second),
                   [](auto first1, auto last1, auto first2, auto last2, auto output) {
                       std::set_difference(first1, last1, first2, last2, output);
                   });
}

std::vector<int> setSymmetricDifference(std::vector<int> first, std::vector<int> second) {
    return combine(std::move(first), std::move(second),
                   [](auto first1, auto last1, auto first2, auto last2, auto output) {
                     std::set_symmetric_difference(first1, last1, first2, last2, output);
                   });
}

std::vector<int> mergeSorted(std::vector<int> first, std::vector<int> second) {
    return combine(std::move(first), std::move(second),
                   [](auto first1, auto last1, auto first2, auto last2, auto output) {
                       std::merge(first1, last1, first2, last2, output);
                   });
}

bool includes(std::vector<int> first, std::vector<int> second) {
    std::sort(first.begin(), first.end());
    std::sort(second.begin(), second.end());
    return std::includes(first.begin(), first.end(), second.begin(), second.end());
}

std::vector<std::string> setUnionStr(std::vector<std::string> first, std::vector<std::string> second) {
    return unionOf(std::move(first), std::move(second));
}

std::vector<std::string> setIntersectionStr(std::vector<std::string> first, std::vector<std::string> second) {
    return intersectionOf(std::move(first), std::move(second));
}

} // namespace datatools
