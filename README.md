# Tumpuk

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue) ![OpenGL](https://img.shields.io/badge/OpenGL-render-5586A4) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey)

**[⬇️ Unduh versi terbaru](https://github.com/AffanAbya30/tumpuk/releases/latest)**

Tumpuk adalah gim arkade 3D untuk PC yang dikembangkan sebagai proyek akhir mata kuliah Komputer Grafis. Kami memilih mekanik menyusun balok karena aturannya mudah dipahami dan memberi ruang untuk menerapkan materi yang telah dipelajari, seperti pemodelan 3D, transformasi, proyeksi ortografik, animasi, dan interaksi pengguna.

Jatuhkan balok saat sejajar dengan balok di bawahnya. Jika penempatannya sedikit meleset, bagian yang tidak bertumpuk akan terpotong dan jatuh. Bagian yang tersisa menjadi pijakan untuk balok berikutnya. Permainan berakhir saat kedua balok sama sekali tidak bertumpuk.

![Gameplay Tumpuk](preview/gameplay.gif)

*Video lengkap: [preview/trimmedvideo.mp4](preview/trimmedvideo.mp4)*

![Menu utama](preview/menu.jpeg)

![Permainan](preview/play.jpeg)

## Daftar Isi

- [Instalasi](#instalasi)
- [Cara Main](#cara-main)
- [Menjalankan Gim](#menjalankan-gim)
- [Struktur Proyek](#struktur-proyek)
- [Penerapan Komputer Grafis](#penerapan-komputer-grafis)
- [Desain Antarmuka](#desain-antarmuka)
- [Troubleshooting](#troubleshooting)
- [Kredit](#kredit)
- [Lisensi](#lisensi)

## Instalasi

Tumpuk tidak memerlukan installer. Cukup unduh, ekstrak, lalu jalankan.

1. Unduh `Tumpuk-Windows-x64.zip` dari halaman [Releases](https://github.com/AffanAbya30/tumpuk/releases/latest).
2. Ekstrak ZIP ke folder mana saja, misalnya `Documents\Tumpuk`.
3. Jalankan `Tumpuk.exe`.
4. Jika muncul peringatan **Windows protected your PC** (SmartScreen), klik **More info** lalu **Run anyway**. Peringatan ini muncul karena executable tidak ditandatangani secara digital.

Persyaratan: Windows 10/11 64-bit dengan kartu grafis yang mendukung OpenGL. Pastikan `credits.txt` dan `LICENSE-fonts.txt` tetap berada di folder yang sama dengan `Tumpuk.exe`.

Untuk menghapus gim, cukup hapus folder tersebut.

## Cara Main

| Kontrol | Aksi |
|---|---|
| Enter atau klik Mulai | Mulai permainan |
| Space atau klik arena | Jatuhkan balok |
| P, Esc, atau klik Jeda | Jeda permainan |
| Enter atau klik Lanjutkan | Lanjutkan permainan |
| R atau klik Coba lagi | Mulai ulang setelah permainan selesai |
| C atau klik Kredit dari menu utama | Lihat anggota kelompok |

Balok bergerak bolak-balik, bergantian pada sumbu X dan Z. Tujuannya menyusun menara setinggi mungkin.

### Aturan dan Mekanik

| Mekanik | Penjelasan |
|---|---|
| **Skor** | Setiap balok yang berhasil ditumpuk menambah skor sebanyak 1. |
| **Terpotong** | Jika balok meleset, bagian yang tidak bertumpuk terpotong dan jatuh. Balok berikutnya memakai ukuran yang tersisa, jadi pijakan makin sempit. |
| **Perfect** | Jika balok dijatuhkan cukup dekat dengan tengah balok di bawahnya (selisih sekitar 12% dari lebar balok), posisinya otomatis dipaskan dan tidak ada bagian yang terpotong. |
| **Combo** | Setiap Perfect berturut-turut menambah combo. Mulai combo 2, layar menampilkan penanda seperti `x3`. Combo kembali ke 0 begitu balok terpotong. |
| **Kecepatan** | Balok bergerak makin cepat seiring kenaikan skor, sampai batas kecepatan maksimum. |
| **Game over** | Permainan berakhir jika balok sama sekali tidak bertumpuk dengan balok di bawahnya. |
| **Rekor** | Skor tertinggi disimpan otomatis dan ditampilkan di menu utama. Layar hasil juga menampilkan combo terbaik pada permainan tersebut. |

**Tips:** kejar Perfect sedini mungkin. Selama balok masih lebar, Perfect lebih mudah didapat, dan ukuran balok tetap terjaga untuk tahap yang lebih cepat.

## Menjalankan Gim

### Windows

Untuk melakukan build dari kode sumber, siapkan Visual Studio 2022 dengan workload Desktop development with C++, termasuk MSVC x64 dan Windows SDK.

1. Clone repository atau ekstrak ZIP ke satu folder.
2. Jalankan `Build-Windows.bat`.
3. Buka `dist\Tumpuk\Tumpuk.exe` setelah build berhasil.

Alternatifnya, buka `Tumpuk.sln` di Visual Studio, pilih konfigurasi Release dan x64, lalu pilih Build > Build Solution. Executable akan tersedia di `dist\Release\Tumpuk.exe`.

Untuk membagikan build Windows, sertakan `Tumpuk.exe`, `credits.txt`, dan `LICENSE-fonts.txt` dalam satu folder. Pemain dapat menjalankan build tersebut secara offline tanpa memasang Visual Studio, GLEW, atau FreeGLUT.

### Linux

Siapkan compiler yang mendukung C++17, CMake, alat build seperti Make atau Ninja, serta paket pengembangan OpenGL dan FreeGLUT. Jalankan dari folder proyek:

```bash
cmake -S . -B build-glut -DTUMPUK_FREEGLUT=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-glut
./build-glut/Tumpuk
```

## Struktur Proyek

```text
tumpuk/
├── src/
│   ├── app/               # orkestrasi aplikasi, input, dan tampilan layar
│   ├── core/              # aturan simulasi dan konfigurasi bersama
│   ├── data/              # pemuatan kredit dan penyimpanan skor
│   ├── platform/          # backend jendela dan abstraksi API OpenGL
│   └── render/            # renderer OpenGL dan assets font
├── tools/make_font.py     # pembuat atlas font
├── preview/               # tangkapan layar untuk README
├── Build-Windows.bat      # skrip build Windows
├── Tumpuk.sln             # solusi Visual Studio
└── CMakeLists.txt         # build Linux
```

## Penerapan Komputer Grafis

| Materi | Penerapan di Tumpuk |
|---|---|
| Geometri 3D | Balok dibentuk dari enam bidang. Perbedaan warna dan gradasi antarsisi membantu menunjukkan kedalaman. |
| Proyeksi dan kamera | Proyeksi ortografik dengan sudut isometrik menjaga skala balok. Kamera mengikuti tinggi menara, sementara antarmuka 2D tetap di koordinat layar. |
| Perhitungan geometri | Saat balok dijatuhkan, gim menghitung irisan antara balok aktif dan penyangganya pada sumbu gerak. Irisan itu menentukan ukuran serta posisi balok berikutnya. |
| Transformasi dan animasi | Potongan bergerak jatuh sambil berputar. Permukaan lantai menjadi batas visual, sehingga bagian potongan yang sudah melewatinya tidak lagi terlihat. |
| Interaksi | Keyboard dan mouse mengontrol permainan. Tampilan menjaga rasio 16:9 saat ukuran jendela berubah dan menyesuaikan koordinat klik dengan area gambar. |

Tumpuk ditulis dalam C++17 dan OpenGL, dengan backend Win32 untuk Windows dan FreeGLUT untuk Linux. Kode dikelompokkan di bawah `src/` berdasarkan peran: `core/` untuk aturan permainan, `app/` untuk alur dan layar, `render/` untuk grafis, `data/` untuk berkas pengguna, dan `platform/` untuk integrasi jendela/OS.

## Desain Antarmuka

Menu utama menempatkan judul dan tombol di kiri, serta menara isometrik di kanan. Menara itu berangkat dari bentuk logo tiga lapis, lalu mendemonstrasikan mekanik pemotongan balok yang digunakan di arena. Font Outfit, palet mint dan lavender, serta tombol bersudut 90° menyatukan tampilan menu, Kredit, arena, jeda, dan hasil.

## Troubleshooting

| Masalah | Solusi |
|---|---|
| Muncul peringatan SmartScreen | Klik **More info** lalu **Run anyway**. |
| Jendela hitam atau gim langsung tertutup | Perbarui driver kartu grafis agar mendukung OpenGL. |
| `Build-Windows.bat` menampilkan "Kompiler C++ Visual Studio tidak ditemukan" | Pasang workload **Desktop development with C++** (MSVC x64 dan Windows SDK) lewat Visual Studio Installer. |
| CMake di Linux gagal menemukan GLUT | Pasang paket pengembangan FreeGLUT, misalnya `sudo apt install freeglut3-dev` di Ubuntu/Debian. |

## Kredit

Nama tim: Ketuanya Ijal ajah

- Faizal Reza Abdillah — ketua kelompok
- Ozora Nathalnael Purba
- Affan Abyarahman
- Neval Pradipta Harimurti

![Kredit](preview/credits.jpeg)

## Lisensi

Font Outfit digunakan di bawah SIL Open Font License 1.1. Lihat `LICENSE-fonts.txt`.
