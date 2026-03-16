#ifndef FFT_H
#define FFT_H

#include <cmath>
#include <vector>
#include <complex>

// 使用标准库的复数类型
typedef std::complex<double> Complex;

class FFT {
public:
    // 构造函数：预计算旋转因子，n必须是2的幂
    FFT(int n);
    ~FFT();

    // 执行FFT变换，输入输出都是复数，in-place操作
    void transform(Complex* data, bool inverse = false);

    // 执行FFT变换，输入是实数，输出是复数（只返回正频率部分，共n/2+1个点）
    void transformReal(double* realData, Complex* spectrum);

    // 计算幅度谱
    static void magnitude(const Complex* spectrum, int n, double* mag);

    // 获取变换点数
    int size() const { return n_; }

    // 检查是否为2的幂
    static bool isPowerOfTwo(int n);

private:
    int n_;                     // 变换点数
    int log2n_;                 // log2(n)
    std::vector<int> bitRev_;   // 位反转表
    std::vector<Complex> twiddle_; // 旋转因子表

    // 计算位反转表
    void computeBitReversal();

    // 计算旋转因子表
    void computeTwiddleFactors();

    // 执行基2蝶形运算
    void butterfly(Complex* data, bool inverse);

    // 位反转重排
    void bitReverseReorder(Complex* data);
};

#endif // FFT_H