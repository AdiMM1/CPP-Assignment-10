#pragma once

#include <functional>
#include <initializer_list>
#include <string>
#include <vector>

namespace datatools {

class DataProcessor {
public:
    using Predicate = std::function<bool(double)>;
    using Comparator = std::function<bool(double, double)>;
    using Transform = std::function<double(double)>;
    using Generator = std::function<double()>;

    DataProcessor() = default;
    explicit DataProcessor(std::vector<double> data);
    DataProcessor(std::initializer_list<double> data);
    DataProcessor(int count, double start);

    [[nodiscard]] int size() const;
    [[nodiscard]] bool empty() const;
    [[nodiscard]] const std::vector<double>& getData() const;

    [[nodiscard]] double sum() const;
    [[nodiscard]] double product() const;
    double average() const;
    double min() const;
    double max() const;
    [[nodiscard]] int countIf(const Predicate& predicate) const;
    [[nodiscard]] bool allOf(const Predicate& predicate) const;
    [[nodiscard]] bool anyOf(const Predicate& predicate) const;
    [[nodiscard]] bool noneOf(const Predicate& predicate) const;
    double findIf(const Predicate& predicate) const;
    double innerProduct(const DataProcessor& other) const;

    void sort();
    void sort(const Comparator& comparator);
    void partialSort(int count);
    void nthElement(int index);
    void applyTransform(const Transform& transform);
    [[nodiscard]] DataProcessor transformed(const Transform& transform) const;
    [[nodiscard]] DataProcessor partialSums() const;
    [[nodiscard]] DataProcessor filter(const Predicate& predicate) const;
    void replaceIf(const Predicate& predicate, double value);
    void fill(double value);
    void generate(int count, const Generator& generator);

    int removeIf(const Predicate& predicate);
    void unique();
    void reverse();
    void rotate(int offset);
    int partition(const Predicate& predicate);
    int stablePartition(const Predicate& predicate);
    [[nodiscard]] std::string toString(const std::string& delimiter = ", ") const;

private:
    std::vector<double> data_;
};

} // namespace datatools
