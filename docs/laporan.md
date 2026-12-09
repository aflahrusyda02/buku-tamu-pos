LAPORAN AKHIR PROYEK ALGORITMA DAN PEMROGRAMAN C

1. Analisis Masalah dan Bukti Tahap Empathize
    A. Konteks dan Permasalahan
    Pos keamanan gerbang utama (one-gate system) pada lingkungan perumahan memiliki peran krusial dalam mengawasi keluar-masuknya pengunjung, kurir, maupun pekerja harian. Selama ini, pencatatan tamu di pos keamanan masih dilakukan secara manual menggunakan buku tulis besar (logbook) dan penukaran kartu identitas (KTP/SIM). Pendekatan manual ini menimbulkan tiga permasalahan utama di lapangan:

        Kesulitan Memantau Tamu Overstay: Saat terjadi pergantian shift jaga, petugas keamanan kesulitan memverifikasi tamu mana saja yang masih berada di dalam area perumahan dan telah melewati batas waktu kunjungan 24 jam.

        Proses Pencarian Lambat: Ketika tamu hendak keluar gerbang untuk menukar KTP atau saat warga menanyakan riwayat kunjungan tertentu, petugas harus membolak-balik halaman buku tulis secara manual satu per satu.

        Rekapitulasi Belum Terotomatisasi: Petugas harus menghitung secara manual jumlah tamu yang masih berada di dalam cluster maupun yang sudah keluar saat menyusun laporan harian.

    B. Bukti Tahap Empathize
        Berdasarkan obrolan singkat dengan petugas keamanan pos, kendala paling sering terjadi pada jam sibuk (siang dan malam hari) ketika banyak tamu dan kurir masuk bersamaan. Petugas mengaku kerepotan mencari baris catatan nama tamu di buku tulis saat hendak mengecek siapa saja yang belum melapor keluar hingga pergantian hari.

2. Solusi dan Batasan Program
    A. Solusi yang Dibangun
    Untuk menyelesaikan permasalahan tersebut, dibangun program berbasis terminal menggunakan bahasa C yang mendigitalisasi buku tamu pos keamanan. Program tidak sekadar menyimpan lalu menampilkan kembali input pengguna, melainkan melakukan pengolahan data secara otomatis:
       
       Program mengambil waktu sistem saat ini secara otomatis (YYYY-MM-DD HH:MM:SS) saat tamu masuk maupun keluar, menghitung selisih durasi kunjungan dalam satuan jam, dan menampilkan peringatan otomatis apabila tamu berstatus masih di dalam selama lebih dari 24 jam (BATAS_JAM).

       Rekapitulasi Status Keamanan: Program menyediakan fitur rekapitulasi yang menghitung total tamu tercatat, jumlah tamu yang masih berada di dalam cluster beserta daftar rinciannya, serta jumlah tamu yang sudah keluar.

       Pengurutan, Pencarian, & Persistensi Data: Program dilengkapi fitur pengurutan prioritas, pencarian berdasarkan nama, penghapusan data dengan konfirmasi, serta penyimpanan otomatis ke berkas lokal data_tamu.csv agar data tetap tersimpan meskipun program ditutup.

    B. Batasan Masalah
        Program berjalan secara luring (offline) di terminal tanpa koneksi internet, basis data eksternal, maupun integrasi perangkat keras seperti kamera CCTV dan palang pintu otomatis (portal gate).

        Penyimpanan menggunakan alokasi memori dinamis (dynamic array of struct) yang dicadangkan ke berkas lokal data_tamu.csv.

        Pencarian data difokuskan pada pencocokan nama tamu secara persis (exact match) yang bersifat peka huruf besar-kecil (case-sensitive).

3. Rancangan Data dan Pembagian Fungsi
    A. Rancangan Struktur Data (struct)
        Program menggunakan satu struktur data utama bernama Tamu yang dikelola secara dinamis menggunakan pointer Tamu *daftar dan fungsi realloc() melalui siapkanSlot() (kapasitas awal 4 elemen dan digandakan 2x lipat setiap kali penuh):

        typedef struct {
            char nama[20];        // Nama tamu
            char blokTujuan[8];   // Nomor blok & rumah tujuan (contoh: "A12")
            char plat[11];        // Nomor plat kendaraan atau "-" jika tanpa kendaraan
            char jamMasuk[20];    // Waktu masuk format "YYYY-MM-DD HH:MM:SS"
            char jamKeluar[20];   // Waktu keluar atau "-" jika masih di dalam
            int status;           // 0 = Masih di dalam cluster, 1 = Sudah keluar
        } Tamu;

    B. Pembagian Tanggung Jawab Fungsi
    Program dirancang secara modular dengan memisahkan tanggung jawab ke dalam 16 fungsi di luar main():

        Manajemen Memori & Data: siapkanSlot() (mengatur alokasi dan realokasi memori dinamis) dan tambahTamu() (menambahkan elemen baru ke array daftar).

        Pengolahan Waktu & Durasi: waktuSekarang() (membaca waktu lokal sistem), keDetik() (mengonversi string tanggal-jam menjadi tipe time_t via mktime), dan lamaDiDalam() (menghitung selisih jam menggunakan difftime).

        Validasi Input & Berkas CSV: bacaTeks() (membaca string via fgets dengan pembersihan buffer stdin dan penolakan input kosong), bacaAngka() (validasi input integer), simpanData() (menulis data ke data_tamu.csv), dan muatData() (membaca data dari data_tamu.csv saat program dimulai).

        Fitur Operasional Utama: tampilkanTamu() (menampilkan daftar beserta peringatan overstay), inputTamu() (alur pendaftaran tamu baru), catatKeluar() (memperbarui jam keluar dan status), urutkanTamu() (pengurutan data), cariTamu() (pencarian nama), tampilkanRekap() (pengolahan statistik keamanan), dan hapusTamu() (penghapusan entri dengan konfirmasi y/n).

4. Penjelasan Algoritma Sorting dan Searching
    A. Algoritma Sorting: Bubble Sort Dua Kriteria (urutkanTamu)

        Cara Kerja: Program membandingkan dua elemen yang bersebelahan (daftar[j] dan daftar[j + 1]) secara berulang. Pertukaran posisi (swap) dilakukan berdasarkan dua tingkat prioritas:

        Prioritas Utama (status): Tamu dengan status == 0 (masih di dalam) ditempatkan di urutan atas sebelum tamu dengan status == 1 (sudah keluar).

        Prioritas Kedua (jamMasuk): Jika kedua tamu memiliki status yang sama, tamu dengan waktu masuk lebih awal (strcmp(daftar[j].jamMasuk, daftar[j + 1].jamMasuk) > 0) ditempatkan lebih atas.

    B. Algoritma Searching: Linear Search (cariTamu)

        Cara Kerja: Program menelusuri elemen array daftar secara berurutan dari indeks 0 hingga jumlah - 1 dan membandingkan atribut nama dengan kata kunci pencarian menggunakan fungsi strcmp(daftar[i].nama, kunci) == 0.

        Alasan Pemilihan: Linear Search dipilih karena:

        Tidak mewajibkan data dalam kondisi terurut berdasarkan nama terlebih dahulu (karena data di lapangan sering diurutkan berdasarkan status dan waktu masuk).

        Mampu menampilkan seluruh riwayat kunjungan apabila satu nama tamu yang sama berkunjung lebih dari satu kali dalam periode pencatatan, berbeda dengan Binary Search standar yang berhenti pada satu indeks temuan pertama.

5. Keterbatasan Program dan Pengembangan Selanjutnya
    
    Meskipun seluruh kebutuhan fungsional pencatatan buku tamu harian telah terpenuhi, program ini masih memiliki beberapa keterbatasan:

    Pencarian Bersifat Exact Match & Case-Sensitive: Pencarian nama saat ini menggunakan strcmp(), sehingga masukan "budi" tidak akan mencocokkan data "Budi", dan belum mendukung pencarian sebagian kata (substring) maupun pencarian berdasarkan plat nomor atau blok tujuan.

    Panjang Karakter Terbatas: Atribut nama dibatasi maksimal 19 karakter, blokTujuan 7 karakter, dan plat 10 karakter sesuai ukuran array char pada struct Tamu.

    Kebergantungan Waktu Sistem: Perhitungan durasi kunjungan dan deteksi overstay bergantung sepenuhnya pada akurasi jam pada sistem komputer lokal yang menjalankan terminal.