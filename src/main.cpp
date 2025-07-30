#include <iostream>
#include <string>
#include "data_loader.h"
#include "preprocessor.h"
#include "statistical_detector.h"
#include "moving_average.h"
#include "isolation_forest.h"
#include "evaluator.h"

int main(int argc, char* argv[]) {
    std::string filepath = (argc > 1) ? argv[1] : "data/timeseries.csv";
    double threshold = (argc > 2) ? std::stod(argv[2]) : 3.0;
    std::string method = (argc > 3) ? argv[3] : "zscore";

    DataLoader loader;
    auto data = loader.load_csv(filepath);
    auto values = loader.get_values(data);

    auto smoothed = Preprocessor::smooth(values, 5);
    std::cout << "Data points: " << values.size() << std::endl;
    std::cout << "Mean: " << Preprocessor::compute_mean(values) << std::endl;
    std::cout << "Std:  " << Preprocessor::compute_std(values) << std::endl;

    std::vector<AnomalyResult> results;
    if (method == "zscore") {
        StatisticalDetector detector(threshold);
        results = detector.detect_zscore(values);
    } else if (method == "iqr") {
        StatisticalDetector detector(threshold);
        results = detector.detect_iqr(values);
    } else if (method == "sma") {
        MovingAverageDetector detector(50, threshold);
        results = detector.detect_sma(values);
    } else if (method == "ema") {
        MovingAverageDetector detector(50, threshold);
        results = detector.detect_ema(values, 0.3);
    } else if (method == "iforest") {
        IsolationForest iforest(100, 0, 0.05);
        iforest.fit(values);
        results = iforest.predict(values);
    }

    int anomaly_count = 0;
    for (const auto& r : results) {
        if (r.is_anomaly) anomaly_count++;
    }
    std::cout << "Anomalies detected: " << anomaly_count << " / " << results.size() << std::endl;
    return 0;
}
