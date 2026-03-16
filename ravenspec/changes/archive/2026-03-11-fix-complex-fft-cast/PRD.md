# fix-complex-fft-cast 产品需求文档

> 创建日期: 2026-03-11

## 需求概述

移除 `testComplexFFT()` 中对 `vector<Complex>` 数据指针的 C 风格强制类型转换，改用正确类型的 `vector<double>` 缓冲区，消除 undefined behavior 并提升代码可读性。

## 核心功能

### 修复 C 风格指针强制转换

**描述**：将 `test_fft.cpp` 第 34 行的 `(double*)original.data()` 强制转换替换为直接使用 `vector<double> original(n)`，使 `generateTestSignal` 调用合法、类型安全。

**边界条件**：
- 正常情况：`original` 改为 `vector<double>`，`generateTestSignal` 直接接收 `double*`，无需强制转换；后续 `data[i] = Complex(original[i], 0.0)` 直接访问 `double` 元素。
- 异常情况：不涉及新增错误路径；改动范围限于 `testComplexFFT()` 内部，不影响公共 API。

### 保持测试行为一致

**描述**：修改后 `testComplexFFT()` 的逻辑行为与修改前完全相同——生成相同的测试信号、执行相同的 FFT/IFFT 验证、输出相同的误差指标。

**边界条件**：
- 正常情况：`maxError < 1e-10` 的通过标准不变。
- 异常情况：如测试失败，输出信息与之前一致。

## 用户场景

### 场景 1：开发者编译并运行测试

**入口**：项目根目录执行 `g++ -o test_fft test_fft.cpp fft.cpp && ./test_fft`
**触发条件**：任意开发者或 CI 编译运行测试程序
**操作流程**：
1. 编译器无警告地编译 `test_fft.cpp`（原 C 风格转换在 `-Wall` 下产生警告）
2. 运行 `./test_fft`，`testComplexFFT` 输出与之前相同
3. 所有测试通过

### 场景 2：开发者阅读 testComplexFFT 代码

**入口**：打开 `test_fft.cpp`，阅读 `testComplexFFT()` 函数
**触发条件**：代码审查或维护
**操作流程**：
1. 看到 `vector<double> original(n)`，类型与 `generateTestSignal` 签名一致
2. 无需理解转换意图，代码意图自解释

## 边界条件

| 场景 | 处理方式 |
|------|----------|
| 修改后 FFT 精度变化 | 不应发生——信号值完全相同；若出现说明存在其他 bug，测试失败会明确提示 |
| 其他测试函数（`testRealFFT`、`performanceTest`）受影响 | 不涉及，改动范围严格限于 `testComplexFFT()` 内的 `original` 变量 |
| 回滚 | 将 `vector<double> original(n)` 还原为 `vector<Complex> original(n)` 并恢复强制转换即可；单文件单函数，回滚成本极低 |

## 非功能需求

- **兼容性**：C++11 及以上均可编译，无新增依赖
- **受影响模块**：仅 `test_fft.cpp` 中的 `testComplexFFT()` 函数；`fft.h`、`fft.cpp`、`example.cpp` 不受影响

## Capabilities

### 新增能力

- `complex-fft-test-signal`: 在 testComplexFFT 中以类型安全方式生成并使用实数测试信号

### 修改能力

_无_
