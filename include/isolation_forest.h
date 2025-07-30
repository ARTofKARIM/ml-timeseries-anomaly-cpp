#pragma once
#include <vector>
#include <memory>
#include <random>
#include "statistical_detector.h"

struct ITreeNode {
    int split_feature;
    double split_value;
    std::unique_ptr<ITreeNode> left;
    std::unique_ptr<ITreeNode> right;
    int size;
    bool is_leaf;
};

class IsolationForest {
public:
    IsolationForest(int n_trees = 100, int max_depth = 0, double contamination = 0.05);
    void fit(const std::vector<double>& data);
    std::vector<AnomalyResult> predict(const std::vector<double>& data);
    std::vector<double> anomaly_scores(const std::vector<double>& data);
private:
    std::unique_ptr<ITreeNode> build_tree(const std::vector<double>& data, int depth, int max_d);
    double path_length(const ITreeNode* node, double value, int depth);
    double average_path_length(int n);
    int n_trees_;
    int max_depth_;
    double contamination_;
    double threshold_;
    std::vector<std::unique_ptr<ITreeNode>> trees_;
    std::mt19937 rng_;
};
