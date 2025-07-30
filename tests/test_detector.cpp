#include <iostream>
#include <cassert>
#include <cmath>
#include <vector>
#include "preprocessor.h"
#include "statistical_detector.h"
#include "moving_average.h"
#include "isolation_forest.h"

void test_mean() {
    std::vector<double> data = {1, 2, 3, 4, 5};
    assert(std::abs(Preprocessor::compute_mean(data) - 3.0) < 1e-6);
    std::cout << "PASS: test_mean" << std::endl;
}

void test_zscore_detection() {
    std::vector<double> data = {1, 1, 1, 1, 100, 1, 1, 1};
    StatisticalDetector detector(2.0);
    auto results = detector.detect_zscore(data);
    assert(results[4].is_anomaly);
    std::cout << "PASS: test_zscore_detection" << std::endl;
}

void test_sma() {
    MovingAverageDetector detector(3, 2.0);
    std::vector<double> data = {1, 2, 3, 4, 5};
    auto sma = detector.compute_sma(data);
    assert(sma.size() == 5);
    std::cout << "PASS: test_sma" << std::endl;
}

void test_isolation_forest() {
    std::vector<double> data;
    for (int i = 0; i < 100; i++) data.push_back(static_cast<double>(i % 10));
    data.push_back(1000);
    IsolationForest iforest(50, 0, 0.05);
    iforest.fit(data);
    auto results = iforest.predict(data);
    assert(results.back().is_anomaly);
    std::cout << "PASS: test_isolation_forest" << std::endl;
}

int main() {
    test_mean();
    test_zscore_detection();
    test_sma();
    test_isolation_forest();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}
