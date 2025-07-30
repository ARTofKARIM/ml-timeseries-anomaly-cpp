#pragma once
#include <vector>
#include "statistical_detector.h"

class MovingAverageDetector {
public:
    MovingAverageDetector(int window_size = 50, double threshold = 3.0);
    std::vector<AnomalyResult> detect_sma(const std::vector<double>& data);
    std::vector<AnomalyResult> detect_ema(const std::vector<double>& data, double alpha = 0.3);
    std::vector<double> compute_sma(const std::vector<double>& data);
    std::vector<double> compute_ema(const std::vector<double>& data, double alpha);
private:
    int window_size_;
    double threshold_;
};
