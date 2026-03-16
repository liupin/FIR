#include "fft.h"
#include <iostream>
#include <cmath>
#include <vector>

using namespace std;

int main() {
    cout << "FFT使用示例" << endl;
    cout << "============" << endl;

    // 示例1: 简单的复数FFT
    {
        cout << "\n1. 复数FFT示例:" << endl;
        const int N = 8;

        // 创建FFT对象（N必须是2的幂）
        FFT fft(N);

        // 准备输入数据（一个简单的脉冲信号）
        vector<Complex> data(N, Complex(0, 0));
        data[0] = Complex(1.0, 0.0);  // 在t=0处的脉冲

        cout << "输入信号: ";
        for (int i = 0; i < N; i++) {
            cout << data[i].real() << " ";
        }
        cout << endl;

        // 执行正向FFT
        fft.transform(data.data(), false);

        cout << "频谱: ";
        for (int i = 0; i < N; i++) {
            cout << "(" << data[i].real() << ", " << data[i].imag() << ") ";
        }
        cout << endl;

        // 执行逆向FFT恢复信号
        fft.transform(data.data(), true);

        cout << "重建信号: ";
        for (int i = 0; i < N; i++) {
            cout << data[i].real() << " ";
        }
        cout << endl;
    }

    // 示例2: 实数信号FFT
    {
        cout << "\n2. 实数FFT示例:" << endl;
        const int N = 16;
        double sampleRate = 100.0;  // 100 Hz采样率

        // 生成一个10 Hz的正弦波
        vector<double> signal(N);
        for (int i = 0; i < N; i++) {
            double t = i / sampleRate;
            signal[i] = sin(2.0 * M_PI * 10.0 * t);  // 10 Hz正弦波
        }

        cout << "输入信号（前8个点）: ";
        for (int i = 0; i < 8; i++) {
            cout << signal[i] << " ";
        }
        cout << "..." << endl;

        // 创建FFT对象
        FFT fft(N);

        // 执行实数FFT
        int spectrumSize = N / 2 + 1;
        vector<Complex> spectrum(spectrumSize);
        fft.transformReal(signal.data(), spectrum.data());

        // 计算幅度谱
        vector<double> magnitude(spectrumSize);
        FFT::magnitude(spectrum.data(), spectrumSize, magnitude.data());

        cout << "幅度谱（前5个频率点）:" << endl;
        for (int i = 0; i < 5; i++) {
            double freq = i * sampleRate / N;
            cout << "  频率 " << freq << " Hz: 幅值 " << magnitude[i] << endl;
        }

        // 找到峰值频率
        double maxMag = 0.0;
        int peakBin = 0;
        for (int i = 0; i < spectrumSize; i++) {
            if (magnitude[i] > maxMag) {
                maxMag = magnitude[i];
                peakBin = i;
            }
        }

        double peakFreq = peakBin * sampleRate / N;
        cout << "峰值频率: " << peakFreq << " Hz (期望: 10 Hz)" << endl;
    }

    // 示例3: 验证FFT性质（时移对应频域相位旋转）
    {
        cout << "\n3. FFT时移性质验证:" << endl;
        const int N = 32;

        vector<Complex> original(N);
        vector<Complex> shifted(N);

        // 生成一个简单的信号
        for (int i = 0; i < N; i++) {
            original[i] = Complex(sin(2.0 * M_PI * i / N), 0.0);
        }

        // 创建时移信号（向右移动4个样本）
        int shift = 4;
        for (int i = 0; i < N; i++) {
            shifted[(i + shift) % N] = original[i];
        }

        FFT fft(N);

        // 计算原始信号的FFT
        vector<Complex> specOriginal = original;
        fft.transform(specOriginal.data(), false);

        // 计算时移信号的FFT
        vector<Complex> specShifted = shifted;
        fft.transform(specShifted.data(), false);

        // 验证时移性质：时移导致频域乘以线性相位因子
        bool propertyHolds = true;
        for (int k = 0; k < N; k++) {
            // 预期的相位旋转
            Complex expected = specOriginal[k] * exp(Complex(0, -2.0 * M_PI * k * shift / N));
            Complex actual = specShifted[k];

            if (abs(expected - actual) > 1e-10) {
                propertyHolds = false;
                break;
            }
        }

        if (propertyHolds) {
            cout << "✓ 时移性质验证通过" << endl;
        } else {
            cout << "✗ 时移性质验证失败" << endl;
        }
    }

    cout << "\n示例完成！" << endl;
    return 0;
}