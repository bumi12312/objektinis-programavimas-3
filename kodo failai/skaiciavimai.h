/**
 * @file skaiciavimai.h
 * @brief Pažymių skaičiavimo funkcijos, sukompiliuotos į atskirą dinaminę biblioteką
 *        (Windows – `skaiciavimai.dll`, Linux – `libskaiciavimai.so`).
 *
 * Kompiliuojant pačią biblioteką apibrėžiamas `SKAICIAVIMAI_EXPORTS`, todėl funkcijos
 * eksportuojamos (`__declspec(dllexport)`); programa, kuri jas naudoja, jas importuoja
 * (`__declspec(dllimport)`).
 */
#ifndef SKAICIAVIMAI_H
#define SKAICIAVIMAI_H

#include <vector>

#if defined(_WIN32)
  #ifdef SKAICIAVIMAI_EXPORTS
    #define SKAICIAVIMAI_API __declspec(dllexport)
  #else
    #define SKAICIAVIMAI_API __declspec(dllimport)
  #endif
#else
  #define SKAICIAVIMAI_API
#endif

/**
 * @brief Apskaičiuoja pažymių vidurkį.
 * @param nd pažymių vektorius
 * @return vidurkis arba 0, jei vektorius tuščias
 */
SKAICIAVIMAI_API double vidurkis(const std::vector<double>& nd);

/**
 * @brief Apskaičiuoja pažymių medianą.
 * @param nd pažymių vektorius (nekeičiamas – rūšiuojama kopija)
 * @return mediana arba 0, jei vektorius tuščias
 */
SKAICIAVIMAI_API double mediana(const std::vector<double>& nd);

/**
 * @brief Galutinio balo formulė: `0.4 * nd + 0.6 * egzaminas`.
 * @param nd        namų darbų įvertis (vidurkis arba mediana)
 * @param egzaminas egzamino pažymys
 * @return galutinis balas
 */
SKAICIAVIMAI_API double galutinisBalas(double nd, double egzaminas);

/// @brief Bibliotekos versija (parodo, kad funkcija paimta iš DLL).
SKAICIAVIMAI_API const char* skaiciavimuVersija();

#endif
