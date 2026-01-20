#pragma once
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <windows.h> // Visual Studio icin bu gereklidir
#include <sql.h>
#include <sqlext.h>
#include <string>
#include <iostream>
#include <clocale> 

using namespace std;

class databaseManager {
private:
    SQLHENV hEnv;
    SQLHDBC hDbc;

    // Baðlantý Bilgileri
    // NOT: Server adini kendi PC adina gore duzenle: "LOCALHOST\\SQLEXPRESS" veya sadece "LOCALHOST"
    const string Server = "DOLPHINBLACKSMT\\SQLEXPRESS";
    const string Database = "RandevuDB";
    const string User = "sa";
    const string Password = "A1b2c3d4!";

    void showSqlError(SQLSMALLINT handleType, SQLHANDLE handle);

public:
    databaseManager();
    ~databaseManager();

    bool connect();
    void disconnect();

    void executeQuery(const string& sql);
    void selectQuery(const string& _sql);

    void hastaEkle(const string& _ad, const string& _soyad, const string& _tcNo, const string& _sifre);

    bool checkPatientLogin(const string& tcNo, const string& sifre);
    bool checkDoctorLogin(const string& tcNo, const string& sifre);
    int getPatientIDByTC(const string& tcNo);
    int getDoctorIDByTC(const string& tcNo);

    void randevuOlustur(int hastaID, int doctorID, const string& tarih);
    void randevuListele(int userID, bool isDoctor);
    void randevuIptal(int randevuID);
    void randevuOnayla(int randevuID);

    bool isSlotAvailable(int doctorID, const string& tarihSaat);
    // Doktor listesini ekrana basan fonksiyon
    void listDoctors();
};

#endif