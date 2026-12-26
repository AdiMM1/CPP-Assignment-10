#pragma once

#include <map>
#include <string>
#include <vector>

namespace datatools {

class TextAnalyzer {
public:
    explicit TextAnalyzer(std::string text = "");

    [[nodiscard]] int countVowels() const;
    [[nodiscard]] int countConsonants() const;
    [[nodiscard]] int countDigits() const;
    [[nodiscard]] int countSpaces() const;
    [[nodiscard]] int countChar(char character) const;
    [[nodiscard]] bool isAlphaOnly() const;
    [[nodiscard]] bool hasDigits() const;

    [[nodiscard]] std::string toUpper() const;
    [[nodiscard]] std::string toLower() const;
    [[nodiscard]] std::string reversed() const;
    [[nodiscard]] std::string removeDigits() const;
    [[nodiscard]] std::string removeVowels() const;
    [[nodiscard]] std::string replaceChar(char from, char replacement) const;
    [[nodiscard]] std::vector<std::string> getWords() const;
    [[nodiscard]] std::vector<std::string> getUniqueWords() const;
    [[nodiscard]] std::map<std::string, int> getWordFrequency() const;
    [[nodiscard]] std::string longestWord() const;
    [[nodiscard]] std::string shortestWord() const;
    [[nodiscard]] std::vector<std::string> wordsSortedByLength() const;
    [[nodiscard]] std::vector<std::string> wordsLongerThan(int length) const;
    [[nodiscard]] std::string joinWords(const std::string& delimiter) const;

private:
    std::string text_;
};

} // namespace datatools
