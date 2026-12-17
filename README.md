# Studentų pažymių programa – v3.0 (diegimo paketas `Setup.exe`)

Programa skirta studentų galutiniams balams apskaičiuoti pagal namų darbų (vidurkį arba medianą) ir egzamino rezultatus, duomenims surūšiuoti, suskirstyti į dvi kategorijas (`< 5.0` ir `>= 5.0`) bei `std::vector` ir `std::list` konteinerių ir skirstymo strategijų spartai tirti.

---

## Greitas įdiegimas (Windows) – `Setup.exe`

1. Atsisiųskite **`Setup.exe`** iš [Releases](../../releases) puslapio (naujausias `v3.0` leidimas → *Assets*).
2. Paleiskite `Setup.exe`. Windows paprašys administratoriaus teisių (diegiama į `C:\Program Files`) – spauskite **Taip**.
   *(Jei pasirodo „Windows protected your PC“ – spauskite **More info → Run anyway**, nes failas nepasirašytas skaitmeniniu parašu.)*
3. Diegimo vedlyje: **Toliau → Sutinku** (licencija) → paliekamas aplankas **`C:\Program Files\VU\Vytautas-Paluckas`** → **Įdiegti** → **Baigti**.
4. Programą paleiskite per **Start → VU → Vytautas-Paluckas → Studentu pazymiu programa** arba darbalaukio nuorodą. Programa visada paleidžiama **administratoriaus teisėmis**.
5. **Išdiegimas:** *Parametrai → Programos → Įdiegtos programos* → „Studentu pazymiu programa (Vytautas-Paluckas)“ → **Išdiegti**, arba **Start → VU → Vytautas-Paluckas → Isdiegti**.

<details>
<summary><b>Ką įdiegia <code>Setup.exe</code> (v3.0)</b></summary>

| Kas | Kur |
| :--- | :--- |
| Programa `studentai.exe` | `C:\Program Files\VU\Vytautas-Paluckas\` |
| Dinaminė biblioteka `skaiciavimai.dll` | `C:\Program Files\VU\Vytautas-Paluckas\` |
| `Naudojimosi instrukcija.txt`, `LICENSE.txt` | `C:\Program Files\VU\Vytautas-Paluckas\` |
| Darbo aplankas (čia kuriami `studentai*.txt` ir kt.) | `C:\Program Files\VU\Vytautas-Paluckas\duomenys\` |
| Išdiegimo programa `Isdiegti.exe` | `C:\Program Files\VU\Vytautas-Paluckas\` |
| Start meniu nuorodos: programa, instrukcija, duomenų aplankas, išdiegimas | **Start → VU → Vytautas-Paluckas** (visiems vartotojams) |
| Darbalaukio nuoroda | `Studentu pazymiu programa` |
| Įrašas „Programos ir funkcijos“ sąraše | „Studentu pazymiu programa (Vytautas-Paluckas)“, leidėjas VU, versija 3.0 |

**Administratoriaus teisės:**
- pats `Setup.exe` reikalauja administratoriaus teisių (`RequestExecutionLevel admin`);
- įdiegta programa visada paleidžiama kaip administratorius – diegimo metu registre įrašoma `HKLM\Software\Microsoft\Windows NT\CurrentVersion\AppCompatFlags\Layers` → `RUNASADMIN`, o nuorodose įjungiama *Run as administrator* žymė.

**Išdiegimas** pašalina visus failus, darbo aplanką, nuorodas ir registro įrašus.

**Diegimo paketo kūrimas** (scenarijus `diegimas/setup.nsi`, [NSIS](https://nsis.sourceforge.io)):
1. Sukompiliuokite programą Windows sistemai (Release) – žr. žemiau esančią CMake instrukciją.
2. `studentai.exe` ir `skaiciavimai.dll` nukopijuokite į `diegimas/failai/`.
3. Aplanke `diegimas` įvykdykite `makensis setup.nsi` – sukuriamas `Setup.exe`.

</details>

<details>
<summary><b>Dinaminė biblioteka <code>skaiciavimai.dll</code> (v3.0)</b></summary>

Galutinio balo skaičiavimo funkcijos iškeltos į atskirą dinaminę biblioteką:

| Funkcija | Paskirtis |
| :--- | :--- |
| `double vidurkis(const std::vector<double>&)` | ND vidurkis |
| `double mediana(const std::vector<double>&)` | ND mediana |
| `double galutinisBalas(double nd, double egz)` | `0.4 * nd + 0.6 * egz` |
| `const char* skaiciavimuVersija()` | Bibliotekos versija (rodoma programos pradžioje) |

- Antraštė `skaiciavimai.h` naudoja makrokomandą `SKAICIAVIMAI_API`: kompiliuojant biblioteką ji tampa `__declspec(dllexport)`, o programai – `__declspec(dllimport)`.
- CMake: `add_library(skaiciavimai SHARED skaiciavimai.cpp)`, o `studentai`, `palyginimas_O*` ir `unit_testai` su ja susiejami per `target_link_libraries`.
- Klasė `Studentas` (`perskaiciuoti()`, `galBalas()`) kviečia šias funkcijas iš DLL. Programos pradžioje išvedama eilutė `Studentu pazymiu programa v3.0 (naudojama skaiciavimai.dll v3.0)`.
- Ištrynus `skaiciavimai.dll`, programa nepasileidžia (Windows praneša, kad DLL nerasta) – tai įrodo, kad funkcijos imamos iš bibliotekos.

</details>

---

<details>
<summary><b>Kompiliavimas iš išeities kodo (CMake, bet kuri OS)</b></summary>

**Reikalinga:** C++17 kompiliatorius (GCC / MinGW, Clang arba MSVC), [CMake](https://cmake.org/download/) ≥ 3.14 ir interneto ryšys pirmam sukonfigūravimui (CMake automatiškai atsisiunčia GoogleTest unit testams).

1. **Atsisiųskite projektą:** GitHub puslapyje **Code → Download ZIP** (arba `git clone`) ir išarchyvuokite.
2. **Patikrinkite CMake:** `cmake --version`. Jei neįdiegtas – [cmake.org/download](https://cmake.org/download/) (Windows), `brew install cmake` (macOS), `sudo apt-get install cmake` (Linux).
3. **Sukonfigūruokite ir sukompiliuokite** (aplanke **`kodo failai`**):
   ```bash
   cmake -B build
   cmake --build build --config Release
   ```
   *(Windows su MinGW: `cmake -B build -G "MinGW Makefiles"`. Be unit testų / be interneto: `cmake -B build -DBUILD_TESTS=OFF`.)*
4. **Sukuriami vykdomieji failai** (`build` arba `build\Release` aplanke):

   | Failas | Paskirtis |
   | :--- | :--- |
   | `studentai` | Pagrindinė programa (meniu) |
   | `studentai_O1`, `studentai_O2`, `studentai_O3` | Ta pati programa su `-O1`, `-O2`, `-O3` optimizavimu |
   | `palyginimas_O1`, `_O2`, `_O3` | `struct` / `class` spartos matavimas (žr. v1.1 skyrių) |
   | `unit_testai` | GoogleTest unit testai |
   | `skaiciavimai.dll` (`libskaiciavimai.so`) | Dinaminė biblioteka – turi būti tame pačiame aplanke kaip `.exe` |

5. **Unit testų paleidimas:**
   ```bash
   cd build
   ctest            # arba: ./unit_testai
   ```
6. **Dokumentacijos generavimas** (nebūtina – sugeneruota jau įkelta į `docs/html`): repozicijos šakniniame aplanke `doxygen Doxyfile`.

</details>

<details>
<summary><b>Naudojimosi instrukcija</b></summary>

Paleiskite `studentai` (`studentai.exe`) – atsidarys meniu. Įveskite punkto numerį ir paspauskite Enter.

| Meniu | Ką daro |
| :---: | :--- |
| **1** | Studentų duomenų įvedimas ranka (vardas, pavardė, ND pažymiai iki tuščios eilutės, egzaminas) – per `cin >> studentas`. |
| **2** | Įvedamas vardas ir pavardė, o pažymiai sugeneruojami atsitiktinai. |
| **3** | Duomenų nuskaitymas iš failo (formatas: `Vardas Pavarde ND1 ... NDn Egz`). |
| **4** | Rezultatų išvedimas ekrane: galutinis balas pagal vidurkį, medianą arba abu. |
| **5** | Sugeneruojami 5 testiniai failai `studentai1000.txt` … `studentai10000000.txt` (jei jau yra – galima naudoti esamus). |
| **6** | Studentų dalijimas į `vargsiukai` (`< 5`) ir `kietiakiai` (`>= 5`) bei įrašymas į failus. |
| **7** | Spartos analizė su visais sugeneruotais failais (nuskaitymas, dalijimas, rūšiavimas, išvedimas). |
| **8** | `std::vector` ir `std::list` palyginimas (3 bandymų vidurkis). |
| **9** | Rankinis įvedimas su objektų adresų atmintyje rodymu. |
| **10** | Trijų dalijimo strategijų palyginimas (galima pasirinkti failus, pvz. `1 2 3`). |
| **11** | Abstrakčios klasės `Zmogus`, paveldėjimo ir *Rule of Three* demonstracija. |
| **0** | Programos pabaiga. |

**Patarimas:** pirmiausia paleiskite **5** (sugeneruoti failus), tada **7**, **8** arba **10**. Testiniai failai sukuriami tame aplanke, iš kurio paleista programa.

</details>

<details>
<summary><b>Repozicijos struktūra</b></summary>

| Kelias | Turinys |
| :--- | :--- |
| `kodo failai/` | Programos išeities kodas (`.h`, `.cpp`) ir `CMakeLists.txt` |
| `kodo failai/zmogus.h`, `studentas.h` | Klasės `Zmogus` (abstrakti) ir `Studentas` (išvestinė) |
| `kodo failai/unit_testai.cpp` | GoogleTest unit testai |
| `kodo failai/skaiciavimai.h`, `.cpp` | Dinaminės bibliotekos `skaiciavimai.dll` kodas |
| `diegimas/setup.nsi` | Diegimo paketo (`Setup.exe`) scenarijus (NSIS) |
| `diegimas/Naudojimosi instrukcija.txt` | Instrukcija, kuri įdiegiama kartu su programa |
| `docs/html/` | Doxygen sugeneruota HTML dokumentacija (atidaryti `docs/html/index.html`) |
| `Doxyfile` | Doxygen konfigūracija |
| `nuotraukos/` | README naudojamos ekrano nuotraukos |

</details>

<details>
<summary><b>Pagrindinės programos funkcijos</b></summary>

- **Duomenų įvestis ir generavimas:** rankinis duomenų įvedimas, atsitiktinis studentų generavimas, duomenų nuskaitymas iš failo bei 5 testinių failų (`1 000` – `10 000 000` įrašų) generavimas.
- **Galutinio balo skaičiavimas:** naudojama formulė {Galutinis} = 0.4*{ND} + 0.6*{Egzaminas} (pasirenkant ND vidurkį arba medianą).
- **Kategorizavimas ir rūšiavimas:** studentų skirstymas į dvi grupes (`< 5.0` ir `>= 5.0`), rūšiavimas pagal vardą, pavardę arba galutinį balą bei išvedimas į ekraną ar atskirus failus.
- **Konteinerių ir atminties tyrimas:** `std::vector` ir `std::list` operacijų laiko palyginimas (3 bandymų vidurkis), objektų adresų atmintyje stebėjimas bei 3 skirstymo strategijų efektyvumo analizė.

</details>

<details>
<summary><b>Versijų istorija (Releases)</b></summary>

- **v0.1** – Pradinė programos versija: rankinis duomenų įvedimas, atsitiktinis pažymių generavimas, galutinio balo skaičiavimas pagal vidurkį ir medianą, rezultatų išvedimas terminale.
- **v0.2** – Sukurtas studentų failų generatorius, studentų skaidymas į dvi grupes (`>= 5.0` ir `< 5.0`), rikiavimas ir modulinė failų struktūra.
- **v0.3** – Pridėtas `std::list` konteinerio palaikymas ir detali spartos bei adresų atmintyje analizė.
- **v1.0** – Realizuotos ir ištirtos 3 studentų skirstymo strategijos bei STL algoritmai (`std::partition`, `std::list::splice`), pridėtas `CMakeLists.txt`.
- **v1.1** – `struct studentas` pakeistas į `class Studentas` su inkapsuliacija ir *Rule of Five*, atliktas `struct` ir `class` palyginimas su `-O1`, `-O2`, `-O3`.
- **v1.2** – Realizuoti ir pademonstruoti *Rule of Three* metodai (`Studentas(const Studentas&)`, `operator=`, `~Studentas()`) bei perdengti įvesties (`operator>>`), išvesties (`operator<<`) ir palyginimo (`==`, `!=`, `<`) operatoriai.
- **v1.5** – Sukurta abstrakti bazinė klasė `Zmogus` (su grynai virtualia funkcija `isvesti() = 0` ir virtualiu destruktoriumi), iš jos išvesta klasė `Studentas` (`public Zmogus`), išlaikant *Rule of Three* bei visą `v1.2` funkcionalumą.
- **v2.0** – Galutinė versija: Doxygen HTML dokumentacija (`docs/html`), 25 GoogleTest unit testai klasėms `Studentas` ir `Zmogus`, CMake diegimas su testais (`ctest`), išsami naudojimosi ir diegimo instrukcija, sutvarkyta repozicija.
- **v3.0** – Diegimo paketas `Setup.exe` (NSIS): diegimas į `C:\Program Files\VU\Vytautas-Paluckas`, nuorodos darbalaukyje ir Start meniu (VU → Vytautas-Paluckas), programa paleidžiama administratoriaus teisėmis, išdiegimas per „Programos ir funkcijos“. Skaičiavimo funkcijos iškeltos į dinaminę biblioteką `skaiciavimai.dll`.

</details>

---

# Spartos analizė

Testavimo sistema:
- CPU: CPU Intel(R) Core(TM) Ultra 7 258V
- RAM: 32 GB
- Diskas: SSD (NVMe)
- Kompiliatorius: GNU GCC, Release režimas

<details>
<summary><b>Failų generavimas</b></summary>

| Įrašų skaičius | Laikas (s) | 
|----------------|------------| 
| 1000 | 0.001455 |
| 10000 | 0.004054 | 
| 100000 | 0.035151 | 
| 1000000 | 0.32785 | 
| 10000000 | 3.32368 |

</details>

<details>
<summary><b>Failų testavimas (vector tipo konteineriai)</b></summary>

1000 įrašų:

<img width="1784" height="270" alt="image" src="https://github.com/user-attachments/assets/721d3335-7a07-42cf-b258-4664d97821eb" />

10000 įrašų:

<img width="1802" height="272" alt="image" src="https://github.com/user-attachments/assets/926973bc-5434-468e-a124-a6b43d2ca107" />

100000 įrašų:

<img width="1816" height="274" alt="image" src="https://github.com/user-attachments/assets/42a95cb4-a098-4ed3-9685-565b414f235f" />

1000000 įrašų:

<img width="1844" height="262" alt="image" src="https://github.com/user-attachments/assets/5ad01bf7-f825-4364-a169-cfc5d8b93f75" />

10000000 įrašų:

<img width="1858" height="266" alt="image" src="https://github.com/user-attachments/assets/4c7dfe92-96e0-4dbc-84d9-5924e10a8c59" />

</details>

<details>
<summary><b>Failų testavimas (list tipo konteineriai)</b></summary>

1000 įrašų:

<img width="1782" height="272" alt="image" src="https://github.com/user-attachments/assets/0464fdb3-1402-4a3d-9db6-9b813c48cd0f" />

10000 įrašų:

<img width="1800" height="268" alt="image" src="https://github.com/user-attachments/assets/e0e3b1b7-af29-490d-9fec-a5366ce7f90e" />

100000 įrašų:

<img width="1812" height="270" alt="image" src="https://github.com/user-attachments/assets/b2bb8524-30f7-4af0-8541-5e1fa122ee4d" />

1000000 įrašų:

<img width="1842" height="268" alt="image" src="https://github.com/user-attachments/assets/f4093aad-2983-425d-a028-d82830a60009" />

10000000 įrašų:

<img width="1854" height="262" alt="image" src="https://github.com/user-attachments/assets/b9c89ac1-6baf-4429-bebb-1bbea4753857" />

</details>

<details>
<summary><b>Konteinerių palyginimas (<code>std::vector</code> vs <code>std::list</code>)</b></summary>

Matavimai atlikti apdorojant failus nuo `1 000` iki `10 000 000` įrašų (rūšiavimas pagal galutinį balą):

### 1 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 0.00187 | 0.00184 |
| Dalinimas | 0.00015 | 0.00016 |
| Rūšiavimas | 0.00022 | 0.00012 |
| Išvedimas (kietiakiai) | 0.00879 | 0.00787 |
| Išvedimas (vargšiukai) | 0.00628 | 0.00565 |
| **Viso** | **0.01731** | **0.01563** |

### 10 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 0.01206 | 0.01292 |
| Dalinimas | 0.00081 | 0.00155 |
| Rūšiavimas | 0.00190 | 0.00248 |
| Išvedimas (kietiakiai) | 0.01021 | 0.01915 |
| Išvedimas (vargšiukai) | 0.00624 | 0.00773 |
| **Viso** | **0.03123** | **0.04383** |

### 100 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 0.12939 | 0.13372 |
| Dalinimas | 0.01206 | 0.01823 |
| Rūšiavimas | 0.03116 | 0.09533 |
| Išvedimas (kietiakiai) | 0.08989 | 0.10513 |
| Išvedimas (vargšiukai) | 0.06908 | 0.07236 |
| **Viso** | **0.33157** | **0.42476** |

### 1 000 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 1.11905 | 1.42057 |
| Dalinimas | 0.11981 | 0.17740 |
| Rūšiavimas | 0.34569 | 1.71010 |
| Išvedimas (kietiakiai) | 0.63137 | 1.17117 |
| Išvedimas (vargšiukai) | 0.45631 | 0.78135 |
| **Viso** | **2.67222** | **5.26059** |

### 10 000 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 2.94296 | 3.67503 |
| Dalinimas | 0.28958 | 0.46019 |
| Rūšiavimas | 1.14340 | 3.68235 |
| Išvedimas (kietiakiai) | 2.02912 | 2.70843 |
| Išvedimas (vargšiukai) | 1.44773 | 2.04600 |
| **Viso** | **7.85280** | **12.57200** |

</details>

<details>
<summary><b>Strategijų testavimas – Studentų skirstymo strategijų palyginimas (3 bandymų vidurkis)</b></summary>

- **1 strategija:** bendro konteinerio skaidymas į du naujus konteinerius (`vargsiukai` ir `kietiakiai`), paliekant pradinį konteinerį nepakeistą.
- **2 strategija:** vieno naujo konteinerio (`vargsiukai`) sukūrimas ir atitinkamų įrašų trynimas iš bendro konteinerio (`erase`). *(Pastaba: `std::vector` su `1 000 000` ir `10 000 000` įrašų šioje strategijoje netestuotas dėl kvadratinio $O(n^2)$ sudėtingumo – jau ties `100 000` įrašų vykdymas užtruko `18,66 s`).*
- **3 strategija:** optimizuotas skaidymas vietoje (`std::vector` – `std::partition` + elementų perkėlimas `std::make_move_iterator`, `std::list` – mazgų perkėlimas per `std::list::splice`).

### 1 strategija (s)
| Įrašų skaičius | Vector (s) | List (s) |
| :--- | :---: | :---: |
| 1 000 | 0.00021 | 0.00017 |
| 10 000 | 0.00161 | 0.00151 |
| 100 000 | 0.01320 | 0.01746 |
| 1 000 000 | 0.13609 | 0.21424 |
| 10 000 000 | 0.46285 | 0.47886 |

### 2 strategija (s)
| Įrašų skaičius | Vector (s) | List (s) |
| :--- | :---: | :---: |
| 1 000 | 0.00179 | 0.00014 |
| 10 000 | 0.16201 | 0.00064 |
| 100 000 | 18.65723 | 0.00747 |
| 1 000 000 | - | 0.07991 |
| 10 000 000 | - | 0.14764 |

### 3 strategija (s)
| Įrašų skaičius | Vector (s) | List (s) |
| :--- | :---: | :---: |
| 1 000 | 0.00004 | 0.00001 |
| 10 000 | 0.00033 | 0.00014 |
| 100 000 | 0.00324 | 0.00275 |
| 1 000 000 | 0.03116 | 0.02856 |
| 10 000 000 | 0.08643 | 0.06834 |

</details>

<details>
<summary><b>STL algoritmų palyginimas (<code>std::vector</code>, 3 strategija)</b></summary>

Palyginti keturi realizacijos variantai:
- **3a (`copy + remove`):** `std::copy_if` į `vargsiukai` + `std::remove_if` su `erase` pradiniame vektoriuje.
- **3b (`partition`):** `std::partition` + perkėlimas į `vargsiukai` ir `erase`.
- **3c (`stable_partition`):** `std::stable_partition` (išlaikant pradinę tvarką) + perkėlimas ir `erase`.
- **3d (`remove_copy_if`):** `std::remove_copy_if` + `std::remove_if` su `erase`.

| Įrašų skaičius | 3a copy+remove (s) | 3b partition (s) | 3c stable_part (s) | 3d remove_copy (s) |
| :--- | :---: | :---: | :---: | :---: |
| 1 000 | 0.00010 | 0.00004 | 0.00008 | 0.00018 |
| 10 000 | 0.00145 | 0.00033 | 0.00090 | 0.00158 |
| 100 000 | 0.01020 | 0.00324 | 0.00777 | 0.01431 |
| 1 000 000 | 0.10620 | 0.03116 | 0.06750 | 0.14352 |
| 10 000 000 | 0.30661 | 0.08643 | 0.26312 | 0.49473 |

</details>

<details>
<summary><b>Laikų sklaida (min – max per 3 bandymus) ir atminties sąnaudos</b></summary>

### `std::vector` laikų sklaida (s)
| Įrašų skaičius | 1 strategija | 2 strategija | 3 strategija (`partition`) |
| :--- | :---: | :---: | :---: |
| 1 000 | 0.0002 – 0.0002 | 0.0016 – 0.0021 | 0.0000 – 0.0001 |
| 10 000 | 0.0015 – 0.0017 | 0.1540 – 0.1769 | 0.0003 – 0.0003 |
| 100 000 | 0.0121 – 0.0151 | 18.3383 – 18.8210 | 0.0031 – 0.0034 |
| 1 000 000 | 0.1320 – 0.1389 | - | 0.0288 – 0.0327 |
| 10 000 000 | 0.3951 – 0.5548 | - | 0.0856 – 0.0870 |

### `std::list` laikų sklaida (s)
| Įrašų skaičius | 1 strategija | 2 strategija | 3 strategija (`splice`) |
| :--- | :---: | :---: | :---: |
| 1 000 | 0.0002 – 0.0002 | 0.0001 – 0.0003 | 0.0000 – 0.0000 |
| 10 000 | 0.0015 – 0.0016 | 0.0006 – 0.0007 | 0.0001 – 0.0002 |
| 100 000 | 0.0164 – 0.0191 | 0.0069 – 0.0083 | 0.0023 – 0.0032 |
| 1 000 000 | 0.1916 – 0.2501 | 0.0770 – 0.0826 | 0.0268 – 0.0310 |
| 10 000 000 | 0.4634 – 0.4966 | 0.1349 – 0.1643 | 0.0554 – 0.0941 |

### Apytikslės atminties sąnaudos po dalijimo
| Įrašų skaičius | 1 str. objektų sk. | 2/3 str. objektų sk. | Vector 1 str. (MB) | Vector 2/3 str. (MB) | List 1 str. (MB) | List 2/3 str. (MB) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| 1 000 | 2 000 | 1 000 | 0.26 | 0.13 | 0.27 | 0.13 |
| 10 000 | 20 000 | 10 000 | 2.59 | 1.30 | 2.67 | 1.34 |
| 100 000 | 200 000 | 100 000 | 25.94 | 12.97 | 26.70 | 13.35 |
| 1 000 000 | 2 000 000 | 1 000 000 | 259.40 | 129.70 | 267.03 | 133.51 |
| 10 000 000 | 5 829 988 | 2 914 994 | 756.15 | 378.07 | 778.39 | 389.19 |

</details>

<details>
<summary><b><code>struct</code> (v1.0) ir <code>class</code> (v1.1) palyginimas su optimizavimo flag'ais (<code>-O1</code>, <code>-O2</code>, <code>-O3</code>)</b></summary>

**Metodika.** Naudojamas vienas fiksuotas konteineris `std::vector` ir greičiausia dalijimo strategija (`std::partition` + perkėlimas į `vargsiukai`). Matuojama visa darbo eiga: nuskaitymas iš failo → dalijimas → rūšiavimas pagal galutinį balą → išvedimas į du failus. Kiekvienas rezultatas – **5 bandymų vidurkis**. Abi versijos testuotos su tais pačiais `studentai100000.txt` ir `studentai1000000.txt` failais ir ta pačia matavimo programa `palyginimas.cpp` (`v1.0` versijai kompiliuota su `-DSTRUCT_VERSIJA`).

Testavimo sistema šiam palyginimui: Intel Xeon @ 2.10 GHz (2 branduoliai), Linux, GCC 13.3, `-std=c++17`.

### Darbo eigos laikai (s), 100 000 įrašų
| Versija | Flag'as | Nuskaitymas | Dalijimas | Rūšiavimas | Išvedimas | **Viso** |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| struct | -O1 | 0.0614 | 0.0032 | 0.0184 | 0.0267 | **0.1097** |
| struct | -O2 | 0.0768 | 0.0041 | 0.0258 | 0.0366 | **0.1433** |
| struct | -O3 | 0.0675 | 0.0035 | 0.0178 | 0.0346 | **0.1234** |
| class | -O1 | 0.1125 | 0.0036 | 0.0209 | 0.0372 | **0.1741** |
| class | -O2 | 0.1047 | 0.0038 | 0.0219 | 0.0397 | **0.1701** |
| class | -O3 | 0.1072 | 0.0035 | 0.0195 | 0.0465 | **0.1768** |

### Darbo eigos laikai (s), 1 000 000 įrašų
| Versija | Flag'as | Nuskaitymas | Dalijimas | Rūšiavimas | Išvedimas | **Viso** |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| struct | -O1 | 0.7560 | 0.0360 | 0.2612 | 0.2735 | **1.3267** |
| struct | -O2 | 0.7366 | 0.0347 | 0.2922 | 0.2941 | **1.3577** |
| struct | -O3 | 0.6789 | 0.0374 | 0.2517 | 0.2743 | **1.2423** |
| class | -O1 | 1.2660 | 0.0397 | 0.3030 | 0.2999 | **1.9086** |
| class | -O2 | 1.2716 | 0.0420 | 0.2747 | 0.2916 | **1.8800** |
| class | -O3 | 1.2902 | 0.0396 | 0.2954 | 0.3026 | **1.9278** |

### Suvestinė: greitis ir vykdomojo failo dydis
| Versija | Flag'as | 100 000 (s) | 1 000 000 (s) | Vykdomojo failo (`studentai`) dydis |
| :--- | :---: | :---: | :---: | :---: |
| struct | -O1 | 0.1097 | 1.3267 | 207 024 B (~202 KB) |
| struct | -O2 | 0.1433 | 1.3577 | 193 016 B (~188 KB) |
| struct | -O3 | 0.1234 | 1.2423 | 260 488 B (~254 KB) |
| class | -O1 | 0.1741 | 1.9086 | 196 424 B (~192 KB) |
| class | -O2 | 0.1701 | 1.8800 | 212 184 B (~207 KB) |
| class | -O3 | 0.1768 | 1.9278 | 236 024 B (~230 KB) |

### Windows (MinGW) matavimas
Ta pati `class` versija su `-O1` Windows/MinGW sistemoje (Intel Core Ultra 7 258V):

| Failas | Nuskaitymas | Dalijimas | Rūšiavimas | Išvedimas | **Viso** |
| :--- | :---: | :---: | :---: | :---: | :---: |
| 100 000 | 1.5991 | 0.0030 | 0.0172 | 0.0776 | **1.6970** |
| 1 000 000 | 17.8954 | 0.0359 | 0.2345 | 0.9212 | **19.0870** |

### Kaip pakartoti matavimus
Sukompiliavus projektą su CMake, `build` aplanke atsiranda `palyginimas_O1`, `palyginimas_O2`, `palyginimas_O3`. Į tą patį aplanką įdėjus `studentai100000.txt` ir `studentai1000000.txt` ir paleidus programą, rezultatai išvedami į ekraną ir pridedami į `palyginimo_rezultatai.txt` (`versija;flag;failas;nuskaitymas;dalijimas;rusiavimas;isvedimas;viso`).

</details>

<details>
<summary><b><code>Studentas</code> klasės <i>Rule of Three</i> ir perdengtų operatorių paaiškinimas (v1.2)</b></summary>

### Trijų metodų taisyklė (*Rule of Three*)
Klasėje `Studentas` realizuoti visi trys specialieji gyvavimo ciklo metodai:
* **Kopijavimo konstruktorius (`Studentas(const Studentas& other)`):** sukuria nepriklausomą objekto kopiją (nukopijuoja `vardas_`, `pavarde_`, `nd_` vektorių ir galutinius balus), todėl pakeitus kopiją originalas lieka nepakitęs.
* **Kopijavimo priskyrimo operatorius (`Studentas& operator=(const Studentas& other)`):** saugiai perrašo egzistuojančio objekto laukus (`if (this != &other)` apsauga nuo savipriskyros) ir grąžina `*this`.
* **Destruktorius (`~Studentas()`):** iškviečiamas automatiškai, kai objektas baigia gyvavimo ciklą (pvz., išeina iš bloko `{ }`). Nariai `std::string` ir `std::vector` patys atlaisvina savo atmintį (RAII), todėl destruktorius papildomai tik sumažina statinį gyvų objektų skaitiklį `gyvuObjektu_`. Skaitiklis didinamas kiekviename konstruktoriuje, o demonstracijoje parodoma, kad išėjus iš bloko jis sumažėja – tai įrodo, jog destruktorius tikrai iškviestas.

### Perdengti įvesties (`operator>>`) ir išvesties (`operator<<`) operatoriai

| Operacija | Kaip realizuota ir naudojama |
| :--- | :--- |
| **Įvestis rankiniu būdu** (`std::cin >> stud`) | Kai `operator>>` kviečiamas su `std::cin`, operatorius interaktyviai paprašo įvesti vardą, pavardę, namų darbų pažymius (iki tuščios eilutės) ir egzamino balą, patikrina įvesties korektiškumą ir apskaičiuoja galutinius balus. |
| **Įvestis automatiniu būdu** | Generuojant atsitiktinius duomenis (`generuotiAtsitiktinai`), atsitiktinai parinkti pažymiai perduodami parametrizuotam konstruktoriui `Studentas(vardas, pavarde, nd, egz)`, o sukurtas įrašas išvedamas per `std::cout << stud`. |
| **Įvestis iš failo** (`failas >> stud`) | Kai `operator>>` kviečiamas su `std::ifstream` arba `std::istringstream`, jis nuskaito vieną netuščią failo eilutę, atskiria vardą, pavardę, namų darbų pažymius bei paskutinį skaičių (egzaminą) ir užpildo `Studentas` objektą. |
| **Išvestis į ekraną** (`std::cout << stud`) | Kai `operator<<` kviečiamas su `std::cout`, išvestis lygiuojama lentelės stulpeliais (`setw(16)`) ir spausdinamas vidurkis, mediana arba abu rezultatai (pagal pasirinktą `IsvedimoRezimas`), išsaugant pradines srauto vėliavėles. |
| **Išvestis į failą** (`out << stud`) | Kai `operator<<` kviečiamas su `std::ofstream`, objektas išvedamas stulpeliais (`setw(20)`) kartu su galutiniu balu į `vargsiukai.txt` arba `kietiakiai.txt` failus. |

### Veikimo demonstracija

<img width="2052" height="512" alt="image" src="https://github.com/user-attachments/assets/09a310d4-e0f3-4f71-b4ad-49b415516ea7" />

#### Įrašyta į failą „demo_studentas.txt“ (per operator<<)

<img width="1258" height="264" alt="image" src="https://github.com/user-attachments/assets/4bc8b7fe-ac8f-4e76-856c-a454766b37cf" />

</details>


<details>
<summary><b>Bazinė abstrakti klasė <code>Zmogus</code> ir išvestinė klasė <code>Studentas</code> (v1.5)</b></summary>

### Klasės hierarchija ir architektūra

| Klasė | Tipas / Paveldėjimas | Laukai | Pagrindiniai metodai |
| :--- | :--- | :--- | :--- |
| **`Zmogus`** (`zmogus.h`, `zmogus.cpp`) | Abstrakti bazinė klasė | `protected:` `vardas_`, `pavarde_` | `vardas()`, `pavarde()` (grąžina `const std::string&`), `setVardas()`, `setPavarde()`, `virtual ~Zmogus()`, grynai virtuali `virtual void isvesti(std::ostream& os) const = 0` |
| **`Studentas`** (`studentas.h`, `studentas.cpp`) | Išvestinė klasė (`class Studentas : public Zmogus`) | `private:` `nd_`, `egzaminas_`, `galutinisVid_`, `galutinisMed_` | *Rule of Three* (`Studentas(const Studentas&)`, `operator=`, `~Studentas() override`), `isvesti() override`, perdengti `operator>>`, `operator<<`, `==`, `!=`, `<` |

### Kodėl negalima sukurti `Zmogus` objekto?
Klasėje `Zmogus` deklaruota grynai virtuali funkcija `virtual void isvesti(std::ostream& os) const = 0;`, todėl C++ kalboje `Zmogus` tampa **abstrakčia klase**. Bandant tiesiogiai sukurti jos objektą (`Zmogus z;`), kompiliatorius neleidžia sukompiliuoti programos:

<img width="1622" height="100" alt="image" src="https://github.com/user-attachments/assets/7807c883-439c-4601-adfe-110a0b574b6a" />

### Veikimo, paveldėjimo ir *Rule of Three* demonstracija (meniu 11)

<img width="2044" height="626" alt="image" src="https://github.com/user-attachments/assets/214f916d-5d04-4a14-84a7-3dd260d286a0" />

</details>

<details>
<summary><b>Dokumentacija (Doxygen) ir unit testai (v2.0)</b></summary>

### Doxygen dokumentacija

Klasių `Zmogus` ir `Studentas` antraštės (`zmogus.h`, `studentas.h`) aprašytos Doxygen komentarais (`/** @brief ... @param ... @return ... */`). Iš jų sugeneruota HTML dokumentacija įkelta į katalogą **`docs/html`** – atsisiuntus repoziciją, atidarykite `docs/html/index.html` naršyklėje. Iš naujo sugeneruoti: `doxygen Doxyfile` (repozicijos šaknyje).

| Puslapis | Turinys |
| :--- | :--- |
| `index.html` | Programos aprašymas |
| `classZmogus.html` | Abstrakti klasė: laukai, konstruktoriai, virtualus destruktorius, grynai virtuali `isvesti()` |
| `classStudentas.html` | Visi `Studentas` metodai, Rule of Three/Five, `>>` / `<<` operatoriai, paveldėjimo diagrama |
| `studentas_8h.html` | Laisvos funkcijos: `vidurkis`, `mediana`, `compare...` |

<img width="1100" height="800" alt="doxygen_pradzia" src="https://github.com/user-attachments/assets/d0fa3f2e-1710-4a0e-9889-3e4abcd67335" />

<img width="1100" height="800" alt="doxygen_studentas" src="https://github.com/user-attachments/assets/603d3144-5f86-4fb7-b3a8-750e384838a7" />

### Unit testai (GoogleTest)

Testai faile `kodo failai/unit_testai.cpp`; GoogleTest CMake atsisiunčia automatiškai (`FetchContent`). Paleidimas: `ctest` arba `unit_testai` `build` aplanke.

| Testų grupė | Kiek | Ką tikrina |
| :--- | :---: | :--- |
| `Skaiciavimai` | 5 | `vidurkis()` ir `mediana()` (lyginis / nelyginis kiekis, tuščias vektorius, pradiniai duomenys nekeičiami) |
| `Studentas` | 4 | Konstruktoriai, galutinio balo formulė, `galBalas()` su vidurkiu / mediana, `setEgzaminas()` |
| `Ivestis` | 4 | `operator>>` ir `readStudent()`: eilutės skaitymas, tuščių eilučių praleidimas, `failbit` esant ne skaičiui |
| `Isvestis` | 1 | `operator<<` išveda vardą, pavardę ir balą |
| `RuleOfThree` | 4 | Kopijavimo konstruktorius, priskyrimas, savipriskyra, destruktoriaus iškvietimas |
| `RuleOfFive` | 1 | Perkėlimo konstruktorius |
| `Zmogus` | 4 | `Zmogus` abstrakti, `Studentas` ją paveldi, virtualus destruktorius per `Zmogus*`, polimorfinis `isvesti()` |
| `Palyginimas` | 2 | `operator<`, `comparePagalPavarde()` |
| **Iš viso** | **25** | **Visi testai praeina** |

<img width="720" height="1308" alt="unit_testai" src="https://github.com/user-attachments/assets/1e3af0ab-2eac-4e13-ba85-77df8704e911" />

### Programos demonstracija (meniu 11)

<img width="930" height="476" alt="demonstracija_v2" src="https://github.com/user-attachments/assets/04872957-c82b-4e0b-8aeb-dcce767110ca" />

</details>


# Išvados

1. **`std::vector` ir `std::list` palyginimas:** Mažuose failuose (`1 000` įrašų) abiejų konteinerių sparta panaši (`0,017 s` vs `0,016 s`), nes laiką lemia disko I/O operacijos. Nuo `100 000` įrašų `std::vector` tampa ~2 kartus spartesnis (`2,67 s` vs `5,26 s` ties `1 000 000` įrašų), ypač rūšiavimo etape (`0,35 s` vs `1,71 s`), dėl nuoseklaus duomenų išdėstymo atmintyje.
2. **Skirstymo strategijos:** **1 strategija** veikia tiesiniu $O(n)$ laiku, bet sunaudoja dvigubai daugiau atminties (`259,4 MB` vs `129,7 MB` ties `1 000 000` įrašų). **2 strategija** efektyvi tik `std::list` ($O(1)$ trynimas), o `std::vector` dėl elementų perstūmimo ($O(n^2)$) ties `100 000` įrašų užtrunka net `18,66 s`. **3 strategija** yra optimaliausia: taupo pusę atminties ir veikia greičiausiai (`0,086 s` vektoriui ir `0,068 s` sąrašui ties `10 000 000` įrašų).
3. **STL algoritmai (`std::vector`):** Greičiausias yra **`std::partition`** (`0,086 s` ties `10 000 000` įrašų), nes pergrupuoja elementus vienu praėjimu vietoje. **`std::stable_partition`** veikia ~3 kartus lėčiau (`0,263 s`) dėl pradinės tvarkos išlaikymo, o dvigubo praėjimo algoritmai (`copy_if + remove_if`, `remove_copy_if`) yra lėčiausi (`0,307 s` – `0,495 s`).

# Išvados (v1.1)

1. **`struct` vs `class` sparta.** `class` versija visa darbo eiga lėtesnė apie 40 % (`1,88 s` vs `1,36 s` ties `1 000 000` įrašų su `-O2`). Beveik visas skirtumas atsiranda **nuskaitymo** etape (`1,27 s` vs `0,74 s`), o dalijimas, rūšiavimas ir išvedimas abiejose versijose trunka beveik vienodai. Priežastis – ne pati klasė, o tai, kad `class Studentas` pažymius saugo ir skaito kaip `double`, o `struct` versija – kaip `int`: atskiru testu nustatyta, kad `1 000 000` eilučių nuskaitymas į `int` trunka `~0,47 s`, į `double` – `~0,91 s`. Pati inkapsuliacija (`private` nariai, `inline` get'eriai) spartos nesumažina, nes kompiliatorius get'erius įterpia tiesiogiai.
2. **Windows/MinGW ypatumas.** Windows sistemoje su MinGW `double` skaitymas per `istream >> double` yra dar daug lėtesnis (`17,9 s` nuskaitymas ties `1 000 000` įrašų), nes MinGW standartinė biblioteka kiekvienam skaičiui keičia lokalės nustatymus. Sveikųjų skaičių (`int`) skaitymui tai neturi įtakos.
3. **Get'erių grąžinimo tipas.** Get'eriai `vardas()` ir `pavarde()` grąžina `const std::string&` – jei grąžintų kopiją (`std::string`), kiekvienas palyginimas rūšiuojant pagal vardą/pavardę kurtų naujas eilutes.
4. **Optimizavimo lygiai (`-O1`, `-O2`, `-O3`).** Šioje programoje skirtumai tarp lygių nedideli (iki ~10 %) ir neviršija matavimų sklaidos, nes daugiausia laiko užima failų skaitymas/rašymas ir srautų (`iostream`) biblioteka, kuri jau sukompiliuota. Greičiausia `struct` versija buvo su `-O3` (`1,24 s`), `class` – su `-O2` (`1,88 s`).
5. **Vykdomojo failo dydis.** `-O3` sukuria didžiausius failus (`230–254 KB`), nes agresyviau įterpia funkcijas (*inlining*) ir išskleidžia ciklus. `-O1`/`-O2` failai mažesni (`188–207 KB`), todėl **`-O2` yra geriausias greičio ir dydžio balansas**.

# Išvados (v1.2)

1. **Trijų metodų taisyklė (*Rule of Three*):** Realizavus kopijavimo konstruktorių, kopijavimo priskyrimo operatorių (su `this != &other` apsauga nuo savipriskyros) ir destruktorių, `Studentas` objektai kopijuojami nepriklausomai – pakeitus kopiją originalus objektas lieka nepakeistas, o baigus darbą ištekliai tvarkingai atlaisvinami.
2. **Perdengtų `>>` ir `<<` operatorių universalumas:** Srauto tipo tikrinimas (`&is == &std::cin` ir `&os == &std::cout`) leidžia vienu interfeisu patogiai atlikti tiek interaktyvią įvestį ir lentelinį išvedimą terminale, tiek automatinį duomenų skaitymą iš failų bei įrašymą į juos, kartu išsaugant pradines srauto formato vėliavėles.

# Išvados (v1.5)

1. **Abstrakčios klasės `Zmogus` ir paveldėjimo nauda:** Bendrųjų asmens duomenų (`vardas_`, `pavarde_`) iškėlimas į bazinę klasę `Zmogus` leidžia ateityje lengvai kurti kitas išvestines klases (pvz., `Destytojas`), nekartojant tų pačių laukų ir metodų, o grynai virtuali funkcija `isvesti() = 0` užtikrina, kad nebus sukurti nepilni bazinės klasės objektai.
2. **Suderinamumas su `v1.2` logika ir *Rule of Three*:** Išvestinė klasė `Studentas` korektiškai deleguoja bazinės dalies kopijavimą ir priskyrimą klasei `Zmogus` (`Zmogus(other)`, `Zmogus::operator=(other)`), todėl visos ankstesnės programos funkcijos (rankinė/failinė įvestis, strategijų tyrimai, perdengti I/O operatoriai) veikia be jokių pokyčių.

# Išvados (v2.0)

1. **Dokumentacija:** Doxygen komentarai antraštėse leidžia vienoje vietoje (HTML puslapyje) matyti visą klasių interfeisą – kiekvieno metodo paskirtį, parametrus ir grąžinamas reikšmes – neskaitant `.cpp` realizacijos.
2. **Unit testai:** 25 GoogleTest testai automatiškai patikrina pagrindines klasių savybes (skaičiavimus, įvestį / išvestį, Rule of Three, abstrakčią klasę ir virtualų destruktorių). Pakeitus kodą užtenka paleisti `ctest`, kad būtų matyti, ar niekas nesugedo – tai ir yra *Test Driven Development* principo nauda.
3. **Diegimas:** visas projektas (programa, spartos matavimai ir testai) sukompiliuojamas dviem CMake komandomis bet kurioje OS.

# Išvados (v3.0)

1. **Diegimo paketas:** vietoje pavienio `.exe` naudotojas gauna vieną `Setup.exe`, kuris pats sukuria programos ir darbo aplankus, Start meniu bei darbalaukio nuorodas ir įrašą „Programos ir funkcijos“ sąraše – programą galima tvarkingai išdiegti nepaliekant failų ar registro įrašų.
2. **Administratoriaus teisės:** diegimas į `C:\Program Files` reikalauja administratoriaus teisių, todėl jų prašo ir `Setup.exe`, ir pati programa (ji rašo duomenų failus į savo aplanką `Program Files` kataloge).
3. **DLL:** skaičiavimo funkcijų iškėlimas į `skaiciavimai.dll` atskiria skaičiavimo logiką nuo programos – biblioteką galima atnaujinti ar naudoti kitose programose neperkompiliuojant `studentai.exe`.
