#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <cstddef>
#include <limits>
#include <string>

struct Patient {
    int idPatient{};
    std::string namaPatient;
    std::string penyakit;
    int severity{};
    unsigned long long waktuDatang{};
};

struct PatientNode {
    Patient info;
    PatientNode* next{};
};

struct PatientQueue {
    PatientNode* head{};
    PatientNode* tail{};
    std::size_t jumlah{};
};

struct Room {
    int idRoom{};
    std::string namaRoom;
    std::string jenisLayanan;
    bool buka{};
    PatientQueue antrean;
    Room* next{};
};

struct RoomList {
    Room* first{};
    Room* last{};
};

struct AkhirInput {};

// Operasi masukan yang juga digunakan oleh menu.
int bacaAngka(const char* prompt, int minimum,
              int maksimum = std::numeric_limits<int>::max());

// Primitif Queue.
bool isQueueEmpty(const PatientQueue& antrean);
void enqueue(PatientQueue& antrean, PatientNode* pasien);
PatientNode* dequeue(PatientQueue& antrean);

// Primitif Multi Linked List.
bool isRoomListEmpty(const RoomList& daftar);
void insertRoom(RoomList& daftar, Room* ruang);
Room* searchRoom(const RoomList& daftar, int idRoom);
void deleteRoom(RoomList& daftar, Room* target);
void bersihkanDaftar(RoomList& daftar);

// Fitur yang dipanggil dari menu.
void tambahRuangan(RoomList& daftar);
void hapusRuangan(RoomList& daftar);
void daftarkanPasien(RoomList& daftar, unsigned long long& nomorKedatangan);
void layaniPasien(const RoomList& daftar);
void pindahkanPasien(const RoomList& daftar);
void cariPasien(const RoomList& daftar);
void tampilkanSemuaAntrean(const RoomList& daftar);

#endif
