#include <iostream>
#include <clocale>
#include <windows.h>
#include "databaseManager.h"
#include "Hasta.h"
#include "Doktor.h"

using namespace std;

// Yükleme animasyonu (Opsiyonel süs)
void loadingAnimation() {
    system("cls");
    system("color 0A");
    cout << "\n\n\n\t\t SISTEM BASLATILIYOR...\n\t\t";
    for (int i = 0; i < 30; i++) { cout << "|"; Sleep(20); }
    system("color 07");
    system("cls");
}

int main() {
    // 1. Ayarlar
    setlocale(LC_ALL, "Turkish");
    SetConsoleTitleA("MediBook - Hastane Yonetim Sistemi v1.0");

    // 2. Veritabanı Nesnesi
    databaseManager db;

    // Açılışta bir kere otomatik test etsin
    if (!db.connect()) {
        cout << "\n[KRITIK] Sunucuya ulasilamadi! Program kapaniyor." << endl;
        system("pause");
        return 0;
    }
    loadingAnimation();

    // 3. Modülleri Hazırla
    Hasta hastaModulu(&db);
    Doktor doktorModulu(&db);

    int anaSecim = -1;

    // --- ANA DÖNGÜ ---
    while (anaSecim != 0) {
        system("cls");
        cout << "==================================================" << endl;
        cout << "        M E D I B O O K   G I R I S               " << endl;
        cout << "==================================================" << endl;
        cout << "Lutfen giris turunu seciniz:" << endl << endl;

        cout << "1. HASTA GIRISI (Randevu Al/Gor)" << endl;
        cout << "2. DOKTOR GIRISI (Randevu Onayla)" << endl;
        cout << "3. [ADMIN] SQL Baglanti Testi" << endl;
        cout << "0. Cikis" << endl;
        cout << "==================================================" << endl;
        cout << "Seciminiz: ";

        if (!(cin >> anaSecim)) {
            cin.clear(); cin.ignore(10000, '\n');
            continue;
        }

        // --- ALGORİTMA BURADA AYRILIYOR ---
        switch (anaSecim) {

            // SENARYO 1: HASTA İSE
        case 1:
        {
            int hastaSecim = -1;
            system("cls");
            cout << "\n--- HASTA ISLEMLERI ---" << endl;
            cout << "1. Giris Yap (Hesabim Var)" << endl;
            cout << "2. Kayit Ol (Yeni Hesap)" << endl;
            cout << "0. Ana Menuye Don" << endl;
            cout << "Secim: ";
            cin >> hastaSecim;

            if (hastaSecim == 1) {
                // Giriş başarılı olursa Hasta Menüsüne atar
                if (hastaModulu.girisYap()) {
                    hastaModulu.anaMenu();
                }
            }
            else if (hastaSecim == 2) {
                // Kayıt olur, sonra tekrar giriş yapması gerekir
                hastaModulu.kayitOl();
            }
            break;
        }

        // SENARYO 2: DOKTOR İSE
        case 2:
            // Doktorlarda kayıt ol yok, direkt giriş var
            if (doktorModulu.girisYap()) {
                doktorModulu.anaMenu();
            }
            break;

            // SENARYO 3: BAĞLANTI TESTİ (İstediğin Özellik)
        case 3:
            system("cls");
            cout << "\n--- BAGLANTI KONTROLU ---" << endl;
            cout << "Sunucuya ping atiliyor..." << endl;
            Sleep(500);

            // DatabaseManager'daki connect fonksiyonunu tekrar çağırıp durumu görüyoruz
            db.disconnect(); // Önce var olanı koparalım ki temiz test olsun
            if (db.connect()) {
                cout << "\n[OK] Baglanti durumu: MUKEMMEL" << endl;
                cout << "SQL Server aktif ve yanit veriyor." << endl;
            }
            else {
                cout << "\n[HATA] Baglanti koptu!" << endl;
            }
            system("pause");
            break;

        case 0:
            cout << "\nCikis yapiliyor..." << endl;
            break;

        default:
            cout << "\nGecersiz secim!" << endl;
            Sleep(1000);
        }
    }

    return 0;
}