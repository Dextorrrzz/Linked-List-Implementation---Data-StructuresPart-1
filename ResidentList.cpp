#include "ResidentList.hpp"
#include <iomanip>

ResidentList::ResidentList(std::string listName) {
	this->listName = listName;
}
	
ResidentList::~ResidentList() {
	std::cout << listName << " removed from memory." << std::endl;
}

Resident* ResidentList::createNewResident(std::string id, int age, std::string transport_mode,
	int distance, float Co2Factor, int avgDay) {

	Resident* resident = new Resident;

	std::string category = age < 18 ? "Children & Teens" : age < 26 ? "University Students" : age < 46 ? "Early Working Adults" :
		age < 61 ? "Late Working Adults" : "Retires";

	resident->id = id;
	resident->age = age;
	resident->transport_mode = transport_mode;
	resident->distance = distance;
	resident->Co2Factor = Co2Factor;
	resident->avgDay = avgDay;
	resident->category = category;
	resident->next = nullptr;

	return resident;
}

void ResidentList::addResidentToEnd(std::string id, int age, std::string transport_mode,
	int distance, float Co2Factor, int avgDay) {

	Resident* resident = createNewResident(id, age, transport_mode, distance, Co2Factor, avgDay);

	if (head == nullptr) {
		head = tail = resident;
	}
	else {
		tail->next = resident;
		tail = resident;
	}

	sizeOfList += 1;
}

void ResidentList::removeResidentfromEnd() {

	if (head == nullptr) {
		std::cout << "List Empty" << std::endl;
		return;
	}

	Resident* prev = nullptr;
	Resident* current = head;

	while (current->next != nullptr) {
		prev = current;
		current = current->next;
	}

	if (prev == nullptr) {
		head = tail = nullptr;
	}
	else {
		prev->next = nullptr;
		tail = prev;
	}

	delete current;
	sizeOfList -= 1;
}


void ResidentList::displayAll() {

	if (head == nullptr) {
		std::cout << "Empty list" << std::endl;
		return;
	}

	Resident* current = head;


	// Header
	std::cout << std::left
		<< std::setw(8) << "ID"
		<< std::setw(8) << "Age"
		<< std::setw(18) << "Transport"
		<< std::setw(12) << "Distance"
		<< std::setw(15) << "Emission"
		<< std::endl;

	std::cout << std::string(65, '-') << std::endl;

	// Data
	while (current != nullptr) {

		float emission = current->Co2Factor * current->distance * current->avgDay;

		std::cout << std::left
			<< std::setw(8) << current->id
			<< std::setw(8) << current->age
			<< std::setw(18) << current->transport_mode
			<< std::setw(12) << current->distance
			<< std::setw(15) << emission
			<< std::endl;

		current = current->next;
	}

	std::cout << std::string(65, '-') << std::endl;
	std::cout << std::endl;
}

Resident* ResidentList::getHead() {
	return head;
}

void ResidentList::setHead(Resident* newHead) {
	head = newHead;
}

std::string ResidentList::getName() {
	return listName;
}

Resident* ResidentList::getTail() {
	return tail;
}

int ResidentList::getSize() {
	return sizeOfList;
}