#pragma once

#include <functional>
#include <iosfwd>
#include <string>
#include <vector>

namespace datatools {

std::vector<std::vector<int>> allPermutations(std::vector<int> data);
bool nextPermutation(std::vector<int>& data);
bool prevPermutation(std::vector<int>& data);

void printWithIterator(const std::vector<int>& data, std::ostream& output,
                       const std::string& delimiter = " ");
void printDoublesWithIterator(const std::vector<double>& data, std::ostream& output,
                              const std::string& delimiter = " ");
std::vector<int> readFromStream(std::istream& input);
void printFiltered(const std::vector<int>& data, std::ostream& output,
                   const std::function<bool(int)>& predicate,
                   const std::string& delimiter = " ");

std::vector<int> generateSequence(int count, int start = 0);
std::vector<int> runningTotal(const std::vector<int>& data);
int dotProduct(const std::vector<int>& first, const std::vector<int>& second);

int eraseValue(std::vector<int>& data, int value);
int eraseIf(std::vector<int>& data, const std::function<bool(int)>& predicate);
void uniqueInPlace(std::vector<int>& data);

} // namespace datatools
