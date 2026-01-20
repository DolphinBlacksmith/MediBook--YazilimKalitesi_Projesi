#pragma once
#ifndef DOKTOR_H
#define DOKTOR_H

#include "databaseManager.h"
#include <string>
#include <iostream>


using namespace std;


class Doktor {
private: 
	databaseManager* db;
	int doktorID;
	string tcNo;

public: 
	Doktor(databaseManager* _db);

	bool girisYap();
	void anaMenu();
private:
	void randevulariYonet();
};
#endif