# Pengujian: Deteksi Kebocoran Waktu

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|---|---|---|---|---|---|
| 1 | Menu: ketik `0` | Program selesai | Tercetak "program selesai." | Berhasil | |
| 2 | Menu: ketik `3` | Pesan "belum dibuat" | Tercetak "belum dibuat" | Berhasil | Fitur 3 memang belum dibuat saat uji |
| 3 | Menu: ketik `9` (percobaan 1) | Pesan "pilihan tidak valid" | Tercetak "belum dibuat" | Gagal | Pilihan 9 dan fitur belum jadi masuk cabang `else` yang sama. Diperbaiki dengan menambah `else if` untuk pilihan 2-5 |
| 4 | Menu: ketik `9` (setelah perbaikan) | Pesan "pilihan tidak valid" | Tercetak, tapi menempel di garis menu | Berhasil sebagian | Tidak ada `\n` di akhir pesan. Diperbaiki, lalu rapi |
| 5 | Pilihan 2 saat data kosong | "Belum ada data" | (belum diuji) | | |
| 6 | Tambah data lalu tampilkan | Data tampil, selisih benar | (belum diuji) | | |
| 7 | Cari nama yang ada | Data ditemukan | (belum diuji) | | |
| 8 | Cari nama yang tidak ada | Pesan tidak ditemukan | (belum diuji) | | |
| 9 | Urutkan data yang acak | Urut dari selisih terbesar | (belum diuji) | | |
| 10 | Input validasi (durasi negatif, jam 30) | Ditolak | (belum diuji) | | |


# Pengujian: Deteksi Kebocoran Waktu

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|---|---|---|---|---|---|
| 1 | Menu: ketik `0` | Program selesai | Tercetak "program selesai." | Berhasil | |
| 2 | Menu: ketik `3` | Pesan "belum dibuat" | Tercetak "belum dibuat" | Berhasil | Fitur 3 memang belum dibuat saat uji |
| 3 | Menu: ketik `9` (percobaan 1) | "Pilihan tidak valid" | Tercetak "belum dibuat" | Gagal | Pilihan 9 dan fitur belum jadi masuk cabang `else` yang sama. Diperbaiki dengan menambah `else if` untuk pilihan 3-5 |
| 4 | Menu: ketik `9` (percobaan 2) | Pesan tampil di barisnya sendiri | Pesan menempel di garis menu | Gagal sebagian | Tidak ada `\n` di akhir pesan. Diperbaiki |
| 5 | Menu: ketik `9` (percobaan 3) | "Pilihan tidak valid" | Tercetak "tampilan tidak valid" | Gagal | Teks pesan salah. Diperbaiki, hasil uji ulang belum dicatat |
| 6 | Pilihan 2 saat data kosong | Pesan "Belum ada data" | Tercetak "belum ada data" | Berhasil | |
| 7 | Tambah aktivitas dengan nama berspasi ("scroll tiktok") | Nama tersimpan utuh | Nama tampil utuh | Berhasil | Memakai `fgets`, bukan `scanf("%s")` |
| 8 | Tambah 2 data, lalu pilihan 2 | Dua data tampil, tiap data satu baris | Dua data tampil, tapi menempel dalam satu baris | Berhasil sebagian | `\n` di perulangan belum ada. Diperbaiki, hasil uji ulang belum dicatat |
| 9 | Input tanggal "11" (bukan format DD-MM-YYYY) | Ditolak | Diterima | Gagal | Validasi tanggal belum dibuat |
| 10 | Kapasitas penuh (100 data) | Pesan "kapasitas data penuh" | | | Belum diuji |
| 11 | Menu: ketik huruf `a` | Ditolak, program tidak macet | | | Belum diuji, nilai kembalian `scanf` belum dicek |
| 12 | Selisih: rencana 30, aktual 180 | +150 | | | Belum ditampilkan di tabel |
| 13 | Selisih: rencana 60, aktual 40 | -20 | | | Belum ditampilkan di tabel |
| 14 | Cari nama yang ada | Data ditemukan | | | Fitur belum dibuat |
| 15 | Cari nama yang tidak ada | "Tidak ditemukan" | | | Fitur belum dibuat |
| 16 | Urutkan data yang acak | Urut dari selisih terbesar | | | Fitur belum dibuat |
| 17 | Input durasi negatif / jam 30 | Ditolak | | | Validasi belum dibuat |


saat menginput bulan 21 satu komputer msaih menjalankan yang dimana program salah