# 🏥 Hastane Randevu Yönetim Sistemi

Bu proje, **Yazılım Kalitesi** dersi kapsamında geliştirilmiş bir **Hastane Randevu Yönetim Sistemi**dir.  
Sistem, **C++** programlama dili ve **Microsoft SQL Server (MSSQL)** kullanılarak geliştirilmiştir.

Projenin amacı; yazılım geliştirme sürecinde **yazılım kalite faktörleri**, **tasarım gereksinimleri**,  
**fonksiyonel ve fonksiyonel olmayan gereksinimler** gibi kavramların gerçek bir sistem üzerinde
uygulanmasını ve belgelenmesini sağlamaktır.

---

## 🎯 Proje Amacı

- Hastalar için randevu alma ve yönetme işlemlerini sağlamak  
- Doktor ve randevu bilgilerinin merkezi bir veritabanında tutulması  
- Yazılım kalitesi prensiplerine uygun, sürdürülebilir ve anlaşılabilir bir sistem geliştirmek  
- Akademik bir proje kapsamında **tam dokümantasyonlu** bir yazılım ortaya koymak

---

## 🛠 Kullanılan Teknolojiler

- **Programlama Dili:** C++
- **Veritabanı:** Microsoft SQL Server (MSSQL)
- **Veritabanı Yönetimi:** SQL Server Management Studio (SSMS)
- **Geliştirme Ortamı:** Visual Studio
- **Sürüm Kontrolü:** Git & GitHub

---

## 📌 Sistem Özellikleri

### 👤 Hasta İşlemleri
- Hasta kaydı oluşturma
- Mevcut hastaların listelenmesi
- Hastaların randevu alabilmesi
- Randevu bilgilerini görüntüleme

### 👨‍⚕️ Doktor İşlemleri
- Doktor bilgilerini yönetme
- Branş bazlı doktor tanımlamaları
- Doktorların randevu takibinin yapılması

### 📅 Randevu Yönetimi
- Tarih ve saat bazlı randevu oluşturma
- Aynı zaman diliminde çakışan randevuların engellenmesi
- Veritabanı üzerinden randevu kayıtlarının tutulması

---

## 🧩 Yazılım Kalitesi Kapsamı

Proje boyunca aşağıdaki **yazılım kalite faktörleri** dikkate alınmıştır:

- **Doğruluk (Correctness)**
- **Güvenilirlik (Reliability)**
- **Bakım Kolaylığı (Maintainability)**
- **Kullanılabilirlik (Usability)**
- **Modülerlik ve okunabilir kod yapısı**

---

## 📐 Gereksinimler

### 🔹 Fonksiyonel Gereksinimler
- Sistem hasta, doktor ve randevu bilgilerini kaydedebilmelidir
- Kullanıcılar randevu oluşturabilmeli ve görüntüleyebilmelidir
- Veritabanı işlemleri güvenli ve tutarlı şekilde gerçekleştirilmelidir

### 🔹 Fonksiyonel Olmayan Gereksinimler
- Sistem anlaşılır ve sade bir kullanıcı arayüzüne sahip olmalıdır
- Kod yapısı okunabilir ve modüler olmalıdır
- Veritabanı işlemleri performanslı şekilde yürütülmelidir
- Sistem bakımı ve genişletilmesi kolay olmalıdır

---

## 🗄 Veritabanı Kurulumu

1. SQL Server Management Studio (SSMS) açılır
2. Yeni bir veritabanı oluşturulur (örnek: `HospitalDB`)
3. `database/` klasörü içinde yer alan `.sql` dosyası çalıştırılır
4. Gerekli tablolar ve ilişkiler otomatik olarak oluşturulur

> Not: Veritabanı dosyaları (`.mdf`, `.ldf`) GitHub reposuna eklenmemiştir.  
> Kurulum script üzerinden yapılmaktadır.

---

## ▶️ Projeyi Çalıştırma

1. Repository klonlanır
2. Veritabanı kurulumu yapılır
3. Proje Visual Studio üzerinden açılır
4. Gerekli bağlantı ayarları kontrol edilir
5. Proje derlenip çalıştırılır

---

## 📚 Dokümantasyon

Bu projede aşağıdaki dokümanlar hazırlanmıştır:

- Yazılım kalite faktörleri analizi
- Sistem tasarım gereksinimleri
- Fonksiyonel ve fonksiyonel olmayan gereksinimler
- Veritabanı tasarımı ve ilişkiler
- Kod açıklamaları

Tüm dokümantasyonlar repository içerisinde yer almaktadır.

---

## 👨‍🎓 Proje Bilgisi

- **Ders:** Yazılım Kalitesi
- **Proje Türü:** Akademik dönem projesi
- **Amaç:** Yazılım kalite süreçlerini uygulamalı olarak öğrenmek

---

## 📎 Not

Bu proje eğitim amaçlı geliştirilmiştir.  
Geri bildirim ve önerilere açıktır.
