# complex-fft-test-signal

## Requirements

### Requirement: testComplexFFT 必须使用类型安全的信号缓冲区
`testComplexFFT()` 必须使用 `vector<double>` 作为信号生成缓冲区，调用 `generateTestSignal` 时不得使用任何强制类型转换。

#### Scenario: 编译无强制类型转换警告
- **WHEN** 以 `-Wall -Wextra` 标志编译 `test_fft.cpp`
- **THEN** 编译器不产生与 `testComplexFFT` 中类型转换相关的警告或错误

#### Scenario: 测试信号正确生成并可用于误差验证
- **WHEN** `testComplexFFT(n)` 执行时
- **THEN** `original[i]`（`double`）持有 `generateTestSignal` 写入的实数值，IFFT 后的误差计算 `abs(data[i].real() - original[i])` 与修改前行为一致，`maxError < 1e-10` 通过标准不变

#### Scenario: 与 testRealFFT 保持一致的信号生成模式
- **WHEN** 阅读 `testComplexFFT` 和 `testRealFFT` 代码时
- **THEN** 两个函数均以 `vector<double>.data()` 直接调用 `generateTestSignal`，无类型转换差异
