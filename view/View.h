#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "../model/Pasien.h"
using namespace std;

class View {
public:
    const string RESET   = "\033[0m";
    const string BOLD    = "\033[1m";
    const string CYAN    = "\033[1;36m";
    const string BLUE    = "\033[1;34m";
    const string MAGENTA = "\033[1;35m";

    string getWarnaPrioritas(int p) {
        if (p == 1) return "\033[1;31m";
        if (p == 2) return "\033[1;33m";
        return "\033[1;32m";
    }

    void cetakGaris(char c = '=', int n = 60) {
        cout << string(n, c) << "\n";
    }

    void cetakHeaderTabel() {
        cetakGaris('-');
        cout << left
             << setw(5)  << "No."
             << setw(20) << "Nama"
             << setw(6)  << "Umur"
             << setw(20) << "Keluhan"
             << setw(10) << "Prioritas"
             << "\n";
        cetakGaris('-');
    }

    void cetakBarisPasien(const Pasien& p, int urutan) {
        string warna = getWarnaPrioritas(p.prioritas);
        cout << left
             << setw(5)  << urutan
             << setw(20) << p.nama
             << setw(6)  << p.umur
             << setw(20) << p.keluhan
             << warna << setw(10) << p.labelPrioritas << RESET
             << "\n";
    }

    void cetakHeader() {
        cout << "\n" << CYAN;
        cout << "  ╔══════════════════════════════════════════════════════════╗\n";
        cout << "  ║        SISTEM ANTREAN RUMAH SAKIT BERBASIS PRIORITAS     ║\n";
        cout << "  ║           Queue Logic + Bubble Sort Algorithm            ║\n";
        cout << "  ╚══════════════════════════════════════════════════════════╝\n";
        cout << RESET;
        cout << "  Prioritas: ";
        cout << "\033[1;31m[1] DARURAT\033[0m  ";
        cout << "\033[1;33m[2] SEDANG\033[0m   ";
        cout << "\033[1;32m[3] RINGAN\033[0m\n\n";
    }

    void cetakMenu(int jumlah) {
        cout << "\n  " << string(44, '=') << "\n";
        cout << "  " << BOLD << "MENU UTAMA" << RESET;
        cout << "  (Pasien dalam antrean: " << CYAN << jumlah << RESET << ")\n";
        cout << "  " << string(44, '=') << "\n";
        cout << "  [1] Tambah Pasien\n";
        cout << "  [2] Lihat Antrean (urutan kedatangan)\n";
        cout << "  [3] Proses Antrean (Sort + Layani)\n";
        cout << "  [0] Keluar\n";
        cout << "  " << string(44, '-') << "\n";
        cout << "  Pilih menu: ";
    }
};