#ifndef Timecomplexity_HPP			
#define Timecomplexity_HPP

#include <chrono>
#include <iostream>
#include <string>
#include "ResidentList.hpp"

class TimeComplexity {
private:
	std::chrono::high_resolution_clock::time_point startTime;
	std::chrono::high_resolution_clock::time_point endTime;
	std::string operationName;
	std::string algorithmName;
	int dataSize;
	
public:

	 
	TimeComplexity() : dataSize(0) {}

	void startTimer(const std::string& operation, const std::string& algorithm, int size);
	void stopTimer();
	long long getDurationInMicroseconds();
	void displayComplexity(long long getDurationInMicroseconds);
	void displayMemory(int dataSize);

	};


#endif
