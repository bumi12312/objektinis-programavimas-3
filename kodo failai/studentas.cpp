#include "studentas.h"
#include <algorithm>
#include <exception>
#include <iomanip>
#include <limits>
#include <numeric>
#include <sstream>
#include <utility>

int Studentas::gyvuObjektu_ = 0;

Studentas::Studentas()
    : Zmogus(), egzaminas_(0.0), galutinisVid_(0.0), galutinisMed_(0.0) {
    ++gyvuObjektu_;
}

Studentas::Studentas(std::istream& is)
    : Zmogus(), egzaminas_(0.0), galutinisVid_(0.0), galutinisMed_(0.0) {
    ++gyvuObjektu_;
    is >> *this;
}

Studentas::Studentas(std::string vardas, std::string pavarde, std::vector<double> nd, double egzaminas)
    : Zmogus(std::move(vardas), std::move(pavarde)),
      nd_(std::move(nd)),
      egzaminas_(egzaminas),
      galutinisVid_(0.0),
      galutinisMed_(0.0) {
    ++gyvuObjektu_;
    perskaiciuoti();
}

Studentas::Studentas(const Studentas& other)
    : Zmogus(other),
      nd_(other.nd_),
      egzaminas_(other.egzaminas_),
      galutinisVid_(other.galutinisVid_),
      galutinisMed_(other.galutinisMed_) {
    ++gyvuObjektu_;
}

Studentas& Studentas::operator=(const Studentas& other) {
    if (this != &other) {
        Zmogus::operator=(other);
        nd_ = other.nd_;
        egzaminas_ = other.egzaminas_;
        galutinisVid_ = other.galutinisVid_;
        galutinisMed_ = other.galutinisMed_;
    }
    return *this;
}

Studentas::~Studentas() {
    --gyvuObjektu_;
}

Studentas::Studentas(Studentas&& other) noexcept
    : Zmogus(std::move(other)),
      nd_(std::move(other.nd_)),
      egzaminas_(other.egzaminas_),
      galutinisVid_(other.galutinisVid_),
      galutinisMed_(other.galutinisMed_) {
    ++gyvuObjektu_;
    other.egzaminas_ = 0.0;
    other.galutinisVid_ = 0.0;
    other.galutinisMed_ = 0.0;
}

Studentas& Studentas::operator=(Studentas&& other) noexcept {
    if (this != &other) {
        Zmogus::operator=(std::move(other));
        nd_ = std::move(other.nd_);
        egzaminas_ = other.egzaminas_;
        galutinisVid_ = other.galutinisVid_;
        galutinisMed_ = other.galutinisMed_;
        other.egzaminas_ = 0.0;
        other.galutinisVid_ = 0.0;
        other.galutinisMed_ = 0.0;
    }
    return *this;
}

void Studentas::perskaiciuoti() {
    galutinisVid_ = galutinisBalas(vidurkis(nd_), egzaminas_);
    galutinisMed_ = galutinisBalas(mediana(nd_), egzaminas_);
}

double Studentas::galBalas(double (*skaiciavimoMetodas)(const std::vector<double>&)) const {
    return galutinisBalas(skaiciavimoMetodas(nd_), egzaminas_);
}

std::istream& Studentas::readStudent(std::istream& is) {
    nd_.clear();
    egzaminas_ = 0.0;
    galutinisVid_ = 0.0;
    galutinisMed_ = 0.0;

    if (!(is >> vardas_ >> pavarde_)) {
        return is;
    }

    double balas;
    while (is >> balas) {
        nd_.push_back(balas);
    }

    if (!nd_.empty()) {
        egzaminas_ = nd_.back();
        nd_.pop_back();
    }

    if (is.eof()) {
        is.clear();
    }

    perskaiciuoti();
    return is;
}

void Studentas::setNd(const std::vector<double>& nd) {
    nd_ = nd;
    perskaiciuoti();
}

void Studentas::setEgzaminas(double egzaminas) {
    egzaminas_ = egzaminas;
    perskaiciuoti();
}

void Studentas::isvesti(std::ostream& os) const {
    std::ios_base::fmtflags senosVel = os.flags();
    std::streamsize senasTikslumas = os.precision();

    os << std::fixed << std::setprecision(2);
    if (&os == &std::cout) {
        os << std::left << std::setw(16) << vardas_
           << std::setw(16) << pavarde_;
        switch (dabartinisIsvedimoRezimas()) {
            case IsvedimoRezimas::Mediana:
                os << galutinisMed_;
                break;
            case IsvedimoRezimas::Abu:
                os << std::left << std::setw(18) << galutinisVid_
                   << std::setw(16) << galutinisMed_;
                break;
            default:
                os << galutinisVid_;
                break;
        }
    } else {
        os << std::left << std::setw(20) << vardas_
           << std::setw(20) << pavarde_
           << galutinisVid_;
    }

    os.flags(senosVel);
    os.precision(senasTikslumas);
}

std::istream& operator>>(std::istream& is, Studentas& s) {
    if (&is == &std::cin) {
        s.nd_.clear();
        s.egzaminas_ = 0.0;
        s.galutinisVid_ = 0.0;
        s.galutinisMed_ = 0.0;

        std::cout << "Vardas: ";
        if (!(is >> s.vardas_)) return is;
        std::cout << "Pavarde: ";
        if (!(is >> s.pavarde_)) return is;
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Namu darbu balai (palikti tuscia, kad baigti):\n";
        while (true) {
            std::string eilute;
            if (!std::getline(is, eilute) || eilute.empty()) break;
            try {
                s.nd_.push_back(std::stod(eilute));
            } catch (const std::exception&) {
                std::cout << "Neteisinga reiksme, bandykite dar karta.\n";
            }
        }

        std::cout << "Egzamino rezultatas: ";
        while (!(is >> s.egzaminas_)) {
            if (is.eof()) return is;
            is.clear();
            is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Neteisinga reiksme, iveskite skaiciu: ";
        }
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        s.perskaiciuoti();
        return is;
    }

    std::string eilute;
    bool rasta = false;
    while (std::getline(is, eilute)) {
        if (eilute.find_first_not_of(" \t\r\n") != std::string::npos) {
            rasta = true;
            break;
        }
    }
    if (!rasta) {
        is.setstate(std::ios::failbit);
        return is;
    }

    std::istringstream iss(eilute);
    s.readStudent(iss);
    if (!iss) {
        is.setstate(std::ios::failbit);
    }
    return is;
}

std::ostream& operator<<(std::ostream& os, const Studentas& s) {
    s.isvesti(os);
    return os;
}

bool Studentas::operator==(const Studentas& other) const {
    return vardas_ == other.vardas_ &&
           pavarde_ == other.pavarde_ &&
           egzaminas_ == other.egzaminas_ &&
           nd_ == other.nd_;
}

bool Studentas::operator!=(const Studentas& other) const {
    return !(*this == other);
}

bool Studentas::operator<(const Studentas& other) const {
    return galutinisVid_ < other.galutinisVid_;
}

bool compare(const Studentas& a, const Studentas& b) {
    return a.vardas() < b.vardas();
}

bool comparePagalPavarde(const Studentas& a, const Studentas& b) {
    return a.pavarde() < b.pavarde();
}

bool comparePagalEgza(const Studentas& a, const Studentas& b) {
    return a.egzaminas() < b.egzaminas();
}

