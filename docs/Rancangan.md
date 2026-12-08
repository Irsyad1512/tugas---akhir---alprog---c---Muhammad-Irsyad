# Rancangan: Deteksi Kebocoran Waktu

## 1. Rancangan struct

```c
typedef struct
{
    char namaAktivitas[50];
    int kategori;
    int jamMulai;
    char tanggal[20];
    int durasiRencana;
    int durasiSebenarnya;
    int id;
} variableAktivitas;
```

| Atribut | Tipe | Keterangan |
|---|---|---|
| id | int | Agar tiap catatan mempunyai identitas tetap. Dibuat otomatis oleh program |
| namaAktivitas | char[50] | Pengguna menginput aktivitas yang dilakukan di HP, misalnya "scroll tiktok" atau "nonton youtube" |
| tanggal | char[20] | Pengguna memasukkan tanggal kejadian, format DD-MM-YYYY |
| kategori | int | Pengguna memilih kategori penggunaan HP: 1 = Refreshing, 2 = Produktivitas, 3 = Hiburan |
| jamMulai | int | Pengguna memasukkan jam mulai dalam format 24 jam (0-23), misalnya 22 untuk pukul 22.00 |
| durasiRencana | int | Target durasi penggunaan HP dalam menit, misalnya 30 |
| durasiSebenarnya | int | Durasi nyata penggunaan HP dalam menit, misalnya 150 |

Data disimpan dalam array of struct `variableAktivitas daftarAktivitas[100]` di dalam `main`, dengan kapasitas 100 data. Array diletakkan di dalam `main` supaya tidak dapat diubah tanpa sengaja oleh fungsi yang tidak diberi array itu.

**Selisih bocor tidak disimpan di struct.** Selisih adalah hasil hitungan dari dua atribut lain, sehingga dihitung oleh fungsi `hitungSelisih`:

```
selisihBocor = durasiSebenarnya - durasiRencana
```

Selisih negatif dibiarkan, artinya aktivitas selesai lebih cepat dari rencana (hemat waktu).

**Status tidak disimpan di struct.** Status adalah hasil olahan dari total selisih, bukan milik satu aktivitas, sehingga ditentukan di fungsi `hitungRekap` dengan percabangan. Karena waktu terbatas, rekap dihitung dari seluruh data (status keseluruhan), bukan per hari.

Batas status berdasarkan total bocor:

| Total bocor | Status |
|---|---|
| 60 menit atau kurang | Aman |
| 61 sampai 180 menit | Waspada |
| Lebih dari 180 menit | Bocor parah |

Batas atas 180 menit mengacu pada acuan screen time rekreasi maksimal 3 jam per hari dari pedoman gerak 24 jam Kanada untuk orang dewasa. Angka 60 menit adalah pilihan saya sendiri.

## 2. Daftar fungsi

Program memakai 9 fungsi buatan sendiri di luar `main`:

| No | Fungsi | Tugas |
|---|---|---|
| 1 | `tampilkanMenu` | Menampilkan menu dan membaca pilihan. Jika input bukan angka, pilihan dianggap tidak valid |
| 2 | `muatDatacontoh` | Mengisi 5 data contoh dan mengembalikan jumlah data yang diisi |
| 3 | `inputAktivitas` | Meminta pengguna mengisi nama, kategori, jam mulai, tanggal, durasi rencana, dan durasi sebenarnya. Kategori, jam mulai, dan durasi divalidasi dengan perulangan `do-while` sampai nilainya masuk rentang. ID diberikan dari luar. Pengecekan kapasitas array penuh dilakukan di `main` sebelum fungsi ini dipanggil |
| 4 | `hitungSelisih` | Menghitung durasi sebenarnya dikurangi durasi rencana untuk satu aktivitas |
| 5 | `tampilkanSemua` | Menampilkan semua data (id, nama, selisih). Jika data kosong, menampilkan "belum ada data" |
| 6 | `urutkanSelisih` | Mengurutkan data dari selisih terbesar ke terkecil dengan selection sort, sehingga "pencuri waktu" terbesar tampil paling atas |
| 7 | `hitungRekap` | Menghitung total rencana, total sebenarnya, dan total bocor, lalu menentukan status Aman, Waspada, atau Bocor parah |
| 8 | `hurufKecil` | Mengubah teks menjadi huruf kecil agar pencarian tidak membedakan huruf besar dan kecil |
| 9 | `cariAktivitas` | Mencari aktivitas berdasarkan kata kunci dengan linear search, lalu menampilkan semua yang cocok beserta selisihnya |

## 3. Pseudocode

### 3.1 Menu utama

```
MULAI
  jumlahData = 0
  idBerikutnya = 1
  jumlahData = PANGGIL muatDatacontoh
  idBerikutnya = jumlahData + 1
  ULANGI
    pilihan = PANGGIL tampilkanMenu
    JIKA pilihan = 1 MAKA
      JIKA jumlahData < 100 MAKA
        simpan hasil inputAktivitas ke daftarAktivitas[jumlahData]
        jumlahData = jumlahData + 1
        idBerikutnya = idBerikutnya + 1
      SELAIN ITU
        TAMPILKAN "kapasitas data penuh"
    JIKA TIDAK, pilihan = 2 MAKA
      PANGGIL tampilkanSemua
    JIKA TIDAK, pilihan = 3 MAKA
      PANGGIL urutkanSelisih
      PANGGIL tampilkanSemua
    JIKA TIDAK, pilihan = 4 MAKA
      PANGGIL hitungRekap
    JIKA TIDAK, pilihan = 5 MAKA
      PANGGIL cariAktivitas
    JIKA TIDAK, pilihan = 0 MAKA
      TAMPILKAN "program selesai"
    SELAIN ITU
      TAMPILKAN "pilihan tidak valid"
  SAMPAI pilihan = 0
SELESAI
```

### 3.2 urutkanSelisih (selection sort)

```
urutkanSelisih(daftarAktivitas, jumlahData)
DEKLARASI:
  i, j, dataTerbesar = integer
  temp = variableAktivitas

UNTUK i <- 0 sampai jumlahData - 2 LAKUKAN
  dataTerbesar <- i
  UNTUK j <- i + 1 sampai jumlahData - 1 LAKUKAN
    JIKA hitungSelisih(daftarAktivitas[j]) > hitungSelisih(daftarAktivitas[dataTerbesar]) MAKA
      dataTerbesar <- j
    AKHIR JIKA
  AKHIR UNTUK
  temp <- daftarAktivitas[dataTerbesar]
  daftarAktivitas[dataTerbesar] <- daftarAktivitas[i]
  daftarAktivitas[i] <- temp
AKHIR UNTUK
```

### 3.3 cariAktivitas (linear search)

```
cariAktivitas(daftarAktivitas, jumlahData)
DEKLARASI:
  i = integer
  kataKunci, namaKecil = teks

JIKA jumlahData = 0 MAKA
  TAMPILKAN "belum ada data"
  keluar dari fungsi
BACA kataKunci
ubah kataKunci ke huruf kecil (PANGGIL hurufKecil)
ditemukan = 0
UNTUK i <- 0 sampai jumlahData - 1 LAKUKAN
  salin nama daftarAktivitas[i] ke namaKecil
  ubah namaKecil ke huruf kecil (PANGGIL hurufKecil)
  JIKA namaKecil mengandung kataKunci MAKA
    TAMPILKAN daftarAktivitas[i]
    ditemukan = 1
  AKHIR JIKA
AKHIR UNTUK
JIKA ditemukan = 0 MAKA
  TAMPILKAN "aktivitas tidak ditemukan"
```

Pencarian tidak berhenti di temuan pertama, karena tujuannya melihat semua riwayat satu aktivitas. Nama aslinya tidak diubah. Yang diubah ke huruf kecil hanya salinannya.

## 4. Kendala dan perbaikan

Pada awalnya, fungsi `urutkanSelisih` tidak mencetak apa pun dan data tidak berubah urutannya. Penyebabnya perulangan dalam memakai syarat `j <= i-1`, sehingga untuk `i = 0` perulangan tidak pernah berjalan satu kali pun. Saya menemukannya dengan menelusuri nilai `i` dan `j` pada tabel uji. Perbaikannya mengganti syarat menjadi `j <= jumlah - 1`, sesuai pseudocode.

Sebelum: `for(int j = i+1; j <= i-1; j++)`
Sesudah: `for(int j = i+1; j <= jumlah -1; j++)`