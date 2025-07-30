#pragma once
#include <string>
#include <vector>
#include <utility>

struct TimeSeriesPoint {
    double timestamp;
    double value;
    int index;
};

class DataLoader {
public:
    DataLoader() = default;
    std::vector<TimeSeriesPoint> load_csv(const std::string& filepath,
                                           const std::string& value_col = "value");
    std::vector<double> get_values(const std::vector<TimeSeriesPoint>& data);
    size_t size() const { return data_.size(); }
private:
    std::vector<TimeSeriesPoint> data_;
};
