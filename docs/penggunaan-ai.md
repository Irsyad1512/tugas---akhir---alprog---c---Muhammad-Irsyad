# Penggunaan AI

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah menjelaskan konsep (struct, array of struct, selection sort, linear search, perulangan, fungsi), membahas rancangan, menyusun draf awal beberapa dokumen, memberi contoh pseudocode pada kasus lain, menunjukkan kesalahan pada kode saya, dan membantu memahami pesan error. Bagian yang terpengaruh adalah usulan masalah, rancangan, catatan proses, format pengujian, pseudocode, dan beberapa fungsi pada `main.c`. Kontribusi saya adalah memilih tema, mengambil keputusan rancangan (misalnya selisih dan status tidak disimpan di struct, serta kategori berupa angka), menulis kode dan mengubah kode sesuai petunjuk ai, menulis sebagian besar kode, dan menjalankan seluruh pengujian. Cara saya memeriksa hasilnya adalah menelusuri algoritma dengan data kecil, mengompilasi dengan `-Wall -Wextra`, dan menjalankan kasus uji yang hasil aslinya saya catat di `pengujian.md`.

## Catatan kejujuran

Saya memilih program yang cukup kompleks untuk menguji diri sendiri, padahal dasar pemrograman C saya belum kuat, bahkan banyak yang belum saya pahami. Akibatnya, saya membutuhkan bantuan AI jauh lebih banyak dari yang seharusnya. Di akhir pengerjaan, karena waktu mepet dan panik, saya juga menyalin kode dari alat AI lain: Menambahkan muatDatacontoh. Setelah itu saya mempelajarinya, mengubah setiap isi variable nya, dan mengujinya. Saya menyesal tidak melaporkannya sejak awal dan tidak memulai belajar dasar lebih dulu. Saya melaporkannya di sini apa adanya.

Bagian yang paling saya pahami adalah struct, perulangan, selection sort, dan menu. Bagian yang masih saya pelajari adalah `strstr` dan pengelolaan input teks. Saya juga masih kesulitan karena variabel yang begitu banyak dan belum sepenuhnya paham cara memakainya.

Saya juga menggunakan AI untuk mengembangkan kalimat dalam dokumen. Saya menulis kalimat hanya sepotong-sepotong sesuai progres yang saya jalankan, lalu AI membantu menyusunnya menjadi kalimat yang lebih lengkap, dan saya menyalinnya ke dokumen. Hal ini berlaku untuk sebagian isi usulan masalah, rancangan, catatan proses, dan pengujian.

## Tiga Interaksi Paling Berpengaruh

### 1. Menyusun Usulan Masalah
- **Yang ditanyakan:** Minta bantuan merapikan ide awal soal "sering lupa waktu saat main HP" menjadi proposal singkat satu halaman.
- **Hasil dari AI:** Draf proposal awal beserta saran atribut data seperti `durasiRencana` dan `durasiAktual`.
- **Revisi saya:** Saya tulis ulang kalimatnya memakai bahasa dan pengalaman sendiri, memperbaiki *typo*, menghapus klaim "kebanyakan mahasiswa" karena belum ada datanya, serta menambahkan atribut `tanggal`.
- **Cara cek:** Mencocokkan ulang isi proposal dengan 5 poin ketentuan yang ada di PDF tugas.

### 2. Memahami Selection Sort dan Linear Search
- **Yang ditanyakan:** Minta penjelasan konsep *selection sort* dan *linear search*, lalu dipandu menyusun *pseudocode*-nya awalnya saya menulis *pseudocode* sendiri lalu saya meminta bantuan ai untuk memvalidasi benar atau salah
- **Hasil dari AI:** Penjelasan alur algoritma memakai analogi lain (studi kasus toko kue) dan latihan menelusuri urutan angka `[40, 90, 10, 70]`.
- **Revisi saya:** Pseudocode awal saya tulis sendiri, diperbaiki lewat petunjuk, dan versi akhirnya dirapikan AI berdasarkan versi saya dan kode final. Saya menyesuaikannya dengan variabel di program saya (i, j, dataTerbesar, dan temp).
- **Cara cek:** Membuat tabel simulasi per putaran hingga hasilnya urut (`90 70 40 10`), lalu mengujinya langsung menggunakan 5 data contoh di program.

### 3. Melacak dan Memperbaiki Bug Kode
- **Yang ditanyakan:** Membantu membaca pesan *error* dan mencari penyebab logika program yang tidak berjalan sesuai harapan.
- **Hasil dari AI:** Penjelasan letak *bug*, seperti batas perulangan dalam yang salah (`j <= i-1`), penggunaan `scanf("%d\n")` yang membuat input tersangkut, tanda `=` yang tertukar dengan `==`, serta pencarian yang masih *case-sensitive*.
- **Revisi saya:** Saya memperbaiki kodenya sendiri baris demi baris. Khusus fungsi `hurufKecil`, saya memodifikasinya dari referensi fungsi `hurufBesar` yang diberikan AI.
- **Cara cek:** Melakukan *compile* ulang dan membandingkan hasil *output* program sebelum dan sesudah kode diperbaiki.

## Bantuan dari sumber lain

Selain AI, saya mencari informasi dari video penjelasan di YouTube tentang selection sort dan linear search, serta membuka situs Petani Kode untuk belajar struct.
 - Video YouTube tentang sorting: https://youtube.com/watch?v=CIl-qRH7-5I
- Video YouTube tentang searching: https://youtube.com/watch?v=hJGfbxlVM3E
- Video YouTube tentang array of struct: https://youtube.com/watch?v=nY0QK3CTRzI
- Situs Petani Kode untuk belajar struct.
