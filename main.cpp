// =========================================================
// File    : main.cpp
// Pembuat   : Aldiva Roelya Padang
// Tugas   : Alur utama program, input/output, integrasi modul
// =========================================================

#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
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

bool adalahSemuaHuruf(const std::string& teks) {
    if (teks.empty()) return false;
    for (char c : teks) {
        if (!std::isalpha(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

bool adalahSemuaDigit(const std::string& teks) {
    if (teks.empty()) return false;
    for (char c : teks) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

std::string keHurufBesar(const std::string& teks) {
    std::string hasil;
    hasil.reserve(teks.size());
    for (char c : teks) {
        hasil.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
    }
    return hasil;
}

void ambilInputPengguna(std::string& hurufDepan, std::string& angkaAwal, int& maxKombinasi) {
    std::string input;

    // Input awalan plat: 1-3 huruf atau [1-3 huruf] [1-4 digit] (default "B")
    while (true) {
        std::cout << "Masukkan awalan plat (contoh: B, BK, atau BK 47; Enter untuk default 'B'): ";
        std::getline(std::cin, input);
        input = hapusSpasiTepi(input);

        if (input.empty()) {
            hurufDepan = "B";
            angkaAwal.clear();
            break;
        }

        std::istringstream iss(input);
        std::vector<std::string> token;
        std::string kata;
        while (iss >> kata) {
            token.push_back(kata);
        }

        if (token.size() == 1 && token[0].length() <= 3 && adalahSemuaHuruf(token[0])) {
            hurufDepan = keHurufBesar(token[0]);
            angkaAwal.clear();
            break;
        }

        if (token.size() == 2 &&
            token[0].length() <= 3 && adalahSemuaHuruf(token[0]) &&
            token[1].length() <= 4 && adalahSemuaDigit(token[1]) && token[1][0] != '0') {
            hurufDepan = keHurufBesar(token[0]);
            angkaAwal = token[1];
            break;
        }

        std::cout << "Input tidak valid! Masukkan 1-3 huruf (misal: BK) atau huruf + angka (misal: BK 47).\n";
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

        if (adalahSemuaDigit(input)) {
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

    std::string hurufDepan = "B";
    std::string angkaAwal;
    int maxKombinasi = 50;
    ambilInputPengguna(hurufDepan, angkaAwal, maxKombinasi);

    // 1. Panggil modul Albariqi (generator.h)
    std::vector<std::string> daftarAwal = buatHurufAwal(hurufDepan);
    std::vector<std::string> daftarAngka = buatAngkaGenap(angkaAwal);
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
    std::string labelAwalan = angkaAwal.empty() ? hurufDepan : (hurufDepan + " " + angkaAwal);
    std::cout << "\nMenampilkan " << daftarPlat.size()
              << " kombinasi plat valid (Awalan '" << labelAwalan << "'):\n";
    std::cout << "---------------------------------------------\n";

    if (daftarPlat.empty()) {
        std::cout << "Tidak ada kombinasi plat valid yang sesuai kriteria.\n";
    } else {
        for (size_t i = 0; i < daftarPlat.size(); ++i) {
            std::cout << std::setw(2) << (i + 1) << ". " << daftarPlat[i] << "\n";
        }
    }

    // Hapus tanda komentar di bawah jika ingin menampilkan hasil uji Bayu saat demo:
    // jalankanUjiValidasi();

    return 0;
}
