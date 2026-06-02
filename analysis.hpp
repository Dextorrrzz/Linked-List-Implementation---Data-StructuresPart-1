#ifndef analysis_HPP
#define analysis_HPP

#include "ResidentList.hpp"


void analyseAllStats(Resident*);
void calcPreferredModes(int[][6], std::string[] ,std::string[]);

void printPreferredModes();

void printAnalysisByAge();
void calcAvgEmission(float[], int[], float[]);
void printCarbonEmission();
void resetStats();




#endif