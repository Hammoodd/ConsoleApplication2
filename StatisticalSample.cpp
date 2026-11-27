#include "StatisticalSample.h"
#include "StatsExceptions.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

void StatisticalSample::validateFinite(double x, const char* context) {
    if (!std::isfinite(x)) {
        throw InvalidSampleValueException(context, x);
    }
}

void StatisticalSample::checkSumOverflow(double currentSum, double addend) {
    const double next = currentSum + addend;
    if (!std::isfinite(next)) {
        throw std::overflow_error("Floating-point overflow during statistical calculation");
    }
}

StatisticalSample::StatisticalSample(std::size_t maxCapacity)
    : maxCapacity_(maxCapacity) {
    if (maxCapacity_ == 0) {
        throw std::invalid_argument("Sample capacity must be positive");
    }
    data_.reserve(maxCapacity_);
}

StatisticalSample::StatisticalSample(std::size_t maxCapacity, const std::vector<double>& initialValues)
    : maxCapacity_(maxCapacity) {
    if (maxCapacity_ == 0) {
        throw std::invalid_argument("Sample capacity must be positive");
    }
    if (initialValues.size() > maxCapacity_) {
        throw SampleCapacityException(maxCapacity_, initialValues.size());
    }

    std::vector<double> prepared;
    prepared.reserve(initialValues.size());
    for (double v : initialValues) {
        validateFinite(v, "constructor");
        prepared.push_back(v);
    }
    data_.swap(prepared);
}

std::size_t StatisticalSample::size() const noexcept {
    return data_.size();
}

std::size_t StatisticalSample::capacity() const noexcept {
    return maxCapacity_;
}

bool StatisticalSample::empty() const noexcept {
    return data_.empty();
}

double StatisticalSample::at(std::size_t index) const {
    return data_.at(index); // генерує std::out_of_range при виході за межі
}

void StatisticalSample::add(double value) {
    validateFinite(value, "add");
    if (data_.size() >= maxCapacity_) {
        throw SampleCapacityException(maxCapacity_, data_.size() + 1);
    }

    std::vector<double> temp = data_;
    temp.push_back(value);
    data_.swap(temp);
}

void StatisticalSample::addBatch(const std::vector<double>& values) {
    if (data_.size() > maxCapacity_ || values.size() > maxCapacity_ - data_.size()) {
        throw SampleCapacityException(maxCapacity_, data_.size() + values.size());
    }

    std::vector<double> temp = data_;
    temp.reserve(data_.size() + values.size());

    double runningSum = 0.0;
    for (double x : temp) {
        validateFinite(x, "addBatch(existing)");
        checkSumOverflow(runningSum, x);
        runningSum += x;
    }

    for (double v : values) {
        validateFinite(v, "addBatch");
        checkSumOverflow(runningSum, v);
        runningSum += v;
        temp.push_back(v);
    }

    data_.swap(temp); // no-throw фіксація стану
}

void StatisticalSample::clear() noexcept {
    data_.clear();
}

double StatisticalSample::mean() const {
    if (data_.empty()) {
        throw InsufficientSampleSizeException(0, 1);
    }

    double sum = 0.0;
    for (double x : data_) {
        checkSumOverflow(sum, x);
        sum += x;
    }

    const double result = sum / static_cast<double>(data_.size());
    if (!std::isfinite(result)) {
        throw std::overflow_error("Mean value is not finite");
    }
    return result;
}

double StatisticalSample::sampleVariance() const {
    if (data_.size() < 2) {
        throw InsufficientSampleSizeException(data_.size(), 2);
    }

    const double m = mean();
    double sumSqDiff = 0.0;

    for (double x : data_) {
        const double diff = x - m;
        if (!std::isfinite(diff)) {
            throw std::overflow_error("Deviation overflow in sample variance");
        }
        const double sq = diff * diff;
        if (!std::isfinite(sq)) {
            throw std::overflow_error("Squared deviation overflow in sample variance");
        }
        checkSumOverflow(sumSqDiff, sq);
        sumSqDiff += sq;
    }

    const double variance = sumSqDiff / static_cast<double>(data_.size() - 1);
    if (!std::isfinite(variance)) {
        throw std::overflow_error("Sample variance overflow");
    }
    return variance;
}

double StatisticalSample::sampleStdDev() const {
    const double variance = sampleVariance();
    const double sd = std::sqrt(variance);
    if (!std::isfinite(sd)) {
        throw std::overflow_error("Standard deviation overflow");
    }
    return sd;
}

double StatisticalSample::quantile(std::size_t qIndex) const {
    if (data_.empty()) {
        throw InsufficientSampleSizeException(0, 1);
    }
    if (qIndex > 4) {
        throw std::out_of_range("Quantile index must be in range [0, 4]");
    }

    std::vector<double> sorted = data_;
    std::sort(sorted.begin(), sorted.end());

    const double pos = (static_cast<double>(qIndex) / 4.0) * static_cast<double>(sorted.size() - 1);
    const std::size_t lo = static_cast<std::size_t>(std::floor(pos));
    const std::size_t hi = static_cast<std::size_t>(std::ceil(pos));
    const double weight = pos - static_cast<double>(lo);

    const double diff = sorted[hi] - sorted[lo];
    if (!std::isfinite(diff)) {
        throw std::overflow_error("Quantile interpolation overflow");
    }

    const double result = sorted[lo] + weight * diff;
    if (!std::isfinite(result)) {
        throw std::overflow_error("Quantile result is not finite");
    }
    return result;
}