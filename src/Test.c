#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_DATA 100

struct Aktivitas {
    int id;
    char namaAktivitas[50];
    char tanggal[20];
    int kategori;
    int durasiRencana;
    int durasiSebenarnya;
    int jamMulai;
};

int isDurasiValid(int durasi) {
    if (durasi < 0 || durasi > 1440) {
        printf("Error: Durasi harus antara 0 hingga 1440 menit!\n");
        return 0;
    }
    return 1;
}

int isJamValid(int jam) {
    if (jam < 0 || jam > 23) {
        printf("Error: Jam tidak valid (harus 0 - 23)!\n");
        return 0;
    }
    return 1;
}

int isKapasitasPenuh(int jumlahData) {
    if (jumlahData >= MAX_DATA) {
        printf("Error: Kapasitas penuh! Maksimal %d data.\n", MAX_DATA);
        return 1;
    }
    return 0;
}

int isDataKosong(int jumlahData) {
    if (jumlahData == 0) {
        printf("Info: Data masih kosong! Silakan tambah aktivitas dulu.\n");
        return 1;
    }
    return 0;
}

void keHurufKecil(char tujuan[], const char asal[]) {
    int i = 0;
    while (asal[i] != '\0') {
        tujuan[i] = tolower((unsigned char)asal[i]);
        i++;
    }
    tujuan[i] = '\0';
}

int hitungSelisih(int durasiSebenarnya, int durasiRencana) {
    return durasiSebenarnya - durasiRencana;
}

int tampilkanMenu() {
    int pilihan;
    do {
        printf("\n=========================================\n");
        printf("   APLIKASI DETEKSI KEBOCORAN WAKTU HP   \n");
        printf("=========================================\n");
        printf("1. Tambah Aktivitas\n");
        printf("2. Tampilkan Semua Aktivitas\n");
        printf("3. Urutkan Durasi Bocor (Terbanyak)\n");
        printf("4. Hitung Rekap & Status Harian\n");
        printf("5. Cari Aktivitas\n");
        printf("0. Keluar\n");
        printf("-----------------------------------------\n");
        printf("Pilih menu (0-5): ");
        scanf("%d", &pilihan);

        if (pilihan < 0 || pilihan > 5) {
            printf("Error: Pilihan tidak ada di menu! Silakan ulangi.\n");
        }
    } while (pilihan < 0 || pilihan > 5);

    return pilihan;
}

void tambahAktivitas(struct Aktivitas data[], int *jumlahData) {
    int idx;
    if (isKapasitasPenuh(*jumlahData)) {
        return;
    }

    idx = *jumlahData;
    data[idx].id = idx + 1;

    printf("\n=== TAMBAH AKTIVITAS BARU ===\n");
    printf("Nama Aktivitas (misal: scroll tiktok) : ");
    scanf(" %[^\n]", data[idx].namaAktivitas);

    printf("Tanggal (DD-MM-YYYY, misal: 02-12-2026) : ");
    scanf(" %[^\n]", data[idx].tanggal);

    do {
        printf("Kategori (1. Produktivitas, 2. Hiburan, 3. Refreshing): ");
        scanf("%d", &data[idx].kategori);
        if (data[idx].kategori < 1 || data[idx].kategori > 3) {
            printf("Error: Kategori salah! Pilih 1, 2, atau 3.\n");
        }
    } while (data[idx].kategori < 1 || data[idx].kategori > 3);

    do {
        printf("Jam Mulai (0-23): ");
        scanf("%d", &data[idx].jamMulai);
    } while (!isJamValid(data[idx].jamMulai));

    do {
        printf("Durasi Rencana (menit, 0-1440): ");
        scanf("%d", &data[idx].durasiRencana);
    } while (!isDurasiValid(data[idx].durasiRencana));

    do {
        printf("Durasi Sebenarnya (menit, 0-1440): ");
        scanf("%d", &data[idx].durasiSebenarnya);
    } while (!isDurasiValid(data[idx].durasiSebenarnya));

    (*jumlahData)++;
    printf("Sukses! Aktivitas ke-%d berhasil disimpan.\n", *jumlahData);
}

void tampilkanSemua(struct Aktivitas data[], int jumlahData) {
    int i, bocor;
    char *namaKategori;

    if (isDataKosong(jumlahData)) {
        return;
    }

    printf("\n=== DAFTAR SEMUA AKTIVITAS ===\n");
    for (i = 0; i < jumlahData; i++) {
        bocor = hitungSelisih(data[i].durasiSebenarnya, data[i].durasiRencana);

        if (data[i].kategori == 1) namaKategori = "Produktivitas";
        else if (data[i].kategori == 2) namaKategori = "Hiburan";
        else namaKategori = "Refreshing";

        printf("[%d] Tgl: %s | Jam: %02d.00 | %s (%s)\n",
               data[i].id, data[i].tanggal, data[i].jamMulai,
               data[i].namaAktivitas, namaKategori);

        if (bocor > 0) {
            printf("    -> Rencana: %d mnt | Aktual: %d mnt | BOCOR: +%d menit!\n",
                   data[i].durasiRencana, data[i].durasiSebenarnya, bocor);
        } else {
            printf("    -> Rencana: %d mnt | Aktual: %d mnt | AMAN (Tidak bocor)\n",
                   data[i].durasiRencana, data[i].durasiSebenarnya);
        }
    }
}

void urutkanDurasi(struct Aktivitas data[], int jumlahData) {
    int i, j, bocorKiri, bocorKanan;
    struct Aktivitas temp;

    if (isDataKosong(jumlahData)) {
        return;
    }

    for (i = 0; i < jumlahData - 1; i++) {
        for (j = 0; j < jumlahData - i - 1; j++) {
            bocorKiri = hitungSelisih(data[j].durasiSebenarnya, data[j].durasiRencana);
            bocorKanan = hitungSelisih(data[j + 1].durasiSebenarnya, data[j + 1].durasiRencana);

            if (bocorKiri < bocorKanan) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }

    printf("\nData berhasil diurutkan dari kebocoran waktu TERBANYAK!\n");
    tampilkanSemua(data, jumlahData);
}

void hitungRekap(struct Aktivitas data[], int jumlahData) {
    int i, bocor;
    int totalProduktivitas = 0, totalHiburan = 0, totalRefreshing = 0;
    char cariTanggal[20];
    int totalBocorHarian = 0;
    int adaDataTanggal = 0;

    if (isDataKosong(jumlahData)) {
        return;
    }

    for (i = 0; i < jumlahData; i++) {
        if (data[i].kategori == 1) {
            totalProduktivitas += data[i].durasiSebenarnya;
        } else if (data[i].kategori == 2) {
            totalHiburan += data[i].durasiSebenarnya;
        } else if (data[i].kategori == 3) {
            totalRefreshing += data[i].durasiSebenarnya;
        }
    }

    printf("\n=== REKAP TOTAL PENGGUNAAN HP PER KATEGORI ===\n");
    printf("1. Produktivitas : %d menit\n", totalProduktivitas);
    printf("2. Hiburan       : %d menit\n", totalHiburan);
    printf("3. Refreshing    : %d menit\n", totalRefreshing);

    printf("\nMasukkan Tanggal untuk cek Status Harian (DD-MM-YYYY): ");
    scanf(" %[^\n]", cariTanggal);

    for (i = 0; i < jumlahData; i++) {
        if (strcmp(data[i].tanggal, cariTanggal) == 0) {
            adaDataTanggal = 1;
            bocor = hitungSelisih(data[i].durasiSebenarnya, data[i].durasiRencana);
            if (bocor > 0) {
                totalBocorHarian += bocor;
            }
        }
    }

    printf("\n=== STATUS HARIAN (%s) ===\n", cariTanggal);
    if (!adaDataTanggal) {
        printf("Tidak ada catatan aktivitas pada tanggal %s.\n", cariTanggal);
    } else {
        printf("Total Kebocoran Waktu: %d menit\n", totalBocorHarian);
        if (totalBocorHarian == 0) {
            printf("Status: SANGAT DISIPLIN (Tidak ada waktu terbuang)\n");
        } else if (totalBocorHarian <= 60) {
            printf("Status: WASPADA (Bocor ringan <= 1 jam)\n");
        } else {
            printf("Status: KRITIS / KEBOCORAN PARAH (> 1 jam!)\n");
        }
    }
}

void mencariAktivitas(struct Aktivitas data[], int jumlahData) {
    int i, bocor;
    char keyword[50];
    char keywordKecil[50];
    char namaKecil[50];
    int ditemukan = 0;

    if (isDataKosong(jumlahData)) {
        return;
    }

    printf("\nMasukkan Nama Aktivitas atau Tanggal (DD-MM-YYYY) yang dicari: ");
    scanf(" %[^\n]", keyword);

    keHurufKecil(keywordKecil, keyword);

    printf("\n=== HASIL PENCARIAN ===\n");
    for (i = 0; i < jumlahData; i++) {
        keHurufKecil(namaKecil, data[i].namaAktivitas);

        if (strstr(namaKecil, keywordKecil) != NULL ||
            strstr(data[i].tanggal, keywordKecil) != NULL) {

            bocor = hitungSelisih(data[i].durasiSebenarnya, data[i].durasiRencana);
            printf("[%d] Tgl: %s | Jam: %02d.00 | %s | Bocor: %d menit\n",
                   data[i].id, data[i].tanggal, data[i].jamMulai,
                   data[i].namaAktivitas, (bocor > 0 ? bocor : 0));
            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        printf("Data dengan kata kunci '%s' tidak ditemukan.\n", keyword);
    }
}

int main() {
    struct Aktivitas data[MAX_DATA];
    int jumlahData = 0;
    int pilihan;

    do {
        pilihan = tampilkanMenu();

        switch (pilihan) {
            case 1:
                tambahAktivitas(data, &jumlahData);
                break;
            case 2:
                tampilkanSemua(data, jumlahData);
                break;
            case 3:
                urutkanDurasi(data, jumlahData);
                break;
            case 4:
                hitungRekap(data, jumlahData);
                break;
            case 5:
                mencariAktivitas(data, jumlahData);
                break;
            case 0:
                printf("\nTerima kasih! Tetap bijak menggunakan waktu.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}
