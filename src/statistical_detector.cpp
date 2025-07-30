#include "statistical_detector.h"
#include "preprocessor.h"
#include <algorithm>
#include <cmath>

StatisticalDetector::StatisticalDetector(double threshold) : threshold_(threshold) {}

std::vector<AnomalyResult> StatisticalDetector::detect_zscore(const std::vector<double>& data) {
    double mean = Preprocessor::compute_mean(data);
    double std_dev = Preprocessor::compute_std(data);
    std::vector<AnomalyResult> results;
    for (size_t i = 0; i < data.size(); i++) {
        double zscore = (std_dev > 1e-10) ? std::abs(data[i] - mean) / std_dev : 0.0;
        results.push_back({static_cast<int>(i), data[i], zscore, zscore > threshold_});
    }
    return results;
}

std::vector<AnomalyResult> StatisticalDetector::detect_modified_zscore(const std::vector<double>& data) {
    std::vector<double> sorted_data = data;
    std::sort(sorted_data.begin(), sorted_data.end());
    double median = sorted_data[sorted_data.size() / 2];
    std::vector<double> abs_deviations;
    for (double v : data) abs_deviations.push_back(std::abs(v - median));
    std::sort(abs_deviations.begin(), abs_deviations.end());
    double mad = abs_deviations[abs_deviations.size() / 2];
    std::vector<AnomalyResult> results;
    for (size_t i = 0; i < data.size(); i++) {
        double score = (mad > 1e-10) ? 0.6745 * std::abs(data[i] - median) / mad : 0.0;
        results.push_back({static_cast<int>(i), data[i], score, score > threshold_});
    }
    return results;
}

std::vector<AnomalyResult> StatisticalDetector::detect_iqr(const std::vector<double>& data, double factor) {
    std::vector<double> sorted_data = data;
    std::sort(sorted_data.begin(), sorted_data.end());
    size_t n = sorted_data.size();
    double q1 = sorted_data[n / 4];
    double q3 = sorted_data[3 * n / 4];
    double iqr = q3 - q1;
    double lower = q1 - factor * iqr;
    double upper = q3 + factor * iqr;
    std::vector<AnomalyResult> results;
    for (size_t i = 0; i < data.size(); i++) {
        bool anomaly = data[i] < lower || data[i] > upper;
        double score = anomaly ? std::abs(data[i] - (q1 + q3) / 2) / (iqr + 1e-10) : 0.0;
        results.push_back({static_cast<int>(i), data[i], score, anomaly});
    }
    return results;
}
