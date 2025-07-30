#pragma once
#include <vector>
#include "statistical_detector.h"

struct EvalMetrics {
    double precision;
    double recall;
    double f1_score;
    int true_positives;
    int false_positives;
    int false_negatives;
};

class Evaluator {
public:
    static EvalMetrics evaluate(const std::vector<AnomalyResult>& predictions,
                                 const std::vector<bool>& ground_truth);
    static void print_metrics(const EvalMetrics& metrics);
};
