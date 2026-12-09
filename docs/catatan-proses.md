# Catatan Proses: Deteksi Kebocoran Waktu

## Tahap 1: Usulan masalah

### 29-30 November 2026
**Pekerjaan:** memilih tema deteksi kebocoran waktu, lalu menulis usulan masalah dan rancangan awal.

**Kendala/keputusan:**
- Bukti empathize memakai pengamatan diri sendiri karena saya belum sempat bertanya ke teman.
- Pada rancangan awal, data hanya memuat satu durasi. Saya memisahkannya menjadi durasi rencana dan durasi sebenarnya, karena masalah saya adalah niat sebentar tetapi kenyataannya berjam-jam.
- Klaim "masalah ini dialami kebanyakan mahasiswa" saya hapus karena belum saya konfirmasi ke siapa pun.

**Perubahan:**
- Sebelum: `durasiMenit`, `direncanakan`
- Sesudah: `durasiRencana`, `durasiAktual` ( belakangan dinamakan `durasiSebenarnya`)

## Tahap 2: Rancangan

### 1 Desember 2026
**Pekerjaan:**
- Menambahkan atribut `tanggal` agar data bisa dikaitkan dengan hari kejadian.
- Menulis rancangan struct, daftar fungsi, dan fungsi penghitung selisih.
- Mulai membuat flowchart di draw.io.

**Kendala/keputusan:**
- `waktu terbuang` dan `status` tidak disimpan di struct karena keduanya hasil olahan dari atribut lain.
- `kategori` dibuat berupa angka pilihan agar penulisannya seragam saat dijumlahkan.
- Selisih negatif dibiarkan supaya terlihat aktivitas yang hemat waktu.
- Rumus selisih saya sempat terbalik (`rencana - sebenarnya`), lalu diperbaiki menjadi `sebenarnya - rencana`.

**Perubahan:**
- Sebelum: struct memuat `namaKamu`, `selisihBocor`, `status`, dan `kategori` bertipe teks
- Sesudah: struct memuat `id`, `tanggal`, `kategori` bertipe `int`, tanpa `selisihBocor` dan `status`
- mengganti nama yang darinya `selisihBocor` menjadi `waktuTerbuang` 
- menghapus selisih negatif dan menggantikan nya menjadi status `hemat`

### 2 Desember 2026
**Pekerjaan:** mengganti flowchart menjadi pseudocode, menghubungkan VS Code ke GitHub, dan menelusuri selection sort dengan data `[40, 90, 10, 70]`.

**Kendala/keputusan:**
- Flowchart saya tinggalkan setengah jadi karena butuh waktu terlalu banyak. Pseudocode dipilih supaya lebih efisien.
- Pseudocode selection sort saya revisi beberapa kali. Kesalahannya: belum ada pertukaran, dan variabel di baris pertukaran salah. Saya baru benar setelah menulis tabel uji per putaran.

## Tahap 3: Coding

### 3-4 Desember 2026
**Pekerjaan:** membuat kerangka `main.c`: struct, fungsi `tampilkanMenu`, dan menu berulang.

**Kendala/keputusan:**
- Dasar C saya belum kuat. Saya belum lancar memakai perulangan, percabangan, dan fungsi, dan sempat panik karena waktu mepet. Saya berhenti sejenak untuk berlatih dasar (`if`, `for`, fungsi, struct) dengan program kecil di luar repositori.
- Mengetik huruf di menu membuat nilai `pilihan` tidak terisi.
- Array of struct saya letakkan di dalam `main` agar tidak diubah tanpa sengaja oleh fungsi lain.

### 5-6 Desember 2026
**Pekerjaan:** menambah `inputAktivitas`, `tampilkanSemua`, `muatDatacontoh`, dan fungsi `urutkanSelisih`.

**Kendala/keputusan:**
- Nama aktivitas yang memakai spasi ("scroll tiktok") terpotong oleh `scanf("%s")`. Saya mengganti dengan `fgets`.
- Selection sort tidak mencetak apa pun karena syarat perulangan dalam salah.
- Saya lupa commit dan push sejak awal proyek. Baru pada 6 Desember saya mulai commit rutin, dan menyadari `Test.exe` ikut ter-commit lalu mengeluarkannya dari Git.

**Perubahan:**
- Sebelum: `for(int j = i+1; j <= i-1; j++)`
- Sesudah: `for(int j = i+1; j <= jumlah -1; j++)`

### 7 Desember 2026
**Pekerjaan:** menyelesaikan sorting dengan pertukaran memakai `temp`, lalu menambah `hitungRekap` dan `cariAktivitas`.

**Kendala/keputusan:**
- Karena panik dan waktu mepet, saya menyalin fungsi `cariAktivitas` dari alat AI lain, lalu mempelajarinya sesudahnya. Hal ini juga saya laporkan di `penggunaan-ai.md`.
- Saya mencoba membuat validasi nama aktivitas dengan perulangan `while (1)` di dalam `inputAktivitas`, tetapi belum selesai dan membuat program tidak bisa lanjut, lalu saya hapus.
- Untuk pencarian, saya menambahkan `<ctype.h>` dan fungsi `hurufKecil` supaya pencarian tidak membedakan huruf besar dan kecil.

**Perubahan:**
- Sebelum: pencarian `youtube` tidak menemukan "nonton Youtube"
- Sesudah: kata kunci dan salinan nama sama-sama diubah ke huruf kecil, sehingga ditemukan

### 8 Desember 2026
**Pekerjaan:** memperbaiki validasi menu, menambah status di rekap, menambah validasi kategori, jam mulai, dan durasi, mengganti nama `Test.c` menjadi `main.c`, serta menjalankan pengujian.
**perubahan**Tampilan: selisih positif diberi label Terbuang, negatif Hemat. Nilai selisih tetap dihitung apa adanya    

**Kendala/keputusan:**
- Mengetik huruf di menu sempat membuat pencarian terbuka lagi karena nilai `pilihan` lama terpakai. Saya mengecek nilai kembalian `scanf`.
- Batas status rekap mengacu pada acuan screen time rekreasi maksimal 3 jam per hari dari pedoman gerak 24 jam Kanada. Angka 60 menit untuk batas Aman adalah pilihan saya sendiri.
- Rekap memakai total seluruh data, bukan per hari. Ini penyederhanaan karena waktu terbatas.
- Validasi tanggal belum dibuat, sehingga tanggal yang salah masih diterima. Ini saya catat sebagai keterbatasan.
- Validasi kategori dan jam mulai sempat tidak mengulang pertanyaan, karena syarat di `if` berbeda dari syarat di `while`. Setelah disamakan, validasi berjalan.

**Perubahan:**
- Sebelum: `scanf("%d",&pilihan);`
- Sesudah: `if(scanf("%d",&pilihan)!=1){ pilihan = -1; }`

## Catatan kejujuran
Saya memilih desain yang terlalu ambisius untuk kemampuan saya, dan saya menyadarinya di tengah jalan. Akibatnya saya banyak dibantu AI, dan di akhir saya panik hingga menyalin satu fungsi. Rancangan sebenarnya sudah saya tulis sendiri lebih dulu, tetapi implementasinya jauh lebih lambat dari rencana. 