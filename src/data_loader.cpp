#include "data_loader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

std::vector<TimeSeriesPoint> DataLoader::load_csv(const std::string& filepath,
                                                    const std::string& value_col) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filepath);
    }
    std::string header_line;
    std::getline(file, header_line);
    std::istringstream hss(header_line);
    std::vector<std::string> headers;
    std::string col;
    int value_idx = -1;
    int idx = 0;
    while (std::getline(hss, col, ',')) {
        headers.push_back(col);
        if (col == value_col) value_idx = idx;
        idx++;
    }
    if (value_idx == -1) value_idx = 1;

    data_.clear();
    std::string line;
    int row = 0;
    while (std::getline(file, line)) {
        std::istringstream lss(line);
        std::string token;
        int col_idx = 0;
        double value = 0;
        while (std::getline(lss, token, ',')) {
            if (col_idx == value_idx) {
                try { value = std::stod(token); } catch (...) { value = 0; }
            }
            col_idx++;
        }
        data_.push_back({static_cast<double>(row), value, row});
        row++;
    }
    std::cout << "Loaded " << data_.size() << " data points" << std::endl;
    return data_;
}

std::vector<double> DataLoader::get_values(const std::vector<TimeSeriesPoint>& data) {
    std::vector<double> values;
    values.reserve(data.size());
    for (const auto& p : data) {
        values.push_back(p.value);
    }
    return values;
}
