# Laporan Akhir: Deteksi Kebocoran Waktu

**Nama / Kelas:** Muhammad Irsyad / MKB 1.A
**Mata kuliah:** Algoritma dan Pemrograman C

## 1. Analisis masalah

**Konteks dan pengguna.** Masalah terjadi saat waktu luang di rumah atau kos, bahkan di tempat yang seharusnya produktif seperti kampus atau meja belajar, terutama pada sore dan malam hari. Pengguna utama adalah saya sendiri, seorang mahasiswa yang sering memakai HP untuk hiburan lalu lupa waktu. Masalah serupa kemungkinan juga dialami mahasiswa lain dengan kebiasaan mirip, tetapi hal ini belum saya konfirmasi.

**Masalah dan cara saat ini.** Hampir setiap hari saya berniat memakai HP hanya sebentar, misalnya 30 menit untuk refreshing, tetapi berlanjut sampai berjam-jam. Akibatnya waktu belajar dan pengerjaan tugas berkurang. Saat ini saya hanya mengandalkan niat dan sering menunda dengan berkata "5 menit lagi". Saya belum pernah memakai fitur pengatur waktu aplikasi, sehingga saya tidak tahu berapa lama waktu saya sebenarnya terbuang.

**Bukti tahap empathize.** Pada suatu malam setelah kuliah, saya berniat membuka TikTok sekitar 30 menit sebelum mengerjakan tugas. Setiap kali ingin berhenti, saya berpikir "5 menit lagi". Ternyata saya baru berhenti setelah sekitar 3 jam, sehingga tugas baru dikerjakan larut malam. Saya menyesal, tetapi kejadian serupa terulang hampir setiap hari. Bukti ini berasal dari pengamatan diri sendiri.

## 2. Solusi dan batasan

**Solusi.** Program terminal berbahasa C yang mencatat aktivitas penggunaan HP (nama aktivitas, tanggal, kategori, jam mulai, durasi rencana, dan durasi sebenarnya). Program menghitung selisih antara rencana dan kenyataan, yang saya sebut kebocoran waktu. Selisih positif berarti waktu terbuang, selisih negatif berarti hemat waktu. Informasi yang dihasilkan:

- daftar semua aktivitas beserta status waktunya (terbuang atau hemat),
- urutan aktivitas dari waktu terbuang terbesar (hasil sorting),
- riwayat aktivitas tertentu berdasarkan kata kunci (hasil searching),
- rekap total rencana, total sebenarnya, total waktu terbuang, dan status Aman, Waspada, atau Bocor parah.

Bagian masalah yang dibantu adalah ketidaktahuan tentang berapa waktu yang sebenarnya terbuang.

**Batasan.** Program membantu menyadarkan dan mengukur, bukan menghentikan kebiasaan secara otomatis. Pencatatan dilakukan manual sehingga hasilnya bergantung pada kejujuran pengguna. Program tidak membaca screen time otomatis, tidak memblokir aplikasi, tidak memberi notifikasi, dan tidak menyimpan data ke file.

## 3. Rancangan data

Data disimpan dalam array of struct `variableAktivitas daftarAktivitas[100]` yang dideklarasikan di dalam `main` dengan kapasitas 100 data.

| Atribut | Tipe | Keterangan |
|---|---|---|
| id | int | Nomor unik, dibuat otomatis oleh program |
| namaAktivitas | char[50] | Nama aktivitas, misalnya "scroll tiktok" |
| tanggal | char[20] | Tanggal kejadian, format DD-MM-YYYY |
| kategori | int | 1 = Refreshing, 2 = Produktivitas, 3 = Hiburan |
| jamMulai | int | Jam mulai 0-23 |
| durasiRencana | int | Target durasi dalam menit |
| durasiSebenarnya | int | Durasi nyata dalam menit |

**Keputusan rancangan:**

- *Selisih tidak disimpan di struct.* Selisih adalah hasil hitungan dari `durasiSebenarnya - durasiRencana`, sehingga dihitung oleh fungsi `hitungSelisih` agar tidak mungkin berbeda dari durasi aslinya. Selisih negatif dibiarkan supaya terlihat aktivitas yang hemat waktu.
- *Status tidak disimpan di struct.* Status adalah hasil olahan dari total selisih, bukan milik satu aktivitas, sehingga ditentukan di `hitungRekap` dengan percabangan.
- *Kategori berupa angka pilihan* agar penulisannya seragam.
- *Array diletakkan di `main`* supaya hanya fungsi yang diberi array itu yang dapat mengubahnya.

**Batas status** (total waktu terbuang): 60 menit atau kurang = Aman, 61 sampai 180 menit = Waspada, lebih dari 180 menit = Bocor parah. Batas 180 menit mengacu pada acuan screen time rekreasi maksimal 3 jam per hari dalam pedoman gerak 24 jam Kanada untuk orang dewasa. Angka 60 menit adalah pilihan saya sendiri. Acuan 3 jam itu menyangkut total screen time rekreasi, bukan kelebihan dari rencana, sehingga status ini hanyalah patokan, bukan penilaian medis.

## 4. Pembagian fungsi

| No | Fungsi | Tanggung jawab |
|---|---|---|
| 1 | `tampilkanMenu` | Menampilkan menu dan membaca pilihan. Input bukan angka dianggap tidak valid |
| 2 | `muatDatacontoh` | Mengisi 5 data contoh dan mengembalikan jumlahnya |
| 3 | `inputAktivitas` | Membaca satu aktivitas dan memvalidasi kategori, jam mulai, dan durasi dengan `do-while` |
| 4 | `hitungSelisih` | Menghitung selisih satu aktivitas |
| 5 | `tampilkanSemua` | Menampilkan semua data beserta status waktunya |
| 6 | `urutkanSelisih` | Mengurutkan data dari selisih terbesar (selection sort) |
| 7 | `hitungRekap` | Menghitung total dan menentukan status |
| 8 | `hurufKecil` | Mengubah teks ke huruf kecil untuk pencarian |
| 9 | `cariAktivitas` | Mencari aktivitas berdasarkan kata kunci (linear search) |

Pengecekan kapasitas array dilakukan di `main` sebelum `inputAktivitas` dipanggil.

## 5. Algoritma

**Menu utama.** Program menyiapkan data contoh, lalu mengulang: tampilkan menu, baca pilihan, jalankan fitur yang dipilih, sampai pilihan 0. Pilihan di luar 0 sampai 5 dan input bukan angka ditolak dengan pesan "pilihan tidak valid". Pseudocode lengkap ada di `docs/rancangan.md`.

**Selection sort (`urutkanSelisih`).** Pada setiap putaran `i`, program mencari data dengan selisih terbesar di antara posisi `i` sampai terakhir, lalu menukarnya ke posisi `i` memakai satu variabel penampung `temp` bertipe struct. Setiap putaran menetapkan satu posisi secara final, sehingga bagian depan array tidak diperiksa lagi. Untuk `n` data diperlukan `n - 1` putaran. Contoh penelusuran pada `[40, 90, 10, 70]`: `[90, 40, 10, 70]`, lalu `[90, 70, 10, 40]`, lalu `[90, 70, 40, 10]`.

**Linear search (`cariAktivitas`).** Kata kunci dan salinan setiap nama aktivitas diubah ke huruf kecil, lalu program memeriksa data satu per satu dari awal sampai akhir dengan `strstr`. Setiap data yang cocok ditampilkan. Jika tidak ada yang cocok, ditampilkan pesan "tidak ditemukan". Nama asli tidak diubah, hanya salinannya.

## 6. Alasan memilih algoritma

**Selection sort.** saya menggunakan selection sort karena saya hanya memakai sedikit data dan juga logika dasar yang mudah di pahami

**Linear search.** karena program saya tidak perlu mengurutkan data terlebih dahulu. Pencarian dilakukan berdasarkan kata kunci yang cocok dengan sebagian nama, bukan kunci yang sama persis, dan data tidak terurut berdasarkan nama, sehingga binary search tidak cocok. Tujuannya melihat seluruh riwayat satu aktivitas, jadi perulangan tidak berhenti pada temuan pertama. Kelemahannya, waktunya sebanding dengan jumlah data, tetapi dengan maksimal 100 data hal itu tidak terasa.

## 7. Pengujian

Pengujian mencakup lebih dari enam kasus: alur normal, data kosong, pencarian ditemukan dan tidak ditemukan, pengurutan dari data tidak teratur, serta validasi menu, kategori, jam mulai, dan durasi. Beberapa kasus awalnya gagal lalu diperbaiki: pilihan 9 yang bercampur dengan "belum dibuat", input huruf di menu, pencarian yang membedakan huruf besar dan kecil, validasi kategori 0, dan validasi jam mulai. Kasus yang masih gagal adalah validasi tanggal, dan label pada hasil pencarian. Kasus kapasitas penuh belum diuji langsung. Tabel lengkap ada di `docs/pengujian.md`.

## 8. Keterbatasan

- Status dihitung dari seluruh data, bukan per hari.
- Tanggal tidak divalidasi.
- Mengetik huruf pada isian angka (kategori, jam, durasi) dapat membuat program berputar tanpa henti.
- Data hilang saat program ditutup karena tidak disimpan ke file.
- Hasil bergantung pada kejujuran pengguna.

## 9. Penggunaan bantuan

AI dipakai untuk menjelaskan konsep, memeriksa kode, dan membantu menyusun kalimat dokumen. Sebuah fungsi juga pernah saya salin dari alat AI lain di akhir pengerjaan. Rincian lengkapnya ada di `docs/penggunaan-ai.md`.