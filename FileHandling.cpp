#include "FileHandling.hpp"
#include <fstream>

void readFromCsv(std::string fileName, ResidentList* residentList) {
	std::string id, age, transport_mode, distance, Co2Factor, avgDay;

	std::ifstream file(fileName);

	if (!file.is_open()) {
		std::cout << "Error: cannot open file." << std::endl;
		return;
	}

	std::string header;
	std::getline(file, header); // discard header

	while (file.good()) {
		std::getline(file, id, ',');

		if (id == "") {
			break;
		}

		std::getline(file, age, ',');
		std::getline(file, transport_mode, ',');
		std::getline(file, distance, ',');
		std::getline(file, Co2Factor, ',');
		std::getline(file, avgDay);


		residentList->addResidentToEnd(id, std::stoi(age), transport_mode,
			std::stoi(distance), std::stof(Co2Factor), std::stoi(avgDay));
	}

	return;
}