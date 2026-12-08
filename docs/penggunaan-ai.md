# Penggunaan AI

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah menjelaskan konsep (struct, array of struct, selection sort, linear search, perulangan, fungsi), membahas rancangan, menyusun draf awal beberapa dokumen, memberi contoh pseudocode pada kasus lain, menunjukkan kesalahan pada kode saya, dan membantu memahami pesan error. Bagian yang terpengaruh adalah usulan masalah, rancangan, catatan proses, format pengujian, pseudocode, dan beberapa fungsi pada `main.c`. Kontribusi saya adalah memilih tema, mengambil keputusan rancangan (misalnya selisih dan status tidak disimpan di struct, serta kategori berupa angka), mengubah draf dengan pengalaman saya sendiri, menulis sebagian besar kode, dan menjalankan seluruh pengujian. Cara saya memeriksa hasilnya adalah menelusuri algoritma dengan data kecil, mengompilasi dengan `-Wall -Wextra`, dan menjalankan kasus uji yang hasil aslinya saya catat di `pengujian.md`.

## Catatan kejujuran

Saya memilih program yang cukup kompleks untuk menguji diri sendiri, padahal dasar pemrograman C saya belum kuat, bahkan banyak yang belum saya pahami. Akibatnya, saya membutuhkan bantuan AI jauh lebih banyak dari yang seharusnya. Di akhir pengerjaan, karena waktu mepet dan panik, saya juga menyalin kode dari alat AI lain: [ISI: fungsi apa saja yang kamu salin]. Setelah itu saya mempelajarinya, mengubahnya (misalnya menambah `hurufKecil` dan salinan nama pada pencarian), dan mengujinya. Saya menyesal tidak melaporkannya sejak awal dan tidak memulai belajar dasar lebih dulu. Saya melaporkannya di sini apa adanya.

Bagian yang paling saya pahami adalah struct, perulangan, selection sort, dan menu. Bagian yang masih saya pelajari adalah `strstr` dan pengelolaan input teks. Saya juga masih kesulitan karena variabel yang begitu banyak dan belum sepenuhnya paham cara memakainya.

## Tiga interaksi paling berpengaruh

### 1. Menyusun usulan masalah
- **Permintaan:** membantu mengubah masalah "lupa waktu saat bermain HP" menjadi usulan satu halaman.
- **Keluaran:** draf usulan yang disusun AI, termasuk atribut `durasiRencana` dan `durasiAktual`.
- **Diterima / diubah / ditolak:** saya mengubah kalimat dengan pengalaman sendiri, memperbaiki ejaan, menghapus klaim "kebanyakan mahasiswa" karena belum saya konfirmasi, serta menambahkan atribut `tanggal`.
- **Cara memeriksa:** mencocokkan isinya dengan lima unsur analisis di PDF tugas.

### 2. Belajar selection sort dan linear search
- **Permintaan:** menjelaskan selection sort dan linear search, lalu membimbing saya menulis pseudocode.
- **Keluaran:** penjelasan, contoh pada kasus lain (toko kue), dan latihan menelusuri `[40, 90, 10, 70]`.
- **Diterima / diubah / ditolak:** pseudocode saya tulis sendiri dan diperbaiki lewat petunjuk (variabel `i`, `j`, `dataTerbesar`, pertukaran dengan `temp`). Contoh AI tidak saya salin mentah.
- **Cara memeriksa:** tabel uji per putaran sampai hasil `90 70 40 10`, lalu uji di program dengan lima data contoh.

### 3. Mencari dan memperbaiki kesalahan kode
- **Permintaan:** membaca pesan error dan menunjukkan letak kesalahan.
- **Keluaran:** penunjukan bug, misalnya perulangan dalam yang tidak pernah berjalan (`j <= i-1`), `scanf("%d\n")` yang membuat program menunggu, `=` yang tertukar dengan `==`, dan pencarian yang membedakan huruf besar dan kecil.
- **Diterima / diubah / ditolak:** saya menulis perbaikannya sendiri. Fungsi `hurufKecil` berawal dari contoh `hurufBesar` dari AI yang saya ubah.
- **Cara memeriksa:** mengompilasi ulang dan menjalankan uji sebelum dan sesudah perbaikan.

## Bantuan dari sumber lain

Selain AI, saya mencari informasi dari video penjelasan di YouTube tentang selection sort dan linear search, serta membuka situs Petani Kode untuk belajar struct.