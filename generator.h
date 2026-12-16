// =========================================================
// File    : generator.h
// Pembuat : Albariqi
// Tugas   : Pembangkit huruf awal, angka genap, huruf akhir
// =========================================================

#ifndef GENERATOR_H
#define GENERATOR_H

#include <string>
#include <vector>

inline bool adalahVokal(char c) {
    return c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
}

inline std::vector<std::string> buatHurufAwal(char hurufDepan) {
    std::vector<std::string> hasil;
    std::string awal(1, hurufDepan);

    hasil.push_back(awal);

    for (char h2 = 'A'; h2 <= 'Z'; ++h2) {
        hasil.push_back(awal + h2);
    }

    for (char h2 = 'A'; h2 <= 'Z'; ++h2) {
        for (char h3 = 'A'; h3 <= 'Z'; ++h3) {
            hasil.push_back(awal + h2 + h3);
        }
    }

    return hasil;
}

inline std::vector<std::string> buatAngkaGenap() {
    std::vector<std::string> hasil;
    for (int angka = 2; angka <= 9998; angka += 2) {
        hasil.push_back(std::to_string(angka));
    }
    return hasil;
}

inline std::vector<std::string> buatHurufAkhir() {
    std::vector<char> konsonan;
    for (char c = 'A'; c <= 'Z'; ++c) {
        if (!adalahVokal(c)) {
            konsonan.push_back(c);
        }
    }

    std::vector<std::string> hasil;

    for (char c1 : konsonan) {
        hasil.push_back(std::string(1, c1));
    }

    for (char c1 : konsonan) {
        for (char c2 : konsonan) {
            std::string duaHuruf;
            duaHuruf.push_back(c1);
            duaHuruf.push_back(c2);
            hasil.push_back(duaHuruf);
        }
    }

    return hasil;
}

#endif
