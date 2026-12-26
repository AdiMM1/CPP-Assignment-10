#pragma once

#include <string>
#include <vector>

namespace datatools {

std::vector<int> setUnion(std::vector<int> first, std::vector<int> second);
std::vector<int> setIntersection(std::vector<int> first, std::vector<int> second);
std::vector<int> setDifference(std::vector<int> first, std::vector<int> second);
std::vector<int> setSymmetricDifference(std::vector<int> first, std::vector<int> second);
std::vector<int> mergeSorted(std::vector<int> first, std::vector<int> second);
bool includes(std::vector<int> first, std::vector<int> second);
std::vector<std::string> setUnionStr(std::vector<std::string> first, std::vector<std::string> second);
std::vector<std::string> setIntersectionStr(std::vector<std::string> first, std::vector<std::string> second);

} // namespace datatools
