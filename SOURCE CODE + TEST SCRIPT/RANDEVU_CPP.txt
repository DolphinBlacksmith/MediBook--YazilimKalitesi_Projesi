#include "randevu.h"


using namespace std;

Randevu::Randevu() {
	id = 0;
	hastaID = 0;
	doktorID = 0;
	tarihSaat = " ";
	durum = "BELIRSIZ";
};


Randevu::Randevu(int _hastaID, int _doktorID, string _tarihSaat, string _durum) {

	hastaID = _hastaID;
	doktorID = _doktorID;
	tarihSaat = _tarihSaat;
	durum = _durum;
};

void Randevu::bilgileriYazdir() {
	cout << "ID: " << id;
	cout << "|Tarih-Saat:  " << tarihSaat;
	cout << "|Durum: " << durum;
}
