#include "isolation_forest.h"
#include <algorithm>
#include <cmath>
#include <numeric>

IsolationForest::IsolationForest(int n_trees, int max_depth, double contamination)
    : n_trees_(n_trees), max_depth_(max_depth), contamination_(contamination),
      threshold_(0.5), rng_(42) {}

void IsolationForest::fit(const std::vector<double>& data) {
    if (max_depth_ == 0) max_depth_ = static_cast<int>(std::ceil(std::log2(data.size())));
    trees_.clear();
    std::uniform_int_distribution<> dist(0, data.size() - 1);
    int sample_size = std::min(static_cast<int>(data.size()), 256);
    for (int t = 0; t < n_trees_; t++) {
        std::vector<double> sample;
        for (int i = 0; i < sample_size; i++) sample.push_back(data[dist(rng_)]);
        trees_.push_back(build_tree(sample, 0, max_depth_));
    }
    auto scores = anomaly_scores(data);
    std::vector<double> sorted_scores = scores;
    std::sort(sorted_scores.rbegin(), sorted_scores.rend());
    int threshold_idx = static_cast<int>(contamination_ * sorted_scores.size());
    threshold_ = sorted_scores[std::min(threshold_idx, static_cast<int>(sorted_scores.size()) - 1)];
}

std::unique_ptr<ITreeNode> IsolationForest::build_tree(const std::vector<double>& data, int depth, int max_d) {
    auto node = std::make_unique<ITreeNode>();
    node->size = data.size();
    if (depth >= max_d || data.size() <= 1) {
        node->is_leaf = true;
        return node;
    }
    auto [min_it, max_it] = std::minmax_element(data.begin(), data.end());
    if (*max_it - *min_it < 1e-10) { node->is_leaf = true; return node; }
    std::uniform_real_distribution<> split_dist(*min_it, *max_it);
    node->split_value = split_dist(rng_);
    node->split_feature = 0;
    node->is_leaf = false;
    std::vector<double> left_data, right_data;
    for (double v : data) {
        if (v < node->split_value) left_data.push_back(v);
        else right_data.push_back(v);
    }
    node->left = build_tree(left_data, depth + 1, max_d);
    node->right = build_tree(right_data, depth + 1, max_d);
    return node;
}

double IsolationForest::path_length(const ITreeNode* node, double value, int depth) {
    if (!node || node->is_leaf) return depth + average_path_length(node ? node->size : 1);
    if (value < node->split_value) return path_length(node->left.get(), value, depth + 1);
    return path_length(node->right.get(), value, depth + 1);
}

double IsolationForest::average_path_length(int n) {
    if (n <= 1) return 0;
    if (n == 2) return 1;
    double h = std::log(n - 1) + 0.5772156649;
    return 2.0 * h - 2.0 * (n - 1.0) / n;
}

std::vector<double> IsolationForest::anomaly_scores(const std::vector<double>& data) {
    double c = average_path_length(256);
    std::vector<double> scores(data.size());
    for (size_t i = 0; i < data.size(); i++) {
        double avg_path = 0;
        for (const auto& tree : trees_) avg_path += path_length(tree.get(), data[i], 0);
        avg_path /= n_trees_;
        scores[i] = std::pow(2.0, -avg_path / c);
    }
    return scores;
}

std::vector<AnomalyResult> IsolationForest::predict(const std::vector<double>& data) {
    auto scores = anomaly_scores(data);
    std::vector<AnomalyResult> results;
    for (size_t i = 0; i < data.size(); i++) {
        results.push_back({static_cast<int>(i), data[i], scores[i], scores[i] > threshold_});
    }
    return results;
}
