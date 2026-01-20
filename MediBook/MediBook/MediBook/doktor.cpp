#include "doktor.h"
#include <Windows.h> //sleep ve cls için


Doktor::Doktor(databaseManager* _db) {
	db = _db;
	doktorID = -1;
}


//giris Ekraný

bool Doktor::girisYap() {
	string _tc, _sifre;
	system("cls");

	cout << "\n ===============================================" << endl;
	cout << "		DOKTOR GIRISI                  " << endl;
	cout << "==================================================" << endl;
	cout << "TC Kimlik No: "; cin >> _tc;
	cout << "Sifre :"; cin >> _sifre;

	//databaseManager ile kontrol

	if (db->checkDoctorLogin(_tc, _sifre)) {
		tcNo = _tc;
		doktorID = db->getDoctorIDByTC(_tc); //ID'yi hafýzaya al
		cout << "\n[BASARILI] Giris yapildi. Iyi calismalar hocam." << endl;
		Sleep(1000);
		return true;
	}
	else {
		cout << "\n [HATA]Hatali Bilgiler! Sisteme erisim reddedildi." << endl;
		Sleep(1500);
		return false;
	}
}

// Ana Menu (ASCII Sanati ile)
void Doktor::anaMenu() {
    int secim = -1;
    while (secim != 0) {
        system("cls");
        cout << R"(
  ____        _    _              
 |  _ \  ___ | | _| |_ ___  _ __  
 | | | |/ _ \| |/ / __/ _ \| '__| 
 | |_| | (_) |   <| || (_) | |    
 |____/ \___/|_|\_\\__\___/|_|    
                                  )" << endl;
        cout << "Hosgeldiniz (Doktor ID: " << doktorID << ")" << endl;
        cout << "----------------------------------------" << endl;
        cout << "1. Randevulari Gor ve Onayla" << endl;
        cout << "0. Cikis Yap" << endl;
        cout << "----------------------------------------" << endl;
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear(); cin.ignore(10000, '\n');
            continue;
        }

        if (secim == 1) randevulariYonet();
    }
}

// Doktorun randevulari listelemesi ve islem yapmasi
void Doktor::randevulariYonet() {
    system("cls");
    cout << "\n--- RANDEVU LISTESI (BUGUN VE GELECEK) ---" << endl;

    // true parametresi = "Ben doktorum, bana hasta ismini ve saati getir" demek
    db->randevuListele(doktorID, true);

    char secim;
    cout << "\nMuayenesi biten bir randevuyu 'Tamamlandi' isaretlemek ister misiniz? (E/H): ";
    cin >> secim;

    if (secim == 'E' || secim == 'e') {
        int rID;
        cout << "Tamamlanacak Randevu ID: ";
        cin >> rID;

        // Veritabaninda guncelleme yapar
        db->randevuOnayla(rID);

        cout << "\n[BILGI] Randevu tamamlandi olarak isaretlendi." << endl;
        Sleep(1500);
    }
}