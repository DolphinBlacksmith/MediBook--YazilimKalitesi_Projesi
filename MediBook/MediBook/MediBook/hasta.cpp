#include "Hasta.h"
#include <windows.h> // Sleep ve cls icin
#include <iomanip>   // Duzenli cikti icin

Hasta::Hasta(databaseManager* _db) {
    db = _db;
    hastaID = -1;
}

// Giris Ekrani
bool Hasta::girisYap() {
    string _tc, _sifre;
    system("cls");
    cout << "\n========================================" << endl;
    cout << "     HASTA GIRISI                 " << endl;
    cout << "========================================" << endl;
    cout << "TC Kimlik No: "; cin >> _tc;
    cout << "Sifre       : "; cin >> _sifre;

    if (db->checkPatientLogin(_tc, _sifre)) {
        tcNo = _tc;
        hastaID = db->getPatientIDByTC(_tc); // ID'yi hafizaya al
        cout << "\n[BASARILI] Giris yapildi. Hosgeldiniz!" << endl;
        Sleep(1000);
        return true;
    }
    else {
        cout << "\n[HATA] Hatali TC veya Sifre!" << endl;
        Sleep(1500);
        return false;
    }
}

// Kayit Ekrani
void Hasta::kayitOl() {
    string _ad, _soyad, _tc, _sifre;
    system("cls");
    cout << "\n========================================" << endl;
    cout << "           YENI HASTA KAYDI             " << endl;
    cout << "========================================" << endl;
    cout << "Ad      : "; cin >> _ad;
    cout << "Soyad   : "; cin >> _soyad;
    cout << "TC No   : "; cin >> _tc;
    cout << "Sifre   : "; cin >> _sifre;

    db->hastaEkle(_ad, _soyad, _tc, _sifre);
    cout << "\n[BILGI] Kayit basarili! Lutfen giris yapiniz." << endl;
    Sleep(1500);
}

// Ana Menu
void Hasta::anaMenu() {
    int secim = -1;
    while (secim != 0) {
        system("cls");
        cout << R"(
  _   _           _         
 | | | | __ _ ___| |_ __ _  
 | |_| |/ _` / __| __/ _` | 
 |  _  | (_| \__ \ || (_| | 
 |_| |_|\__,_|___/\__\__,_| 
                            )" << endl;
        cout << "Hosgeldiniz (Hasta ID: " << hastaID << ")" << endl;
        cout << "----------------------------------------" << endl;
        cout << "1. Yeni Randevu Al" << endl;
        cout << "2. Randevularimi Gor / Iptal Et" << endl;
        cout << "0. Cikis Yap" << endl;
        cout << "----------------------------------------" << endl;
        cout << "Seciminiz: ";

        if (!(cin >> secim)) {
            cin.clear(); cin.ignore(10000, '\n');
            continue;
        }

        if (secim == 1) randevuAl();
        else if (secim == 2) randevulariListele(); // ÝÞTE HATA BURADAYDI, BUNUN KODU EKSÝKTÝ
    }
}

// DOKTOR ID VE SAAT SECMELI RANDEVU SISTEMI
void Hasta::randevuAl() {
    string tarihGun;
    int doktorID;

    system("cls");
    cout << "\n--- RANDEVU ALMA SISTEMI ---" << endl;

    // 1. Doktorlari Listele ve ID Iste
    db->listDoctors();

    cout << "\nRandevu almak istediginiz Doktorun ID'sini girin: ";
    cin >> doktorID;

    // 2. Tarih Girisi
    cout << "Tarih (YYYY-AA-GG formatinda, orn: 2025-10-20): ";
    cin >> tarihGun;

    system("cls");
    cout << "--- " << tarihGun << " Icin Musait Saatler ---" << endl;
    cout << "Secilen Doktor ID: " << doktorID << endl;
    cout << "---------------------------------------" << endl;

    // Sabit Saat Dilimleri
    string saatDilimleri[] = {
        "09:00-10:00",
        "10:00-11:00",
        "11:00-12:00",
        "13:00-14:00",
        "14:00-15:00",
        "15:00-16:00",
        "16:00-17:00"
    };

    // Saatleri Listele
    bool musaitlikVar = false;
    for (int i = 0; i < 7; i++) {
        string tamTarih = tarihGun + " " + saatDilimleri[i];

        bool musait = db->isSlotAvailable(doktorID, tamTarih);

        cout << (i + 1) << ". " << saatDilimleri[i] << " -> ";
        if (musait) {
            cout << "[MUSAYIT]" << endl;
            musaitlikVar = true;
        }
        else {
            cout << "[DOLU]" << endl;
        }
    }

    if (!musaitlikVar) {
        cout << "\n[UZGUNUZ] Bu tarihte doktorumuzun tum saatleri dolu." << endl;
        system("pause");
        return;
    }

    // 3. Secim Yaptir
    int secim;
    cout << "\nLutfen bir saat numarasi secin (1-7): ";
    cin >> secim;

    int index = secim - 1;
    if (index >= 0 && index < 7) {
        string secilenSaat = saatDilimleri[index];
        string tamRandevuStringi = tarihGun + " " + secilenSaat;

        if (db->isSlotAvailable(doktorID, tamRandevuStringi)) {
            // DOKTOR ID ile kayýt yapýyoruz
            db->randevuOlustur(hastaID, doktorID, tamRandevuStringi);

            cout << "\n[BASARILI] Randevunuz " << tamRandevuStringi << " icin olusturuldu!" << endl;
        }
        else {
            cout << "\n[HATA] Bu saat dilimi maalesef dolu!" << endl;
        }
    }
    else {
        cout << "\n[HATA] Gecersiz secim!" << endl;
    }

    cout << "\nDevam etmek icin Enter'a basin...";
    cin.ignore(); getchar();
}

// EKSÝK OLAN VE HATAYA SEBEP OLAN FONKSÝYON BU:
void Hasta::randevulariListele() {
    system("cls");
    cout << "\n--- MEVCUT RANDEVULARIM ---" << endl;

    // false = doktor degil, hasta bakiyor demek
    db->randevuListele(hastaID, false);

    char secim;
    cout << "\nRandevu iptal etmek ister misiniz? (E/H): ";
    cin >> secim;

    if (secim == 'E' || secim == 'e') {
        int rID;
        cout << "Iptal edilecek Randevu ID: ";
        cin >> rID;
        db->randevuIptal(rID);
        cout << "\nRandevu iptal edildi." << endl;
        Sleep(1500);
    }
}