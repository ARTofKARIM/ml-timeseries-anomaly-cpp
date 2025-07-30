#include "moving_average.h"
#include "preprocessor.h"
#include <cmath>
#include <numeric>

MovingAverageDetector::MovingAverageDetector(int window_size, double threshold)
    : window_size_(window_size), threshold_(threshold) {}

std::vector<double> MovingAverageDetector::compute_sma(const std::vector<double>& data) {
    std::vector<double> sma(data.size(), 0.0);
    for (size_t i = 0; i < data.size(); i++) {
        int start = std::max(0, static_cast<int>(i) - window_size_ + 1);
        double sum = 0;
        for (int j = start; j <= static_cast<int>(i); j++) sum += data[j];
        sma[i] = sum / (i - start + 1);
    }
    return sma;
}

std::vector<double> MovingAverageDetector::compute_ema(const std::vector<double>& data, double alpha) {
    std::vector<double> ema(data.size());
    ema[0] = data[0];
    for (size_t i = 1; i < data.size(); i++) {
        ema[i] = alpha * data[i] + (1 - alpha) * ema[i - 1];
    }
    return ema;
}

std::vector<AnomalyResult> MovingAverageDetector::detect_sma(const std::vector<double>& data) {
    auto sma = compute_sma(data);
    std::vector<double> residuals(data.size());
    for (size_t i = 0; i < data.size(); i++) residuals[i] = data[i] - sma[i];
    double std_dev = Preprocessor::compute_std(residuals);
    std::vector<AnomalyResult> results;
    for (size_t i = 0; i < data.size(); i++) {
        double score = (std_dev > 1e-10) ? std::abs(residuals[i]) / std_dev : 0.0;
        results.push_back({static_cast<int>(i), data[i], score, score > threshold_});
    }
    return results;
}

std::vector<AnomalyResult> MovingAverageDetector::detect_ema(const std::vector<double>& data, double alpha) {
    auto ema = compute_ema(data, alpha);
    std::vector<double> residuals(data.size());
    for (size_t i = 0; i < data.size(); i++) residuals[i] = data[i] - ema[i];
    double std_dev = Preprocessor::compute_std(residuals);
    std::vector<AnomalyResult> results;
    for (size_t i = 0; i < data.size(); i++) {
        double score = (std_dev > 1e-10) ? std::abs(residuals[i]) / std_dev : 0.0;
        results.push_back({static_cast<int>(i), data[i], score, score > threshold_});
    }
    return results;
}
