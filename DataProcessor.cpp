#include "DataProcessor.hpp"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace datatools {
namespace {

std::size_t checkedSize(int count) {
    if (count < 0) {
        throw std::invalid_argument("Count cannot be negative");
    }
    return static_cast<std::size_t>(count);
}

} // namespace

// TODO (completed): Build the numeric container, including an iota sequence.
DataProcessor::DataProcessor(std::vector<double> data) : data_(std::move(data)) {}

DataProcessor::DataProcessor(std::initializer_list<double> data) : data_(data) {}

DataProcessor::DataProcessor(int count, double start) : data_(checkedSize(count)) {
    std::iota(data_.begin(), data_.end(), start);
}

int DataProcessor::size() const {
    return static_cast<int>(data_.size());
}

bool DataProcessor::empty() const {
    return data_.empty();
}

const std::vector<double>& DataProcessor::getData() const {
    return data_;
}

// TODO (completed): Numeric algorithms and queries.
double DataProcessor::sum() const {
    return std::accumulate(data_.begin(), data_.end(), 0.0);
}

double DataProcessor::product() const {
    return std::accumulate(data_.begin(), data_.end(), 1.0, std::multiplies<double>{});
}

double DataProcessor::average() const {
    if (empty()) {
        throw std::invalid_argument("Cannot average empty data");
    }
    return sum() / static_cast<double>(data_.size());
}

double DataProcessor::min() const {
    if (empty()) {
        throw std::invalid_argument("Empty data has no minimum");
    }
    return *std::min_element(data_.begin(), data_.end());
}

double DataProcessor::max() const {
    if (empty()) {
        throw std::invalid_argument("Empty data has no maximum");
    }
    return *std::max_element(data_.begin(), data_.end());
}

int DataProcessor::countIf(const Predicate& predicate) const {
    return static_cast<int>(std::count_if(data_.begin(), data_.end(), predicate));
}

bool DataProcessor::allOf(const Predicate& predicate) const {
    return std::all_of(data_.begin(), data_.end(), predicate);
}

bool DataProcessor::anyOf(const Predicate& predicate) const {
    return std::any_of(data_.begin(), data_.end(), predicate);
}

bool DataProcessor::noneOf(const Predicate& predicate) const {
    return std::none_of(data_.begin(), data_.end(), predicate);
}

double DataProcessor::findIf(const Predicate& predicate) const {
    const auto found = std::find_if(data_.begin(), data_.end(), predicate);
    if (found == data_.end()) {
        throw std::invalid_argument("No matching element");
    }
    return *found;
}

double DataProcessor::innerProduct(const DataProcessor& other) const {
    if (data_.size() != other.data_.size()) {
        throw std::invalid_argument("Data sizes must match");
    }
    return std::inner_product(data_.begin(), data_.end(), other.data_.begin(), 0.0);
}

// TODO (completed): Sorting and selection algorithms.
void DataProcessor::sort() {
    std::sort(data_.begin(), data_.end());
}

void DataProcessor::sort(const Comparator& comparator) {
    std::sort(data_.begin(), data_.end(), comparator);
}

void DataProcessor::partialSort(int count) {
    if (count < 0 || checkedSize(count) > data_.size()) {
        throw std::invalid_argument("Partial sort count out of range");
    }
    std::partial_sort(data_.begin(), std::next(data_.begin(), count), data_.end());
}

void DataProcessor::nthElement(int index) {
    if (index < 0 || checkedSize(index) >= data_.size()) {
        throw std::invalid_argument("Index out of range");
    }
    std::nth_element(data_.begin(), std::next(data_.begin(), index), data_.end());
}

// TODO (completed): Transform, filter, replace, fill and generate.
void DataProcessor::applyTransform(const Transform& transform) {
    std::transform(data_.begin(), data_.end(), data_.begin(), transform);
}

DataProcessor DataProcessor::transformed(const Transform& transform) const {
    DataProcessor result(*this);
    result.applyTransform(transform);
    return result;
}

DataProcessor DataProcessor::partialSums() const {
    std::vector<double> result(data_.size());
    std::partial_sum(data_.begin(), data_.end(), result.begin());
    return DataProcessor(std::move(result));
}

DataProcessor DataProcessor::filter(const Predicate& predicate) const {
    std::vector<double> result;
    std::copy_if(data_.begin(), data_.end(), std::back_inserter(result), predicate);
    return DataProcessor(std::move(result));
}

void DataProcessor::replaceIf(const Predicate& predicate, double value) {
    std::replace_if(data_.begin(), data_.end(), predicate, value);
}

void DataProcessor::fill(double value) {
    std::fill(data_.begin(), data_.end(), value);
}

void DataProcessor::generate(int count, const Generator& generator) {
    data_.resize(checkedSize(count));
    std::generate(data_.begin(), data_.end(), generator);
}

// TODO (completed): Erase-remove idiom and changes to element order.
int DataProcessor::removeIf(const Predicate& predicate) {
    const auto originalSize = size();
    data_.erase(std::remove_if(data_.begin(), data_.end(), predicate), data_.end());
    return originalSize - size();
}

void DataProcessor::unique() {
    data_.erase(std::unique(data_.begin(), data_.end()), data_.end());
}

void DataProcessor::reverse() {
    std::reverse(data_.begin(), data_.end());
}

void DataProcessor::rotate(int offset) {
    if (empty()) {
        return;
    }
    const auto length = static_cast<std::vector<double>::difference_type>(data_.size());
    auto shift = static_cast<std::vector<double>::difference_type>(offset) % length;
    if (shift < 0) {
        shift += length;
    }
    std::rotate(data_.begin(), std::next(data_.begin(), shift), data_.end());
}

int DataProcessor::partition(const Predicate& predicate) {
    const auto middle = std::partition(data_.begin(), data_.end(), predicate);
    return static_cast<int>(std::distance(data_.begin(), middle));
}

int DataProcessor::stablePartition(const Predicate& predicate) {
    const auto middle = std::stable_partition(data_.begin(), data_.end(), predicate);
    return static_cast<int>(std::distance(data_.begin(), middle));
}

// TODO (completed): Format without a trailing separator.
std::string DataProcessor::toString(const std::string& delimiter) const {
    if (empty()) {
        return {};
    }
    std::ostringstream output;
    std::copy(data_.begin(), std::prev(data_.end()),
              std::ostream_iterator<double>(output, delimiter.c_str()));
    output << data_.back();
    return output.str();
}

} // namespace datatools
