// =========================================================
// File    : main.cpp
// Pembuat   : Aldiva Roelya Padang
// Tugas   : Alur utama program, input/output, integrasi modul
// =========================================================

#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "generator.h"  // Modul Albariqi
#include "validator.h"  // Modul Bayu

std::string hapusSpasiTepi(const std::string& teks) {
    size_t awal = teks.find_first_not_of(" \t\r\n");
    if (awal == std::string::npos) return "";
    size_t akhir = teks.find_last_not_of(" \t\r\n");
    return teks.substr(awal, akhir - awal + 1);
}

void ambilInputPengguna(char& hurufDepan, int& maxKombinasi) {
    std::string input;

    // Input huruf awal (default 'B')
    while (true) {
        std::cout << "Masukkan huruf awal (Tekan Enter untuk default 'B'): ";
        std::getline(std::cin, input);
        input = hapusSpasiTepi(input);

        if (input.empty()) {
            hurufDepan = 'B';
            break;
        }
        if (input.length() == 1 && std::isalpha(static_cast<unsigned char>(input[0]))) {
            hurufDepan = static_cast<char>(std::toupper(static_cast<unsigned char>(input[0])));
            break;
        }
        std::cout << "Input tidak valid! Masukkan tepat 1 huruf alfabet (A-Z).\n";
    }

    // Input jumlah maksimal kombinasi (default 50)
    while (true) {
        std::cout << "Masukkan jumlah maksimal kombinasi (Tekan Enter untuk default 50): ";
        std::getline(std::cin, input);
        input = hapusSpasiTepi(input);

        if (input.empty()) {
            maxKombinasi = 50;
            break;
        }

        bool semuaDigit = true;
        for (char c : input) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                semuaDigit = false;
                break;
            }
        }

        if (semuaDigit) {
            try {
                int nilai = std::stoi(input);
                if (nilai > 0) {
                    maxKombinasi = nilai;
                    break;
                }
            } catch (...) {
                // Melewati batas nilai int
            }
        }
        std::cout << "Input tidak valid! Masukkan bilangan bulat positif.\n";
    }
}

int main() {
    std::cout << "=== Program Generator Nomor Plat Kendaraan (C++) ===\n\n";

    char hurufDepan = 'B';
    int maxKombinasi = 50;
    ambilInputPengguna(hurufDepan, maxKombinasi);

    // 1. Panggil modul Albariqi (generator.h)
    std::vector<std::string> daftarAwal = buatHurufAwal(hurufDepan);
    std::vector<std::string> daftarAngka = buatAngkaGenap();
    std::vector<std::string> daftarAkhir = buatHurufAkhir();

    // 2. Panggil modul Bayu (validator.h)
    std::vector<std::string> daftarPlat = hasilkanKombinasiValid(
        hurufDepan,
        daftarAwal,
        daftarAngka,
        daftarAkhir,
        maxKombinasi
    );

    // 3. Tampilkan hasil
    std::cout << "\nMenampilkan " << daftarPlat.size()
              << " kombinasi plat valid (Awalan '" << hurufDepan << "'):\n";
    std::cout << "---------------------------------------------\n";

    for (size_t i = 0; i < daftarPlat.size(); ++i) {
        std::cout << std::setw(2) << (i + 1) << ". " << daftarPlat[i] << "\n";
    }

    // Hapus tanda komentar di bawah jika ingin menampilkan hasil uji Bayu saat demo:
    // jalankanUjiValidasi();

    return 0;
}
