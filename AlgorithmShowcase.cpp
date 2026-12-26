#include "AlgorithmShowcase.hpp"

#include <algorithm>
#include <cstddef>
#include <istream>
#include <iterator>
#include <numeric>
#include <ostream>
#include <stdexcept>

namespace datatools {

std::vector<std::vector<int>> allPermutations(std::vector<int> data) {
    std::sort(data.begin(), data.end());
    std::vector<std::vector<int>> result;

    result.push_back(data);

    while (std::next_permutation(data.begin(), data.end())) {
        result.push_back(data);
    }

    return result;
}

bool nextPermutation(std::vector<int>& data) {
    return std::next_permutation(data.begin(), data.end());
}

bool prevPermutation(std::vector<int>& data) {
    return std::prev_permutation(data.begin(), data.end());
}

// TODO (completed): IO iterators, including filtered output.
void printWithIterator(const std::vector<int>& data, std::ostream& output,
                       const std::string& delimiter) {
    std::copy(data.begin(), data.end(), std::ostream_iterator<int>(output, delimiter.c_str()));
}

void printDoublesWithIterator(const std::vector<double>& data, std::ostream& output,
                              const std::string& delimiter) {
    std::copy(data.begin(), data.end(), std::ostream_iterator<double>(output, delimiter.c_str()));
}

std::vector<int> readFromStream(std::istream& input) {
    return {std::istream_iterator<int>(input), std::istream_iterator<int>()};
}

void printFiltered(const std::vector<int>& data, std::ostream& output,
                   const std::function<bool(int)>& predicate, const std::string& delimiter) {
    std::copy_if(data.begin(), data.end(),
                 std::ostream_iterator<int>(output, delimiter.c_str()), predicate);
}

// TODO (completed): Algorithms from <numeric>.
std::vector<int> generateSequence(int count, int start) {
    if (count < 0) {
        throw std::invalid_argument("Count cannot be negative");
    }
    std::vector<int> result(static_cast<std::size_t>(count));
    std::iota(result.begin(), result.end(), start);
    return result;
}

std::vector<int> runningTotal(const std::vector<int>& data) {
    std::vector<int> result(data.size());
    std::partial_sum(data.begin(), data.end(), result.begin());
    return result;
}

int dotProduct(const std::vector<int>& first, const std::vector<int>& second) {
    if (first.size() != second.size()) {
        throw std::invalid_argument("Vector sizes must match");
    }
    return std::inner_product(first.begin(), first.end(), second.begin(), 0);
}

// TODO (completed): Erase-remove idiom, including adjacent duplicates.
int eraseValue(std::vector<int>& data, int value) {
    const auto oldSize = data.size();
    data.erase(std::remove(data.begin(), data.end(), value), data.end());
    return static_cast<int>(oldSize - data.size());
}

int eraseIf(std::vector<int>& data, const std::function<bool(int)>& predicate) {
    const auto oldSize = data.size();
    data.erase(std::remove_if(data.begin(), data.end(), predicate), data.end());
    return static_cast<int>(oldSize - data.size());
}

void uniqueInPlace(std::vector<int>& data) {
    data.erase(std::unique(data.begin(), data.end()), data.end());
}

} // namespace datatools
