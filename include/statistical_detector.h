#pragma once
#include <vector>

struct AnomalyResult {
    int index;
    double value;
    double score;
    bool is_anomaly;
};

class StatisticalDetector {
public:
    StatisticalDetector(double threshold = 3.0);
    std::vector<AnomalyResult> detect_zscore(const std::vector<double>& data);
    std::vector<AnomalyResult> detect_modified_zscore(const std::vector<double>& data);
    std::vector<AnomalyResult> detect_iqr(const std::vector<double>& data, double factor = 1.5);
    void set_threshold(double t) { threshold_ = t; }
private:
    double threshold_;
};
