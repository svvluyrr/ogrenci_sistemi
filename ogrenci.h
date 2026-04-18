#ifndef OGRENCI_H
#define OGRENCI_H

#include <string>
using namespace std;


struct Ogrenci {
    long long id;   // 9 haneli öğrenci numarası
    string ad;
    string soyad;
    int vize;
    int final;
};

// Fonksiyonlar
void ogrenciEkle();
void ogrencileriListele();
void ogrenciSil(long long id);
void ogrenciGuncelle(long long id);
void ogrenciAra();
void sinifOrtalamasi();
void dbBaglan();

// input fonksiyonları
long long safeLongLongInput(string mesaj);
int safeIntInput(string mesaj);
int safeMenuInput(string mesaj);
string safeStringInput(string mesaj);

bool isValidName(string text);

#endif