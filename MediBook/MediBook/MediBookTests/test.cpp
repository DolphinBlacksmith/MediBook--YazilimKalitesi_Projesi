#include "pch.h" // BU SATIR EN TEPEDE KALSIN
#include "gtest/gtest.h"

// Senin projendeki dosyalara erismek icin:
// (Dosya yollari proje yapina gore degisebilir, hata verirse ../MediBook/ kismini kontrol et)
#include "../MediBook/Randevu.h"
#include "../MediBook/Randevu.cpp"
#include "../MediBook/databaseManager.h"
// Linker hatasi almamak icin cpp dosyasini da include ediyoruz (Pratik cozum):
#include "../MediBook/databaseManager.cpp" 

// --- TEST 1: Randevu Sinifi Testi ---
TEST(RandevuTest, VarsayilanDegerler) {
    Randevu r;
    EXPECT_EQ(r.id, 0);
    EXPECT_EQ(r.durum, "BELIRSIZ");
}

TEST(RandevuTest, ParametreliKurucu) {
    Randevu r(10, 20, "2025-10-10 09:00", "Bekliyor");
    EXPECT_EQ(r.hastaID, 10);
    EXPECT_EQ(r.doktorID, 20);
    EXPECT_EQ(r.tarihSaat, "2025-10-10 09:00");
}

// --- TEST 2: Veritabani Baglantisi ---
TEST(DatabaseTest, BaglantiAciliyorMu) {
    databaseManager db;
    // Baglanmayi dene
    bool sonuc = db.connect();

    // Eger baglanti basariliysa true donmeli
    EXPECT_TRUE(sonuc) << "Veritabani baglantisi kurulamadi!";
}

// --- TEST 3: Login Testi ---
TEST(LoginTest, DoktorGirisKontrolu) {
    databaseManager db;
    db.connect();

    // Dogru TC ve Sifre (Veritabaninda ekli oldugunu bildigimiz)
    bool dogru = db.checkDoctorLogin("11111111111", "1234");

    // Yanlis Sifre
    bool yanlis = db.checkDoctorLogin("11111111111", "9999");

    EXPECT_TRUE(dogru) << "Dogru bilgilerle giris yapilamadi!";
    EXPECT_FALSE(yanlis) << "Yanlis sifreyle giris yapildi!";
}