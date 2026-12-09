# Buku Tamu Pos

Program C berbasis terminal untuk mencatat tamu yang masuk dan keluar cluster, dengan penyimpanan di file CSV.

Nama : Aflah Rusyda Ardian
Kelas : 3A MKB

## Ringkasan Masalah
-

## Calon pengguna
Satpam cluster

## Solusi
Sistem pencatatan tamu pos dengan detail nama, plat, tujuan, dan jam keluar-masuk tamu.

## Fitur
- Tampilkan daftar tamu, dengan peringatan jika tamu di dalam lebih dari 24 jam
- Tambah tamu (jam masuk tercatat otomatis)
- Catat jam keluar (otomatis)
- Urutkan: tamu yang masih di dalam dulu, lalu yang sudah keluar, dan di tiap kelompok berdasarkan jam masuk
- Cari tamu berdasarkan nama
- Rekap jumlah tamu dan daftar yang masih di dalam
- Hapus tamu (dengan konfirmasi)
- Penyimpanan otomatis ke `data_tamu.csv`

## Struktur Proyek
```
.
├── src/
│   └── main.c
├── README.md
├── pengujian.md
└── penggunaan-ai.md
```

## Cara Kompilasi dan Menjalankan
**Lingkungan:** Windows 11, gcc 6.3.0

```
gcc src/main.c -o bukutamu
bukutamu
```

## Cara Penggunaan
Program menampilkan menu:

| Pilihan | Fungsi |
|---------|--------|
| 1 | Tampilkan Tamu |
| 2 | Tambah Tamu |
| 3 | Catat Jam Keluar |
| 4 | Urutkan |
| 5 | Cari Tamu |
| 6 | Rekap |
| 7 | Hapus Tamu |
| 0 | Keluar |

Contoh: Pilih: 5 - Nama yang dicari: Bahar - 5. Bahar | Blok C65 | Masuk 2026-12-09 15:03:48 | Sudah keluar

## Format Data
Data disimpan di `data_tamu.csv`, dipisah titik koma (`;`):

```
Nama;Blok;Plat;Jam Masuk;Jam Keluar;Status
Budi;A12;B 1234 CD;2026-12-04 08:30:15;-;0
```
Status `0` berarti masih di dalam, `1` berarti sudah keluar.

Jika file belum ada atau kosong, program mengisi 5 data contoh saat pertama dijalankan.

## Struktur Data dan Algoritma
- **Struct `Tamu`** menyimpan nama, blok, plat, jam masuk, jam keluar, dan status.
- **Array dinamis** (`realloc`): kapasitas awal 4, lalu digandakan saat penuh.
- **Bubble sort** untuk pengurutan (status, lalu jam masuk).
- **Sequential search** untuk pencarian nama.
- **`mktime` dan `difftime`** untuk menghitung lama tamu di dalam.

## Keterbatasan
- Nama dan blok tidak boleh mengandung tanda `;`.
- Pencarian harus sama persis (huruf besar-kecil dibedakan).

## Pengujian
Lihat [pengujian.md](docs/pengujian.md).

## Penggunaan AI
Lihat [penggunaan-ai.md](docs/penggunaan-ai.md).