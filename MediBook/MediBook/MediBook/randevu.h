#pragma once
#ifndef RANDEVU_H
#define RANDEVU_H
#include <iostream>
#include <string>

using namespace std;


class Randevu {
public:
	int id;
	int hastaID;
	int doktorID;
	string tarihSaat;
	string durum;


	Randevu();
	Randevu(int _hastaID, int _doktorID, string _tarhiSaat, string _durum);


	void bilgileriYazdir();
};




#endif