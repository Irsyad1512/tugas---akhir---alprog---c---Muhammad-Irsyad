#include <stdio.h>
#include <string.h>

 typedef struct{
    int rencana;
    int aktual; 
}selisihAktivitas;  

selisihAktivitas inputAktivitas(){
    selisihAktivitas data;

    printf("masukan durasi rencana :");
    scanf("%d",& data.rencana);
    printf("masukan durasi aktual :");
    scanf("%d",& data.aktual);


    return data;
}

int hitungSelisih(selisihAktivitas data){
    if (data.aktual > data.rencana){
        return data.aktual-data.rencana;
    }else{
        return data.rencana-data.aktual;
    }
}

int main(){
    selisihAktivitas aktivitas1 = inputAktivitas();

        int hasilSelisih = hitungSelisih(aktivitas1);

        printf("rencana : %d\n",aktivitas1.rencana);
        printf("aktual : %d\n",aktivitas1.aktual);
        printf("hasil selisih :%d",hasilSelisih);



}