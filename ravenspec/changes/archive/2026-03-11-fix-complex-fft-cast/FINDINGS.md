# fix-complex-fft-cast 发现与决策

> 创建日期: 2026-03-11
> 本文档在开发全程持续更新

## 技术决策

### 使用 `vector<double>` 替代 `vector<Complex>` 作为信号缓冲区

- **决策**：在 `testComplexFFT()` 中将 `original` 的类型改为 `vector<double>`，直接传 `original.data()` 给 `generateTestSignal`，消除 C 风格类型转换。
- **理由**：`generateTestSignal` 写入的是 `double` 数组，而 `original` 在 `testComplexFFT` 中的用途（保存实数信号 + 与 IFFT 结果做误差比较）仅需要 `double`。使用正确类型让类型系统自动保证安全，无需理解转换语义。`testRealFFT` 已经证明了这种模式的正确性。
- **放弃方案**：将 C 风格转换替换为 `reinterpret_cast<double*>`——仍是 UB，不解决根本问题，仅改变转换的书写形式，无价值，放弃。

### 不修改 `generateTestSignal` 签名

- **决策**：`generateTestSignal(double*, int, double)` 签名保持不变。
- **理由**：问题在调用方而非被调用方；`testRealFFT` 已经正确使用该签名。修改签名属于过度改动。
- **放弃方案**：将 `generateTestSignal` 改为接受 `vector<Complex>&` 或模板化——会扩大改动范围，影响 `testRealFFT`，不合比例，放弃。

## 踩坑记录

<!-- 开发过程中持续填充 -->

## 变更摘要

| 日期 | 变更内容 | 原因 | 影响范围 |
|------|----------|------|----------|
