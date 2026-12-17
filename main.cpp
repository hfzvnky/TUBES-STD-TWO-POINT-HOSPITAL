#include "hospital.h"

#include <iostream>

int main() {
    RoomList daftar{};
    unsigned long long nomorKedatangan = 0;
    try {
        int pilihan;
        do {
            std::cout << "\n=== Hospital Patient Queue ===\n"
                         "1. Tambah Ruangan\n"
                         "2. Hapus Ruangan\n"
                         "3. Daftarkan Pasien\n"
                         "4. Lihat Semua Antrean\n"
                         "5. Layani Pasien\n"
                         "6. Pindahkan Pasien\n"
                         "7. Cari Pasien\n"
                         "0. Keluar\n";
            pilihan = bacaAngka("Pilihan: ", 0, 7);
            switch (pilihan) {
                case 1: tambahRuangan(daftar); break;
                case 2: hapusRuangan(daftar); break;
                case 3: daftarkanPasien(daftar, nomorKedatangan); break;
                case 4: tampilkanSemuaAntrean(daftar); break;
                case 5: layaniPasien(daftar); break;
                case 6: pindahkanPasien(daftar); break;
                case 7: cariPasien(daftar); break;
                case 0: break;
            }
        } while (pilihan != 0);
    } catch (const AkhirInput&) {
        std::cout << "\nInput berakhir.\n";
    }
    bersihkanDaftar(daftar);
    std::cout << "Program selesai.\n";
}
