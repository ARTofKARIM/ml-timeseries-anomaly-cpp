#include "evaluator.h"
#include <iostream>
#include <iomanip>

EvalMetrics Evaluator::evaluate(const std::vector<AnomalyResult>& predictions,
                                 const std::vector<bool>& ground_truth) {
    EvalMetrics m{0, 0, 0, 0, 0, 0};
    for (size_t i = 0; i < predictions.size() && i < ground_truth.size(); i++) {
        if (predictions[i].is_anomaly && ground_truth[i]) m.true_positives++;
        else if (predictions[i].is_anomaly && !ground_truth[i]) m.false_positives++;
        else if (!predictions[i].is_anomaly && ground_truth[i]) m.false_negatives++;
    }
    m.precision = (m.true_positives + m.false_positives > 0) ?
        static_cast<double>(m.true_positives) / (m.true_positives + m.false_positives) : 0.0;
    m.recall = (m.true_positives + m.false_negatives > 0) ?
        static_cast<double>(m.true_positives) / (m.true_positives + m.false_negatives) : 0.0;
    m.f1_score = (m.precision + m.recall > 0) ?
        2.0 * m.precision * m.recall / (m.precision + m.recall) : 0.0;
    return m;
}

void Evaluator::print_metrics(const EvalMetrics& m) {
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Precision: " << m.precision << std::endl;
    std::cout << "Recall:    " << m.recall << std::endl;
    std::cout << "F1-Score:  " << m.f1_score << std::endl;
    std::cout << "TP: " << m.true_positives << " FP: " << m.false_positives << " FN: " << m.false_negatives << std::endl;
}
