#include "Sorting.hpp"


// ------------------- bubble sort-----------------------------------------------------

Resident* sortByAge(Resident* head) {
	if (head == nullptr) {
		std::cout << "Empty List!" << std::endl;
		return nullptr;
	}

	bool swapped; // if swapping doesnt happen, this can help us exit function early

	Resident* current;
	Resident* prev = nullptr;
	Resident* lastsorted = nullptr;

	do {
		swapped = false;
		current = head;
		prev = nullptr;

		while (current->next != lastsorted) {
			if (current->age > current->next->age) {
				Resident* nextNode = current->next;

				if (prev == nullptr) {
					head = nextNode;
				}
				else {
					prev->next = nextNode;
				}

				current->next = nextNode->next;
				nextNode->next = current;

				prev = nextNode;
				swapped = true;
			}
			else {
				prev = current;
				current = current->next;
			}
		}

		lastsorted = current;
	} while (swapped);

	return head;
}

Resident* sortByDailyDistance(Resident* head) {
	if (head == nullptr) {
		std::cout << "Empty List!" << std::endl;
		return nullptr;
	}

	bool swapped;
	Resident* current;
	Resident* prev = nullptr;
	Resident* lastsorted = nullptr;

	do {
		swapped = false;
		current = head;
		prev = nullptr;

		while (current->next != lastsorted) {
			if (current->distance > current->next->distance) {
				Resident* nextNode = current->next;

				if (prev == nullptr) {
					head = nextNode;
				}
				else {
					prev->next = nextNode;
				}

				current->next = nextNode->next;
				nextNode->next = current;

				prev = nextNode;
				swapped = true;
			}
			else {
				prev = current;
				current = current->next;
			}
		}

		lastsorted = current;
	} while (swapped);

	return head;
}

Resident* sortByEmission(Resident* head) {
	if (head == nullptr) {
		std::cout << "Empty List!" << std::endl;
		return nullptr;
	}

	bool swapped;
	Resident* current;
	Resident* prev = nullptr;
	Resident* lastsorted = nullptr;
	do {
		swapped = false;
		current = head;
		prev = nullptr;
		while (current->next != lastsorted) {
			float currentEmission = float(current->Co2Factor * current->distance * current->avgDay);
			float nextEmission = float(current->next->Co2Factor * current->next->distance * current->next->avgDay);
			if (currentEmission > nextEmission) {
				Resident* nextNode = current->next;
				if (prev == nullptr) {
					head = nextNode;
				}
				else {
					prev->next = nextNode;
				}
				current->next = nextNode->next;
				nextNode->next = current;
				prev = nextNode;
				swapped = true;
			}
			else {
				prev = current;
				current = current->next;
			}
		}

		lastsorted = current;
	} while (swapped);

	return head;
}


// ------------------------------------- merge sort ----------------------------------------------

Resident* getMid(Resident* head) {
	// when fast or fast->next goes out of bounds, 
	// the slow pointer will be pointing to middle node

	Resident* slow = head;
	Resident* fast = head->next;

	while (fast && fast->next) {
		slow = slow->next;
		fast = fast->next->next;
	}

	return slow;
}

Resident* mergeByAge(Resident* left, Resident* right) {

	// merging two sorted linked lists

	Resident dummy;
	Resident* tail = &dummy;

	while (left && right) {
		if (left->age > right->age) {
			tail->next = right;
			right = right->next; // since current right node is sorted, move the right pointer
		}
		else {
			tail->next = left;
			left = left->next; // since current left node is sorted, move the left pointer
		}

		tail = tail->next; 
	}

	if (left) {
		tail->next = left; // if left nodes are still present, attach to the tail
	}

	if (right) {
		tail->next = right; // if right nodes are still present, attach to the tail
	}

	return dummy.next;
}

Resident* mergeByDistance(Resident* left, Resident* right) {

	Resident dummy;
	Resident* tail = &dummy;

	while (left && right) {
		if (left->distance > right->distance) {
			tail->next = right;
			right = right->next;
		}
		else {
			tail->next = left;
			left = left->next;
		}
		tail = tail->next;
	}

	if (left) {
		tail->next = left;
	}

	if (right) {
		tail->next = right;
	}

	return dummy.next;
}

Resident* mergeByEmission(Resident* left, Resident* right) {

	Resident dummy;
	Resident* tail = &dummy;

	while (left && right) {
		float leftEmission = float(left->Co2Factor * left->distance * left->avgDay);
		float rightEmission = float(right->Co2Factor * right->distance * right->avgDay);


		if (leftEmission > rightEmission) {
			tail->next = right;
			right = right->next;
		}
		else {
			tail->next = left;
			left = left->next;
		}
		tail = tail->next;
	}

	if (left) {
		tail->next = left;
	}

	if (right) {
		tail->next = right;
	}

	return dummy.next;
}

Resident* mergeSort(Resident* head, std::string sortBy) {

	if (!head || !head->next) {
		return head;
	}

	Resident* left = head;
	Resident* right = getMid(head); // finding mid node to split
	Resident* temp = right->next; // temp holder for right->next nodes;

	right->next = nullptr; // this splits the list and attach nullptr to end of left list

	right = temp; // reassinging right 

	left = mergeSort(left, sortBy); // recursive call to split 
	right = mergeSort(right, sortBy);

	if (sortBy == "age") {
		return mergeByAge(left, right);
	}

	if (sortBy == "distance") {
		return mergeByDistance(left, right);
	}

	if (sortBy == "emission") {
		return mergeByEmission(left, right);
	}
}