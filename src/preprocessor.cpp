#include "preprocessor.h"
#include <algorithm>
#include <numeric>
#include <cmath>

double Preprocessor::compute_mean(const std::vector<double>& data) {
    if (data.empty()) return 0.0;
    return std::accumulate(data.begin(), data.end(), 0.0) / data.size();
}

double Preprocessor::compute_std(const std::vector<double>& data) {
    if (data.size() < 2) return 0.0;
    double mean = compute_mean(data);
    double sq_sum = 0.0;
    for (double v : data) sq_sum += (v - mean) * (v - mean);
    return std::sqrt(sq_sum / (data.size() - 1));
}

std::vector<double> Preprocessor::normalize_zscore(const std::vector<double>& data) {
    double mean = compute_mean(data);
    double std_dev = compute_std(data);
    std::vector<double> result(data.size());
    for (size_t i = 0; i < data.size(); i++) {
        result[i] = (std_dev > 1e-10) ? (data[i] - mean) / std_dev : 0.0;
    }
    return result;
}

std::vector<double> Preprocessor::normalize_minmax(const std::vector<double>& data) {
    auto [min_it, max_it] = std::minmax_element(data.begin(), data.end());
    double range = *max_it - *min_it;
    std::vector<double> result(data.size());
    for (size_t i = 0; i < data.size(); i++) {
        result[i] = (range > 1e-10) ? (data[i] - *min_it) / range : 0.0;
    }
    return result;
}

std::vector<double> Preprocessor::fill_missing(const std::vector<double>& data, double fill_value) {
    std::vector<double> result = data;
    for (auto& v : result) {
        if (std::isnan(v)) v = fill_value;
    }
    return result;
}

std::vector<double> Preprocessor::smooth(const std::vector<double>& data, int window_size) {
    std::vector<double> result(data.size());
    int half = window_size / 2;
    for (size_t i = 0; i < data.size(); i++) {
        double sum = 0;
        int count = 0;
        for (int j = -half; j <= half; j++) {
            int idx = static_cast<int>(i) + j;
            if (idx >= 0 && idx < static_cast<int>(data.size())) {
                sum += data[idx];
                count++;
            }
        }
        result[i] = sum / count;
    }
    return result;
}
