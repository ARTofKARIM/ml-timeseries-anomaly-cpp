# Time Series Anomaly Detection (C++)

A high-performance time series anomaly detection library written in C++17 with multiple detection algorithms including Z-score, IQR, Moving Average, and Isolation Forest.

## Architecture
```
ml-timeseries-anomaly-cpp/
├── include/
│   ├── data_loader.h
│   ├── preprocessor.h
│   ├── statistical_detector.h
│   ├── moving_average.h
│   ├── isolation_forest.h
│   └── evaluator.h
├── src/
│   ├── data_loader.cpp
│   ├── preprocessor.cpp
│   ├── statistical_detector.cpp
│   ├── moving_average.cpp
│   ├── isolation_forest.cpp
│   ├── evaluator.cpp
│   └── main.cpp
├── tests/test_detector.cpp
├── config/config.yaml
└── CMakeLists.txt
```

## Detection Methods
| Method | Complexity | Best For |
|--------|-----------|----------|
| Z-Score | O(n) | Gaussian data |
| Modified Z-Score | O(n log n) | Non-Gaussian data |
| IQR | O(n log n) | Robust to outliers |
| SMA Residual | O(n*w) | Trend detection |
| EMA Residual | O(n) | Recent changes |
| Isolation Forest | O(n*t*log n) | Complex patterns |

## Build
```bash
mkdir build && cd build
cmake .. && make
./anomaly_detector data/timeseries.csv 3.0 zscore
```

## Technologies
- C++17, CMake, STL











