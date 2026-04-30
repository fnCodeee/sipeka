#include <iostream>
#include "view/View.h"
#include "controller/AntreanController.h"
#include "helper/InputHelper.h"
using namespace std;

// ENTRY POINT — mirip index.js atau App.jsx
int main() {
    AntreanController controller;
    View view;
    int pilihan;

    view.cetakHeader();

    do {
        view.cetakMenu(controller.jumlahPasien());
        pilihan = inputInt("", 0, 3);

        switch (pilihan) {
            case 1: controller.tambahPasien();    break;
            case 2: controller.tampilkanAntrean(); break;
            case 3: controller.prosesAntrean();    break;
            case 0: cout << "\n  Terima kasih. Program selesai.\n\n"; break;
        }

    } while (pilihan != 0);

    return 0;
}