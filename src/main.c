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
    printf("=========================================================\n");
    printf("                    SILAHKAN PILIH                      \n ");
    printf("=========================================================\n");
    printf(" 1. Tambah Aktivitas\n");
    printf(" 2. Tampilkan Semua Aktivitas\n");  
    printf(" 3. Urutkan Waktu Terbuang \n");
    printf(" 4. Hitung Rekap Aktivitas & Status Harian\n");
    printf(" 5. Cari Aktivitas\n");
    printf(" 0. Keluar\n");
    printf("masukan pilihan mu :");
        if(scanf("%d",&pilihan)!=1){
            pilihan = -1;
        }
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
    
        printf("Nama aktivitas(contoh : scroll Tiktok) :");
        fgets(data.namaAktivitas, sizeof(data.namaAktivitas),stdin);
        data.namaAktivitas[strcspn(data.namaAktivitas, "\n")] = '\0';
    do {
        printf("Kategori :\n1.Refreshing\n2.Produktivitas\n3.Hiburan\nPilih angka 1-3: ");
        scanf("%d",& data.kategori);
            if(data.kategori < 1 || data.kategori > 3){
                printf("Pilihan Tidak Valid\n");
            }
        }while(data.kategori < 1 || data.kategori > 3);

    do{
        printf("Waktu Mulai (0-23) :");
        scanf("%d",& data.jamMulai);
            if(data.jamMulai < 0 || data.jamMulai > 23){
                printf("Waktu tidak valid\n");
            }
    }while(data.jamMulai < 0 || data.jamMulai > 23);

        printf("Tanggal (DD-MM-YYY) :");
        scanf("%19s", data.tanggal);
    
    do{
        printf("Durasi rencana :");
        scanf("%d",& data.durasiRencana);
            if(data.durasiRencana < 1 ||data.durasiRencana > 1440){
                printf("waktu tidak valid\n");
            }
    }while(data.durasiRencana < 1 ||data.durasiRencana > 1440);

    do{
        printf("Durasi aktual :");
        scanf("%d",& data.durasiSebenarnya);
            if(data.durasiSebenarnya < 1 || data.durasiSebenarnya > 1440){
                printf("waktu tidak valid\n");
            }
        }while(data.durasiSebenarnya < 1 || data.durasiSebenarnya > 1440);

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
    printf("----------------------------------------------------------\n");
        for(int i = 0; i < jumlah; i++){
            printf("data ke: %d\n",daftar[i].id);
            printf("aktivitas : %s\n",daftar[i].namaAktivitas);
        
    int selisih = hitungSelisih(daftar[i]);
            if(selisih > 0){
                printf("Status Waktu   : Terbuang %d menit\n", selisih);
            }else if(selisih < 0){
                printf("Status Waktu   : Hemat %d menit\n", -selisih);
            }else{
                printf("Status Waktu   : Tepat waktu (0 menit)\n");
            }
        }   
    printf("----------------------------------------------------------\n");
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
     
         printf("\n----------------------------------------------------------\n");
    printf("                   REKAP AKTIVITAS HARIAN               \n");
    printf("-------------------------------------------------------------------\n");
    printf("Total Rencana        : %d menit\n", totalRencana);
    printf("Durasi Sebenarnya    : %d menit\n", totalAktual);
    printf("Total waktu terbuang : %d menit\n", totalBocor);
    printf("---------------------------------------------------------------\n");
    
        if(totalBocor <= 60){
            printf("Status           : aman\n");
        }else if(totalBocor <= 180){
            printf("Status           : waspada kesehatan\n");
        }else{
            printf("Status           : Waktu Terbuang parah, lebih dari acuan 3 jam\n");
        }

         printf("------------------------------------------------------------\n\n");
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

     printf("\n----------------------------------------------------------\n");
    printf("                     HASIL PENCARIAN                      \n");
    printf("----------------------------------------------------------\n");

    int ditemukan = 0;
    for (int i = 0; i < jumlah; i++) {
        char namaKecil[50];
            strcpy(namaKecil, daftar[i].namaAktivitas);
            hurufKecil(namaKecil);

        if (strstr(namaKecil, kataKunci) != NULL) {
            if(ditemukan == 1){
                printf("\n");
            }
            

            printf("ID Aktivitas      : %d\n", daftar[i].id);
            printf("Nama Aktivitas    : %s\n", daftar[i].namaAktivitas);
            printf("Tanggal & Jam     : %s (Pukul %02d:00)\n", daftar[i].tanggal, daftar[i].jamMulai);
            int selisih = hitungSelisih(daftar[i]);
            if(selisih > 0){
                printf("Status Waktu   : Terbuang %d menit\n", selisih);
        }else if(selisih < 0){
                printf("Status Waktu   : Hemat %d menit\n", -selisih);
             }else{
                 printf("Status Waktu   : Tepat waktu (0 menit)\n");
             
          }
           ditemukan = 1; 
    }
}
    if (!ditemukan ) {
        printf("Aktivitas dengan kata kunci \"%s\" tidak ditemukan.\n", kataKunci);
    }
    printf("----------------------------------------------------------\n\n");
   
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
                printf("\npilihan tidak valid\n"); 
             }
        }while(pilihan != 0);

    return 0;
}
