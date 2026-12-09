# Penggunaan AI

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah susunan kerangka fungsi dan md; bagian yang terpengaruh adalah hasil programnya rapih dan minim kesalahan; kontribusi saya adalah mengembangkan kerangka yang diberikan menjadi program yang sesuai dengan keinginan saya; dan cara saya memeriksa hasilnya adalah menjalankan program, menguji 6 kasus uji di pengujian.md, memastikan saya bisa menjelaskan tiap fungsi.

## Interaksi 1
- **Prompt:** "tapi itu sorting nya jam masuk doang y?"
- **Ringkasan keluaran:** Iya, sortingnya cuma berdasarkan jam masuk, dari yang paling awal ke paling akhir. Ini terlihat di urutkanTamu(), di bagian perbandingan. Saran : Tampilkan yang masih di dalam ada di atas, lalu yang sudah keluar, dan di dalam tiap kelompok diurutkan berdasarkan jam masuk. Tanpa urutan kedua itu, urutan di dalam kelompok bisa acak setelah beberapa kali diurutkan.
- **Diterima** saya menerima masukan dan bantuan untuk opsi sorting menggunakan status tamu, jadi saya ubah isi dari fungsi urutkanTamu
- **Cara memeriksa:** jalankan program di terminal, dan berhasil

## Interaksi 2
- **Prompt:** "apakah fungsi catatKeluar saya sudah benar?"
- **Ringkasan keluaran:** "Strukturnya benar, tapi dua baris isiannya salah, dan keduanya akan gagal dikompilasi. Jangan lupa, dua perbaikan dari tadi:
Di tambahTamu: daftar[jumlah].status = 0; (tanpa strcpy).
catatKeluar harus ada di atas main, kalau tidak compiler tidak menemukannya."
- **Diterima :** saya menerima masukan dan koreksi hasil AI
- **Cara memeriksa:** jalankan program di terminal, dan berhasil

## Interaksi 3
- **Prompt:** "hmmm, kalau misal nya aku mau tambah fitur hapus tamu dari daftar bisa, waktu masuk dan keluarnya real time, trus kayak ada semacam penyimpanannya gitu daftar tamunya di csv, bisa?"
- **Ringkasan keluaran:** "Soal menyebut edit/hapus dan penyimpanan file itu opsional, dan fitur tambahan tidak diperlukan untuk nilai maksimal."
- **ditolak:** saya menolak masukan dari AI, karena saya merasa fitur tersebut tetap diperlukan
- **Cara memeriksa:** -

## Sumber belajar lain
- materi kuliah ALPRO
- diskusi dengan AI
- situs https://www.w3schools.com/c/ 