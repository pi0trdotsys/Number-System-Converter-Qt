#include "konwerter.h"

#include <QComboBox>
#include <QDir>
#include <QFile>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>

// Okno w obu językach. Zrzuty okna trafiają do katalogu z argumentu ZRZUTY, jeśli jest ustawiony.
class TestJezyki : public QObject
{
    Q_OBJECT

    QTemporaryDir katalog; // ustawienia i raport.txt, z dala od plików użytkownika

    static void wybierz(Konwerter &okno, const QString &jezyk)
    {
        QComboBox *wybor = okno.findChild<QComboBox *>("wyborJezyka");
        wybor->setCurrentIndex(wybor->findData(jezyk));
    }

    static QStringList napisy(const Konwerter &okno)
    {
        QStringList wszystkie{okno.windowTitle(), okno.findChild<QComboBox *>("wyborJezyka")->itemText(0)};
        for (const QLabel *napis : okno.findChildren<QLabel *>())
            wszystkie << napis->text();
        for (const QPushButton *przycisk : okno.findChildren<QPushButton *>())
            wszystkie << przycisk->text();
        return wszystkie;
    }

    static void kliknij(Konwerter &okno, const char *przycisk)
    {
        okno.findChild<QPushButton *>(przycisk)->click();
    }

    static QString wynik(const Konwerter &okno)
    {
        return okno.findChild<QLabel *>("label")->text().trimmed();
    }

private slots:
    void initTestCase()
    {
        QVERIFY(katalog.isValid());
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, katalog.path());
        QCoreApplication::setOrganizationName("Testy");
        QCoreApplication::setApplicationName("Testy");
        QVERIFY(QDir::setCurrent(katalog.path()));
    }

    void init()
    {
        QSettings().clear();
        QFile::remove("raport.txt");
    }

    void jezykSystemu()
    {
        QCOMPARE(Konwerter::jezyk("system", {"pl-PL", "en-US"}), QString("pl"));
        QCOMPARE(Konwerter::jezyk("system", {"pl"}), QString("pl"));
        QCOMPARE(Konwerter::jezyk("system", {"de-DE", "pl-PL"}), QString("en"));
        QCOMPARE(Konwerter::jezyk("system", {}), QString("en"));
        QCOMPARE(Konwerter::jezyk("pl", {"en-US"}), QString("pl"));
        QCOMPARE(Konwerter::jezyk("en", {"pl-PL"}), QString("en"));
    }

    void zmianaObejmujeWszystkieNapisy()
    {
        Konwerter okno;
        wybierz(okno, "pl");
        okno.findChild<QLineEdit *>("lineEdit")->setText("42");
        kliknij(okno, "BINButton");
        QCOMPARE(wynik(okno), QString("Liczba zapisana w systemie dwójkowym: 101010"));
        const QStringList polskie = napisy(okno);
        wybierz(okno, "en");
        QCOMPARE(wynik(okno), QString("Your number in binary: 101010"));
        const QStringList angielskie = napisy(okno);
        QCOMPARE(okno.windowTitle(), QString("Number System Converter"));
        QStringList takieSame;
        for (int i = 0; i < polskie.size(); ++i)
            if (polskie[i] == angielskie[i])
                takieSame << polskie[i];
        takieSame.sort();
        QCOMPARE(takieSame, QStringList({"BIN", "HEX", "OCT"}));
        wybierz(okno, "pl");
        QCOMPARE(napisy(okno), polskie);
    }

    void wynikiPoAngielsku()
    {
        Konwerter okno;
        wybierz(okno, "en");
        kliknij(okno, "HEXButton");
        QCOMPARE(wynik(okno), QString("0 < Your number < 2147483648."));
        okno.findChild<QLineEdit *>("lineEdit")->setText("255");
        kliknij(okno, "HEXButton");
        QCOMPARE(wynik(okno), QString("Your number in hexadecimal: FF"));
        kliknij(okno, "OCTButton");
        QCOMPARE(wynik(okno), QString("Your number in octal: 377"));
        okno.findChild<QLineEdit *>("lineEdit_2")->setText("12");
        okno.findChild<QLineEdit *>("lineEdit_3")->setText("18");
        kliknij(okno, "NWDButton");
        QCOMPARE(wynik(okno), QString("The greatest common divisor is 6"));
        kliknij(okno, "NWWButton");
        QCOMPARE(wynik(okno), QString("The least common multiple is 36"));
    }

    void raportPoPolskuJakDotad()
    {
        {
            Konwerter okno;
            wybierz(okno, "pl");
            okno.findChild<QLineEdit *>("lineEdit")->setText("5");
            kliknij(okno, "BINButton");
        }
        QFile raport("raport.txt");
        QVERIFY(raport.open(QFile::ReadOnly));
        QTextStream tekst(&raport);
        QCOMPARE(tekst.readAll(), QString("Liczba podana dziesiętnie: 5\nLiczba zapisana binarnie: 101\n\n"));
    }

    void wyborJestZapamietany()
    {
        {
            Konwerter okno;
            wybierz(okno, "pl");
        }
        QCOMPARE(QSettings().value("jezyk").toString(), QString("pl"));
        QCOMPARE(Konwerter().windowTitle(), QString("Konwerter Systemów Liczbowych"));
        QSettings().setValue("jezyk", "xx"); // zepsuty zapis oznacza język systemu
        QCOMPARE(Konwerter().findChild<QComboBox *>("wyborJezyka")->currentData().toString(), QString("system"));
    }

    void napisySieMieszcza()
    {
        for (const QString jezyk : {"pl", "en"}) {
            Konwerter okno;
            wybierz(okno, jezyk);
            okno.findChild<QLineEdit *>("lineEdit")->setText("42");
            okno.findChild<QLineEdit *>("lineEdit_2")->setText("12");
            okno.findChild<QLineEdit *>("lineEdit_3")->setText("18");
            kliknij(okno, "BINButton");
            okno.show();
            QVERIFY(QTest::qWaitForWindowExposed(&okno));
            for (const QWidget *element : okno.findChildren<QWidget *>())
                if (qobject_cast<const QLabel *>(element) || qobject_cast<const QPushButton *>(element))
                    QVERIFY2(element->width() >= element->minimumSizeHint().width(),
                             qPrintable(jezyk + ": " + element->objectName()));
            const QString zrzuty = qEnvironmentVariable("ZRZUTY");
            if (!zrzuty.isEmpty()) {
                QVERIFY(QDir().mkpath(zrzuty + "/" + jezyk));
                QVERIFY(okno.grab().save(zrzuty + "/" + jezyk + "/window.png"));
                kliknij(okno, "NWWButton");
                QVERIFY(okno.grab().save(zrzuty + "/" + jezyk + "/lcm.png"));
            }
        }
    }
};

QTEST_MAIN(TestJezyki)
#include "test_jezyki.moc"
