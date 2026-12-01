# Rancangan: Deteksi Kebocoran Waktu

## 1. Rancangan struct

```c
struct Aktivitas {
    int id;
    char namaAktivitas[50];
    char tanggal[20];
    int  kategori;
    int durasiRencana;
    int durasiSebenarnya;
    int jamMulai;
};
```

|      atribut    |Tipe|                      Keterangan                        |
|     -------     |----|                      ----------                        |

|      id         | int |          agar tiap catatan mempunyai identitas tetap  |

| namaAktivitas   | char |    pengguna menginput aktivitasnya menggunakan HP    |  
                                    ("scroll tiktok, nonton youtube");
| tanggal         | char | pengguna memasukan keterangan tanggal menggunakan HP |
                                        ("DD - MM - YYYY")
| kategori        | int |      pengguna memberi tahu kepentingan penggunaan HP  |
                             ("1. Produktivitas, 2. Hiburan,3. Refreshing")
|  jamMulai       | int |         pengguna memasukkan waktu memulai bermain hp  |
                            ("dalam 24 jam/ misal = 22 untuk jam 22.00")
| durasiRencana   | int |      pengguna merencanakan batas waktu penggunaan HP  |
                                         ("Target : 30 menit")
|durasiSebenarnya | int |  pengguna memasukan waktu setelah menggunakan HP      |
                                     ("durasiAktual : 150 menit")

untuk selisihBocor saya tidak memasukan ke struct karena saya akan membuat suatu fungsi(function) yang dimana selisih waktu bocor di dapatkan dari :
selisihBocor = durasiSebenarnya - durasiRencana.

untuk status harian tidak di simpan di struct karena status harian adalah dari perhitungan selisihBocor dari aktivitas dalam satu hari bukan aktivitas keseluruhan pengguna maka dari itu saya tidak memasukan kedalam struct dan akan menggunakan kondisional.
