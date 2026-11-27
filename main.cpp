#include "ScopeLogger.h"
#include "StatisticalSample.h"
#include "StatsExceptions.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

static void printSample(const StatisticalSample& s) {
    std::cout << "Sample (size=" << s.size() << "): [";
    for (std::size_t i = 0; i < s.size(); ++i) {
        std::cout << s.at(i) << (i + 1 < s.size() ? ", " : "");
    }
    std::cout << "]\n";
}

// Рівень 3: генерація винятку
static void level3ComputeQuantile(const StatisticalSample& sample) {
    ScopeLogger logger("level3ComputeQuantile");
    std::cout << "Requesting invalid quantile index 9...\n";
    (void)sample.quantile(9); // генерує std::out_of_range
}

// Рівень 2: перехоплення, діагностика та повторне генерування через throw;
static void level2Intermediate(const StatisticalSample& sample) {
    ScopeLogger logger("level2Intermediate");
    try {
        level3ComputeQuantile(sample);
    }
    catch (const std::exception& ex) {
        std::cout << "[LOG] level2 caught exception: " << ex.what() << '\n';
        throw; // зберігає фактичний тип та об'єкт винятку
    }
}

// Рівень 1: проміжний виклик
static void level1Outer(const StatisticalSample& sample) {
    ScopeLogger logger("level1Outer");
    level2Intermediate(sample);
}

int main() {
    try {
        StatisticalSample sample(10, { 2.0, 4.0, 6.0, 8.0 });
        std::cout << "Mean: " << sample.mean() << '\n';
        std::cout << "Sample variance: " << sample.sampleVariance() << '\n';
        std::cout << "Median (q=2): " << sample.quantile(2) << '\n';

        std::cout << "\n--- Strong guarantee test on addBatch ---\n";
        printSample(sample);

        const std::vector<double> badBatch = {
            10.0,
            12.0,
            std::numeric_limits<double>::quiet_NaN()
        };

        try {
            sample.addBatch(badBatch);
        }
        catch (const InvalidSampleValueException& ex) {
            std::cout << "Caught InvalidSampleValueException: " << ex.what()
                << " (context=" << ex.context() << ")\n";
        }

        std::cout << "State after failed addBatch:\n";
        printSample(sample);

        std::cout << "\n--- Stack unwinding & rethrow demo ---\n";
        try {
            level1Outer(sample);
        }
        catch (const std::out_of_range& ex) {
            std::cout << "[MAIN] Caught propagated std::out_of_range: " << ex.what() << '\n';
        }
        catch (const StatsException& ex) {
            std::cout << "[MAIN] Caught StatsException: " << ex.what() << '\n';
        }
        catch (const std::exception& ex) {
            std::cout << "[MAIN] Caught std::exception: " << ex.what() << '\n';
        }
    }
    catch (const std::exception& ex) {
        std::cerr << "Unhandled error: " << ex.what() << '\n';
        return 1;
    }

    std::cout << "Program finished cleanly.\n";
    return 0;
}   