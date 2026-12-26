# Program Manajemen Email

Program manajemen email berbasis terminal yang dibuat sebagai latihan implementasi struktur data dengan C++. Program menyediakan operasi email, pencarian linear dan hash table, pengurutan, serta pengelompokan email dalam folder berbentuk tree.

## Fitur

- Membuat email baru beserta judul, subjek, konten, dan waktu otomatis.
- Menghapus email aktif.
- Berpindah antara email berikutnya atau sebelumnya.
- Menampilkan detail satu email atau daftar seluruh email.
- Mencari email berdasarkan judul, subjek, dan konten tanpa membedakan huruf besar atau kecil.
- Menampilkan seluruh data pada hash table.
- Mengelola folder dan subfolder melalui struktur tree.
- Mencari folder berdasarkan nama.
- Melihat email yang berada di folder aktif.
- Menempatkan email baru secara otomatis ke folder aktif.

## Struktur Data

| Komponen | Implementasi |
|---|---|
| Penyimpanan email | Array statis dengan kapasitas maksimal 30 email |
| Pencarian subjek | Hash table berukuran 20 slot menggunakan chaining |
| Fungsi hash | Penjumlahan nilai ASCII subjek, kemudian modulo 20 |
| Penyimpanan folder | General tree dengan parent, children, dan maksimal 5 subfolder |
| Relasi email-folder | Array indeks email pada setiap node folder |
| Navigasi email | Email aktif berdasarkan indeks array |

Fungsi pencarian email mendukung pencarian linear pada semua field. Pencarian hash difokuskan pada subjek dan memiliki fallback ke pencarian linear apabila hasil pada slot hash tidak ditemukan.

## Struktur Folder Default

```text
My Emails
├── Inbox
├── Sent
└── Spam
```

Pengguna dapat menambah subfolder di bawah folder aktif, mencari folder, berpindah ke subfolder atau folder induk, serta melihat isi folder aktif.

## Kebutuhan

- Kompilator C++ yang mendukung C++11 atau lebih baru
- `g++` atau `g++-13`

Program menggunakan perintah `system("clear")`, sehingga terminal perlu mendukung perintah `clear`.

## Build dan Menjalankan

Kompilasi dengan `g++`:

```bash
g++ -std=c++11 -Wall -Wextra -g main.cpp -o main
```

Atau, jika menggunakan kompilator dari `.vscode/tasks.json`:

```bash
g++-13 -g main.cpp -o main
```

Jalankan program:

```bash
./main
```

Di Visual Studio Code, projek juga dapat dibangun melalui perintah **Tasks: Run Build Task** karena konfigurasi `.vscode/tasks.json` sudah tersedia.

## Penggunaan

### Menu Email

```text
1. Buat Email
2. Hapus Email
3. Pindah Email
4. Tampilkan Detail Email
5. Tampilkan Daftar Email
6. Cari Email
7. Tampilkan Hash Table
8. Masuk Menu Folder Tree
9. Keluar
```

Pada menu daftar email, pengguna dapat memilih pengurutan:

1. Bubble sort berdasarkan subjek.
2. Selection sort berdasarkan timestamp.
3. Insertion sort berdasarkan judul.
4. Tanpa pengurutan.

Pada menu pencarian, pengguna dapat memilih pencarian linear atau pencarian hash berdasarkan subjek.

### Menu Folder

```text
1. Tampilkan struktur folder (tree)
2. Buat subfolder
3. Pindah ke subfolder
4. Naik ke folder induk
5. Cari Folder
6. Lihat email di folder ini
7. Kembali ke menu utama
```

## Batasan Program

- Maksimal 30 email tersimpan sekaligus.
- Maksimal 5 subfolder untuk setiap folder.
- Maksimal 30 indeks email dapat disimpan pada satu folder.
- Data disimpan hanya selama program berjalan dan tidak menggunakan file atau database.
- Navigasi folder hanya mendukung perpindahan ke subfolder langsung atau folder induk.