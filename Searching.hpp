#ifndef Searching_HPP
#define Searching_HPP

#include "Residentlist.hpp"
#include <iostream>
#include <iomanip>

void searchByAgeGroup(ResidentList* list, int minAge , int maxAge);
void searchByTransportMode(ResidentList* list, std::string mode);
void searchByDailyDistanceThreshold(ResidentList* list , int threshold, bool greaterThan);

#endif
