#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>

class StatsException : public std::runtime_error {
public:
    explicit StatsException(const std::string& message)
        : std::runtime_error(message) {}
};

// 1. Некоректне числове значення (NaN / Inf)
class InvalidSampleValueException : public StatsException {
private:
    std::string context_;
    double value_;

public:
    InvalidSampleValueException(const std::string& context, double value)
        : StatsException("Non-finite sample value in '" + context + "'"),
        context_(context),
        value_(value) {
    }

    const std::string& context() const noexcept { return context_; }
    double value() const noexcept { return value_; }
};

// 2. Недостатньо даних для статистичної операції (наприклад, порожня вибірка або n < 2)
class InsufficientSampleSizeException : public StatsException {
private:
    std::size_t actualSize_;
    std::size_t requiredSize_;

public:
    InsufficientSampleSizeException(std::size_t actualSize, std::size_t requiredSize)
        : StatsException("Insufficient sample size for requested operation"),
        actualSize_(actualSize),
        requiredSize_(requiredSize) {
    }

    std::size_t actualSize() const noexcept { return actualSize_; }
    std::size_t requiredSize() const noexcept { return requiredSize_; }
};

// 3. Перевищення максимальної місткості вибірки
class SampleCapacityException : public StatsException {
private:
    std::size_t capacity_;
    std::size_t requested_;

public:
    SampleCapacityException(std::size_t capacity, std::size_t requested)
        : StatsException("Sample capacity limit exceeded"),
        capacity_(capacity),
        requested_(requested) {
    }

    std::size_t capacity() const noexcept { return capacity_; }
    std::size_t requested() const noexcept { return requested_; }
}
;