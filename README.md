# Hospital Patient Queue

Proyek Tugas Besar Struktur Data berupa simulasi antrean pasien berbasis console menggunakan C++. Proyek ini terinspirasi dari mekanik Patient Queue pada Two Point Hospital.

## Fitur

- Menambah dan menghapus ruangan.
- Mendaftarkan dan mencari pasien berdasarkan ID.
- Menampilkan antrean setiap ruangan.
- Melayani pasien terdepan dan memindahkan pasien antar-ruangan.

## Struktur Data

- **Multi Linked List** menyimpan daftar ruangan sebagai list induk. Setiap ruangan memiliki antrean pasien sebagai list anak.
- **Queue** mengatur pelayanan dengan prinsip FIFO. Pasien masuk lewat belakang antrean dan dilayani dari depan. Pasien yang dipindahkan masuk ke belakang antrean ruangan tujuan.

## Cara Menjalankan

1. Unduh repositori melalui **Code → Download ZIP**, lalu ekstrak.
2. Buka `PatientQueue.cbp` di Code::Blocks dengan compiler GCC/MinGW yang mendukung C++17.
3. Tekan **F9** untuk menjalankan program.
4. Pilih menu `1` untuk menambah ruangan, lalu menu `3` untuk mendaftarkan pasien.

## Anggota Kelompok

- Hafiz Vainaky - 103052300065
- Muhammad Azura Zakaria - 103052400091
- Dhika Ananta Pratama - 103052300099
