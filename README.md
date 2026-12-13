# Tubes-matdis

## Deskripsi Proyek

Repositori ini berisi tugas besar mata kuliah **Matematika Diskrit** mengenai penerapan prinsip kombinatorika dalam pembuatan program pembangkit dan validator kombinasi nomor plat kendaraan bermotor menggunakan bahasa pemrograman **C++** dengan pendekatan modular.

Program menerima input **huruf awal** (default `'B'`) dan **jumlah maksimal kombinasi** (default `50`), kemudian menghasilkan daftar nomor plat yang memenuhi seluruh aturan format dan batasan yang ditetapkan.

---

## Anggota Kelompok — Kel 2 Muchu

| Nama | NIM | Peran | File Tanggung Jawab |
| :--- | :--- | :--- | :--- |
| **Aldiva Roelya Padang** | 25142007 | Project Manager (PM) & Integrator | `main.cpp` |
| **Albariqi Deanda Tarigan** | 251402037 | Developer Modul Generator | `generator.h` |
| **Bayu Pranoto** | 251402066 | Developer Modul Validator & QA | `validator.h` |

---

## Spesifikasi & Kriteria Nomor Plat

Format nomor plat kendaraan:
```text
[Huruf Awal] [Angka] [Huruf Akhir]
```

Kombinasi dinyatakan **valid** apabila memenuhi seluruh kriteria berikut:
1. **Huruf Awal**: Terdiri dari 1–3 huruf besar alfabet (`A–Z`) dan harus dimulai dengan huruf tertentu sesuai input pengguna (default `'B'`).
2. **Angka**: Terdiri dari 1–4 digit (`0–9999`), tidak boleh diawali angka `0`, dan harus berupa bilangan genap (`2` sampai `9998`).
3. **Huruf Akhir**: Terdiri dari 1–2 huruf besar alfabet (`A–Z`) tanpa mengandung huruf vokal (`A, E, I, O, U`).
4. **Panjang Total**: Tidak boleh melebihi **10 karakter** (termasuk 2 karakter spasi).

---

## Struktur Proyek

```text
Tubes-matdis/
├── main.cpp        # Alur utama, validasi input/output, dan integrasi modul (Aldiva)
├── generator.h     # Pembangkit komponen huruf awal, angka genap, dan huruf akhir (Albariqi)
├── validator.h     # Validasi kriteria, pembatasan kombinasi, dan fungsi uji (Bayu)
└── README.md       # Dokumentasi proyek
```

---

## Cara Kompilasi & Menjalankan

### Menggunakan Terminal / Command Prompt (`g++`)
1. Clone repositori ini:
   ```bash
   git clone <link-repositori-github-kalian>
   cd Tubes-matdis
   ```
2. Kompilasi program:
   ```bash
   g++ -std=c++11 main.cpp -o plat_kendaraan
   ```
3. Jalankan program:
   - **Windows:**
     ```bash
     plat_kendaraan.exe
     ```
   - **Linux / macOS:**
     ```bash
     ./plat_kendaraan
     ```

### Menggunakan IDE (Dev-C++ / Code::Blocks)
1. Pastikan file `main.cpp`, `generator.h`, dan `validator.h` berada dalam satu folder yang sama.
2. Buka `main.cpp` lalu jalankan **Compile & Run** (`F11` di Dev-C++ atau `F9` di Code::Blocks).

---

## Contoh Penggunaan

### Input
```text
Masukkan huruf awal (Tekan Enter untuk default 'B'): B
Masukkan jumlah maksimal kombinasi (Tekan Enter untuk default 50): 50
```

### Output (Sebagian)
```text
Menampilkan 50 kombinasi plat valid (Awalan 'B'):
---------------------------------------------
 1. B 2 B
 2. B 2 C
 3. B 2 D
 4. B 2 F
 5. B 2 G
...
50. B 2 CK
```
