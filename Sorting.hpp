#ifndef Sorting_HPP
#define Sorting _HPP

#include "ResidentList.hpp"

Resident* sortByAge(Resident*);
Resident* sortByDailyDistance(Resident*);
Resident* sortByEmission(Resident* );

Resident* getMid(Resident*);
Resident* mergeByAge(Resident*, Resident*);
Resident* mergeByDistance(Resident*, Resident*);
Resident* mergeByEmission(Resident*, Resident*);

Resident* mergeSort(Resident*, std::string);
#endif 

