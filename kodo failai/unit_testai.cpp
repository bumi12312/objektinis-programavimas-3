/**
 * @file unit_testai.cpp
 * @brief Studentas ir Zmogus klasių unit testai (GoogleTest).
 *
 * Paleidimas: sukompiliavus projektą su CMake, paleisti `unit_testai`
 * arba `ctest` komandą build kataloge.
 */
#include <gtest/gtest.h>

#include <memory>
#include <sstream>
#include <type_traits>
#include <vector>

#include "studentas.h"

// ---------------------------------------------------------------------------
// Pagalbinės funkcijos vidurkis() ir mediana()
// ---------------------------------------------------------------------------

TEST(Skaiciavimai, VidurkisTeisingas) {
    EXPECT_DOUBLE_EQ(vidurkis({8, 9, 10}), 9.0);
    EXPECT_DOUBLE_EQ(vidurkis({5}), 5.0);
}

TEST(Skaiciavimai, VidurkisTusciasVektorius) {
    EXPECT_DOUBLE_EQ(vidurkis({}), 0.0);
}

TEST(Skaiciavimai, MedianaNelyginisKiekis) {
    EXPECT_DOUBLE_EQ(mediana({10, 2, 7}), 7.0);
}

TEST(Skaiciavimai, MedianaLyginisKiekis) {
    EXPECT_DOUBLE_EQ(mediana({1, 4, 2, 3}), 2.5);
}

TEST(Skaiciavimai, GalutinioBaloFormuleIsDll) {
    EXPECT_DOUBLE_EQ(galutinisBalas(10, 10), 10.0);
    EXPECT_DOUBLE_EQ(galutinisBalas(5, 10), 0.4 * 5 + 0.6 * 10);
    EXPECT_STREQ(skaiciavimuVersija(), "skaiciavimai.dll v3.0");
}

TEST(Skaiciavimai, MedianaNekeiciaPradiniuDuomenu) {
    const std::vector<double> nd{9, 1, 5};
    mediana(nd);
    EXPECT_EQ(nd, (std::vector<double>{9, 1, 5}));
}

// ---------------------------------------------------------------------------
// Konstruktoriai ir galutinio balo skaičiavimas
// ---------------------------------------------------------------------------

TEST(Studentas, NumatytasisKonstruktoriusViskasNulis) {
    Studentas s;
    EXPECT_TRUE(s.vardas().empty());
    EXPECT_TRUE(s.nd().empty());
    EXPECT_DOUBLE_EQ(s.egzaminas(), 0.0);
    EXPECT_DOUBLE_EQ(s.galutinisVid(), 0.0);
    EXPECT_DOUBLE_EQ(s.galutinisMed(), 0.0);
}

TEST(Studentas, KonstruktoriusApskaiciuojaGalutiniBala) {
    Studentas s("Jonas", "Jonaitis", {8, 9, 10}, 9);
    EXPECT_EQ(s.vardas(), "Jonas");
    EXPECT_EQ(s.pavarde(), "Jonaitis");
    EXPECT_DOUBLE_EQ(s.galutinisVid(), 0.4 * 9 + 0.6 * 9);
    EXPECT_DOUBLE_EQ(s.galutinisMed(), 0.4 * 9 + 0.6 * 9);
}

TEST(Studentas, GalBalasSuSkirtingaisMetodais) {
    Studentas s("A", "B", {1, 2, 9}, 10);
    EXPECT_DOUBLE_EQ(s.galBalas(vidurkis), 0.4 * 4 + 0.6 * 10);
    EXPECT_DOUBLE_EQ(s.galBalas(mediana), 0.4 * 2 + 0.6 * 10);
    EXPECT_DOUBLE_EQ(s.galBalas(), s.galBalas(mediana));  // numatytasis - mediana
}

TEST(Studentas, SetEgzaminasPerskaiciuojaBala) {
    Studentas s("A", "B", {10, 10}, 0);
    s.setEgzaminas(10);
    EXPECT_DOUBLE_EQ(s.galutinisVid(), 10.0);
}

// ---------------------------------------------------------------------------
// Įvestis: readStudent() ir operator>>
// ---------------------------------------------------------------------------

TEST(Ivestis, OperatoriusSkaitoEiluteIsSrauto) {
    std::istringstream in("Ona Onaite 7 8 9 10\n");
    Studentas s;
    in >> s;
    EXPECT_TRUE(in);
    EXPECT_EQ(s.vardas(), "Ona");
    EXPECT_EQ(s.pavarde(), "Onaite");
    EXPECT_EQ(s.nd(), (std::vector<double>{7, 8, 9}));
    EXPECT_DOUBLE_EQ(s.egzaminas(), 10.0);  // paskutinis skaičius - egzaminas
}

TEST(Ivestis, SkaitoKeliasEilutesPraleisdamasTuscias) {
    std::istringstream in("A B 5 6\n\nC D 7 8\n");
    Studentas s1, s2;
    in >> s1 >> s2;
    EXPECT_EQ(s1.vardas(), "A");
    EXPECT_EQ(s2.vardas(), "C");
    EXPECT_DOUBLE_EQ(s2.egzaminas(), 8.0);
}

TEST(Ivestis, NeSkaiciusNustatoFailbit) {
    std::istringstream in("A B 5 x");
    Studentas s;
    s.readStudent(in);
    EXPECT_TRUE(in.fail());
}

TEST(Ivestis, KonstruktoriusIsSrauto) {
    std::istringstream in("Petras Petraitis 10 10 10");
    Studentas s(in);
    EXPECT_EQ(s.pavarde(), "Petraitis");
    EXPECT_DOUBLE_EQ(s.galutinisVid(), 10.0);
}

// ---------------------------------------------------------------------------
// Išvestis: operator<< (ne į std::cout - failo formatas)
// ---------------------------------------------------------------------------

TEST(Isvestis, OperatoriusIsvedaVardaPavardeIrBala) {
    Studentas s("Jonas", "Jonaitis", {8, 9, 10}, 9);
    std::ostringstream out;
    out << s;
    const std::string tekstas = out.str();
    EXPECT_NE(tekstas.find("Jonas"), std::string::npos);
    EXPECT_NE(tekstas.find("Jonaitis"), std::string::npos);
    EXPECT_NE(tekstas.find("9.00"), std::string::npos);
}

// ---------------------------------------------------------------------------
// Rule of Three / Five
// ---------------------------------------------------------------------------

TEST(RuleOfThree, KopijavimoKonstruktoriusSukuriaNepriklausomaKopija) {
    Studentas a("Jonas", "Jonaitis", {8, 9}, 10);
    Studentas b(a);
    EXPECT_EQ(a, b);
    b.setVardas("Petras");
    EXPECT_EQ(a.vardas(), "Jonas");  // originalas nepakito
    EXPECT_NE(a, b);
}

TEST(RuleOfThree, KopijavimoPriskyrimas) {
    Studentas a("Jonas", "Jonaitis", {8, 9}, 10);
    Studentas b;
    b = a;
    EXPECT_EQ(a, b);
    EXPECT_DOUBLE_EQ(b.galutinisVid(), a.galutinisVid());
}

TEST(RuleOfThree, SavipriskyraNesugadinaObjekto) {
    Studentas a("Jonas", "Jonaitis", {8, 9}, 10);
    Studentas& ta_pati = a;
    a = ta_pati;
    EXPECT_EQ(a.vardas(), "Jonas");
    EXPECT_EQ(a.nd().size(), 2u);
}

TEST(RuleOfThree, DestruktoriusIskvieciamasIsejusIsBloko) {
    const int pries = Studentas::gyvuObjektuSk();
    {
        Studentas laikinas("L", "S", {10}, 10);
        EXPECT_EQ(Studentas::gyvuObjektuSk(), pries + 1);
    }
    EXPECT_EQ(Studentas::gyvuObjektuSk(), pries);
}

TEST(RuleOfFive, PerkelimasPerkeliaDuomenis) {
    Studentas a("Jonas", "Jonaitis", {8, 9}, 10);
    Studentas b(std::move(a));
    EXPECT_EQ(b.vardas(), "Jonas");
    EXPECT_EQ(b.nd().size(), 2u);
    EXPECT_TRUE(a.nd().empty());  // NOLINT: tikrinama perkelto objekto būsena
}

// ---------------------------------------------------------------------------
// Abstrakti klasė Zmogus ir paveldėjimas
// ---------------------------------------------------------------------------

TEST(Zmogus, YraAbstraktiKlase) {
    static_assert(std::is_abstract<Zmogus>::value, "Zmogus turi buti abstrakti");
    EXPECT_TRUE(std::is_abstract<Zmogus>::value);
}

TEST(Zmogus, StudentasPaveldiZmogu) {
    EXPECT_TRUE((std::is_base_of<Zmogus, Studentas>::value));
}

TEST(Zmogus, VirtualusDestruktoriusPerBazinesKlasesRodykle) {
    const int pries = Studentas::gyvuObjektuSk();
    std::unique_ptr<Zmogus> z = std::make_unique<Studentas>("A", "B", std::vector<double>{5}, 5);
    EXPECT_EQ(Studentas::gyvuObjektuSk(), pries + 1);
    z.reset();  // trinama per Zmogus* -> turi būti iškviestas ~Studentas()
    EXPECT_EQ(Studentas::gyvuObjektuSk(), pries);
}

TEST(Zmogus, PolimorfinisIsvedimas) {
    Studentas s("Jonas", "Jonaitis", {10}, 10);
    const Zmogus& z = s;
    std::ostringstream out;
    z.isvesti(out);  // kviečiama Studentas::isvesti()
    EXPECT_NE(out.str().find("10.00"), std::string::npos);
}

// ---------------------------------------------------------------------------
// Palyginimo operatoriai
// ---------------------------------------------------------------------------

TEST(Palyginimas, MaziauPagalGalutiniBala) {
    Studentas silpnas("A", "A", {2}, 2);
    Studentas stiprus("B", "B", {10}, 10);
    EXPECT_LT(silpnas, stiprus);
    EXPECT_FALSE(stiprus < silpnas);
}

TEST(Palyginimas, ComparePagalPavarde) {
    Studentas a("X", "Adomaitis", {5}, 5);
    Studentas b("Y", "Zukas", {5}, 5);
    EXPECT_TRUE(comparePagalPavarde(a, b));
    EXPECT_FALSE(comparePagalPavarde(b, a));
}
