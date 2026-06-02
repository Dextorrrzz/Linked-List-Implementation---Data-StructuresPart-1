#include "TimeComplexity.hpp"
#include <chrono>
#include <iostream>
#include <string>


void TimeComplexity::startTimer(const std::string& algorithm, const std::string& operation, int size) {
    algorithmName = algorithm;
    operationName = operation;
    dataSize = size;
    startTime = std::chrono::high_resolution_clock::now();
} 


void TimeComplexity::stopTimer() {
    endTime = std::chrono::high_resolution_clock::now();
}

long long TimeComplexity::getDurationInMicroseconds() {
    return std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();
}

void TimeComplexity::displayComplexity(long long durationMicroseconds) {
    std::cout << "\n========== TIME COMPLEXITY ANALYSIS ==========" << std::endl;
    std::cout << "Algorithm: " << algorithmName << std::endl;
    std::cout << "Operation: " << operationName << std::endl;
    std::cout << "Data Size (n): " << dataSize << " residents" << std::endl;
    std::cout << "Actual time taken: " << durationMicroseconds << " microseconds" << std::endl;
    std::cout << "===============================================" << std::endl;
}

void TimeComplexity::displayMemory(int dataSize) {
    std::cout << "Estimated Memory Usage: "
        << dataSize * sizeof(Resident)
        << " bytes\n";
}
