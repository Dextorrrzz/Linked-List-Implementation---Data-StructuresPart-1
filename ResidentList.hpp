#ifndef ResidentList_HPP
#define ResidentList_HPP

#include <iostream>
#include <string>


struct Resident {
    std::string id;
    int age = 0;
    std::string transport_mode;
    int distance = 0;
    float Co2Factor = 0.0f;
    int avgDay = 0;
    std::string category;
    int city = 0; // 1 or 2 or 3 


    Resident* next = nullptr;
};


class ResidentList {
    Resident* head = nullptr;
    Resident* tail = nullptr;

    int sizeOfList = 0;

    std::string listName = "";

private:
    Resident* createNewResident(std::string, int, std::string, int, float, int);

public:
    ResidentList() {};
    ResidentList(std::string);

    ~ResidentList();

    Resident* getHead();
    void setHead(Resident* );
    Resident* getTail();
    std::string getName();

    void addResidentToEnd(std::string, int, std::string, int, float, int);
    void removeResidentfromEnd();
    void displayAll();

    int getSize();
};


#endif