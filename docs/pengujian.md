# Pengujian

**Lingkungan uji:** Windows 11, compiler gcc versi 6.3.0 
**Perintah kompilasi:** `gcc src/main.c -o bukutamu`
**Data uji:** data simulasi

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|----|------------------|------------------|--------------|--------|---------|
| 1 | Alur normal: tambah 1 tamu (nama "Rusdi", blok "A3", plat "T 1234 XY") lalu tampilkan data | Data tersimpan, jam masuk terisi otomatis, tampil di daftar | Jam masuk tercatat otomatis: 2026-12-09 01:20:50\nTamu berhasil ditambah. | Berhasil | |
| 2 | Belum ada data: pilih menu Tampilkan Tamu | Muncul pesan "Belum ada data tamu.", program tidak crash | - | | |
| 3 | Pencarian ditemukan: cari nama yang ada | Data tamu yang cocok ditampilkan | 1. Rusdi | Blok A3 | Masuk 2026-12-09 01:20:50 | Di dalam | | Algoritma sequential search |
| 4 | Pencarian tidak ditemukan: cari "Ajeng" | Pesan "Data tidak ditemukan." | Data tidak ditemukan. | | |
| 5 | Pengurutan: isi 5 data tamu, lalu jadikan salah satunya tercatat sudah keluar | Data tamu yang masih di dalam muncul di atas | sebelum dicatat keluar, data tamu masih berurut sesuai jam masuk & sesudah tercatat keluar, data tamu yang keluar ditaruh di bawah | | Algoritma bubble sort |
| 6 | Validasi menu: ketik 99 di menu | Pesan pilihan tidak valid, menu muncul lagi | Pilihan tidak valid. | | |

## Kegagalan yang ditemukan
- sempat ada beberapa kesalahan, tetapi tak sempat terdokumentasi karena terminal sudah tertutup.