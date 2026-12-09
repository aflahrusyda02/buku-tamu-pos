Usulan Masalah

## Konteks dan Calon Pengguna
    PosKonteks keamanan gerbang utama di lingkungan perumahan Royal campaka Cluster Botanica.
    Calon Pengguna: Petugas keamanan (satpam) yang mencatat keluar dan masuknya pengunjung, kurir paket atau ojol, dan teknisi.

## Masalah dan Penanganan Saat Ini
    Pencatatan tamu saat ini masih memakai buku tulis manual dan penukaran KTP, sehingga menimbulkan beberapa kendala:
        Sulit Memantau Tamu Overstay. Saat pergantian shift jaga, satpam kesulitan mengecek tamu yang masih berada di dalam cluster melewati batas waktu 24 jam.
        Pencarian Lambat. Satpam harus membolak-balik buku tulis secara manual saat mencari nama tamu untuk mengecek status kunjungan atau saat tamu keluar.
        Perhitungan jumlah tamu yang masih di dalam cluster maupun yang sudah keluar masih dihitung manual dari buku catatan.
        
## Bukti Tahap Empathize
    Berdasarkan obrolan singkat dengan petugas keamanan, antrean dan kesalahan catat sering terjadi pada jam sibuk ketika banyak tamu dan kurir masuk bersamaan. Petugas mengaku kerepotan mencari baris catatan nama tamu di buku tulis saat hendak mengecek siapa saja yang belum melapor keluar hingga pergantian hari.

## Solusi dan Manfaat
    Program berbasis terminal berbahasa C ini mendigitalisasi buku tamu pos keamanan dengan fitur utama:
        Pencatatan Waktu Otomatis & Deteksi Overstay. Mencatat waktu masuk dan keluar secara real-time, menghitung selisih durasi kunjungan, serta menampilkan peringatan jika tamu berada di dalam cluster lebih dari 24jam.
        Rekapitulasi Keamanan. Menampilkan ringkasan total tamu, jumlah tamu yang masih berada di dalam cluster beserta daftar rinciannya, dan jumlah tamu yang sudah keluar.
        Pengurutan, Pencarian, dan Penyimpanan Berkas. Memudahkan pengecekan prioritas tamu yang masih di dalam, pencarian berdasarkan nama, serta penyimpanan data otomatis ke file CSV.

## Batasan Masalah
    Program berjalan offline di terminal tanpa koneksi internet, basis data eksternal.
    Penyimpanan menggunakan alokasi memori dinamis (dynamic array of struct) yang dicadangkan ke berkas lokal data_tamu.csv
    Pencarian data difokuskan pada pencocokan nama tamu secara persis.

## Rencana Struktur Data, Sorting, dan Searching
    Struktur Data (struct Tamu). Menyimpan atribut nama, blokTujuan, plat, jamMasuk, jamKeluar, dan status (0: Di dalam, 1: Sudah keluar).
    Sorting (Bubble Sort Mandiri). Mengurutkan daftar tamu dengan memprioritaskan tamu yang masih berada di dalam cluster terlebih dahulu (status == 0), lalu diurutkan berdasarkan waktu masuk paling awal (jamMasuk terlama).
    Searching (Linear Search Mandiri). Mencari data kunjungan tamu berdasarkan nama tamu (strcmp) untuk melihat blok tujuan, jam masuk, dan status keberadaannya.