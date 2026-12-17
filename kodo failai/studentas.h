/**
 * @mainpage Studentų pažymių programa – v3.0
 *
 * Programa skaičiuoja studentų galutinius balus (`0.4 * ND + 0.6 * egzaminas`,
 * kur ND – namų darbų vidurkis arba mediana), dalina studentus į dvi grupes
 * (`< 5` ir `>= 5`) ir tiria konteinerių bei dalijimo strategijų spartą.
 *
 * Pagrindinės klasės:
 * - Zmogus – abstrakti bazinė klasė (vardas, pavardė, grynai virtuali isvesti()).
 * - Studentas – išvestinė klasė su pažymiais, Rule of Three/Five metodais ir
 *   perdengtais `>>` / `<<` operatoriais.
 *
 * - skaiciavimai.h – vidurkio, medianos ir galutinio balo funkcijos, sukompiliuotos
 *   į atskirą dinaminę biblioteką `skaiciavimai.dll`.
 *
 * Klasių elgsena patikrinta unit testais (`unit_testai.cpp`, GoogleTest).
 * Windows sistemai programa platinama kaip diegimo failas `Setup.exe`.
 */

/**
 * @file studentas.h
 * @brief Klasės Studentas ir su ja susijusių funkcijų aprašas.
 */
#ifndef STUDENTAS_H
#define STUDENTAS_H

#include "zmogus.h"
#include "skaiciavimai.h"
#include <iostream>
#include <string>
#include <vector>

// vidurkis(), mediana() ir galutinisBalas() yra dinaminėje bibliotekoje skaiciavimai.dll

/// @brief Kurį galutinį balą rodyti išvedant į ekraną.
enum class IsvedimoRezimas {
    Vidurkis = 1,  ///< Rodyti galutinį balą pagal vidurkį.
    Mediana = 2,   ///< Rodyti galutinį balą pagal medianą.
    Abu = 3        ///< Rodyti abu galutinius balus.
};

/// @brief Grąžina (ir leidžia pakeisti) globalų išvedimo į ekraną režimą.
inline IsvedimoRezimas& dabartinisIsvedimoRezimas() {
    static IsvedimoRezimas r = IsvedimoRezimas::Vidurkis;
    return r;
}

/**
 * @brief Studentas: vardas, pavardė (iš Zmogus), namų darbų ir egzamino pažymiai.
 *
 * Galutinis balas skaičiuojamas pagal formulę
 * `0.4 * ND + 0.6 * egzaminas`, kur ND – vidurkis arba mediana.
 * Abu galutiniai balai perskaičiuojami automatiškai, kai keičiasi pažymiai.
 *
 * Klasė realizuoja „Rule of Three“ (ir „Rule of Five“) metodus bei perdengtus
 * įvesties `>>` ir išvesties `<<` operatorius.
 *
 * Pavyzdys:
 * @code
 * Studentas s("Jonas", "Jonaitis", {8, 9, 10}, 9);
 * std::cout << s.galutinisVid();   // 9.0
 * std::istringstream in("Ona Onaite 10 10 10");
 * Studentas t;
 * in >> t;                          // nd = {10, 10}, egzaminas = 10
 * @endcode
 */
class Studentas : public Zmogus {
private:
    std::vector<double> nd_;  ///< Namų darbų pažymiai.
    double egzaminas_;        ///< Egzamino pažymys.
    double galutinisVid_;     ///< Galutinis balas pagal ND vidurkį.
    double galutinisMed_;     ///< Galutinis balas pagal ND medianą.

    /// @brief Perskaičiuoja galutinisVid_ ir galutinisMed_ pagal dabartinius pažymius.
    void perskaiciuoti();

    /// @brief Šiuo metu gyvų (sukurtų, bet dar nesunaikintų) Studentas objektų skaičius.
    static int gyvuObjektu_;

public:
    /// @brief Grąžina gyvų Studentas objektų skaičių (naudojama destruktoriaus demonstracijai).
    static int gyvuObjektuSk() { return gyvuObjektu_; }

    /// @brief Numatytasis konstruktorius: visi pažymiai ir balai lygūs 0.
    Studentas();

    /**
     * @brief Sukuria studentą, nuskaitydamas duomenis iš srauto (per operator>>).
     * @param is įvesties srautas
     */
    explicit Studentas(std::istream& is);

    /**
     * @brief Sukuria studentą iš pateiktų duomenų ir apskaičiuoja galutinius balus.
     * @param vardas    vardas
     * @param pavarde   pavardė
     * @param nd        namų darbų pažymiai
     * @param egzaminas egzamino pažymys
     */
    Studentas(std::string vardas, std::string pavarde, std::vector<double> nd, double egzaminas);

    /// @brief Kopijavimo konstruktorius (Rule of Three): sukuria nepriklausomą kopiją.
    Studentas(const Studentas& other);
    /// @brief Kopijavimo priskyrimo operatorius (Rule of Three), apsaugotas nuo savipriskyros.
    Studentas& operator=(const Studentas& other);
    /// @brief Destruktorius (Rule of Three): sumažina gyvų objektų skaitiklį.
    ~Studentas() override;

    /// @brief Perkėlimo konstruktorius (Rule of Five).
    Studentas(Studentas&& other) noexcept;
    /// @brief Perkėlimo priskyrimo operatorius (Rule of Five).
    Studentas& operator=(Studentas&& other) noexcept;

    /// @brief Egzamino pažymys.
    inline double egzaminas() const { return egzaminas_; }
    /// @brief Namų darbų pažymiai.
    inline const std::vector<double>& nd() const { return nd_; }
    /// @brief Galutinis balas pagal ND vidurkį.
    inline double galutinisVid() const { return galutinisVid_; }
    /// @brief Galutinis balas pagal ND medianą.
    inline double galutinisMed() const { return galutinisMed_; }

    /**
     * @brief Apskaičiuoja galutinį balą pasirinktu ND skaičiavimo metodu.
     * @param skaiciavimoMetodas funkcija ND įverčiui (pvz. vidurkis arba mediana)
     * @return 0.4 * metodas(ND) + 0.6 * egzaminas
     */
    double galBalas(double (*skaiciavimoMetodas)(const std::vector<double>&) = mediana) const;

    /**
     * @brief Nuskaito studentą iš vienos eilutės srauto: `vardas pavarde nd1 nd2 ... egz`.
     *
     * Paskutinis skaičius laikomas egzamino pažymiu.
     * @param is įvesties srautas
     * @return tas pats srautas (failbit nustatomas, jei eilutėje yra ne skaičius)
     */
    std::istream& readStudent(std::istream& is);

    /// @brief Pakeičia ND pažymius ir perskaičiuoja galutinius balus.
    void setNd(const std::vector<double>& nd);
    /// @brief Pakeičia egzamino pažymį ir perskaičiuoja galutinius balus.
    void setEgzaminas(double egzaminas);

    /**
     * @brief Išveda studentą į srautą.
     *
     * Į `std::cout` – lentelės stulpeliais pagal dabartinisIsvedimoRezimas();
     * į kitus srautus (failus) – vardas, pavardė ir galutinis balas (vid.).
     * @param os išvesties srautas
     */
    void isvesti(std::ostream& os) const override;

    /**
     * @brief Įvesties operatorius.
     *
     * Su `std::cin` – interaktyvi įvestis (klausia vardo, pavardės, ND ir egzamino);
     * su failu ar `std::istringstream` – nuskaito vieną netuščią eilutę.
     */
    friend std::istream& operator>>(std::istream& is, Studentas& s);

    /// @brief Išvesties operatorius (kviečia isvesti()).
    friend std::ostream& operator<<(std::ostream& os, const Studentas& s);

    /// @brief Lygūs, jei sutampa vardas, pavardė, ND ir egzaminas.
    bool operator==(const Studentas& other) const;
    /// @brief Priešingas operator==.
    bool operator!=(const Studentas& other) const;
    /// @brief Palygina pagal galutinį balą (vidurkį).
    bool operator<(const Studentas& other) const;
};

/// @brief Studentai, padalinti į dvi grupes pagal galutinį balą.
struct Kategorijos {
    std::vector<Studentas> vargsiukai;  ///< Galutinis balas < 5.
    std::vector<Studentas> kietiakiai;  ///< Galutinis balas >= 5.
};

/// @brief Palygina studentus pagal vardą.
bool compare(const Studentas& a, const Studentas& b);
/// @brief Palygina studentus pagal pavardę.
bool comparePagalPavarde(const Studentas& a, const Studentas& b);
/// @brief Palygina studentus pagal egzamino pažymį.
bool comparePagalEgza(const Studentas& a, const Studentas& b);

#endif
