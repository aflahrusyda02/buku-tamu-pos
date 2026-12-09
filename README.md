# Buku Tamu Pos

Program C berbasis terminal untuk mencatat tamu yang masuk dan keluar cluster, dengan penyimpanan di file CSV.

Nama : Aflah Rusyda Ardian
Kelas : 3A MKB

## Ringkasan Masalah
Konteks & Pengguna: Pos keamanan gerbang utama (one-gate system) di lingkungan perumahan/cluster dengan calon pengguna adalah petugas keamanan (satpam) yang berjaga mencatat keluar-masuknya pengunjung dan kendaraan.

Permasalahan Utama: Pencatatan tamu saat ini masih dilakukan secara manual menggunakan buku tulis (logbook) dan penukaran kartu identitas (KTP/SIM). Cara manual ini menyulitkan petugas saat pergantian shift untuk mendeteksi tamu yang masih berada di dalam cluster melewati batas waktu 24 jam (overstay), memperlambat pencarian riwayat kunjungan berdasarkan nama tamu, serta membuat rekapitulasi harian (jumlah tamu aktif vs sudah keluar) harus dihitung secara manual.

Bukti Tahap Empathize: Berdasarkan pengamatan langsung di gerbang cluster dan obrolan singkat dengan petugas keamanan pos, penumpukan catatan dan kesalahan pencatatan sering terjadi pada jam sibuk ketika banyak tamu maupun kurir masuk bersamaan, sehingga petugas kerepotan melacak siapa saja yang belum melapor keluar hingga pergantian hari.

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

## Rancangan
Lihat [rancangan.md](docs/rancangan.md).

## Usulan Masalah
Lihat [usulan-masalah.md](docs/usulan-masalah.md).

## Catatan Proses
Lihat [catatan-proses.md](docs/catatan-proses.md).

## Pengujian
Lihat [pengujian.md](docs/pengujian.md).

## Penggunaan AI
Lihat [penggunaan-ai.md](docs/penggunaan-ai.md).

## Video
https://drive.google.com/drive/folders/11_TUq0eQ_iYiGnbRmqr47dKtKUOv3Bja

## Laporan
Lihat [laporan.md](docs/laporan.md).