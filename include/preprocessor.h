#pragma once
#include <vector>

class Preprocessor {
public:
    static std::vector<double> normalize_zscore(const std::vector<double>& data);
    static std::vector<double> normalize_minmax(const std::vector<double>& data);
    static std::vector<double> fill_missing(const std::vector<double>& data, double fill_value = 0.0);
    static std::vector<double> smooth(const std::vector<double>& data, int window_size);
    static double compute_mean(const std::vector<double>& data);
    static double compute_std(const std::vector<double>& data);
};
