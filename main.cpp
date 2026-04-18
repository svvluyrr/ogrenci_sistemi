#include <iostream>
#include "ogrenci.h"

using namespace std;

int main() {

    dbBaglan();   // 🔥 EN BAŞTA

    int secim;
    long long id;

    do {
        cout << "\n===== ÖĞRENCİ YÖNETİM SİSTEMİ =====\n";
        cout << "1- Öğrenci Ekle\n";
        cout << "2- Öğrenci Listele\n";
        cout << "3- Öğrenci Sil\n";
        cout << "4- Öğrenci Güncelle\n";
        cout << "5- Öğrenci Ara\n";
        cout << "6- Sınıf Ortalaması\n";
        cout << "7- Çıkış\n";

        secim = safeMenuInput("Seçim: ");

        switch (secim) {
            case 1:
                ogrenciEkle();
                break;

            case 2:
                ogrencileriListele();
                break;

            case 3:
                id = safeLongLongInput("Silinecek Öğrencinin Numarası: ");
                ogrenciSil(id);
                break;

            case 4:
                id = safeLongLongInput("Güncellenecek Öğrencinin Numarası: ");
                ogrenciGuncelle(id);
                break;

            case 5:
                ogrenciAra();
                break;

            case 6:
                sinifOrtalamasi();
                break;
        }

    } while (secim != 7);

    return 0;
}