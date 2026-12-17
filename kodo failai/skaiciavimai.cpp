/**
 * @file skaiciavimai.cpp
 * @brief skaiciavimai.dll realizacija.
 */
#ifndef SKAICIAVIMAI_EXPORTS
#define SKAICIAVIMAI_EXPORTS  // kompiliuojama pati biblioteka - funkcijos eksportuojamos
#endif
#include "skaiciavimai.h"

#include <algorithm>
#include <numeric>

double vidurkis(const std::vector<double>& nd) {
    if (nd.empty()) return 0.0;
    double suma = std::accumulate(nd.begin(), nd.end(), 0.0);
    return suma / nd.size();
}

double mediana(const std::vector<double>& nd) {
    if (nd.empty()) return 0.0;
    std::vector<double> v = nd;  // kopija reikalinga tik rusiavimui
    std::sort(v.begin(), v.end());
    size_t n = v.size();
    if (n % 2 == 1) {
        return v[n / 2];
    }
    return (v[n / 2 - 1] + v[n / 2]) / 2.0;
}

double galutinisBalas(double nd, double egzaminas) {
    return 0.4 * nd + 0.6 * egzaminas;
}

const char* skaiciavimuVersija() {
    return "skaiciavimai.dll v3.0";
}
