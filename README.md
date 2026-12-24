<div align="center">

# Number System Converter

**A small desktop app that converts decimal numbers to binary, octal and hexadecimal, and finds the GCD and LCM of two numbers.**

🇬🇧 English · [🇵🇱 Polski](README.pl.md)

[![CI](https://github.com/pi0trdotsys/Number-System-Converter-Qt/actions/workflows/ci.yml/badge.svg)](https://github.com/pi0trdotsys/Number-System-Converter-Qt/actions/workflows/ci.yml)
![C++11](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
![Qt Widgets](https://img.shields.io/badge/Qt-Widgets-41CD52?logo=qt&logoColor=white)
[![License](https://img.shields.io/github/license/pi0trdotsys/Number-System-Converter-Qt)](LICENSE)

[Report a problem](https://github.com/pi0trdotsys/Number-System-Converter-Qt/issues)

</div>

You type a number, click a button and see the result at once. Every calculation is also added to a text file, so you can check your homework or notes later. The app is written in C++ with Qt and is short enough to read as a first Qt project.

## Screenshots

| Convert a number | Compare two numbers |
|:---:|:---:|
| <img src="docs/screenshots/en/window.png" width="400" alt="Window with the number 42 converted to binary: 101010"> | <img src="docs/screenshots/en/lcm.png" width="400" alt="Window with the numbers 12 and 18 and their least common multiple: 36"> |

The pictures show the window on Linux.

## Features

- **Decimal to binary, octal and hexadecimal:** type a number and click **BIN**, **OCT** or **HEX**.
- **Greatest common divisor:** calculated for two numbers with the Euclidean algorithm.
- **Least common multiple:** calculated from the greatest common divisor.
- **History in a file:** each calculation is added to `raport.txt` in the folder the app was started from. One button clears the file.
- **Polish and English:** the app follows your system language, and a list in the corner of the window changes it at once. New entries in `raport.txt` use the chosen language too.
- **Input check:** the fields accept only whole numbers up to 1,000,000,000. For an empty field or a zero you see a hint instead of a result.

## Getting started

### Build in Qt Creator

1. Install [Qt](https://www.qt.io/) with Qt Creator.
2. Open `Konwerter.pro`.
3. Build the project and run it.

### Build in a terminal

These commands are for Ubuntu and use the same packages as the automatic build:

```bash
sudo apt-get install -y qtbase5-dev qt5-qmake qttools5-dev-tools build-essential
git clone https://github.com/pi0trdotsys/Number-System-Converter-Qt.git
cd Number-System-Converter-Qt
qmake Konwerter.pro
make
./Konwerter
```

## Usage

Type a number in the top field, or two numbers in the lower fields, and click a button. The result appears at the bottom of the window.

| Button | What it does |
|---|---|
| **BIN**, **OCT**, **HEX** | convert the number from the top field |
| **Find the greatest common divisor** | greatest common divisor of the numbers in the two lower fields |
| **Find the least common multiple** | least common multiple of the numbers in the two lower fields |
| **Clear the data saved to the file** | clears `raport.txt` |

## Tech stack

- C++11
- Qt Widgets (`QT += core gui widgets`)
- qmake (`Konwerter.pro`)

## Development

The logic is in `konwerter.cpp` and the window layout in `konwerter.ui`, which you can edit in Qt Designer. The texts in the code are in Polish and the English ones are in `tlumaczenia/konwerter_en.ts`. After you change a text, run `lupdate Konwerter.pro` and fill in that file, for example in Qt Linguist.

GitHub Actions builds the project with Qt 5 on every pull request, checks that no English text is missing and tests the window in both languages. You can run the same tests like this:

```bash
mkdir build-testy && cd build-testy
qmake ../testy/testy.pro
make
./testy
```

## Project status

Stable, with low activity. Known limitations:

- It converts only from decimal, not to it.
- On Windows the least common multiple is wrong when the product of the two numbers is larger than 2,147,483,647, because the calculation uses a 32-bit type there.

## License

MIT, see [LICENSE](LICENSE).
