# Pengujian: Deteksi Kebocoran Waktu

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|---|---|---|---|---|---|
| 1 | Menu: ketik `0` | Program selesai | "program selesai." | Berhasil | |
| 2 | Pilihan 2 saat data kosong (sebelum data contoh dimuat otomatis) | "belum ada data" | Tercetak | Berhasil | Setelah `muatDatacontoh` ditambahkan, kasus ini tidak bisa diulang |
| 3 | Menu: ketik `9` | "Pilihan tidak valid" | Awalnya "belum dibuat", lalu pesan menempel di garis menu, lalu teks salah. Setelah tiga perbaikan tampil benar | Berhasil (setelah perbaikan) | Cabang `else` tercampur, `\n` hilang, teks pesan salah |
| 4 | Menu: ketik huruf `abc` | Ditolak, menu muncul lagi | Awalnya pencarian terbuka lagi karena `pilihan` memakai nilai lama. Setelah nilai kembalian `scanf` dicek, ditolak | Berhasil (setelah perbaikan) | Gagal pada percobaan pertama |
| 5 | Tambah data dengan nama berspasi ("scroll youtube") | Nama tersimpan utuh | Tersimpan utuh | Berhasil | Memakai `fgets`, bukan `scanf("%s")` |
| 6 | Pilihan 3, lalu lihat selisih | Urut dari terbesar | 120, 120, 25, -30, -40 | Berhasil | Id ikut berpindah bersama datanya |
| 7 | Cari `Youtube` | Ditemukan | Ditemukan [ID: 1] | Berhasil | |
| 8 | Cari `youtube` (huruf kecil) | Ditemukan | Awalnya "tidak ditemukan". Setelah salinan nama diubah ke huruf kecil, ditemukan | Berhasil (setelah perbaikan) | `strstr` membedakan huruf besar dan kecil |
| 9 | Cari `xyz` | "Aktivitas tidak ditemukan." | Tercetak | Berhasil | |
| 10 | Pilihan 4 (rekap) | Rencana 285, aktual 480, bocor 195, status Bocor parah | Sesuai | Berhasil | |
| 11 | Kategori `0` | Ditolak | Awalnya diterima. Setelah batas bawah diperbaiki, ditolak | Berhasil (setelah perbaikan) | Batas bawah salah |
| 12 | Kategori `9` lalu `2` | `9` ditolak, `2` diterima | Sesuai | Berhasil | |
| 13 | Jam mulai `24` lalu `10` | `24` ditolak, `10` diterima | Awalnya pesan tampil tapi data tetap diterima. Setelah diperbaiki, sesuai | Berhasil (setelah perbaikan) | Syarat `if` dan `while` berbeda |
| 14 | Durasi rencana dan aktual `-5` lalu nilai valid | `-5` ditolak | Sesuai | Berhasil | |
| 15 | Input tanggal "11" atau bulan 21 | Ditolak | Diterima | Gagal | Validasi tanggal belum dibuat. Ini keterbatasan program |
| 16 | Status Waspada dan Aman pada rekap | sesuai | | Berhasil | |
| 17 | Kapasitas penuh (100 data) | Pesan "kapasitas data penuh" | | Belum diuji | |
| 18 | Durasi rencana 1441 lalu 1440 | 1441 ditolak, 1440 diterima | Sesuai | Berhasil | |
| 19 | Cari youtube, hasil negatif (data hemat) | Label sesuai arti angka | Awalnya "Waktu terbuang : -30 menit". Setelah diperbaiki: "Status Waktu : Hemat 30 menit" | Berhasil (setelah perbaikan) | Label awalnya tidak membedakan hemat dan terbuang |
| 20 | Judul rekap | Sesuai isi | Judul menyebut "Harian", padahal total seluruh data | Gagal sebagian | Ditulis sebagai keterbatasan |