<div align="center">

# Number System Converter

**Mała aplikacja na komputer, która zamienia liczby dziesiętne na dwójkowe, ósemkowe i szesnastkowe oraz liczy NWD i NWW dwóch liczb.**

[🇬🇧 English](README.md) · 🇵🇱 Polski

[![CI](https://github.com/pi0trdotsys/Number-System-Converter-Qt/actions/workflows/ci.yml/badge.svg)](https://github.com/pi0trdotsys/Number-System-Converter-Qt/actions/workflows/ci.yml)
![C++11](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
![Qt Widgets](https://img.shields.io/badge/Qt-Widgets-41CD52?logo=qt&logoColor=white)
[![License](https://img.shields.io/github/license/pi0trdotsys/Number-System-Converter-Qt)](LICENSE)

[Zgłoś problem](https://github.com/pi0trdotsys/Number-System-Converter-Qt/issues)

</div>

Wpisujesz liczbę, klikasz przycisk i od razu widzisz wynik. Każde obliczenie trafia też do pliku tekstowego, więc możesz do niego wrócić przy zadaniu domowym lub notatkach. Aplikacja jest napisana w C++ z Qt i na tyle krótka, że da się ją przeczytać jako pierwszy projekt w Qt.

## Zrzuty ekranu

| Zamiana liczby | Dwie liczby |
|:---:|:---:|
| <img src="docs/screenshots/pl/window.png" width="400" alt="Okno z liczbą 42 zamienioną na system dwójkowy: 101010"> | <img src="docs/screenshots/pl/lcm.png" width="400" alt="Okno z liczbami 12 i 18 oraz ich najmniejszą wspólną wielokrotnością: 36"> |

Obrazy pokazują okno na Linuksie.

## Funkcje

- **Z dziesiętnego na dwójkowy, ósemkowy i szesnastkowy:** wpisz liczbę i kliknij **BIN**, **OCT** lub **HEX**.
- **Największy wspólny dzielnik:** liczony dla dwóch liczb algorytmem Euklidesa.
- **Najmniejsza wspólna wielokrotność:** liczona z największego wspólnego dzielnika.
- **Historia w pliku:** każde obliczenie jest dopisywane do `raport.txt` w folderze, z którego uruchomiono aplikację. Jeden przycisk czyści plik.
- **Po polsku i po angielsku:** aplikacja mówi w języku systemu, a lista w rogu okna zmienia go od razu. Nowe wpisy w `raport.txt` też są w wybranym języku.
- **Kontrola danych:** pola przyjmują tylko liczby całkowite do 1 000 000 000. Przy pustym polu lub zerze zamiast wyniku widać podpowiedź.

## Jak zacząć

### Budowanie w Qt Creatorze

1. Zainstaluj [Qt](https://www.qt.io/) razem z Qt Creatorem.
2. Otwórz `Konwerter.pro`.
3. Zbuduj projekt i go uruchom.

### Budowanie w terminalu

To polecenia dla Ubuntu, z tymi samymi pakietami co w automatycznym budowaniu:

```bash
sudo apt-get install -y qtbase5-dev qt5-qmake qttools5-dev-tools build-essential
git clone https://github.com/pi0trdotsys/Number-System-Converter-Qt.git
cd Number-System-Converter-Qt
qmake Konwerter.pro
make
./Konwerter
```

## Obsługa

Wpisz liczbę w górnym polu albo dwie liczby w dolnych polach i kliknij przycisk. Wynik pojawi się na dole okna.

| Przycisk | Co robi |
|---|---|
| **BIN**, **OCT**, **HEX** | zamienia liczbę z górnego pola |
| **Oblicz największy wspólny dzielnik** | liczy NWD liczb z dwóch dolnych pól |
| **Oblicz najmniejszą wspólną wielokrotność** | liczy NWW liczb z dwóch dolnych pól |
| **Wyczyść dane zapisane do pliku** | czyści `raport.txt` |

## Technologie

- C++11
- Qt Widgets (`QT += core gui widgets`)
- qmake (`Konwerter.pro`)

## Dla deweloperów

Logika jest w `konwerter.cpp`, a układ okna w `konwerter.ui`, który można edytować w Qt Designerze. Napisy w kodzie są po polsku, a angielskie w `tlumaczenia/konwerter_en.ts`. Po zmianie napisu uruchom `lupdate Konwerter.pro` i uzupełnij ten plik, na przykład w Qt Linguist.

GitHub Actions buduje projekt z Qt 5 w każdym pull requeście, sprawdza, czy nie brakuje angielskich napisów, i testuje okno w obu językach. Te same testy uruchomisz tak:

```bash
mkdir build-testy && cd build-testy
qmake ../testy/testy.pro
make
./testy
```

## Status projektu

Stabilny, zmiany są rzadkie. Znane ograniczenia:

- Zamienia liczby tylko z systemu dziesiętnego, a nie na niego.
- Na Windowsie najmniejsza wspólna wielokrotność jest błędna, gdy iloczyn liczb przekracza 2 147 483 647, bo obliczenie używa tam typu 32-bitowego.

## Licencja

MIT, zobacz [LICENSE](LICENSE).
