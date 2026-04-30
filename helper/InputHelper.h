#pragma once
#include <iostream>
#include <string>
#include <limits>
#include <climits>
using namespace std;

// HELPER — mirip middleware validasi di Express
int inputInt(const string& prompt, int minVal = INT_MIN, int maxVal = INT_MAX) {
    int nilai;
    while (true) {
        cout << prompt;
        cin >> nilai;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  \033[1;31m[!] Input tidak valid. Masukkan angka.\033[0m\n";
        } else if (nilai < minVal || nilai > maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  \033[1;31m[!] Angka harus antara " << minVal
                 << " dan " << maxVal << ".\033[0m\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
    }
}