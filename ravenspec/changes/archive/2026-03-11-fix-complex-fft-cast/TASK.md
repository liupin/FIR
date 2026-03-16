# fix-complex-fft-cast 实现任务

> 基于 DESIGN.md 拆分 | 创建日期: 2026-03-11

## Phase 1: 修改 test_fft.cpp

- [x] 1.1 在 `test_fft.cpp` 的 `testComplexFFT()` 中，将第 31 行 `vector<Complex> original(n)` 改为 `vector<double> original(n)`
- [x] 1.2 移除第 34 行的 `(double*)` 强制类型转换，改为直接传 `original.data()` `blockedBy: 1.1`
- [x] 1.3 将第 37 行 `Complex(original[i].real(), 0.0)` 改为 `Complex(original[i], 0.0)` `blockedBy: 1.1`
- [x] 1.4 将第 61 行误差计算中的 `original[i].real()` 改为 `original[i]` `blockedBy: 1.1`

## Phase 2: 验证

- [x] 2.1 编译 `test_fft.cpp`（`g++ -std=c++11 -Wall -Wextra -o test_fft test_fft.cpp fft.cpp`），确认无强制类型转换相关警告 `blockedBy: 1.1, 1.2, 1.3, 1.4`
- [x] 2.2 运行 `./test_fft`，确认 `testComplexFFT(1024)` 和 `testComplexFFT(2048)` 均输出「✓ 复数FFT测试通过」 `blockedBy: 2.1`
