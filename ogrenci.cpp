#include <iostream>
#include <vector>
#include <limits>
#include <cctype>
#include <sqlite3.h>
#include "ogrenci.h"

using namespace std;
sqlite3 *db;
vector<Ogrenci> ogrenciler;
void dbBaglan() {
    int rc = sqlite3_open("ogrenci.db", &db);

    if (rc) {
        cout << "Veritabani baglanti hatasi\n";
    } else {
        cout << "Veritabani baglandi\n";
    }
}




long long safeLongLongInput(string mesaj) {
    long long x;

    while (true) {
        cout << mesaj;
        cin >> x;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Hata! Sadece sayı girmelisiniz.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
    }
}

int safeIntInput(string mesaj) {
    int x;

    while (true) {
        cout << mesaj;
        cin >> x;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Hata! Sadece sayı girmelisiniz\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
    }
}

int safeMenuInput(string mesaj) {
    return safeIntInput(mesaj);
}

bool isValidName(string text) {
    if (text.empty()) return false;

    for (char c : text) {
        if (!isalpha(c) && c !=' ')
        return false;
    }
    return true;
}

string safeStringInput(string mesaj) {
    string input;

    while (true) {
        cout << mesaj;

        getline(cin >> ws, input);  // 🔥 EN KRİTİK FIX

        if (!isValidName(input)) {
            cout << "Hata! Sadece harf girmelisiniz!\n";
        } else {
            return input;
        }
    }
}
//öğrenci ekleme
void ogrenciEkle() {
    Ogrenci o;

    o.id = safeLongLongInput("Öğrenci Numarası: ");

    if (o.id < 100000000 || o.id > 999999999) {
        cout << "Hata! Öğrenci numarası 9 haneli olmalı.\n";
        return;
    }

    for (auto &x : ogrenciler) {
        if (x.id == o.id) {
            cout << "Hata! Bu numaraya ait öğrenci var.\n";
            return;
        }
    }
    o.ad = safeStringInput("Ad: ");
    o.soyad = safeStringInput("Soyad: ");
    o.vize = safeIntInput("Vize: ");
    o.final = safeIntInput("Final: ");

    
    ogrenciler.push_back(o);

    // 🔥 SADE OUTPUT
    cout << o.ad << " " << o.soyad << " adlı öğrenci listeye eklendi.\n";
}
//öğrenci durumu hesapla
string durumHesapla(float ort) {
    if (ort < 50) return "Kaldı";
    else if (ort < 70) return "Geçti";
    else return "Başarılı";
}
//öğrenci listeleme
void ogrencileriListele() {
    for (auto o : ogrenciler) {
        float ort = o.vize * 0.4 + o.final * 0.6;

        cout << "Öğrenci Numarası: " << o.id
             << " | " << o.ad
             << " " << o.soyad
             << " | Ortalama: " << ort << endl;
    }
}
//öğrenci silme
void ogrenciSil(long long id) {
    for (int i = 0; i < ogrenciler.size(); i++) {
        if (ogrenciler[i].id == id) {
            ogrenciler.erase(ogrenciler.begin() + i);
            cout << "Öğrenci Silindi!\n";
            return;
        }
    }
    cout << "Öğrenci Bulunamadı!\n";
}
//öğrenci güncelleme
void ogrenciGuncelle(long long id) {
    for (auto &o : ogrenciler) {
        if (o.id == id) {
            o.vize = safeIntInput("Yeni vize: ");
            o.final = safeIntInput("Yeni final: ");
            cout << "Öğrenci Güncellendi!\n";
            return;
        }
    }
    cout << "Öğrenci Bulunamadı!\n";
}
//öğrenci arama
void ogrenciAra() {
    string ad = safeStringInput("Aranan Öğrenci Adı ve Soyadı: ");

    for (auto o : ogrenciler) {
        if (o.ad == ad) {
            cout << o.id << " " << o.ad << " " << o.soyad << endl;
        }
    }
}
//sınıf ortalamaası
void sinifOrtalamasi() {
    if (ogrenciler.empty()) {
        cout << "Liste Boş!\n";
        return;
    }

    float toplam = 0;

    for (auto o : ogrenciler) {
        toplam += (o.vize * 0.4 + o.final * 0.6);
    }

    cout << "Sınıf Ortalaması: " << toplam / ogrenciler.size() << endl;
}
