#include "ResidentList.hpp"
#include "FileHandling.hpp"
#include <iostream>
#include "analysis.hpp"
#include "Sorting.hpp"
#include <limits>
#include "Searching.hpp"
#include "TimeComplexity.hpp"
void pauseScreen() {
	std::cout << "\nPress Enter to continue...";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::cin.get();
}


ResidentList* cityAList = new ResidentList("City A Dataset");
ResidentList* cityBList = new ResidentList("City B Dataset");
ResidentList* cityCList = new ResidentList("City C Dataset");


void loadAllData() {
	readFromCsv("dataset1-cityA.csv", cityAList);
	readFromCsv("dataset2-cityB.csv", cityBList);
	readFromCsv("dataset3-cityC.csv", cityCList);
}


int main() {

	loadAllData(); // creates 3 linked lists and store data from csv files

	int mainChoice;

	do {
		std::cout << "=====MAIN MENU=====" << std::endl;
		std::cout << "1. Dataset 1 - City A (Metropolitan)" << std::endl;
		std::cout << "2. Dataset 2 - City B (University Town)" << std::endl;
		std::cout << "3. Dataset 3 - City C (Suburban/Rural)" << std::endl;
		std::cout << "4. Combined Dataset (Compare Emissions)" << std::endl;
		std::cout << "0. Exit" << std::endl;
		std::cout << "Please make a choice: " << std::endl;
		std::cin >> mainChoice;

		if (mainChoice == 0) {
			std::cout << "Exiting Program..." << std::endl;
			break;
		}

		if (mainChoice >= 1 && mainChoice <= 3) {
			ResidentList* selectedList = nullptr;
			std::string datasetName;

			switch (mainChoice) {
			case 1:selectedList = cityAList;
				datasetName = "Dataset 1 - City A";
				break;
			case 2:selectedList = cityBList; 
				datasetName = "Dataset 2 - City B";
				break;
			case 3:selectedList = cityCList; 
				datasetName = "Dataset 3 - City C";
				break;
			}

			// after choosing which city, show the dataset analysis menu 

			int subChoice;

			do {
				resetStats();
				analyseAllStats(selectedList->getHead());
				std::cout << "\n========== " << datasetName << " ==========" << std::endl;
				std::cout << "1. Display Data" << std::endl;
				std::cout << "2. Display Transport Modes across age" << std::endl;
				std::cout << "3. Display Carbon Emission across age" << std::endl;
				std::cout << "4. Display Summary" << std::endl;
				std::cout << "5. Sort" << std::endl;
				std::cout << "6. Search" << std::endl;
				std::cout << "0. Back to Main Menu" << std::endl;
				std::cout << "Make your choice: " << std::endl;
				std::cin >> subChoice;

				switch (subChoice) {
				case 1:
					selectedList->displayAll();
					pauseScreen();
					break;
				case 2:
					printPreferredModes();
					pauseScreen();
					break;
				case 3:
					printCarbonEmission();
					pauseScreen();
					break;
				case 4:
					printAnalysisByAge();
					pauseScreen();
					break;
				case 5: {
					int sortChoice;
					std::cout << "\n--- TYPE OF SORT --\n";
					std::cout << "1.Bubble sort\n";
					std::cout << "2.Merge sort\n";
					std::cout << "Enter choice: " << std::endl;
					std::cin >> sortChoice;

					int dataSize = selectedList->getSize();

					TimeComplexity timer; // creates a time to hold start and end timer

					if (sortChoice == 1) {
						// ----------------------------------bubble sort-------------------------------

						int sortsubChoice;
						std::cout << "\n--- SORT OPTIONS ---\n";
						std::cout << "1. Sort by Age\n";
						std::cout << "2. Sort by Daily Distance\n";
						std::cout << "3. Sort by Emission\n";
						std::cout << "Enter choice: " << std::endl;
						std::cin >> sortsubChoice;
						if (sortsubChoice == 1) {
							// sorting
							timer.startTimer("Bubble Sort", "Sort by Age", dataSize);
							Resident* newHead = sortByAge(selectedList->getHead());
							timer.stopTimer();

							// displaying to console
							std::cout << "Sorted by Age!" << std::endl;
							selectedList->setHead(newHead);
							selectedList->displayAll();
							timer.displayComplexity(timer.getDurationInMicroseconds());
							timer.displayMemory(dataSize);
							pauseScreen();
						}
						else if (sortsubChoice == 2) {
							timer.startTimer("Bubble Sort", "Sort by Daily Distance ", dataSize);
							Resident* newHead = sortByDailyDistance(selectedList->getHead());
							timer.stopTimer();

							std::cout << "Sorted by Daily Distance!" << std::endl;

							selectedList->setHead(newHead);
							selectedList->displayAll();
							timer.displayComplexity(timer.getDurationInMicroseconds());
							timer.displayMemory(dataSize);

							pauseScreen();

						}
						else if (sortsubChoice == 3) {
							timer.startTimer("Bubble Sort", "Sort by Emission", dataSize);
							Resident* newHead = sortByEmission(selectedList->getHead());
							timer.stopTimer();

							std::cout << "Sorted by Emission!" << std::endl;
							selectedList->setHead(newHead);
							selectedList->displayAll();
							timer.displayComplexity(timer.getDurationInMicroseconds());
							timer.displayMemory(dataSize);

							pauseScreen();
						}
						else {
							std::cout << "Invalid choice! Please Try Again!" << std::endl;
						}

					}
					else if (sortChoice == 2) {

						// ------------------------------------------- merge sort ---------------------------------
						int sortsubChoicee;
						std::cout << "\n--- SORT OPTIONS ---\n";
						std::cout << "1. Sort by Age\n";
						std::cout << "2. Sort by Daily Distance\n";
						std::cout << "3. Sort by Emission\n";
						std::cout << "Enter choice: " << std::endl;
						std::cin >> sortsubChoicee;
						if (sortsubChoicee == 1) {
							timer.startTimer("Merge sort", "Sort by  Age", dataSize);
							Resident* newHead = mergeSort(selectedList->getHead(), "age");
							timer.stopTimer();
							std::cout << "Sorted by Age!" << std::endl;
							selectedList->setHead(newHead);
							selectedList->displayAll();
							timer.displayComplexity(timer.getDurationInMicroseconds());
							timer.displayMemory(dataSize);

							pauseScreen();
						}
						else if (sortsubChoicee == 2) {
							timer.startTimer("Merge sort", "Sort by Daily Distance", dataSize);
							Resident* newHead = mergeSort(selectedList->getHead(), "distance");
							timer.stopTimer();
							std::cout << "Sorted by Daily Distance!" << std::endl;
							selectedList->setHead(newHead);
							selectedList->displayAll();
							timer.displayComplexity(timer.getDurationInMicroseconds());
							timer.displayMemory(dataSize);

							pauseScreen();
						}
						else if (sortsubChoicee == 3) {
							timer.startTimer("Merge sort", "Sort by Emission", dataSize);
							Resident* newHead = mergeSort(selectedList->getHead(), "emission");
							timer.stopTimer();
							std::cout << "Sorted by Emission!" << std::endl;
							selectedList->setHead(newHead);
							selectedList->displayAll();
							timer.displayComplexity(timer.getDurationInMicroseconds());
							timer.displayMemory(dataSize);

							pauseScreen();
						}
						else {
							std::cout << "Invalid choice! Please Try Again!" << std::endl;
						}
					}
					else {
						std::cout << "Invalid choice! Please Try Again!" << std::endl;
					}
					break;
					}
				case 6: {
					int searchChoice;
					TimeComplexity timer;
					int dataSize = selectedList->getSize();

					// ------------------- Search Menu ----------------------------------

					std::cout << "1. Search by Age Group\n";
					std::cout << "2. Search by Mode of Transport\n";
					std::cout << "3. Search by Daily Distance Threshold\n";
					std::cout << "Enter Choice: " << std::endl;
					std::cin >> searchChoice;

					if (searchChoice == 1) {
						int minAge, maxAge;
						std::cout << "Enter Minimum Age: " << std::endl;
						std::cin >> minAge;
						std::cout << "Enter Maximum Age: " << std::endl;
						std::cin >> maxAge;

						// sorting first so that output is sorted and good for visualization
						Resident* newHead = mergeSort(selectedList->getHead(), "age");
						selectedList->setHead(newHead);

						timer.startTimer("Linear search", " Search by Age Group", dataSize);
						searchByAgeGroup(selectedList, minAge, maxAge);
						timer.stopTimer();

						timer.displayComplexity(timer.getDurationInMicroseconds());
						timer.displayMemory(dataSize);

						break;
					}

					else if (searchChoice == 2) {
						std::string mode;
						std::cout << "Enter Mode of Transport (Car, Bus, Train, Bicycle, Walking, Other): " << std::endl;
						std::cin >> mode;
						timer.startTimer("Linear search", "Search by Mode of Transport", dataSize);
						searchByTransportMode(selectedList, mode);
						timer.stopTimer();
						timer.displayComplexity(timer.getDurationInMicroseconds());
						timer.displayMemory(dataSize);

						break;
					}

					else if (searchChoice == 3) {
						int threshold;
						std::string condition;
						std::cout << "Enter Distance Threshold (km): " << std::endl;
						std::cin >> threshold;
						std::cout << "Enter Greater than or Less than Threshold (Enter 'greater' or 'less'): " << std::endl;
						std::cin >> condition;
						timer.startTimer("Linear search", "Search by Daily Distance Threshold", dataSize);
						searchByDailyDistanceThreshold(selectedList, threshold, condition == "greater");
						timer.stopTimer();
						timer.displayComplexity(timer.getDurationInMicroseconds());
						timer.displayMemory(dataSize);

						break;
					}

					else {
						std::cout << "Invalid choice! Please Try Again!" << std::endl;
						break;
					}
				}
				case 0: {
					std::cout << "Returning to Main Menu..." << std::endl;
					break;
				}
				default:
					std::cout << "Invalid choice! Please Try Again!" << std::endl;
				}
			} while (subChoice != 0);
		}
		else if (mainChoice == 4) {
			// creates a new list and store all data from 3 cities

			ResidentList* allResidents = new ResidentList("Combined dataset");
			readFromCsv("dataset1-cityA.csv", allResidents);
			readFromCsv("dataset2-cityB.csv", allResidents);
			readFromCsv("dataset3-cityC.csv", allResidents);

			resetStats();
			analyseAllStats(allResidents->getHead());

			std::cout << "\n========== COMBINED DATASET COMPARISON ==========\n";
			
			printAnalysisByAge();
			pauseScreen();
		}
		else {
			std::cout << "Invalid choice! Please Try Again!" << std::endl;
		}

	} while (mainChoice != 0);


	return 0;
}