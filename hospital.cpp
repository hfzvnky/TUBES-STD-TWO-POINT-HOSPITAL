#include "hospital.h"

#include <iostream>
#include <sstream>

static std::string bacaBaris(const char* prompt) {
    std::cout << prompt;
    std::string baris;
    if (!std::getline(std::cin, baris)) {
        throw AkhirInput{};
    }
    return baris;
}

int bacaAngka(const char* prompt, int minimum, int maksimum) {
    while (true) {
        std::istringstream input(bacaBaris(prompt));
        int nilai;
        char tambahan;
        if (input >> nilai && !(input >> tambahan) &&
            nilai >= minimum && nilai <= maksimum) {
            return nilai;
        }
        std::cout << "Masukkan bilangan bulat dalam rentang yang diminta.\n";
    }
}

static std::string bacaTeks(const char* prompt) {
    while (true) {
        const std::string baris = bacaBaris(prompt);
        const auto awal = baris.find_first_not_of(" \t\r");
        if (awal != std::string::npos) {
            const auto akhir = baris.find_last_not_of(" \t\r");
            return baris.substr(awal, akhir - awal + 1);
        }
        std::cout << "Isian wajib diisi.\n";
    }
}

// Primitif Queue. Inisialisasi {} menghasilkan head dan tail bernilai nullptr.
bool isQueueEmpty(const PatientQueue& antrean) {
    return antrean.head == nullptr;
}

void enqueue(PatientQueue& antrean, PatientNode* pasien) {
    pasien->next = nullptr;
    if (isQueueEmpty(antrean)) {
        antrean.head = pasien;
    } else {
        antrean.tail->next = pasien;
    }
    antrean.tail = pasien;
    ++antrean.jumlah;
}

// Pendahulu nullptr berarti simpul yang dilepas adalah head.
static PatientNode* lepasSimpul(PatientQueue& antrean, PatientNode* pendahulu) {
    PatientNode* pasien = pendahulu ? pendahulu->next : antrean.head;
    if (!pasien) {
        return nullptr;
    }
    if (pendahulu) {
        pendahulu->next = pasien->next;
    } else {
        antrean.head = pasien->next;
    }
    if (antrean.tail == pasien) {
        antrean.tail = pendahulu;
    }
    pasien->next = nullptr;
    --antrean.jumlah;
    return pasien;
}

PatientNode* dequeue(PatientQueue& antrean) {
    return lepasSimpul(antrean, nullptr);
}

// Primitif Multi Linked List. Setiap simpul Room menyimpan Queue anak.
bool isRoomListEmpty(const RoomList& daftar) {
    return daftar.first == nullptr;
}

void insertRoom(RoomList& daftar, Room* ruang) {
    if (isRoomListEmpty(daftar)) {
        daftar.first = ruang;
    } else {
        daftar.last->next = ruang;
    }
    daftar.last = ruang;
}

Room* searchRoom(const RoomList& daftar, int idRoom) {
    Room* ruang = daftar.first;
    while (ruang && ruang->idRoom != idRoom) {
        ruang = ruang->next;
    }
    return ruang;
}

void deleteRoom(RoomList& daftar, Room* target) {
    // Dipanggil untuk ruangan yang ada dan antreannya sudah kosong.
    Room* pendahulu = nullptr;
    for (Room* ruang = daftar.first; ruang != target; ruang = ruang->next) {
        pendahulu = ruang;
    }
    if (pendahulu) {
        pendahulu->next = target->next;
    } else {
        daftar.first = target->next;
    }
    if (daftar.last == target) {
        daftar.last = pendahulu;
    }
    delete target;
}

void bersihkanDaftar(RoomList& daftar) {
    while (!isRoomListEmpty(daftar)) {
        Room* ruang = daftar.first;
        while (!isQueueEmpty(ruang->antrean)) {
            delete dequeue(ruang->antrean);
        }
        deleteRoom(daftar, ruang);
    }
}

static Room* pilihRuangan(const RoomList& daftar, const char* prompt) {
    Room* ruang = searchRoom(daftar, bacaAngka(prompt, 1));
    if (!ruang) {
        std::cout << "Ruangan tidak ditemukan.\n";
    }
    return ruang;
}

static void cetakPasien(const Patient& pasien) {
    std::cout << '[' << pasien.idPatient << "] " << pasien.namaPatient
              << " | Penyakit: " << pasien.penyakit
              << " | Keparahan: " << pasien.severity
              << " | Urutan datang: " << pasien.waktuDatang << '\n';
}

struct LokasiPasien {
    const Room* ruang{};
    const PatientNode* simpul{};
    std::size_t posisi{};
};

static LokasiPasien temukanPasien(const RoomList& daftar, int idPatient) {
    for (const Room* ruang = daftar.first; ruang; ruang = ruang->next) {
        std::size_t posisi = 1;
        for (const PatientNode* pasien = ruang->antrean.head; pasien;
             pasien = pasien->next, ++posisi) {
            if (pasien->info.idPatient == idPatient) {
                return {ruang, pasien, posisi};
            }
        }
    }
    return {};
}

// Fitur aplikasi yang menggabungkan primitif dengan aturan simulasi.
void tambahRuangan(RoomList& daftar) {
    const int id = bacaAngka("ID ruangan: ", 1);
    if (searchRoom(daftar, id)) {
        std::cout << "ID ruangan sudah digunakan.\n";
        return;
    }
    const std::string nama = bacaTeks("Nama ruangan: ");
    const std::string layanan = bacaTeks("Jenis layanan: ");
    const bool buka = bacaAngka("Status (1 Buka, 2 Tutup): ", 1, 2) == 1;
    insertRoom(daftar, new Room{id, nama, layanan, buka, {}, nullptr});
    std::cout << "Ruangan " << nama << " ditambahkan.\n";
}

void hapusRuangan(RoomList& daftar) {
    Room* ruang = pilihRuangan(daftar, "ID ruangan yang akan dihapus: ");
    if (!ruang) {
        return;
    }
    if (!isQueueEmpty(ruang->antrean)) {
        std::cout << "Ruangan masih memiliki pasien. Layani atau pindahkan pasien dulu.\n";
        return;
    }
    deleteRoom(daftar, ruang);
    std::cout << "Ruangan dihapus.\n";
}

void daftarkanPasien(RoomList& daftar, unsigned long long& nomorKedatangan) {
    Room* ruang = pilihRuangan(daftar, "ID ruangan tujuan: ");
    if (!ruang) {
        return;
    }
    if (!ruang->buka) {
        std::cout << "Ruangan tujuan tutup.\n";
        return;
    }
    Patient pasien;
    pasien.idPatient = bacaAngka("ID pasien: ", 1);
    if (temukanPasien(daftar, pasien.idPatient).simpul) {
        std::cout << "ID pasien sudah ada dalam antrean.\n";
        return;
    }
    pasien.namaPatient = bacaTeks("Nama pasien: ");
    pasien.penyakit = bacaTeks("Penyakit: ");
    pasien.severity = bacaAngka("Keparahan (1-5): ", 1, 5);
    pasien.waktuDatang = nomorKedatangan + 1;
    enqueue(ruang->antrean, new PatientNode{pasien, nullptr});
    ++nomorKedatangan;
    std::cout << pasien.namaPatient << " masuk ke " << ruang->namaRoom
              << ", posisi " << ruang->antrean.jumlah << ".\n";
}

void layaniPasien(const RoomList& daftar) {
    Room* ruang = pilihRuangan(daftar, "ID ruangan: ");
    if (!ruang) {
        return;
    }
    if (!ruang->buka) {
        std::cout << "Ruangan tutup.\n";
        return;
    }
    PatientNode* pasien = dequeue(ruang->antrean);
    if (!pasien) {
        std::cout << "Antrean kosong.\n";
        return;
    }
    std::cout << "Selesai dilayani di " << ruang->namaRoom << ".\n";
    cetakPasien(pasien->info);
    delete pasien;
    if (!isQueueEmpty(ruang->antrean)) {
        std::cout << "Pasien berikutnya: " << ruang->antrean.head->info.namaPatient << ".\n";
    }
}

void pindahkanPasien(const RoomList& daftar) {
    Room* asal = pilihRuangan(daftar, "ID ruangan asal: ");
    if (!asal) {
        return;
    }
    const int idPatient = bacaAngka("ID pasien yang akan dipindah: ", 1);
    Room* tujuan = pilihRuangan(daftar, "ID ruangan tujuan: ");
    if (!tujuan) {
        return;
    }
    if (asal == tujuan) {
        std::cout << "Pilih ruangan tujuan yang berbeda.\n";
        return;
    }
    if (!tujuan->buka) {
        std::cout << "Ruangan tujuan tutup.\n";
        return;
    }

    PatientNode* pendahulu = nullptr;
    PatientNode* pasien = asal->antrean.head;
    while (pasien && pasien->info.idPatient != idPatient) {
        pendahulu = pasien;
        pasien = pasien->next;
    }
    if (!pasien) {
        std::cout << "Pasien tidak ditemukan di ruangan asal.\n";
        return;
    }

    // Simpul yang sama masuk di tail tujuan. Urutan pasien lain tetap sama.
    enqueue(tujuan->antrean, lepasSimpul(asal->antrean, pendahulu));
    std::cout << pasien->info.namaPatient << " dipindahkan ke " << tujuan->namaRoom
              << ", posisi " << tujuan->antrean.jumlah << ".\n";
}

void cariPasien(const RoomList& daftar) {
    const int idPatient = bacaAngka("ID pasien: ", 1);
    const LokasiPasien lokasi = temukanPasien(daftar, idPatient);
    if (!lokasi.simpul) {
        std::cout << "Pasien tidak ditemukan di seluruh antrean.\n";
        return;
    }
    std::cout << "Ruangan: " << lokasi.ruang->namaRoom
              << " | Posisi: " << lokasi.posisi << '\n';
    cetakPasien(lokasi.simpul->info);
}

void tampilkanSemuaAntrean(const RoomList& daftar) {
    if (isRoomListEmpty(daftar)) {
        std::cout << "Belum ada ruangan.\n";
        return;
    }
    for (const Room* ruang = daftar.first; ruang; ruang = ruang->next) {
        std::cout << "\n[" << ruang->idRoom << "] " << ruang->namaRoom
                  << " | " << ruang->jenisLayanan
                  << " | " << (ruang->buka ? "Buka" : "Tutup")
                  << " | Jumlah pasien: " << ruang->antrean.jumlah << '\n';
        if (isQueueEmpty(ruang->antrean)) {
            std::cout << "Antrean kosong.\n";
        }
        std::size_t posisi = 1;
        for (const PatientNode* pasien = ruang->antrean.head; pasien;
             pasien = pasien->next, ++posisi) {
            std::cout << posisi << ". ";
            cetakPasien(pasien->info);
        }
    }
}
