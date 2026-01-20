#include "databaseManager.h"
#include <iostream>
#include <clocale>
#include <string>

// Iostream nesnelerini dogrudan kullanmak icin
using namespace std;

// *******************************************************************
// TEMEL YAPILANDIRMA VE HATA YÖNETÝMÝ
// *******************************************************************

// Hata bilgisini konsola yazdirir
void databaseManager::showSqlError(SQLSMALLINT _handleType, SQLHANDLE _handle) {
    SQLCHAR sqlState[6], message[SQL_MAX_MESSAGE_LENGTH];
    SQLINTEGER nativeError;
    SQLSMALLINT length;

    // Visual Studio'da SQLGetDiagRec sorunsuz çalýþýr
    SQLGetDiagRec(_handleType, _handle, 1, sqlState, &nativeError, message, sizeof(message), &length);

    // Hata mesajýný konsola yazdýr
    cerr << "SQL HATA [" << sqlState << "]: " << message << endl;
}

// Yapýcý (Constructor)
databaseManager::databaseManager() {
    hEnv = SQL_NULL_HENV;
    hDbc = SQL_NULL_HDBC;
    setlocale(LC_ALL, "Turkish"); // Turkce karakter destegi
}

// Yýkýcý (Destructor)
databaseManager::~databaseManager() {
    disconnect();
}

// Veritabanýna baðlanýr
bool databaseManager::connect() {
    // 1. Ortam (Environment) Hazirligi
    if (SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv) != SQL_SUCCESS) {
        cerr << "Hata: Ortam taniticisi olusturulamadi." << endl;
        return false;
    }

    // ODBC Versiyonunu ayarla
    SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);

    // 2. Baglanti (Connection) Hazirligi
    if (SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc) != SQL_SUCCESS) {
        cerr << "Hata: Baglanti taniticisi olusturulamadi." << endl;
        return false;
    }

    // 3. Baglanti Dizesi (Visual Studio/Windows icin)
    string connStr = "DRIVER={SQL Server};SERVER=" + Server +
        ";DATABASE=" + Database + ";UID=" + User + ";PWD=" + Password +
        ";TrustServerCertificate=yes;";

    SQLCHAR outConnectionString[1024];
    SQLSMALLINT outLength;

    // 4. Baglanma Denemesi
    SQLRETURN ret = SQLDriverConnect(
        hDbc,
        NULL,
        (SQLCHAR*)connStr.c_str(),
        (SQLSMALLINT)connStr.length(),
        outConnectionString,
        sizeof(outConnectionString),
        &outLength,
        SQL_DRIVER_COMPLETE
    );

    if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
        cout << "------------------------------------------" << endl;
        cout << "BASARILI: Veritabanina baglandi!" << endl;
        cout << "------------------------------------------" << endl;
        return true;
    }
    else {
        cerr << "HATA: SQLDriverConnect basarisiz oldu." << endl;
        showSqlError(SQL_HANDLE_DBC, hDbc);
        return false;
    }
}

// Veritabanýndan baðlantýyý keser (Bu fonksiyon daha önce eksikti)
void databaseManager::disconnect() {
    if (hDbc != SQL_NULL_HDBC) {
        SQLDisconnect(hDbc);
        SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        hDbc = SQL_NULL_HDBC;
    }

    if (hEnv != SQL_NULL_HENV) {
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        hEnv = SQL_NULL_HENV;
    }
}

// *******************************************************************
// SORGULAMA VE VERÝ EKLEME (DML & DDL)
// *******************************************************************

// SELECT dýþýndaki sorgularý çalýþtýrýr (INSERT, UPDATE, DELETE)
void databaseManager::executeQuery(const string& sql) {
    SQLHSTMT stmtHandle = SQL_NULL_HSTMT;

    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmtHandle);

    SQLRETURN ret = SQLExecDirect(stmtHandle, (SQLCHAR*)sql.c_str(), SQL_NTS);

    if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
        cerr << "HATA: Islem basarisiz oldu." << endl;
        showSqlError(SQL_HANDLE_STMT, stmtHandle);
    }
    else {
        cout << "Islem basariyla tamamlandi." << endl;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmtHandle);
}

// Yeni hasta kaydý ekler (INSERT)
void databaseManager::hastaEkle(const string& _ad, const string& _soyad, const string& _tcNo, const string& _sifre) {
    string insertSql = "INSERT INTO HASTALAR (Ad, Soyad, TC_Kimlik_No, Sifre) VALUES (N'" +
        _ad + "', N'" + _soyad + "', '" + _tcNo + "', '" + _sifre + "');";

    executeQuery(insertSql);
}

// Veritabanýndan veri çeker ve konsola yazdýrýr (SELECT)
void databaseManager::selectQuery(const string& _sql) {
    SQLHSTMT stmtHandle = SQL_NULL_HSTMT;

    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmtHandle);

    SQLRETURN ret = SQLExecDirect(stmtHandle, (SQLCHAR*)_sql.c_str(), SQL_NTS);

    if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
        SQLSMALLINT columnCount;
        SQLNumResultCols(stmtHandle, &columnCount);

        cout << "\n--- Sorgu Sonuclari ---" << endl;

        // Veri Çekme Döngüsü
        while (SQLFetch(stmtHandle) == SQL_SUCCESS) {
            for (int i = 1; i <= columnCount; i++) {
                SQLCHAR cellData[512];
                SQLLEN indicator;

                SQLGetData(stmtHandle, i, SQL_C_CHAR, cellData, sizeof(cellData), &indicator);

                if (indicator == SQL_NULL_DATA) {
                    cout << "NULL\t";
                }
                else {
                    cout << cellData << "\t";
                }
            }
            cout << endl;
        }
        cout << "-----------------------" << endl;
    }
    else {
        cerr << "HATA: Veri cekilemedi!" << endl;
        showSqlError(SQL_HANDLE_STMT, stmtHandle);
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmtHandle);
}

// *******************************************************************
// ÝÞ MANTÝÐI VE ROL TABANLI FONKSÝYONLAR (GÝRÝÞ KONTROLÜ)
// *******************************************************************

// TC ve þifreye göre kullanýcýnýn varlýðýný kontrol eder (Hasta)
bool databaseManager::checkPatientLogin(const string& tcNo, const string& sifre) {
    SQLHSTMT stmtHandle = SQL_NULL_HSTMT;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmtHandle);

    string sql = "SELECT HastaID FROM HASTALAR WHERE TC_Kimlik_No = '" + tcNo + "' AND Sifre = '" + sifre + "'";

    SQLRETURN ret = SQLExecDirect(stmtHandle, (SQLCHAR*)sql.c_str(), SQL_NTS);
    bool success = false;

    if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
        // Eðer bir satýr çekilebilirse, kullanýcý var demektir
        if (SQLFetch(stmtHandle) == SQL_SUCCESS) {
            success = true;
        }
    }
    SQLFreeHandle(SQL_HANDLE_STMT, stmtHandle);
    return success;
}

// TC ve þifreye göre kullanýcýnýn varlýðýný kontrol eder (Doktor)
bool databaseManager::checkDoctorLogin(const string& tcNo, const string& sifre) {
    SQLHSTMT stmtHandle = SQL_NULL_HSTMT;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmtHandle);

    string sql = "SELECT DoctorID FROM DOCTORLAR WHERE TC_Kimlik_No = '" + tcNo + "' AND Sifre = '" + sifre + "'";

    SQLRETURN ret = SQLExecDirect(stmtHandle, (SQLCHAR*)sql.c_str(), SQL_NTS);
    bool success = false;

    if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
        if (SQLFetch(stmtHandle) == SQL_SUCCESS) {
            success = true;
        }
    }
    SQLFreeHandle(SQL_HANDLE_STMT, stmtHandle);
    return success;
}

// TC'ye göre HastaID'yi çeker
int databaseManager::getPatientIDByTC(const string& tcNo) {
    SQLHSTMT stmtHandle = SQL_NULL_HSTMT;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmtHandle);

    string sql = "SELECT HastaID FROM HASTALAR WHERE TC_Kimlik_No = '" + tcNo + "'";
    SQLRETURN ret = SQLExecDirect(stmtHandle, (SQLCHAR*)sql.c_str(), SQL_NTS);

    int id = -1;
    long tempId = 0; // SQL_C_LONG icin gecici degisken

    if (ret == SQL_SUCCESS && SQLFetch(stmtHandle) == SQL_SUCCESS) {
        SQLGetData(stmtHandle, 1, SQL_C_LONG, &tempId, sizeof(tempId), NULL);
        id = (int)tempId;
    }
    SQLFreeHandle(SQL_HANDLE_STMT, stmtHandle);
    return id;
}

// TC'ye göre DoctorID'yi çeker
int databaseManager::getDoctorIDByTC(const string& tcNo) {
    SQLHSTMT stmtHandle = SQL_NULL_HSTMT;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmtHandle);

    string sql = "SELECT DoctorID FROM DOCTORLAR WHERE TC_Kimlik_No = '" + tcNo + "'";
    SQLRETURN ret = SQLExecDirect(stmtHandle, (SQLCHAR*)sql.c_str(), SQL_NTS);

    int id = -1;
    long tempId = 0;

    if (ret == SQL_SUCCESS && SQLFetch(stmtHandle) == SQL_SUCCESS) {
        SQLGetData(stmtHandle, 1, SQL_C_LONG, &tempId, sizeof(tempId), NULL);
        id = (int)tempId;
    }
    SQLFreeHandle(SQL_HANDLE_STMT, stmtHandle);
    return id;
}


// *******************************************************************
// RANDEVU YÖNETÝMÝ FONKSÝYONLARI
// *******************************************************************

// Yeni randevu oluþturur
// ARTIK TC YOK, DIREKT ID ILE CALISIYOR
void databaseManager::randevuOlustur(int hastaID, int doctorID, const string& tarih) {
    // ID zaten elimizde oldugu icin tekrar sorgulamaya gerek yok!

    string insertSql = "INSERT INTO RANDEVULAR (HastaID, DoctorID, RandevuTarihSaat, Durum) VALUES (" +
        to_string(hastaID) + ", " +
        to_string(doctorID) + ", '" + // Artik direkt int doctorID kullaniyoruz
        tarih + "', N'Bekliyor')";

    executeQuery(insertSql);
}

// Randevularý listeler (Hasta veya Doktor için)
void databaseManager::randevuListele(int userID, bool isDoctor) {
    string sql;

    if (isDoctor) {
        // Doktor, tüm randevularýný listeler
        sql = "SELECT R.RandevuID, H.Ad, H.Soyad, R.RandevuTarihSaat, R.Durum "
            "FROM RANDEVULAR R JOIN HASTALAR H ON R.HastaID = H.HastaID "
            "WHERE R.DoctorID = " + to_string(userID) + " ORDER BY R.RandevuTarihSaat";
    }
    else {
        // Hasta, sadece kendi randevularýný listeler
        sql = "SELECT R.RandevuID, D.Ad, D.Soyad, R.RandevuTarihSaat, R.Durum "
            "FROM RANDEVULAR R JOIN DOCTORLAR D ON R.DoctorID = D.DoctorID "
            "WHERE R.HastaID = " + to_string(userID) + " ORDER BY R.RandevuTarihSaat";
    }

    // Select sorgusunu çalýþtýrýr
    selectQuery(sql);
}

// Randevuyu iptal eder (Hasta)
void databaseManager::randevuIptal(int randevuID) {
    string updateSql = "UPDATE RANDEVULAR SET Durum = N'Iptal Edildi' WHERE RandevuID = " + to_string(randevuID);
    executeQuery(updateSql);
}

// Randevuyu tamamlandý olarak iþaretler (Doktor)
void databaseManager::randevuOnayla(int randevuID) {
    string updateSql = "UPDATE RANDEVULAR SET Durum = N'Tamamlandi' WHERE RandevuID = " + to_string(randevuID);
    executeQuery(updateSql);
}



// Belirtilen tarih ve saatte doktorun randevusu var mý kontrol eder
bool databaseManager::isSlotAvailable(int doctorID, const string& tarihSaat) {
    SQLHSTMT stmtHandle = SQL_NULL_HSTMT;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmtHandle);

    // COUNT(*) ile o saatte kaç randevu var sayýyoruz (Bekliyor veya Onaylandý olanlar)
    string sql = "SELECT COUNT(*) FROM RANDEVULAR WHERE DoctorID = " + to_string(doctorID) +
        " AND RandevuTarihSaat = '" + tarihSaat + "' AND Durum != N'Iptal Edildi'";

    SQLRETURN ret = SQLExecDirect(stmtHandle, (SQLCHAR*)sql.c_str(), SQL_NTS);

    long count = 0;
    if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
        if (SQLFetch(stmtHandle) == SQL_SUCCESS) {
            SQLGetData(stmtHandle, 1, SQL_C_LONG, &count, sizeof(count), NULL);
        }
    }
    SQLFreeHandle(SQL_HANDLE_STMT, stmtHandle);

    // Eðer count 0 ise o saat boþtur (true), yoksa doludur (false)
    return (count == 0);
}


void databaseManager::listDoctors() {
    SQLHSTMT stmtHandle = SQL_NULL_HSTMT;
    SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &stmtHandle);

    // Sadece ID ve Isim Soyisim cekiyoruz (TC yok!)
    string sql = "SELECT DoctorID, Ad, Soyad FROM DOCTORLAR";

    SQLRETURN ret = SQLExecDirect(stmtHandle, (SQLCHAR*)sql.c_str(), SQL_NTS);

    cout << "\n--- DOKTOR LISTESI ---" << endl;
    if (ret == SQL_SUCCESS || ret == SQL_SUCCESS_WITH_INFO) {
        cout << "ID\tAD SOYAD" << endl;
        cout << "--\t--------" << endl;

        while (SQLFetch(stmtHandle) == SQL_SUCCESS) {
            long id;
            char ad[50], soyad[50];

            SQLGetData(stmtHandle, 1, SQL_C_LONG, &id, sizeof(id), NULL);
            SQLGetData(stmtHandle, 2, SQL_C_CHAR, ad, sizeof(ad), NULL);
            SQLGetData(stmtHandle, 3, SQL_C_CHAR, soyad, sizeof(soyad), NULL);

            cout << "[" << id << "]\t" << ad << " " << soyad << endl;
        }
    }
    cout << "----------------------" << endl;
    SQLFreeHandle(SQL_HANDLE_STMT, stmtHandle);
}