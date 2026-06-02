#include "Searching.hpp"
#include <iomanip>
#include <cctype>

// Helper function to transform input to lowercase
std::string toLowerCase(std::string s) {

	for (char& c : s) {
		c = std::tolower(c);
	}

	return s;
}

void searchByAgeGroup(ResidentList* list,int minAge , int maxAge) {
	if (list->getHead() == nullptr){
		std::cout << "Empty List!" << std::endl;
		return;
	}
	if (minAge > maxAge) {
		std::cout << "Invalid Age Range!" << std::endl;
		return;
	}

	Resident* current = list->getHead();
	int count = 0;
	float totalEmission = 0;

	std::cout << "Residents aged between " << minAge << " and " << maxAge << ":" << std::endl;
	std::cout << std::left
		<< std::setw(8) << "ID"
		<< std::setw(8) << "Age"
		<< std::setw(18) << "Transport"
		<< std::setw(12) << "Distance"
		<< std::setw(15) << "Emission"
		<< std::endl;
	std::cout << std::string(70, '-') << std::endl;

	while (current != nullptr) {
		if (current->age >= minAge && current->age <=maxAge){
			float monthlyEmission = current->Co2Factor * current->distance * current->avgDay;
			std::cout << std::left;
			std::cout << std::setw(12) << current->id;
			std::cout << std::setw(8) << current->age;
			std::cout << std::setw(18) << current->transport_mode;
			std::cout << std::setw(12) << current->distance;
			std::cout << std::setw(15) << monthlyEmission;
		    std::cout << std::endl;

			totalEmission += monthlyEmission;
			count++;
		}
		current = current->next;
	}
	std::cout << std::string(70, '-') << std::endl;

	if (count == 0) {
		std ::cout << "No residents found in this age group." << std::endl;

	}
	else {
	std::cout << "Found " << count << "resident(s)";
	std::cout << "Total Monthly C02: " << totalEmission << " kg CO2" << std::endl;
	std::cout << "Averafe Monthly CO2 per Resident: " << totalEmission / count << " kg CO2" << std::endl;
	}

}
void searchByTransportMode(ResidentList* list, std::string mode) {
	if (list->getHead() == nullptr) {
		std::cout << "Empty List!" << std::endl;
		return;
	}
	Resident* current = list->getHead();
	int count = 0;
	float totalEmission = 0;
	float totalDistance = 0;

	std::cout << "Residents using " << mode << ":" << std::endl;
	std::cout << std::left
		<< std::setw(12) << "ID"
		<< std::setw(8) << "Age"
		<< std::setw(30) << "Category"
		<< std::setw(12) << "Distance"
		<< std::setw(15) << "Montly C02(kg)"
		<< std::endl;
	std::cout << std::string(70, '-') << std::endl;

	while (current != nullptr) {
		if (toLowerCase(current->transport_mode) == toLowerCase(mode)) {
			float monthlyEmission = current->Co2Factor * current->distance * current->avgDay;
			std::cout << std::left;
			std::cout << std::setw(12) << current->id;
			std::cout << std::setw(8) << current->age;
			std::cout << std::setw(30) << current->category;
			std::cout << std::setw(12) << current->distance;
			std::cout << std::setw(15) << monthlyEmission;
			std::cout << std::endl;
			totalEmission += monthlyEmission;
			totalDistance += current->distance * current->avgDay;
			count++;
		}
		current = current->next;
	}

	std::cout << std::string(70, '-') << std::endl;

	if (count == 0) {
		std::cout << "No residents found using this mode of transport." << std::endl;
	}
	else {
		std::cout << "Found " << count << " resident(s)" << std::endl;
		std::cout << "Total Monthly CO2: " << totalEmission << " kg CO2" << std::endl;
		std::cout << "Average Monthly CO2 per Resident: " << totalEmission / count << " kg CO2" << std::endl;
	}
}

void searchByDailyDistanceThreshold(ResidentList* list, int threshold, bool greaterThan) {
	if (list->getHead() == nullptr) {
		std::cout << "Empty List!" << std::endl;
		return;
	}
	Resident* current = list->getHead();
	int count = 0;
	float totalEmission = 0;
	std::string condition = greaterThan ? "greater than" : "less than";
	std::cout << "Residents with daily distance " << condition << " " << threshold << " km:" << std::endl;
	std::cout << std::left
		<< std::setw(8) << "ID"
		<< std::setw(8) << "Age"
		<< std::setw(18) << "Transport Mode"
		<< std::setw(12) << "Distance"
		<< std::setw(15) << "Monthly C02 (kg)"
		<< std::endl;
	std::cout << std::string(70, '-') << std::endl;
	while (current != nullptr) {
		bool conditionMet = greaterThan ? (current->distance > threshold) : (current->distance < threshold);
		if (conditionMet) {
			float monthlyEmission = current->Co2Factor * current->distance * current->avgDay;
			std::cout << std::left;
			std::cout << std::setw(12) << current->id;
			std::cout << std::setw(8) << current->age;
			std::cout << std::setw(18) << current->transport_mode;
			std::cout << std::setw(12) << current->distance;
			std::cout << std::setw(15) << monthlyEmission;
			std::cout << std::endl;
			totalEmission += monthlyEmission;
			count++;
		}
		current = current->next;
	}
	std::cout << std::string(70, '-') << std::endl;
	if (count == 0) {
		std::cout << "No residents found matching the distance criteria." << std::endl;
	}
	else {
		std::cout << "Found " << count << " resident(s)" << std::endl;
		std::cout << "Total Monthly CO2: " << totalEmission << " kg CO2" << std::endl;
		std::cout << "Average Monthly CO2 per Resident: " << totalEmission / count << " kg CO2" << std::endl;
	}
}