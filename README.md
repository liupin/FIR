# 高效的C++ FFT实现

这是一个高效的快速傅里叶变换（FFT）实现，使用C++编写。采用迭代的Cooley-Tukey算法，支持复数FFT和实数FFT。

## 特性

- 支持任意2的幂次方点数（64, 128, 256, ...）
- 复数FFT（正向和逆向变换）
- 实数FFT（自动处理共轭对称性）
- 预计算旋转因子和位反转表，提高运行效率
- 迭代算法，避免递归开销
- 使用C++11标准，无外部依赖

## 性能

在Apple M系列芯片上测试（N=16384）：
- 复数FFT：约0.19毫秒
- 实数FFT：约0.21毫秒

时间复杂度：O(N log N)

## 使用方法

### 基本示例

```cpp
#include "fft.h"
#include <vector>

int main() {
    const int N = 1024;

    // 创建FFT对象
    FFT fft(N);

    // 准备复数数据
    std::vector<Complex> data(N);
    for (int i = 0; i < N; i++) {
        data[i] = Complex(sin(2.0 * M_PI * i / N), 0.0);
    }

    // 正向FFT
    fft.transform(data.data(), false);

    // 逆向FFT（恢复信号）
    fft.transform(data.data(), true);

    return 0;
}
```

### 实数FFT

```cpp
#include "fft.h"

int main() {
    const int N = 1024;
    FFT fft(N);

    // 实数输入信号
    std::vector<double> signal(N);
    // ... 填充信号数据

    // 频谱输出（N/2+1个复数）
    std::vector<Complex> spectrum(N/2 + 1);
    fft.transformReal(signal.data(), spectrum.data());

    // 计算幅度谱
    std::vector<double> magnitude(N/2 + 1);
    FFT::magnitude(spectrum.data(), spectrum.size(), magnitude.data());

    return 0;
}
```

## 接口说明

### FFT类

```cpp
class FFT {
public:
    // 构造函数：n必须是2的幂
    FFT(int n);

    // 复数FFT变换
    // data: 输入/输出数据（复数数组）
    // inverse: false=正向FFT, true=逆向FFT
    void transform(Complex* data, bool inverse = false);

    // 实数FFT变换
    // realData: 实数输入信号
    // spectrum: 复数频谱输出（正频率部分，N/2+1个点）
    void transformReal(double* realData, Complex* spectrum);

    // 计算幅度谱（静态方法）
    static void magnitude(const Complex* spectrum, int n, double* mag);

    // 检查是否为2的幂（静态方法）
    static bool isPowerOfTwo(int n);

    // 获取变换点数
    int size() const;
};
```

## 编译选项

推荐使用优化编译：
```bash
g++ -std=c++11 -O3 -o your_program fft.cpp your_program.cpp -lm
```

### 编译测试程序
```bash
g++ -std=c++11 -O3 -o test_fft fft.cpp test_fft.cpp -lm
./test_fft
```

### 编译示例程序
```bash
g++ -std=c++11 -O3 -o example fft.cpp example.cpp -lm
./example
```

## 算法细节

1. **迭代Cooley-Tukey算法**：使用基2蝶形运算，避免递归调用
2. **预计算旋转因子**：在构造函数中计算所有旋转因子，减少运行时三角函数调用
3. **位反转重排**：使用预计算的位反转表进行数据重排
4. **内存效率**：使用原地计算，减少内存分配

## 验证

测试程序验证了：
- 复数FFT的正向和逆向变换（重建误差<1e-15）
- 实数FFT的频率检测能力
- FFT的时移性质
- 不同大小FFT的性能表现

## 注意事项

1. 变换点数必须是2的幂（64, 128, 256, ...）
2. 实数FFT的输出只包含正频率部分（N/2+1个点）
3. 逆向FFT会自动进行缩放（除以N）
4. 线程安全性：非线程安全，每个线程应使用独立的FFT对象

## 扩展建议

1. 如需更高性能，可考虑：
   - 使用SIMD指令（SSE/AVX）
   - 多线程并行计算
   - 使用平台特定的优化库

2. 如需非2的幂点数，可考虑：
   - 使用混合基FFT
   - 使用Chirp-Z变换
   - 补零到最近的2的幂

## 许可证

本代码可自由使用，修改和分发。