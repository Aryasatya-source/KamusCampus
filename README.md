# 🎓 Campus Survival Guide — Kamus Gimmick C++ (Derita Mahasiswa & Kuliah ⇄ English)

**Tugas Besar Praktikum Struktur Data — Kelompok 5**  
Aplikasi kamus desktop dwibahasa (**Indonesia ⇄ English**) berbasis **C++17**, **SDL2**, dan **Dear ImGui** yang mengangkat istilah-istilah ikonik dunia perkuliahan dan perjuangan mahasiswa. Dibangun dengan arsitektur modular menggunakan struktur data **Red-Black Tree (RBT)** mandiri (*from scratch*) serta sistem **Easter Egg (Gimmick)** interaktif berbasis *OOP Polymorphism*.

---

## ✨ Fitur Utama

1. **Pencarian Dwibahasa Cepat ($O(\log N)$):** Mendukung mode terjemahan **Indonesia → English** dan **English → Indonesia** secara *case-insensitive* menggunakan dua instance **Red-Black Tree** mandiri.
2. **Antarmuka Bertema Kampus (*Sticky Notes & Binder*):** Kustomisasi tampilan Dear ImGui bernuansa kertas binder bergaris, *sticky note* kuning lengkap dengan selotip, dan lencana status node RBT (`RED`/`BLACK`).
3. **Fitur Darurat "Panic Boss Key" (`F1`):** Tombol kamuflase instan yang mengubah tampilan kamus dan judul jendela menjadi **Spreadsheet Excel Palsu** (`Rekap_Praktikum_Struktur_Data_2026.xlsx`) saat dosen lewat.
4. **Sistem Easter Egg Polimorfik:** Pencarian kata kunci tertentu akan memicu aksi visual unik (peringatan darurat berkedip, stempel revisi bergetar, tombol *ACC* yang kabur saat didekati kursor, konfeti wisuda, gambar meme, dan audio `.wav`).
5. **Autocomplete & Quick-Pick Chips:** Saran kata otomatis secara *real-time* berbasis *in-order traversal* saat mengetik dan tombol pintas istilah populer.

---

## 🏗️ Arsitektur Modular & Struktur Data

* **Struktur Data Utama (`include/RedBlackTree.hpp`):**
  * Menggunakan `RedBlackTree` mandiri tanpa kontainer asosiatif STL (`std::map`, `std::unordered_map`, `std::set`).
  * Mengimplementasikan operasi `leftRotate()`, `rightRotate()`, dan `insertFixup()` untuk menjaga 5 properti keseimbangan Red-Black Tree.
  * Pembersihan memori dinamis secara rekursif melalui destruktor (`delete`) untuk mencegah *memory leak*.
* **Desain Easter Egg (`include/EasterEgg.hpp` & `include/CampusEggs.hpp`):**
  * Menggunakan *abstract base class* `EasterEgg` dengan fungsi virtual murni `renderUI(SDL_Renderer* renderer)`.
  * Diturunkan menjadi class modular (`DospemEgg`, `RevisiEgg`, `AccRunawayEgg`, `TitipAbsenEgg`, `SkripsiEgg`, `DeadlineEgg`, `SksEgg`, `WisudaEgg`) agar rendering UI bebas dari tumpukan `if-else`.
* **Pemisahan Layer UI (`include/UIRenderer.hpp` & `src/UIRenderer.cpp`):**
  * Memisahkan logika tampilan *Campus Mode* dan *Excel Boss Key Mode* dari *entry point* `src/main.cpp`.

---

## 📂 Struktur Direktori

```text
KamusCampus/
├── assets/                 # Aset gambar meme (.png/.jpg) dan efek suara (.wav)
├── data/                   # Dataset kosakata kamus_campus.txt (ID ⇄ EN)
├── include/
│   ├── AppModels.hpp       # Struct DictionaryEntry, AppState, & StringUtil
│   ├── CampusEggs.hpp      # Class turunan EasterEgg (Polymorphism)
│   ├── EasterEgg.hpp       # Abstract interface dasar EasterEgg
│   ├── RedBlackTree.hpp    # Implementasi Red-Black Tree dari nol
│   ├── ThemeHelper.hpp     # Preset tema Campus Binder & Excel Boss Key
│   └── UIRenderer.hpp      # Deklarasi modul antarmuka pengguna
├── libs/
│   ├── imgui/              # Library GUI Dear ImGui + backend SDL2
│   └── stb_image.h         # Loader tekstur gambar PNG/JPG
├── src/
│   ├── main.cpp            # Inisialisasi SDL2/ImGui, main loop, & manajemen memori
│   └── UIRenderer.cpp      # Implementasi layout kamus, autocomplete, & Boss Key
├── CMakeLists.txt          # Konfigurasi build CMake (Cross-Platform)
└── Makefile                # Konfigurasi build GNU Make (Linux/macOS/WSL/MSYS2)
```

---

## 🚀 Panduan Kompilasi & Menjalankan Aplikasi

### Prasyarat Library
* **Linux / WSL (Ubuntu/Debian):**
  ```bash
  sudo apt update && sudo apt install -y g++ make cmake libsdl2-dev
  ```
* **Windows (MSYS2 MinGW64):**
  ```bash
  pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2 make cmake
  ```
* **macOS (Homebrew):**
  ```bash
  brew install sdl2 make cmake
  ```

### Opsi 1: Menggunakan Makefile (Linux / WSL / macOS / MSYS2)
```bash
# Kompilasi dan langsung jalankan aplikasi
make run

# Bersihkan hasil kompilasi lama
make clean
```

### Opsi 2: Menggunakan CMake (Cross-Platform)
```bash
mkdir build && cd build
cmake ..
cmake --build .

# Jalankan executable
./kamus_app        # Linux / macOS / WSL
kamus_app.exe      # Windows
```

---

## 🎮 Cheat Sheet Kata Kunci Easter Egg (15 Kosakata)

Ketikkan salah satu kata kunci berikut (berlaku untuk pencarian **ID → EN** maupun **EN → ID**) untuk memicu gimmick tersembunyi:

| No | Bahasa Indonesia | English | Efek Easter Egg (Gimmick) |
|:---:|:---|:---|:---|
| **1** | `titip absen` | `proxy attendance` | Bingkai polaroid meme & konfirmasi tanda tangan absensi |
| **2** | `dospem` | `thesis advisor` | Peringatan darurat berkedip + simulasi chat horor & audio `.wav` |
| **3** | `revisi` | `revision` | Stempel merah *"CORET & ULANGI BAB 1!"* bergetar + catatan tinta merah |
| **4** | `skripsi` | `undergraduate thesis` | Progress bar kelulusan yang terjebak di 99% |
| **5** | `semhas` | `results seminar` | Simulasi sidang hasil & indikator detak jantung tegang |
| **6** | `sks` | `credit hours` | Indikator energi mahasiswa 3% vs kadar kafein 96% |
| **7** | `plagiasi` | `plagiarism` | Peringatan skor Turnitin tinggi |
| **8** | `krs` | `study plan card` | Simulasi server SIAKAD penuh saat war KRS |
| **9** | `ipk` | `gpa` | Grafik ekspektasi vs realita nilai semester |
| **10** | `begadang` | `pull an all-nighter` | Visual kopi sachet & mode bertahan hidup jam 3 pagi |
| **11** | `deadline` | `due date` | Timer hitung mundur panik bergetar `00:59:99` |
| **12** | `acc` | `approval` | Tombol interaktif *"Minta TTD / ACC Dospem"* yang kabur saat didekati kursor |
| **13** | `praktikum` | `lab session` | Meme *"Error di laptop sendiri, jalan di laptop asdos"* |
| **14** | `asdos` | `teaching assistant` | Pop-up pertanyaan *"Jelaskan baris kode ini saat QnA"* |
| **15** | `wisuda` | `graduation` | Animasi konfeti meriah & perayaan lulus S.Kom |

---

## 🛠️ Roadmap Pengembangan Lanjutan

1. **Implementasi `include/RedBlackTree.hpp`:** Melengkapi `struct Node`, `leftRotate()`, `rightRotate()`, `insertFixup()`, pencarian $O(\log N)$ *case-insensitive*, *in-order prefix search* untuk autocomplete, serta destruktor rekursif.
2. **Dataset Eksternal `data/kamus_campus.txt`:** Menyimpan minimal 15 pasang kosakata dengan format delimiter `|` yang dibaca saat startup menggunakan `std::ifstream` ke dalam `rbtIndoToEng` dan `rbtEngToIndo`.
3. **Integrasi RBT ke `src/UIRenderer.cpp`:** Mengganti pencarian linear mockup dengan query ke kedua pohon RBT serta menampilkan warna node (`RED`/`BLACK`) dan *depth* asli pada kartu *Sticky Note*.
4. **Penambahan Aset Meme & Audio Nyata:** Memuat gambar `.png`/`.jpg` menggunakan `libs/stb_image.h` dan memutar efek suara `.wav` menggunakan API bawaan SDL2 (`SDL_LoadWAV` & `SDL_OpenAudioDevice`).

---