# Rancangan: Deteksi Kebocoran Waktu

## 1. Rancangan struct

```c
struct tambahAktivitas {
    int id;
    char namaAktivitas[50];
    char tanggal[20];
    int  kategori;
    int durasiRencana;
    int durasiSebenarnya;
    int jamMulai;
};
```

| atribut          | Tipe | Keterangan                                                                                     |
| ---------------- | ---- | ---------------------------------------------------------------------------------------------- |
| id               | int  | agar tiap catatan mempunyai identitas tetap                                                    |
| namaAktivitas    | char | pengguna menginput aktivitasnya menggunakan HP ("scroll tiktok, nonton youtube");              |
| tanggal          | char | pengguna memasukan keterangan tanggal menggunakan HP ("DD - MM - YYYY")                        |
| kategori         | int  | pengguna memberi tahu kepentingan penggunaan HP ("1. Produktivitas, 2. Hiburan,3. Refreshing") |
| jamMulai         | int  | pengguna memasukkan waktu memulai bermain hp ("dalam 24 jam/ misal = 22 untuk jam 22.00")      |
| durasiRencana    | int  | pengguna merencanakan batas waktu penggunaan HP ("Target : 30 menit")                          |
| durasiSebenarnya | int  | pengguna memasukan waktu setelah menggunakan HP("durasiAktual : 150 menit")                    |

untuk selisihBocor saya tidak memasukan ke struct karena saya akan membuat suatu fungsi(function) yang dimana selisih waktu bocor di dapatkan dari :
selisihBocor = durasiSebenarnya - durasiRencana.

untuk status harian tidak di simpan di struct karena status harian adalah dari perhitungan selisihBocor dari aktivitas dalam satu hari bukan aktivitas keseluruhan pengguna maka dari itu saya tidak memasukan kedalam struct dan akan menggunakan kondisional.

lalu saya akan membuat 8 function yang terdiri dari

## 2. Daftar fungsi

| No  | Fungsi           | Tugas                                                                                                                                                                                                                                                                                                                                               |
| --- | ---------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 1   | Tampilan menu    | saya akan membuat function ini untuk membuat kondisional yang dimana pengguna hanya memilih satu menu dan jika pilihan tidak ada di menu makan akan dilakukan perulangan lagi                                                                                                                                                                       |
| 2   | tambah aktivitas | Fungsi ini mengecek kapasitas array terlebih dahulu. Jika sudah penuh, program menampilkan pesan dan tidak menyimpan data. Jika masih ada tempat, pengguna mengisi nama aktivitas, tanggal, kategori, jam mulai, durasi rencana, dan durasi sebenarnya, lalu data diperiksa oleh fungsi validasi sebelum disimpan. ID dibuat otomatis oleh program. |
| 3   | tampilkan semua  | berfungsi untuk menampilkan semua data agar pengguna bisa melihat berapa banyak waktu yang bocor saat menggunakan HP                                                                                                                                                                                                                                |
| 4   | urutkan durasi   | rencana saya membuat function ini menggunakan sorting untuk mengurutkan kapan waktu yang paling banyak terbuang                                                                                                                                                                                                                                     |
| 5   | hitung rekap     | saya membuat function ini agar saya bisa melihat berapa banyak total setiap kategori dan status saya dalam satu hari                                                                                                                                                                                                                                |
| 6   | hitung selisih   | saya membuat function ini yang berfungsi untuk menghitung kebocoran waktu yang di dapatkan dari durasi sebenarnya di kurangi durasi rencana                                                                                                                                                                                                         |
| 7   | validasi         | saya membuat function ini agar mencegah program memproses input yang salah                                                                                                                                                                                                                                                                          |
| 8   | mencariAktivitas | saya membuat function ini untuk pengguna bisa tahu aktivitas dia dengan hanya mencari misalkan dia mencari ("youtube") maka akan terlhat history dia menggunakan youtube                                                                                                                                                                            |
| 9   | ukuranHuruf      | saya membuat fungsi ini agar komputer bisa membaca dan memproses jika terjadi perbedaan penulisan                                                                                                                                                                                                                                                   |

## 3. pseudocode

### 3.1 MENU UTAMA

MULAI
Jumlah data = 0
id berikutnya = 1
PANGGIL MUAT DATA //FUNCTION
ULANGI

PANGGIL TampilanMenu
BACA PILIHAN

JIKA PILIHAN = 1 MAKA
PANGGIL tambahAktivitas

JIKA TIDAK JIKA PILIHAN = 2 MAKA
PANGGIL tampilkanSemua

JIKA TIDAK JIKA PILIHAN = 3 MAKA
PANGGIL urutkanDurasi

JIKA TIDAK JIKA PILIHAN = 4 MAKA
PANGGIL hitungRekap

JIKA TIDAK JIKA PILIHAN = 5 MAKA
PANGGIL mencariAktivitas

JIKA TIDAK JIKA PILIHAN = 0 MAKA
TAMPILKAN TERIMA KASIH

SELAIN ITU = TAMPILKAN "PILIHAN TIDAK VALID"
SAMPAI PILIHAN = 0

SELESAI

### 3.2 urutkan Durasi (selection sort)
urutkanDurasi (daftarAktivitas, jumlahData)
DEKLARASI :
i, j, dataTerbesar = integer
temp = struct aktivitas 

UNTUK i <- 0 sampai jumlahData -2 LAKUKAN
   dataTerbesar <- i 
    UNTUK j <- i+1 sampai jumlah data -1 LAKUKAN
        JIKA hitungSelisih (daftarAktivitas [j]) > hitungSelisih (daftarAktivitas [dataTerbesar]) MAKA
        dataTerbesar <- j 
        AKHIR JIKA
    AKHIR UNTUK

temp <- daftarAktivitas [dataTerbesar]
    daftarAktivitas[dataTerbesar] <- daftarAktivitas[i]
daftarAktivitas [i] <- temp
AKHIR UNTUK

### 3.3 mencari aktivitas

mencariAktivitas (daftarAktivitas, jumlahData)
DEKLARASI
i = int



baca namaDicari
ditemukan = 0
untuk i dari 0 sampai jumlahData - 1
jika nama aktivitas[i] sama dengan namaDicari maka
tampilkan Aktivitas[i]
ditemukan = 1
jika ditemukan = 0 maka
tampilkan "aktivitas tidak ditemukan"
