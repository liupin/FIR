#include "fft.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <chrono>
#include <cstdlib>

using namespace std;

// 生成测试信号：多个正弦波的叠加
void generateTestSignal(double* signal, int n, double sampleRate) {
    double f1 = 50.0;   // 50 Hz
    double f2 = 120.0;  // 120 Hz
    double f3 = 200.0;  // 200 Hz

    for (int i = 0; i < n; i++) {
        double t = i / sampleRate;
        signal[i] = 2.0 * sin(2.0 * M_PI * f1 * t) +
                    1.0 * sin(2.0 * M_PI * f2 * t) +
                    0.5 * sin(2.0 * M_PI * f3 * t);
    }
}

// 测试复数FFT的正向和逆向变换
void testComplexFFT(int n) {
    cout << "\n=== 测试复数FFT (N=" << n << ") ===" << endl;

    // 准备数据
    vector<Complex> data(n);
    vector<double> original(n);
    double sampleRate = 1000.0; // 1 kHz

    generateTestSignal(original.data(), n, sampleRate);
    // 将实数信号复制到复数的实部
    for (int i = 0; i < n; i++) {
        data[i] = Complex(original[i], 0.0);
    }

    // 创建FFT对象
    FFT fft(n);

    // 正向变换
    auto start = chrono::high_resolution_clock::now();
    fft.transform(data.data(), false);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration<double>(end - start).count();
    cout << "正向FFT时间: " << duration * 1000 << " ms" << endl;

    // 逆向变换
    start = chrono::high_resolution_clock::now();
    fft.transform(data.data(), true);
    end = chrono::high_resolution_clock::now();
    duration = chrono::duration<double>(end - start).count();
    cout << "逆向FFT时间: " << duration * 1000 << " ms" << endl;

    // 计算重建误差
    double maxError = 0.0;
    double rmsError = 0.0;
    for (int i = 0; i < n; i++) {
        double error = abs(data[i].real() - original[i]);
        maxError = max(maxError, error);
        rmsError += error * error;
    }
    rmsError = sqrt(rmsError / n);

    cout << "最大重建误差: " << maxError << endl;
    cout << "RMS重建误差: " << rmsError << endl;

    if (maxError < 1e-10) {
        cout << "✓ 复数FFT测试通过" << endl;
    } else {
        cout << "✗ 复数FFT测试失败" << endl;
    }
}

// 测试实数FFT
void testRealFFT(int n) {
    cout << "\n=== 测试实数FFT (N=" << n << ") ===" << endl;

    // 生成实数信号
    vector<double> signal(n);
    double sampleRate = 1000.0;
    generateTestSignal(signal.data(), n, sampleRate);

    // 创建FFT对象
    FFT fft(n);

    // 执行实数FFT
    int spectrumSize = n / 2 + 1;
    vector<Complex> spectrum(spectrumSize);

    auto start = chrono::high_resolution_clock::now();
    fft.transformReal(signal.data(), spectrum.data());
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration<double>(end - start).count();

    cout << "实数FFT时间: " << duration * 1000 << " ms" << endl;

    // 计算幅度谱
    vector<double> magnitude(spectrumSize);
    FFT::magnitude(spectrum.data(), spectrumSize, magnitude.data());

    // 寻找峰值频率
    double maxMag = 0.0;
    int peakBin = 0;
    for (int i = 0; i < spectrumSize; i++) {
        if (magnitude[i] > maxMag) {
            maxMag = magnitude[i];
            peakBin = i;
        }
    }

    double peakFreq = peakBin * sampleRate / n;
    cout << "检测到峰值频率: " << peakFreq << " Hz (幅值: " << maxMag << ")" << endl;

    // 期望在50, 120, 200 Hz附近有峰值
    cout << "期望峰值: 50 Hz, 120 Hz, 200 Hz" << endl;

    // 检查主要频率成分
    bool found50 = false, found120 = false, found200 = false;
    for (int i = 0; i < spectrumSize; i++) {
        double freq = i * sampleRate / n;
        double mag = magnitude[i];
        if (mag > n * 0.1) {  // 幅值阈值
            cout << "  频率: " << freq << " Hz, 幅值: " << mag << endl;
            if (abs(freq - 50) < 5) found50 = true;
            if (abs(freq - 120) < 5) found120 = true;
            if (abs(freq - 200) < 5) found200 = true;
        }
    }

    if (found50 && found120 && found200) {
        cout << "✓ 实数FFT测试通过" << endl;
    } else {
        cout << "✗ 实数FFT测试失败" << endl;
    }
}

// 性能测试：不同大小的FFT
void performanceTest() {
    cout << "\n=== 性能测试 ===" << endl;
    cout << setw(10) << "N" << setw(15) << "正向FFT(ms)" << setw(15) << "逆向FFT(ms)" << endl;
    cout << string(40, '-') << endl;

    int sizes[] = {64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384};

    for (int n : sizes) {
        if (!FFT::isPowerOfTwo(n)) continue;

        // 准备数据
        vector<Complex> data(n);
        for (int i = 0; i < n; i++) {
            data[i] = Complex(i * 0.01, 0.0);
        }

        FFT fft(n);

        // 正向变换时间
        auto start = chrono::high_resolution_clock::now();
        fft.transform(data.data(), false);
        auto end = chrono::high_resolution_clock::now();
        double forwardTime = chrono::duration<double>(end - start).count() * 1000;

        // 逆向变换时间
        start = chrono::high_resolution_clock::now();
        fft.transform(data.data(), true);
        end = chrono::high_resolution_clock::now();
        double inverseTime = chrono::duration<double>(end - start).count() * 1000;

        cout << setw(10) << n
             << setw(15) << fixed << setprecision(3) << forwardTime
             << setw(15) << fixed << setprecision(3) << inverseTime << endl;
    }
}

int main() {
    cout << "FFT实现测试程序" << endl;
    cout << "==================" << endl;

    try {
        // 测试不同大小的FFT
        testComplexFFT(1024);
        testComplexFFT(2048);

        testRealFFT(1024);
        testRealFFT(2048);

        // 性能测试
        performanceTest();

        cout << "\n所有测试完成！" << endl;

    } catch (const exception& e) {
        cerr << "错误: " << e.what() << endl;
        return 1;
    }

    return 0;
}