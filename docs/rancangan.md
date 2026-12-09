Rancangan dan Progres Program

## Rancangan Struktur Data (struct)
Program menggunakan struct Tamu yang disimpan dalam alokasi memori dinamis (dynamic array) melalui pointer Tamu *daftar agar kapasitas data dapat bertambah secara fleksibel menggunakan realloc() saat jumlah tamu melebihi kapasitas awal.

    typedef struct {
    char nama[20];        // Nama lengkap/panggilan tamu
    char blokTujuan[8];   // Nomor blok & rumah tujuan (contoh: "A12")
    char plat[11];        // Nomor plat kendaraan atau "-" jika berjalan kaki
    char jamMasuk[20];    // Waktu masuk format "YYYY-MM-DD HH:MM:SS"
    char jamKeluar[20];   // Waktu keluar atau "-" jika masih di dalam cluster
    int status;           // 0 = Masih di dalam cluster, 1 = Sudah keluar
} Tamu;

Variabel Global Pengelola Memori & Konfigurasi:

    Tamu *daftar = NULL; — Pointer menuju array dinamis penyimpan data tamu.
    int jumlah = 0; — Menyimpan jumlah data tamu yang sedang tersimpan saat ini.
    int kapasitas = 0; — Menyimpan kapasitas alokasi memori saat ini (dimulai dari 4 slot dan digandakan saat penuh).
    #define BATAS_JAM 24 — Konstanta batas maksimal durasi kunjungan sebelum sistem memunculkan peringatan overstay.

## Daftar Fungsi dan Pembagian Tanggung Jawab
Program dibagi ke dalam beberapa fungsi modular di luar main() dengan pembagian tugas sebagai berikut:

    Manajemen Memori & Data Dasar:
        int siapkanSlot() — Mengecek ketersediaan kapasitas memori dan melakukan realloc() sebesar 2x lipat jika slot sudah penuh.
        void tambahTamu(char *nama, char *blok, char *plat, char *jam) — Memasukkan satu entri data tamu baru ke dalam array dinamis daftar.
  
    Pengolahan Waktu & Durasi:
        void waktuSekarang(char *hasil) — Mengambil waktu sistem saat ini dan memformatnya menjadi string "YYYY-MM-DD HH:MM:SS".
        time_t keDetik(char *teks) — Mengonversi string waktu masuk menjadi detik epoch (time_t) menggunakan sscanf dan mktime().
        int lamaDiDalam(int i) — Menghitung selisih durasi kunjungan tamu (dalam satuan jam) dari waktu masuk hingga saat ini dengan difftime().

    Validasi Input & Penyimpanan File:
        void bacaTeks(char *pertanyaan, char *tujuan, int ukuran) — Membaca input string dengan aman (fgets), membersihkan buffer sisa karakter, dan menolak input kosong.
        int bacaAngka(char *pertanyaan) — Membaca dan memvalidasi input bilangan bulat dari pengguna.
        void simpanData() — Menyimpan seluruh isi array of struct ke berkas lokal data_tamu.csv.
        void muatData() — Membaca dan memuat ulang data dari data_tamu.csv saat program pertama kali dijalankan.

    Fitur Utama & Pengolahan Data:
        void tampilkanTamu() — Menampilkan seluruh daftar tamu beserta status kunjungan dan peringatan overstay ($\ge 24$ jam).
        void inputTamu() — Menangani alur antarmuka penambahan tamu baru dan pencatatan jam masuk otomatis.
        void catatKeluar() — Memperbarui jamKeluar secara otomatis dan mengubah status menjadi 1 (Sudah keluar).
        void urutkanTamu() — Mengurutkan data menggunakan algoritma Bubble Sort dua kriteria (prioritas status masih di dalam, lalu waktu masuk terlama).
        void cariTamu() — Mencari data tamu berdasarkan nama menggunakan algoritma Linear Search.
        void tampilkanRekap() — Mengolah statistik total tamu, jumlah tamu yang masih di dalam vs sudah keluar, serta daftar tamu yang masih berada di dalam cluster.
        void hapusTamu() — Menghapus entri data tertentu dengan konfirmasi pengguna (y/n) dan menggeser elemen array.

## Pseudocode Alur Utama & Algoritma Inti
    A. Pseudocode Alur Utama (main)
        
        Panggil muatData() untuk membaca file "data_tamu.csv"
        JIKA jumlah == 0 MAKA
            Isi 5 data simulasi awal menggunakan tambahTamu()
        AKHIR JIKA

        ULANGI
            Tampilkan menu utama (1. Tampilkan, 2. Tambah, 3. Catat Keluar,
                                4. Urutkan, 5. Cari, 6. Rekap, 7. Hapus, 0. Keluar)
            Baca input pilihan menu
            PILIH pilihan:
                KASUS 1: Panggil tampilkanTamu()
                KASUS 2: Panggil inputTamu()
                KASUS 3: Panggil catatKeluar()
                KASUS 4: Panggil urutkanTamu()
                KASUS 5: Panggil cariTamu()
                KASUS 6: Panggil tampilkanRekap()
                KASUS 7: Panggil hapusTamu()
                KASUS 0: Tampilkan "Selesai."
                SELAIN ITU: Tampilkan "Pilihan tidak valid."
            AKHIR PILIH
        SELAMA pilihan != 0

        Bebaskan memori dinamis dengan free(daftar)
    
    B. Pseudocode Pengolahan Durasi & Deteksi Overstay (lamaDiDalam)

        FUNGSI lamaDiDalam(indeks i) -> INTEGER
        JIKA daftar[i].status != 0 MAKA
            KEMBALIKAN -1
        AKHIR JIKA

        Konversi string daftar[i].jamMasuk ke detik epoch (masuk = keDetik(jamMasuk))
        JIKA masuk == -1 MAKA
            KEMBALIKAN -1
        AKHIR JIKA

        Hitung selisih = difftime(waktu_sekarang, masuk) / 3600
        KEMBALIKAN (INTEGER) selisih
    
    C. Pseudocode Pengurutan Dua Kriteria (urutkanTamu — Bubble Sort)
        PROSEDUR urutkanTamu()
            JIKA jumlah == 0 MAKA
                Tampilkan "Belum ada data tamu." dan KELUAR
            AKHIR JIKA

            UNTUK i = 0 SAMPAI jumlah - 2 LAKUKAN
                UNTUK j = 0 SAMPAI jumlah - i - 2 LAKUKAN
                    tukar = 0
                    // Kriteria 1: Status 0 (Di dalam) didahulukan daripada status 1 (Sudah keluar)
                    JIKA daftar[j].status > daftar[j + 1].status MAKA
                        tukar = 1
                    // Kriteria 2: Jika status sama, urutkan berdasarkan jamMasuk paling awal
                    LAIN JIKA daftar[j].status == daftar[j + 1].status DAN
                            strcmp(daftar[j].jamMasuk, daftar[j + 1].jamMasuk) > 0 MAKA
                        tukar = 1
                    AKHIR JIKA

                    JIKA tukar == 1 MAKA
                        Tukar posisi struct daftar[j] dengan daftar[j + 1]
                    AKHIR JIKA
                AKHIR UNTUK
            AKHIR UNTUK

            Panggil simpanData() dan tampilkanTamu()
        AKHIR PROSEDUR

    D. Pseudocode Pencarian Tamu (cariTamu — Linear Search)
        PROSEDUR cariTamu()
        JIKA jumlah == 0 MAKA
            Tampilkan "Belum ada data tamu." dan KELUAR
        AKHIR JIKA

        Baca input nama kunci pencarian dari pengguna
        ketemu = 0

        UNTUK i = 0 SAMPAI jumlah - 1 LAKUKAN
            JIKA strcmp(daftar[i].nama, kunci) == 0 MAKA
                Tampilkan detail data daftar[i]
                ketemu = 1
            AKHIR JIKA
        AKHIR UNTUK

        JIKA ketemu == 0 MAKA
            Tampilkan "Data tidak ditemukan."
        AKHIR JIKA
    AKHIR PROSEDUR

## Kendala Pengembangan Awal dan Upaya Perbaikan
    Kendala: Pada versi prototipe awal, pencampuran penggunaan scanf("%d", ...) untuk membaca angka menu dan fgets() untuk membaca nama tamu sering menyebabkan input nama terlewati (input skipping) karena karakter newline (\n) masih tertinggal di buffer masukan standar (stdin). Selain itu, input teks yang lebih panjang dari ukuran array berisiko merusak pembacaan input berikutnya.

    Upaya Perbaikan: Membuat dua fungsi pembantu khusus berbasis fgets(), yaitu bacaAngka() (menggunakan fgets lalu diparsing aman dengan sscanf) dan bacaTeks() (dilengkapi loop pembersih sisa karakter while ((c = getchar()) != '\n' && c != EOF) apabila input melebihi batas ukuran buffer serta validasi agar input tidak kosong).