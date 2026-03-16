# fix-complex-fft-cast 技术方案

## 方案概述

在 `test_fft.cpp` 的 `testComplexFFT()` 函数中，将 `vector<Complex> original` 替换为 `vector<double> original`，使 `generateTestSignal` 的调用不再需要 C 风格强制类型转换，消除 undefined behavior，同时简化后续对 `original` 元素的访问方式。

## 关键决策

### 将 `original` 的类型从 `vector<Complex>` 改为 `vector<double>`

**选择**：在 `testComplexFFT()` 中声明 `vector<double> original(n)`，直接传 `original.data()` 给 `generateTestSignal`。

**理由**：`generateTestSignal` 的签名是 `void(double*, int, double)`——它写入的是 `double` 数组。`original` 在 `testComplexFFT` 中的唯一用途是：① 保存生成的实数信号；② 在误差检验循环中与 IFFT 结果比较。这两个用途只需要 `double`，与 `Complex` 无关。使用正确类型让编译器的类型系统自动保证正确性，无需理解转换意图。

**备选**：保留 `vector<Complex>`，使用 `reinterpret_cast<double*>` 替换 C 风格转换 → 仍是 UB，仅形式上更"现代"，不解决问题，放弃。

### 不修改 `generateTestSignal` 的签名

**选择**：`generateTestSignal` 保持 `void(double*, int, double)` 不变。

**理由**：`testRealFFT` 已经正确地以 `vector<double>.data()` 调用它，签名本身无误；问题在调用方，不在被调用方。修改签名会产生不必要的 API 变动。

**备选**：将 `generateTestSignal` 改为接受 `vector<Complex>&` → 会破坏 `testRealFFT` 的调用，改动范围扩大，放弃。

## 改动范围

| 文件 | 操作 | 改动内容 |
|------|------|----------|
| `test_fft.cpp` | 修改 | `testComplexFFT()` 内：`vector<Complex> original` → `vector<double> original`；移除第 34 行的 `(double*)` 强制转换；将第 37 行 `original[i].real()` 改为 `original[i]`；将第 61 行 `original[i].real()` 改为 `original[i]` |

## 关键接口

```cpp
// 修改前（test_fft.cpp:31, 34, 37, 61）
vector<Complex> original(n);
generateTestSignal((double*)original.data(), n, sampleRate); // UB
data[i] = Complex(original[i].real(), 0.0);
double error = abs(data[i].real() - original[i].real());

// 修改后
vector<double> original(n);
generateTestSignal(original.data(), n, sampleRate);          // 类型安全
data[i] = Complex(original[i], 0.0);
double error = abs(data[i].real() - original[i]);
```

## 风险与边界

| 风险 | 影响 | 应对 |
|------|------|------|
| 修改引入精度差异 | 低 | 信号值逐元素相同（`std::complex<double>` 的实部存储与 `double` 精度一致），测试通过标准 `maxError < 1e-10` 不变 |
| 影响其他测试函数 | 无 | `testRealFFT`、`performanceTest` 均不使用 `original` 变量，完全独立 |
