#pragma once

#include <map>
#include <string>
#include <vector>

namespace datatools {

class TextAnalyzer {
public:
    explicit TextAnalyzer(std::string text = "");

    int countVowels() const;
    int countConsonants() const;
    int countDigits() const;
    int countSpaces() const;
    int countChar(char character) const;
    bool isAlphaOnly() const;
    bool hasDigits() const;

    std::string toUpper() const;
    std::string toLower() const;
    std::string reversed() const;
    std::string removeDigits() const;
    std::string removeVowels() const;
    std::string replaceChar(char from, char replacement) const;
    std::vector<std::string> getWords() const;
    std::vector<std::string> getUniqueWords() const;
    std::map<std::string, int> getWordFrequency() const;
    std::string longestWord() const;
    std::string shortestWord() const;
    std::vector<std::string> wordsSortedByLength() const;
    std::vector<std::string> wordsLongerThan(int length) const;
    std::string joinWords(const std::string& delimiter) const;

private:
    std::string text_;
};

} // namespace datatools
