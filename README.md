# Number System Converter (Qt)

**Desktop number system converter (HEX, OCT, BIN, DEC) in Qt · Desktopowy konwerter systemów liczbowych (HEX, OCT, BIN, DEC) w Qt**

![License](https://img.shields.io/github/license/pi0trdotsys/Number-System-Converter-Qt)

## Features
- Decimal system -> BIN
- Decimal system -> OCT
- Decimal system -> HEX
- Calculates LCM and GCD (of two numbers; GCD via the Euclidean algorithm)
- Saves all operations to the .txt file (`raport.txt`, appended on each operation; a button clears it) 📄
- Input is restricted to integers between 0 and 1,000,000,000; the user interface is in Polish.

## Tech stack
- C++ (C++11), Qt Widgets (`QT += core gui`, qmake project `Konwerter.pro`)

## Getting started
1. Install Qt (with Qt Creator).
2. Open `Konwerter.pro` in Qt Creator, then build and run.

## Project status
Stable / low activity

## License
MIT — see [LICENSE](LICENSE)
