# Deteksi Kebocoran Waktu

**Nama / Kelas:** Muhammad Irsyad / MKB 1.A

## Ringkasan
**Masalah dan pengguna.** Masalah terjadi saat waktu luang di rumah atau kos, bahkan di tempat yang seharusnya produktif seperti kampus atau meja belajar, terutama pada sore dan malam hari. Pengguna utama adalah saya sendiri, seorang mahasiswa yang sering memakai HP untuk hiburan lalu lupa waktu. Masalah serupa kemungkinan juga dialami mahasiswa lain dengan kebiasaan mirip, tetapi hal ini belum saya konfirmasi.

**Solusi.** Saya membuat program terminal berbahasa C untuk mencatat aktivitas penggunaan HP (nama aktivitas, tanggal, kategori, durasi rencana, durasi sebenarnya, dan jam mulai). Program menghitung selisih antara rencana dan kenyataan, yang saya sebut kebocoran waktu. Selisih positif berarti waktu terbuang, selisih negatif berarti hemat waktu. Program juga mengurutkan aktivitas dari waktu terbuang terbesar, mencari aktivitas berdasarkan kata kunci, dan menampilkan rekap beserta status Aman, Waspada, atau Bocor parah. Bagian masalah yang dibantu adalah ketidaktahuan tentang berapa lama waktu yang sebenarnya terbuang.

**Batasan.** Program membantu menyadarkan dan mengukur, bukan menghentikan kebiasaan secara otomatis. Pencatatan manual, data tidak tersimpan ke file, dan status dihitung dari seluruh data, bukan per hari.

## Fitur dan pemetaan konsep
| Konsep | Lokasi |
|---|---|
| Array of struct | `variableAktivitas daftarAktivitas[100]` di `main`, struct di `src/main.c` |
| Sorting (selection sort) | fungsi `urutkanSelisih` di `src/main.c` |
| Searching (linear search) | fungsi `cariAktivitas` di `src/main.c` |
| Fungsi lain | `tampilkanMenu`, `muatDatacontoh`, `inputAktivitas`, `hitungSelisih`, `tampilkanSemua`, `hitungRekap`, `hurufKecil` |

## Cara menjalankan
- Lingkungan: (tulis sistem operasi dan compilernya, misalnya Windows, GCC 6.3.0 MinGW)
- Kompilasi: `gcc -Wall -Wextra -std=c11 src/main.c -o main.exe`
- Jalankan: `.\main.exe`
- Contoh penggunaan: pengguna memerintahkan sistem untuk melakukan apa dengan mengetikan angka 1 - 5 di menu 

## Dokumen
- [Usulan masalah](docs/usulan-masalah.md)
- [Rancangan](docs/rancangan.md)
- [Laporan](docs/laporan.md)
- [Pengujian](docs/pengujian.md)
- [Catatan proses](docs/catatan-proses.md)
- [Penggunaan AI](docs/penggunaan-ai.md)

## Video presentasi
Link youtube presentasi = (https://youtu.be/1CErZXK3pqk)

## Keterbatasan
Rekap keseluruhan data buka perhari
Tanggal tidak divalidasi 
Mengetik huruf di isian angka (kategori, jam, durasi) membuat program berputar tanpa henti.
Data tidak tersimpan ke file, hilang saat program ditutup.

## Sumber
**Youtube**
Belajar sorting (https://youtube.com/watch?v=CIl-qRH7-5I&si=uJ3rJ8G8DbeK96aG)
Belajar searching (https://youtube.com/watch?v=hJGfbxlVM3E&si=geQNCukD6CM3NpXZ)
Belajar Array of struct (https://youtube.com/watch?v=nY0QK3CTRzI&si=XKud_71CUmtXrnBm)