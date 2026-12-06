#include <stdio.h>
#include <string.h>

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

void urutkanSelisih(variableAktivitas daftar[], int jumlah, int dataTerbesar){
        for(int i = 0;  i<= jumlah -2; i++ ){
            dataTerbesar = i;
            for(int j = i+1; j <= i-1; j++){
                if(hitungSelisih(daftar[j]) > hitungSelisih(daftar[dataTerbesar])){
                    dataTerbesar = j;
                    printf("data terbesar :",dataTerbesar)
                }
            }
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
             }else {
                printf("pilihan tidak valid\n");
             }
        }while(pilihan != 0);

    return 0;
}


