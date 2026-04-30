#pragma once
#include <string>
using namespace std;

// MODEL — mirip interface/schema di TypeScript
struct Pasien {
    int    nomorAntrean;
    string nama;
    int    umur;
    string keluhan;
    int    prioritas;      // 1=Darurat, 2=Sedang, 3=Ringan
    string labelPrioritas;
};