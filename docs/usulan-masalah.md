# Usulan Masalah:

# Deteksi Kebocoran Waktu

## **Nama / Kelas:** Muhammad Irsyad / MKB 1.A

## 1. Konteks dan pengguna

Masalah terjadi saat waktu luang di rumah atau kos, bahkan di tempat produktif seperti kampus atau meja belajar, terutama pada sore dan malam hari. Pengguna utama adalah saya sendiri sebagai mahasiswa yang sering menggunakan handphone untuk hiburan lalu lupa waktu. Masalah serupa kemungkinan juga dialami mahasiswa lain dengan kebiasaan mirip, tetapi hal ini belum saya konfirmasi.

## 2. Masalah dan cara saat ini

Hampir setiap hari saya berniat memakai HP hanya sebentar, misalnya 30 menit untuk refreshing, tetapi berlanjut sampai berjam-jam. Akibatnya waktu belajar dan pengerjaan tugas berkurang. Saat ini saya hanya mengandalkan niat dan sering menunda dengan berkata "5 menit lagi". Saya belum pernah menggunakan fitur pengatur waktu aplikasi, sehingga saya tidak tahu berapa lama waktu saya terbuang.

## 3. Bukti tahap empathize

**Pengamatan diri sendiri:** Pada suatu malam setelah kuliah, saya berniat membuka TikTok sekitar 30 menit untuk refreshing sebelum mengerjakan tugas. Setiap kali ingin berhenti, saya berpikir "5 menit lagi". Ternyata saya baru berhenti setelah sekitar 3 jam, sehingga tugas baru dikerjakan larut malam. Saya menyesal, tetapi kejadian serupa terulang hampir setiap hari.

## 4. Solusi dan manfaat

Saya membuat program terminal berbahasa C untuk mencatat aktivitas penggunaan handphone (nama aktivitas,tanggal pengunaan , kategori, durasi rencana, durasi sebenarnya, dan jam mulai). Program menghitung selisih antara rencana dan kenyataan, yang saya sebut kebocoran waktu. Bagian masalah yang dibantu adalah ketidaktahuan tentang berapa lama waktu yang terbuang, sekaligus mendorong pengguna untuk lebih introspeksi diri.

Informasi yang dihasilkan:

- total waktu terbuang (waktu bocor).
- tanggal penggunaan.
- aktivitas yang paling besar membocorkan waktu (hasil pengurutan).
- riwayat satu aktivitas tertentu (hasil pencarian).
- status harian dan saran.

Manfaatnya, dengan melihat angka nyata, saya menjadi sadar kapan waktu terbuang dan dapat menetapkan target yang lebih realistis untuk menguranginya. Program ini bertujuan menyadarkan dan mengukur, bukan menghentikan kebiasaan secara otomatis.

## 5. Batasan

Pencatatan dilakukan manual sehingga hasilnya bergantung pada kejujuran saya saat mengisi. Program tidak membaca screen time otomatis, tidak memblokir aplikasi, tidak ada notifikasi atau alarm, tanpa GUI dan internet. Penyimpanan ke file bersifat opsional.

## 6. Rencana data

Array of struct `Aktivitas` berkapasitas 100 data dengan atribut: id, namaAktivitas, tanggal, kategori, durasiRencana (menit), durasiSebenarnya (menit), jamMulai (0-23). Disediakan 5-6 data contoh anonim (Terbuang 120, 120, 25, lalu Hemat 30, 30, 40) . Validasi: durasi tidak negatif dan tidak lebih dari 1440, jam 0-23, kapasitas penuh, data kosong, dan pilihan menu salah.

## 7. Rencana sorting dan searching

- **Sorting:** selection sort berdasarkan selisih (durasiSebenarnya dikurangi durasiRencana) dari terbesar, agar "pencuri waktu" terbesar tampil paling atas. Dipilih karena data sedikit dan algoritmanya mudah dijelask   an.
- **Searching:** linear search berdasarkan nama aktivitas, untuk melihat riwayat kebocoran satu aktivitas. saya memilih linear search karena data tidak perlu diurutkan terlebih dahulu.
