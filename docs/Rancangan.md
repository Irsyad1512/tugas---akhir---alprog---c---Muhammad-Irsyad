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

## 5. Cuplikan Kode Non-Final (Tahap Progres)

Berikut adalalah kode non final ku pada tahap progres sebelum penyempurnaan validasi `do-while` dan pemformatan status keluaran akhir:
```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>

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
        
int tampilkanMenu(){
    int pilihan;
    int c;
    printf("\n======================================================\n");
    printf("                    SILAHKAN PILIH                     \n ");
    printf("=======================================================\n");
    printf(" 1. Tambah Aktivitas\n");
    printf(" 2. Tampilkan Semua Aktivitas\n");  
    printf(" 3. Urutkan Durasi Bocor\n");
    printf(" 4. Hitung Rekap Aktivitas & Status Harian\n");
    printf(" 5. Cari Aktivitas\n");
    printf(" 0. Keluar\n");
    printf("masukan pilihan mu :");
    scanf("%d",&pilihan);
    while ((c = getchar()) != '\n' && c != EOF);
  
    return pilihan;
}

int muatDatacontoh (variableAktivitas daftar[]){
    daftar[0].id = 1;
    strcpy(daftar[0].namaAktivitas,"nonton Youtube");
    daftar[0].kategori = 1;
    daftar[0].jamMulai = 20;
    strcpy(daftar[0].tanggal,"12-10-2026");
    daftar[0].durasiRencana = 30;
    daftar[0].durasiSebenarnya = 150;

    daftar[1].id = 2;
    strcpy(daftar[1].namaAktivitas,"nonton instagram");
    daftar[1].kategori = 3;
    daftar[1].jamMulai = 12;
    strcpy(daftar[1].tanggal,"13-11-2026");
    daftar[1].durasiRencana = 120;
    daftar[1].durasiSebenarnya = 80;

    daftar[2].id = 3;
    strcpy(daftar[2].namaAktivitas,"main game");
    daftar[2].kategori = 3;
    daftar[2].jamMulai = 11;
    strcpy(daftar[2].tanggal,"7-12-2026");
    daftar[2].durasiRencana = 25;
    daftar[2].durasiSebenarnya = 50;

    daftar[3].id = 4;
    strcpy(daftar[3].namaAktivitas,"buka shope");
    daftar[3].kategori = 2;
    daftar[3].jamMulai = 10;
    strcpy(daftar[3].tanggal,"9-1-2026");
    daftar[3].durasiRencana = 30;
    daftar[3].durasiSebenarnya = 150;

    daftar[4].id = 5;
    strcpy(daftar[4].namaAktivitas,"edit capcut");
    daftar[4].kategori = 3;
    daftar[4].jamMulai = 01;
    strcpy(daftar[4].tanggal,"30-6-2026");
    daftar[4].durasiRencana = 80;
    daftar[4].durasiSebenarnya = 50;

        return 5;



}

variableAktivitas inputAktivitas(int idBaru){
variableAktivitas data;
    
    int c;
    data.id = idBaru;
    while (1){
            fgets(data.namaAktivitas, sizeof(data.namaAktivitas),stdin);
        data.namaAktivitas[strcspn(data.namaAktivitas, "\n")] = '\0';
    }
    
        

    
        printf("Nama aktivitas(contoh : scroll Tiktok) :");
        fgets(data.namaAktivitas, sizeof(data.namaAktivitas),stdin);
        data.namaAktivitas[strcspn(data.namaAktivitas, "\n")] = '\0';

        printf("Kategori :\n1.Refreshing\n2.Produktivitas\n3.Hiburan\nPilih angka 1-3: ");
        scanf("%d",& data.kategori);

        printf("Waktu Mulai (0-23) :");
        scanf("%d",& data.jamMulai);

        printf("Tanggal (DD-MM-YYY) :");
        scanf("%19s", data.tanggal);

        printf("Durasi rencana :");
        scanf("%d",& data.durasiRencana);

        printf("Durasi aktual :");
        scanf("%d",& data.durasiSebenarnya);

         while ((c = getchar()) != '\n' && c != EOF); 
    return data;
}


int hitungSelisih (variableAktivitas data){
    return data.durasiSebenarnya - data.durasiRencana;
}

void tampilkanSemua (variableAktivitas daftar[], int jumlah){
    if(jumlah == 0){
        printf("belum ada data\n");
    }
        for(int i = 0; i < jumlah; i++){
            printf("data ke: %d\n",daftar[i].id);
            printf("aktivitas : %s\n",daftar[i].namaAktivitas);
            printf("selisih kebocoran : %d\n",hitungSelisih(daftar[i]));
        }   
}

void urutkanSelisih(variableAktivitas daftar[], int jumlah){
    int dataTerbesar;
        for(int i = 0;  i<= jumlah -2; i++ ){
            dataTerbesar = i;
            for(int j = i+1; j <= jumlah -1; j++){
                if(hitungSelisih(daftar[j]) > hitungSelisih(daftar[dataTerbesar])){
                    dataTerbesar = j;

                }
            }
            variableAktivitas temp;
                temp = daftar[i];
                daftar[i] = daftar[dataTerbesar];
                daftar[dataTerbesar] = temp;

        }
}

void hitungRekap(variableAktivitas daftar[] , int jumlah){
    int totalRencana = 0;
    int totalAktual = 0;
    int totalBocor = 0;
     for (int i = 0; i < jumlah; i++)
     {
        totalRencana += daftar[i].durasiRencana;
        totalAktual += daftar[i].durasiSebenarnya;
        totalBocor += hitungSelisih(daftar[i]);
     }
        printf("Rencana Kamu:%d\ndurasi sebenarnya:%d\ntotal bocor:%d",totalRencana,totalAktual,totalBocor);
    }

void hurufKecil(char teks[]){
    for(int i = 0; teks[i] != '\0'; i++){
        teks[i] = tolower(teks[i]);
    }
}
     
void cariAktivitas(variableAktivitas daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    char kataKunci[50];
    printf("masukan aktivitas yang mau kamu cari (nonton Youtube) :");
    fgets(kataKunci, sizeof(kataKunci), stdin);
    kataKunci[strcspn(kataKunci, "\n")] = '\0';
    hurufKecil(kataKunci);

    int ditemukan = 0;
    for (int i = 0; i < jumlah; i++) {
        char namaKecil[50];
            strcpy(namaKecil, daftar[i].namaAktivitas);
            hurufKecil(namaKecil);

        if (strstr(namaKecil, kataKunci) != NULL) {
            printf("Ditemukan [ID: %d]: %s (Selisih bocor: %d menit)\n", 
                   daftar[i].id, daftar[i].namaAktivitas, hitungSelisih(daftar[i]));
            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        printf("Aktivitas tidak ditemukan.\n");
    }
}
int main(){
    variableAktivitas  daftarAktivitas[100];
    int jumlahData = 0;
    int idBerikutnya =1;
    int pilihan;
    jumlahData = muatDatacontoh(daftarAktivitas);
    idBerikutnya = jumlahData +1;
    
    

        do{
            pilihan = tampilkanMenu();

             if(pilihan ==1 ){
                 if(jumlahData<100){
                    daftarAktivitas [jumlahData] = inputAktivitas(idBerikutnya);
                    jumlahData++;
                    idBerikutnya++;
                }else{
                 printf("kapasitas data penuh\n");
                }
             }else if(pilihan == 0){
                printf("program selesai.\n");
                     }else if (pilihan ==2){
                        tampilkanSemua(daftarAktivitas, jumlahData);
             }else if (pilihan == 3){
                urutkanSelisih(daftarAktivitas,jumlahData);
                tampilkanSemua(daftarAktivitas,jumlahData);
             }else if(pilihan == 4) {
                hitungRekap(daftarAktivitas,jumlahData);
             }else if(pilihan == 5){
                cariAktivitas(daftarAktivitas, jumlahData);
             }else{
                printf("pilihan tidak valid"); 
             }
        }while(pilihan != 0);

    return 0;
}
```