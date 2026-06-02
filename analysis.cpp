#include "analysis.hpp"
#include <iomanip>


// initialize stats holder

std::string categories[5] = { "Children & Teens", "University Students",
	"Early Working Adults", "Late Working Adults", "Retires" };

std::string modes[6] = { "Car", "Bus", "Bicycle", "Walking" , "School Bus", "Carpool" };

int residentCountByAge[5] = { 0 }; // store number of residents for each age category

float totalEmission[5] = { 0 }; // store total emission for each age category

int transportCount[5][6] = { 0 }; // store number of tranport for each mode for each age category

float avgEmission[5] = { 0 }; // store average emission for each age category

std::string preferredModes[5]; // store most occurred mode of transport for each age category

float totalEmissionPerMode[5][6] = { 0 }; // store total emission for each mode for each age category

float avgEmissionPerMode[5][6] = { 0 }; // store average emission of each age category for each mode


void analyseAllStats(Resident* head) {

	// this function will calculate and populate the above stats holders

	Resident* current = head;

	while(current != nullptr) {

		int categoryIndex = -1;
		int modeIndex = -1;

		for (int i = 0; i < 5; i++) {
			if (categories[i] == current->category) {
				categoryIndex = i;
				break;
			}
		}

		for (int i = 0; i < 6; i++) {
			if (modes[i] == current->transport_mode) {
				modeIndex = i;
				break;
			}
		}

		if (categoryIndex != -1 && modeIndex != -1) {
			float emission = float(current->Co2Factor * current->distance * current->avgDay);

			residentCountByAge[categoryIndex]++;
			totalEmission[categoryIndex] += emission;
			totalEmissionPerMode[categoryIndex][modeIndex] += emission;
			transportCount[categoryIndex][modeIndex]++;
		}

		current = current->next;
	}

	for (int i = 0; i < 5; i++) {
		int max = 0;
		int maxIndex = -1;
		for (int j = 0; j < 6; j++) {
			if (transportCount[i][j] > max) {
				max = transportCount[i][j];
				maxIndex = j;
			}
		}

		if (max == 0) {
			preferredModes[i] = "No data";
		}
		else {
			preferredModes[i] = modes[maxIndex];
		}
	}
}

void printPreferredModes() {

	std::cout << std::left << std::setw(30) << "Category"
		<< std::setw(15) << "Residents"
		<< std::setw(30) << "Preferred Mode of Transport"
		<< std::endl;

	std::cout << std::string(75, '-') << std::endl;


	for (int i = 0; i < 5; i++) {
		
		std::cout << std::left << std::setw(30) << categories[i]
			<< std::setw(15) << residentCountByAge[i]
			<< std::setw(30) << preferredModes[i]
			<< std::endl;
	}

	std::cout << std::string(75, '-') << std::endl;


	std::cout << std::endl;
}


void printAnalysisByAge() {

	for (int i = 0; i < 5; i++) {
		if (residentCountByAge[i] == 0) continue;

		std::cout << "Category: " << categories[i] << std::endl;

		std::cout << std::string(60, '-') << std::endl;
		
		std::cout << std::left << std::setw(20) << "Mode of Transport"
			<< std::setw(10) << "Count"
			<< std::setw(25) << "Total Emission (kg CO2)"
			<< std::setw(20) << "Average per Resident" << std::endl;

		for (int j = 0; j < 6; j++) {
			float avgEmission;

			if (transportCount[i][j] == 0) {
				avgEmission = 0;
			}
			else {
				avgEmission = float(totalEmissionPerMode[i][j] / transportCount[i][j]);
			}

			std::cout << std::left << std::setw(20) << modes[j]
				<< std::setw(10) << transportCount[i][j]
				<< std::setw(25) << totalEmissionPerMode[i][j]
				<< std::setw(20) << avgEmission << std::endl;
		}

		std::cout << std::string(60, '-') << std::endl;
		std::cout << "Total Emission for Age Group: " << totalEmission[i] << " kg Co2";
		std::cout << std::endl;
		std::cout << std::endl;
		std::cout << std::endl;

	}

}

void printCarbonEmission() {

	std::cout << std::left << std::setw(30) << "Category"
		<< std::setw(10) << "Count"
		<< std::setw(25) << "Total Emission (kg CO2)"
		<< std::endl;

	std::cout << std::string(75, '-') << std::endl;

	for (int i = 0; i < 5; i++) {

		std::cout << std::left << std::setw(30) << categories[i]
			<< std::setw(10) << residentCountByAge[i]
			<< std::setw(25) << totalEmission[i]
			<< std::endl;
	}

	std::cout << std::string(75, '-') << std::endl;
	std::cout << std::endl;
}

void resetStats() {

	// this function is to reset stats everytime the user change to different city dataset

	for (int i = 0; i < 5; i++) {
		residentCountByAge[i] = 0;
		totalEmission[i] = 0;
		preferredModes[i] = "";

		for (int j = 0; j < 6; j++) {
			transportCount[i][j] = 0;
			totalEmissionPerMode[i][j] = 0;
		}
	}
}



