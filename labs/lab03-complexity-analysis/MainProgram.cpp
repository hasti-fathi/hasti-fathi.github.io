#include "functions.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>

// ---------------- Q1: O(n^3) ----------------
long long maxSubarrayCubic(const int arr[], int n, long long& steps) {
    steps = 0;
    if (n <= 0) return 0;

    long long best = arr[0];

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            long long sum = 0;
            for (int k = i; k <= j; k++) {
                sum += arr[k];
                steps++;
            }
            if (sum > best) best = sum;
        }
    }
    return best;
}

// ---------------- Q2: O(n^2) ----------------
long long maxSubarrayQuadratic(const int arr[], int n, long long& steps) {
    steps = 0;
    if (n <= 0) return 0;

    long long best = arr[0];

    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += arr[j];
            steps++;
            if (sum > best) best = sum;
        }
    }
    return best;
}

// ---------------- Q3: O(n) Kadane ----------------
long long maxSubarrayLinear(const int arr[], int n, long long& steps) {
    steps = 0;
    if (n <= 0) return 0;

    long long current = arr[0];
    long long best = arr[0];
    steps++;                         // first element

    for (int i = 1; i < n; i++) {
        current = std::max((long long)arr[i], current + arr[i]);
        best = std::max(best, current);
        steps++;                     // one step per element
    }
    return best;
}

// ---------------- Q4a ----------------
double timeAlgorithmMs(MaxSubarrayFn alg, const int arr[], int n, int repeats) {
    using namespace std::chrono;

    if (repeats <= 0) repeats = 1;

    long long steps = 0;
    volatile long long sink = 0;     // prevents the compiler from removing the calls

    auto start = steady_clock::now();
    for (int i = 0; i < repeats; i++) {
        sink = alg(arr, n, steps);
    }
    auto end = steady_clock::now();

    double totalMs = duration<double, std::milli>(end - start).count();
    return totalMs / repeats;
}

// ---------------- Q4b ----------------
double estimateExponent(int n1, double t1, int n2, double t2) {
    return std::log(t2 / t1) / std::log(static_cast<double>(n2) / n1);
}

// ---------------- Q4c ----------------
std::string bigOFromExponent(double k) {
    int exponent = static_cast<int>(std::round(k));

    if (exponent <= 0) return "O(1)";
    if (exponent == 1) return "O(n)";
    return "O(n^" + std::to_string(exponent) + ")";
} 
