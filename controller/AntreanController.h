#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "../model/Pasien.h"
#include "../helper/InputHelper.h"
#include "../view/View.h"
using namespace std;

// CONTROLLER — logic bisnis, mirip Express router+controller
class AntreanController {
private:
    vector<Pasien> antrean;
    int counterNomor = 0;
    View view;

    string getLabelPrioritas(int p) {
        if (p == 1) return "DARURAT";
        if (p == 2) return "SEDANG ";
        return "RINGAN ";
    }

    int autoPrioritas(const string& keluhan) {
        string k = keluhan;
        transform(k.begin(), k.end(), k.begin(), ::tolower);

        vector<string> darurat = {
            "sesak", "nafas", "jantung", "stroke", "pingsan",
            "pendarahan", "kecelakaan", "kejang", "tidak sadar",
            "kritis", "darurat", "serangan"
        };
        vector<string> sedang = {
            "demam", "muntah", "diare", "patah", "luka",
            "nyeri", "sakit kepala", "hipertensi", "asma",
            "alergi", "gigi", "perut"
        };

        for (auto& kata : darurat)
            if (k.find(kata) != string::npos) return 1;
        for (auto& kata : sedang)
            if (k.find(kata) != string::npos) return 2;
        return 3;
    }

public:
    void tambahPasien() {
        Pasien p;
        p.nomorAntrean = ++counterNomor;

        cout << view.CYAN << "\n  [ TAMBAH PASIEN BARU ]\n" << view.RESET;
        view.cetakGaris('-');

        cout << "  Nama     : ";
        getline(cin, p.nama);

        p.umur = inputInt("  Umur     : ", 0, 150);

        cout << "  Keluhan  : ";
        getline(cin, p.keluhan);

        int autoPri = autoPrioritas(p.keluhan);
        string autoLabel = getLabelPrioritas(autoPri);

        cout << "\n  Sistem mendeteksi prioritas: "
             << view.getWarnaPrioritas(autoPri) << autoLabel << view.RESET << "\n";
        int pilih = inputInt("  Pilih prioritas manual? (1=Ya / 0=Gunakan auto): ", 0, 1);

        if (pilih == 1) {
            cout << "\n  Pilih prioritas:\n";
            cout << "  \033[1;31m[1] DARURAT\033[0m  - Mengancam jiwa\n";
            cout << "  \033[1;33m[2] SEDANG \033[0m  - Perlu penanganan segera\n";
            cout << "  \033[1;32m[3] RINGAN \033[0m  - Tidak mendesak\n";
            p.prioritas = inputInt("  Pilihan: ", 1, 3);
        } else {
            p.prioritas = autoPri;
        }

        p.labelPrioritas = getLabelPrioritas(p.prioritas);
        antrean.push_back(p);

        cout << "\n  " << view.BOLD << "✓ Pasien " << p.nama
             << " berhasil didaftarkan!" << view.RESET << "\n";
        cout << "  Nomor Antrean: " << view.CYAN << "#" << p.nomorAntrean << view.RESET << "\n";
    }

    void tampilkanAntrean() {
        cout << view.BLUE << "\n  [ ANTREAN SAAT INI - Urutan Kedatangan (FIFO) ]\n" << view.RESET;

        if (antrean.empty()) {
            cout << "  Antrean kosong.\n";
            return;
        }

        view.cetakHeaderTabel();
        for (int i = 0; i < (int)antrean.size(); i++)
            view.cetakBarisPasien(antrean[i], i + 1);
        view.cetakGaris('-');
        cout << "  Total pasien: " << view.BOLD << antrean.size() << view.RESET << "\n";
    }

    void bubbleSort() {
        int n = antrean.size();
        bool adaSwap;
        int totalPass = 0, totalSwap = 0;

        cout << view.MAGENTA << "\n  [ PROSES BUBBLE SORT ]\n" << view.RESET;
        cout << "  Mengurutkan " << n << " pasien berdasarkan prioritas...\n\n";

        for (int i = 0; i < n - 1; i++) {
            adaSwap = false;
            cout << "  Pass ke-" << (i + 1) << ":\n";

            for (int j = 0; j < n - i - 1; j++) {
                bool perluSwap = false;

                if (antrean[j].prioritas > antrean[j + 1].prioritas)
                    perluSwap = true;
                else if (antrean[j].prioritas == antrean[j + 1].prioritas &&
                         antrean[j].nomorAntrean > antrean[j + 1].nomorAntrean)
                    perluSwap = true;

                if (perluSwap) {
                    cout << "    Swap: [" << antrean[j].nama << " (P"
                         << antrean[j].prioritas << ")] <-> ["
                         << antrean[j + 1].nama << " (P"
                         << antrean[j + 1].prioritas << ")]\n";
                    swap(antrean[j], antrean[j + 1]);
                    adaSwap = true;
                    totalSwap++;
                }
            }

            totalPass++;
            if (!adaSwap) {
                cout << "    (Tidak ada swap — antrean sudah terurut)\n";
                break;
            }
        }

        cout << "\n  " << view.BOLD << "✓ Bubble Sort selesai!" << view.RESET
             << " | Pass: " << totalPass
             << " | Total Swap: " << totalSwap << "\n";
    }

    void prosesAntrean() {
        if (antrean.empty()) {
            cout << "\n  Antrean kosong. Tidak ada yang diproses.\n";
            return;
        }

        cout << view.CYAN << "\n  [ PROSES ANTREAN DIMULAI ]\n" << view.RESET;

        bubbleSort();

        cout << view.BLUE << "\n  [ ANTREAN SETELAH DIURUTKAN ]\n" << view.RESET;
        view.cetakHeaderTabel();
        for (int i = 0; i < (int)antrean.size(); i++)
            view.cetakBarisPasien(antrean[i], i + 1);
        view.cetakGaris('-');

        cout << "\n  Mulai melayani pasien satu per satu...\n";
        int urutan = 1;

        while (!antrean.empty()) {
            Pasien p = antrean.front();
            antrean.erase(antrean.begin());

            string warna = view.getWarnaPrioritas(p.prioritas);

            cout << "\n";
            view.cetakGaris('~', 50);
            cout << "  " << view.BOLD << "MELAYANI PASIEN #" << urutan++ << view.RESET << "\n";
            view.cetakGaris('~', 50);
            cout << "  Nama      : " << view.BOLD << p.nama   << view.RESET << "\n";
            cout << "  Umur      : " << p.umur << " tahun\n";
            cout << "  Keluhan   : " << p.keluhan << "\n";
            cout << "  Prioritas : " << warna << p.labelPrioritas << view.RESET << "\n";
            cout << "  Status    : \033[1;32m✓ SEDANG DITANGANI\033[0m\n";

            cout << "\n  Tekan ENTER untuk layani pasien berikutnya...";
            cin.get();
        }

        cout << "\n";
        view.cetakGaris();
        cout << "  " << view.BOLD << "✓ Semua pasien telah dilayani. Antrean kosong.\033[0m\n";
        view.cetakGaris();
    }

    bool isEmpty()      { return antrean.empty(); }
    int jumlahPasien()  { return antrean.size(); }
};