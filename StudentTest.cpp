// AI-generated reference tests for study; write your own tests for submission.
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "DataProcessor.hpp"
#include "TextAnalyzer.hpp"
#include "SetOperations.hpp"
#include "AlgorithmShowcase.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace datatools;

TEST_CASE("Reference - empty product identity") {
    const DataProcessor data;
    CHECK(data.product() == doctest::Approx(1.0));
    CHECK(data.partialSums().empty());
}

TEST_CASE("Reference - empty predicates") {
    const DataProcessor data;
    auto positive = [](double x) { return x > 0; };
    CHECK(data.allOf(positive));
    CHECK_FALSE(data.anyOf(positive));
    CHECK(data.noneOf(positive));
}

TEST_CASE("Reference - negative sequence length") {
    CHECK_THROWS_AS(DataProcessor(-1, 0.0), std::invalid_argument);
    CHECK_THROWS_AS(generateSequence(-1, 0), std::invalid_argument);
}

TEST_CASE("Reference - zero and fractional sequence") {
    CHECK(DataProcessor(0, 2.5).empty());
    CHECK(DataProcessor(3, -0.5).getData() == std::vector<double>{-0.5, 0.5, 1.5});
}

TEST_CASE("Reference - fractional product") {
    const DataProcessor data({-2.0, 0.5, 3.0});
    CHECK(data.product() == doctest::Approx(-3.0));
    CHECK(data.sum() == doctest::Approx(1.5));
}

TEST_CASE("Reference - search returns first matching item") {
    const DataProcessor data({8.0, 2.0, 6.0, 4.0});
    CHECK(data.findIf([](double x) { return x > 3; }) == doctest::Approx(8.0));
}

TEST_CASE("Reference - empty partial sort and invalid ranges") {
    DataProcessor data;
    data.partialSort(0);
    CHECK_THROWS_AS(data.partialSort(1), std::invalid_argument);
    CHECK_THROWS_AS(data.partialSort(-1), std::invalid_argument);
    CHECK_THROWS_AS(data.nthElement(0), std::invalid_argument);
}

TEST_CASE("Reference - nth element last") {
    DataProcessor data({-1.0, 4.0, 2.0});
    data.nthElement(2);
    CHECK(data.getData().back() == doctest::Approx(4.0));
}

TEST_CASE("Reference - no matching filter keeps original") {
    const DataProcessor data({-2.0, -1.0});
    CHECK(data.filter([](double x) { return x > 0; }).empty());
    CHECK(data.size() == 2);
}

TEST_CASE("Reference - generation can shrink and clear") {
    DataProcessor data({1.0, 2.0, 3.0});
    data.generate(1, [] { return 9.5; });
    CHECK(data.getData() == std::vector<double>{9.5});
    data.generate(0, [] { return 0.0; });
    CHECK(data.empty());
}

TEST_CASE("Reference - remove every element") {
    DataProcessor data({0.0, 0.0});
    CHECK(data.removeIf([](double x) { return x == 0; }) == 2);
    CHECK(data.empty());
}

TEST_CASE("Reference - unique only removes adjacent duplicates") {
    DataProcessor data({2.0, 1.0, 2.0, 2.0});
    data.unique();
    CHECK(data.getData() == std::vector<double>{2.0, 1.0, 2.0});
}

TEST_CASE("Reference - rotate wraps and supports negative offsets") {
    DataProcessor data({1.0, 2.0, 3.0});
    data.rotate(4);
    CHECK(data.getData() == std::vector<double>{2.0, 3.0, 1.0});
    data.rotate(-1);
    CHECK(data.getData() == std::vector<double>{1.0, 2.0, 3.0});
    DataProcessor empty;
    empty.rotate(5);
    CHECK(empty.empty());
}

TEST_CASE("Reference - stable partition preserves both groups") {
    DataProcessor data({9.0, 1.0, 7.0, 2.0, 8.0, 3.0});
    CHECK(data.stablePartition([](double x) { return x < 5; }) == 3);
    CHECK(data.getData() == std::vector<double>{1.0, 2.0, 3.0, 9.0, 7.0, 8.0});
}

TEST_CASE("Reference - exact delimiter formatting") {
    const DataProcessor data({-3.0, 2.5, 0.0});
    CHECK(data.toString("|") == "-3|2.5|0");
    CHECK(DataProcessor().toString() == "");
}

TEST_CASE("Reference - text case and punctuation") {
    const TextAnalyzer text("A!y 9");
    CHECK(text.countVowels() == 1);
    CHECK(text.countConsonants() == 1);
    CHECK_FALSE(text.isAlphaOnly());
    CHECK(text.removeVowels() == "!y 9");
}

TEST_CASE("Reference - text whitespace separates words") {
    const TextAnalyzer text("  one\ttwo\nthree  ");
    CHECK(text.getWords() == std::vector<std::string>{"one", "two", "three"});
    CHECK(text.joinWords("/") == "one/two/three");
}

TEST_CASE("Reference - case insensitive word counts") {
    const TextAnalyzer text("Cat CAT dog cat");
    CHECK(text.getUniqueWords() == std::vector<std::string>{"cat", "dog"});
    const auto counts = text.getWordFrequency();
    CHECK(counts.at("cat") == 3);
    CHECK(counts.at("dog") == 1);
}

TEST_CASE("Reference - equal length words keep original order") {
    const TextAnalyzer text("bb aa c dd");
    CHECK(text.wordsSortedByLength() == std::vector<std::string>{"c", "bb", "aa", "dd"});
    CHECK(text.longestWord() == "bb");
}

TEST_CASE("Reference - empty text results") {
    const TextAnalyzer text(" \t ");
    CHECK(text.shortestWord().empty());
    CHECK(text.longestWord().empty());
    CHECK(text.joinWords(",").empty());
}

TEST_CASE("Reference - unsorted set inputs do not change the source") {
    const std::vector<int> first{4, 1, 3};
    CHECK(setUnion(first, {2, 1}) == std::vector<int>{1, 2, 3, 4});
    CHECK(setIntersection(first, {3, 1, 0}) == std::vector<int>{1, 3});
    CHECK(first == std::vector<int>{4, 1, 3});
}

TEST_CASE("Reference - difference is directional") {
    CHECK(setDifference({3, 1}, {2, 3}) == std::vector<int>{1});
    CHECK(setDifference({2, 3}, {3, 1}) == std::vector<int>{2});
}

TEST_CASE("Reference - set multiplicity follows STL") {
    CHECK(setIntersection({2, 2, 2}, {2, 2}) == std::vector<int>{2, 2});
    CHECK_FALSE(datatools::includes({2}, {2, 2}));
}

TEST_CASE("Reference - string set operation unsorted") {
    CHECK(setUnionStr({"z", "a"}, {"b", "a"}) == std::vector<std::string>{"a", "b", "z"});
    CHECK(setIntersectionStr({"z", "a"}, {"b"}).empty());
}

TEST_CASE("Reference - permutations with repeated values") {
    const auto permutations = allPermutations({2, 1, 1});
    CHECK(permutations == std::vector<std::vector<int>>{{1, 1, 2}, {1, 2, 1}, {2, 1, 1}});
}

TEST_CASE("Reference - previous permutation wraps") {
    std::vector<int> data{1, 2, 3};
    CHECK_FALSE(prevPermutation(data));
    CHECK(data == std::vector<int>{3, 2, 1});
}

TEST_CASE("Reference - input iterator stops at failed extraction") {
    std::istringstream input(" -5 0 abc 20");
    CHECK(readFromStream(input) == std::vector<int>{-5, 0});
    CHECK(input.fail());
}

TEST_CASE("Reference - filtered output with custom delimiter") {
    std::ostringstream output;
    printFiltered({-2, 0, 3, -1}, output, [](int x) { return x < 0; }, "|");
    CHECK(output.str() == "-2|-1|");
}

TEST_CASE("Reference - negative running totals and empty dot product") {
    CHECK(runningTotal({4, -6, 3}) == std::vector<int>{4, -2, 1});
    CHECK(dotProduct({}, {}) == 0);
}

TEST_CASE("Reference - erase no matches and all matches") {
    std::vector<int> data{7, 7};
    CHECK(eraseIf(data, [](int x) { return x < 0; }) == 0);
    CHECK(eraseValue(data, 7) == 2);
    CHECK(data.empty());
}
