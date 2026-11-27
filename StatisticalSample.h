
#pragma once

#include <cstddef>
#include <vector>

class StatisticalSample {
private:
    std::vector<double> data_;
    std::size_t maxCapacity_;

    static void validateFinite(double x, const char* context);
    static void checkSumOverflow(double currentSum, double addend);

public:
    explicit StatisticalSample(std::size_t maxCapacity);
    StatisticalSample(std::size_t maxCapacity, const std::vector<double>& initialValues);

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;
    double at(std::size_t index) const;

    // Гарантії безпеки для методів зміни стану:
    void add(double value);                              // strong guarantee
    void addBatch(const std::vector<double>& values);    // strong guarantee
    void clear() noexcept;                               // no-throw guarantee

    // Обчислювальні методи:
    double mean() const;
    double sampleVariance() const;   // незміщена вибіркова дисперсія (ділення на n - 1)
    double sampleStdDev() const;     // вибіркове середньоквадратичне відхилення
    double quantile(std::size_t qIndex) const; // qIndex in [0..4]: 0-min, 1-Q1, 2-median, 3-Q3, 4-max
};