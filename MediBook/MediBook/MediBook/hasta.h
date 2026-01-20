#pragma once
#include "databaseManager.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Hasta {
private:
	databaseManager* db;
	int hastaID;
	string ad, soyad, tcNo;


public:
	Hasta(databaseManager* _db); //constructer fonk.

	//iþlevsel fonksiyonlar

	bool girisYap();
	void kayitOl();
	void anaMenu();


private:

	void randevuAl();
	void randevulariListele();

};