#include "TextAnalyzer.hpp"

#include <algorithm>
#include <cctype>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <string>

namespace datatools {
namespace {

bool isLetter(char character) {
    return std::isalpha(static_cast<unsigned char>(character)) != 0;
}

bool isDigit(char character) {
    return std::isdigit(static_cast<unsigned char>(character)) != 0;
}

bool isSpace(char character) {
    return std::isspace(static_cast<unsigned char>(character)) != 0;
}

char lowerChar(char character) {
    return static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
}

char upperChar(char character) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(character)));
}

bool isVowel(char character) {
    const std::string vowels = "aeiou";
    return std::find(vowels.begin(), vowels.end(),
                     lowerChar(character)) != vowels.end();
}

bool shorter(const std::string& first, const std::string& second) {
    return first.size() < second.size();
}

} // namespace

TextAnalyzer::TextAnalyzer(std::string text) : text_(std::move(text)) {}

// TODO (completed): Character queries.
int TextAnalyzer::countVowels() const {
    return static_cast<int>(std::count_if(text_.begin(), text_.end(), isVowel));
}

int TextAnalyzer::countConsonants() const {
    return static_cast<int>(std::count_if(text_.begin(), text_.end(), [](char character) {
        return isLetter(character) && !isVowel(character);
    }));
}

int TextAnalyzer::countDigits() const {
    return static_cast<int>(std::count_if(text_.begin(), text_.end(), isDigit));
}

int TextAnalyzer::countSpaces() const {
    return static_cast<int>(std::count_if(text_.begin(), text_.end(), isSpace));
}

int TextAnalyzer::countChar(char character) const {
    return static_cast<int>(std::count(text_.begin(), text_.end(), character));
}

bool TextAnalyzer::isAlphaOnly() const {
    return std::all_of(text_.begin(), text_.end(), [](char character) {
        return isLetter(character) || isSpace(character);
    });
}

bool TextAnalyzer::hasDigits() const {
    return std::any_of(text_.begin(), text_.end(), isDigit);
}

// TODO (completed): Return transformed text without modifying the source.
std::string TextAnalyzer::toUpper() const {
    std::string result = text_;
    std::transform(result.begin(), result.end(), result.begin(), upperChar);
    return result;
}

std::string TextAnalyzer::toLower() const {
    std::string result = text_;
    std::transform(result.begin(), result.end(), result.begin(), lowerChar);
    return result;
}

std::string TextAnalyzer::reversed() const {
    std::string result = text_;
    std::reverse(result.begin(), result.end());
    return result;
}

std::string TextAnalyzer::removeDigits() const {
    std::string result = text_;
    result.erase(std::remove_if(result.begin(), result.end(), isDigit), result.end());
    return result;
}

std::string TextAnalyzer::removeVowels() const {
    std::string result = text_;
    result.erase(std::remove_if(result.begin(), result.end(), isVowel), result.end());
    return result;
}

std::string TextAnalyzer::replaceChar(char from, char replacement) const {
    std::string result = text_;
    std::replace(result.begin(), result.end(), from, replacement);
    return result;
}

// TODO (completed): Split by whitespace using input stream iterators.
std::vector<std::string> TextAnalyzer::getWords() const {
    std::istringstream input(text_);
    return {std::istream_iterator<std::string>(input), std::istream_iterator<std::string>()};
}

std::vector<std::string> TextAnalyzer::getUniqueWords() const {
    auto words = TextAnalyzer(toLower()).getWords();
    std::sort(words.begin(), words.end());
    words.erase(std::unique(words.begin(), words.end()), words.end());
    return words;
}

std::map<std::string, int> TextAnalyzer::getWordFrequency() const {
    const auto words = TextAnalyzer(toLower()).getWords();
    std::map<std::string, int> frequency;
    std::for_each(words.begin(), words.end(), [&frequency](const std::string& word) {
        ++frequency[word];
    });
    return frequency;
}

std::string TextAnalyzer::longestWord() const {
    const auto words = getWords();
    const auto found = std::max_element(words.begin(), words.end(), shorter);
    return found == words.end() ? std::string{} : *found;
}

std::string TextAnalyzer::shortestWord() const {
    const auto words = getWords();
    const auto found = std::min_element(words.begin(), words.end(), shorter);
    return found == words.end() ? std::string{} : *found;
}

std::vector<std::string> TextAnalyzer::wordsSortedByLength() const {
    auto words = getWords();
    std::stable_sort(words.begin(), words.end(), shorter);
    return words;
}

std::vector<std::string> TextAnalyzer::wordsLongerThan(int length) const {
    if (length < 0) {
        throw std::invalid_argument("Length cannot be negative");
    }
    const auto words = getWords();
    std::vector<std::string> result;
    std::copy_if(words.begin(), words.end(), std::back_inserter(result),
                 [length](const std::string& word) {
                     return word.size() > static_cast<std::size_t>(length);
                 });
    return result;
}

std::string TextAnalyzer::joinWords(const std::string& delimiter) const {
    const auto words = getWords();
    if (words.empty()) {
        return {};
    }
    std::ostringstream output;
    std::copy(words.begin(), std::prev(words.end()),
              std::ostream_iterator<std::string>(output, delimiter.c_str()));
    output << words.back();
    return output.str();
}

} // namespace datatools
