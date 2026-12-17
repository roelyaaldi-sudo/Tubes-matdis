// =========================================================
// File    : validator.h
// Pembuat : Bayu
// Tugas   : Validasi aturan plat, penggabungan, dan testing
// =========================================================

#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "generator.h"

inline bool cekValidPlat(const std::string& plat, const std::string& awalan) {
    // Kriteria d: panjang total plat maksimal 10 karakter (termasuk spasi)
    if (plat.length() > 10) {
        return false;
    }

    // Format wajib 3 bagian dipisah oleh tepat 2 spasi tunggal
    size_t spasi1 = plat.find(' ');
    if (spasi1 == std::string::npos) return false;

    size_t spasi2 = plat.find(' ', spasi1 + 1);
    if (spasi2 == std::string::npos) return false;

    if (plat.find(' ', spasi2 + 1) != std::string::npos) return false;

    std::string awal = plat.substr(0, spasi1);
    std::string angka = plat.substr(spasi1 + 1, spasi2 - spasi1 - 1);
    std::string akhir = plat.substr(spasi2 + 1);

    // Validasi Huruf Awal (1-3 huruf besar, diawali awalan)
    if (awalan.empty() || awalan.length() > 3 ||
        awal.length() < 1 || awal.length() > 3 ||
        awal.compare(0, awalan.length(), awalan) != 0) {
        return false;
    }
    for (char c : awal) {
        if (c < 'A' || c > 'Z') return false;
    }

    // Validasi Angka (1-4 digit, tidak diawali '0', bilangan genap)
    if (angka.length() < 1 || angka.length() > 4 || angka[0] == '0') {
        return false;
    }
    for (char c : angka) {
        if (c < '0' || c > '9') return false;
    }
    if ((angka.back() - '0') % 2 != 0) {
        return false;
    }

    // Validasi Huruf Akhir (1-2 huruf besar, tanpa vokal)
    if (akhir.length() < 1 || akhir.length() > 2) {
        return false;
    }
    for (char c : akhir) {
        if (c < 'A' || c > 'Z' || adalahVokal(c)) return false;
    }

    return true;
}

inline bool cekValidPlat(const std::string& plat, char hurufDepan) {
    return cekValidPlat(plat, std::string(1, hurufDepan));
}

inline std::vector<std::string> hasilkanKombinasiValid(
    const std::string& awalan,
    const std::vector<std::string>& daftarAwal,
    const std::vector<std::string>& daftarAngka,
    const std::vector<std::string>& daftarAkhir,
    int maxKombinasi
) {
    std::vector<std::string> hasil;
    if (maxKombinasi <= 0) {
        return hasil;
    }

    for (const std::string& awal : daftarAwal) {
        for (const std::string& angka : daftarAngka) {
            for (const std::string& akhir : daftarAkhir) {
                std::string plat = awal + " " + angka + " " + akhir;
                if (plat.length() <= 10 && cekValidPlat(plat, awalan)) {
                    hasil.push_back(plat);
                    if (static_cast<int>(hasil.size()) >= maxKombinasi) {
                        return hasil;
                    }
                }
            }
        }
    }

    return hasil;
}

inline std::vector<std::string> hasilkanKombinasiValid(
    char hurufDepan,
    const std::vector<std::string>& daftarAwal,
    const std::vector<std::string>& daftarAngka,
    const std::vector<std::string>& daftarAkhir,
    int maxKombinasi
) {
    return hasilkanKombinasiValid(
        std::string(1, hurufDepan),
        daftarAwal,
        daftarAngka,
        daftarAkhir,
        maxKombinasi
    );
}

// Fungsi pengujian mandiri untuk demo QA oleh Bayu
inline void jalankanUjiValidasi() {
    std::vector<std::pair<std::string, bool>> contohUji = {
        {"B 2 BC", true},         // Valid
        {"B 02 BC", false},       // Tidak valid: diawali 0
        {"B 3 BC", false},        // Tidak valid: ganjil
        {"B 2 BA", false},        // Tidak valid: mengandung vokal A
        {"BAA 9998 BC", false},   // Tidak valid: 11 karakter (> 10)
        {"BAA 9998 B", true}      // Valid: tepat 10 karakter
    };

    std::cout << "\n=== Hasil Uji Validasi (Modul Bayu) ===\n";
    for (const auto& uji : contohUji) {
        bool status = cekValidPlat(uji.first, 'B');
        std::cout << "Plat '" << uji.first << "' -> "
                  << (status ? "VALID" : "TIDAK VALID")
                  << " (Ekspektasi: " << (uji.second ? "VALID" : "TIDAK VALID") << ")\n";
    }
}

#endif