#include "fft.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>

FFT::FFT(int n) : n_(n), log2n_(0) {
    if (!isPowerOfTwo(n)) {
        throw std::invalid_argument("FFT size must be a power of two");
    }

    // 计算log2(n)
    int temp = n;
    while (temp >>= 1) {
        log2n_++;
    }

    // 预计算表
    computeBitReversal();
    computeTwiddleFactors();
}

FFT::~FFT() {
    // 自动清理，vector会自动释放
}

bool FFT::isPowerOfTwo(int n) {
    return (n > 0) && ((n & (n - 1)) == 0);
}

void FFT::computeBitReversal() {
    bitRev_.resize(n_);
    for (int i = 0; i < n_; i++) {
        int rev = 0;
        int temp = i;
        for (int j = 0; j < log2n_; j++) {
            rev = (rev << 1) | (temp & 1);
            temp >>= 1;
        }
        bitRev_[i] = rev;
    }
}

void FFT::computeTwiddleFactors() {
    twiddle_.resize(n_ / 2);
    double angleStep = 2.0 * M_PI / n_;
    for (int i = 0; i < n_ / 2; i++) {
        double angle = -angleStep * i;  // 负号用于正向变换
        twiddle_[i] = Complex(cos(angle), sin(angle));
    }
}

void FFT::bitReverseReorder(Complex* data) {
    for (int i = 0; i < n_; i++) {
        int rev = bitRev_[i];
        if (i < rev) {
            std::swap(data[i], data[rev]);
        }
    }
}

void FFT::butterfly(Complex* data, bool inverse) {
    // 迭代FFT：Cooley-Tukey算法
    for (int stage = 1; stage <= log2n_; stage++) {
        int butterflySize = 1 << stage;           // 蝶形块大小
        int halfSize = butterflySize >> 1;        // 蝶形块的一半
        int twiddleStep = n_ / butterflySize;     // 旋转因子步长

        for (int block = 0; block < n_; block += butterflySize) {
            for (int k = 0; k < halfSize; k++) {
                int evenIndex = block + k;
                int oddIndex = evenIndex + halfSize;

                // 获取旋转因子
                int twiddleIndex = k * twiddleStep;
                Complex twiddle = twiddle_[twiddleIndex];

                // 如果是逆变换，取共轭
                if (inverse) {
                    twiddle = std::conj(twiddle);
                }

                // 蝶形运算
                Complex even = data[evenIndex];
                Complex odd = data[oddIndex] * twiddle;

                data[evenIndex] = even + odd;
                data[oddIndex] = even - odd;
            }
        }
    }

    // 逆变换需要除以n
    if (inverse) {
        double scale = 1.0 / n_;
        for (int i = 0; i < n_; i++) {
            data[i] *= scale;
        }
    }
}

void FFT::transform(Complex* data, bool inverse) {
    // 步骤1: 位反转重排
    bitReverseReorder(data);

    // 步骤2: 蝶形运算
    butterfly(data, inverse);
}

void FFT::transformReal(double* realData, Complex* spectrum) {
    // 将实数数据复制到复数数组，虚部为0
    std::vector<Complex> temp(n_);
    for (int i = 0; i < n_; i++) {
        temp[i] = Complex(realData[i], 0.0);
    }

    // 执行FFT
    transform(temp.data(), false);

    // 只返回正频率部分（0到n/2）
    int outputSize = n_ / 2 + 1;
    for (int i = 0; i < outputSize; i++) {
        spectrum[i] = temp[i];
    }
}

void FFT::magnitude(const Complex* spectrum, int n, double* mag) {
    for (int i = 0; i < n; i++) {
        mag[i] = std::abs(spectrum[i]);
    }
}