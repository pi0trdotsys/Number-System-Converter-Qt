#include "konwerter.h"
#include "studio.h"
#include "ui_konwerter.h"

//zastosowane bibilioteki QT/C++
#include<QMessageBox>
#include<QFile>
#include<QTextStream>
#include<QIntValidator>
#include<iostream>
#include<QComboBox>
#include<QCoreApplication>
#include<QGridLayout>
#include<QLocale>
#include<QSettings>

Konwerter::Konwerter(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Konwerter)
{
    ui->setupUi(this);
    ui->lineEdit->setValidator(new QIntValidator(0, 1000000000, this));
    ui->lineEdit_2->setValidator(new QIntValidator(0, 1000000000, this));
    ui->lineEdit_3->setValidator(new QIntValidator(0, 1000000000, this));

    // Na dole okna logo studia na środku, a w prawym rogu wybór języka
    wyborJezyka = new QComboBox(this);
    wyborJezyka->setObjectName("wyborJezyka");
    wyborJezyka->setLayoutDirection(Qt::LeftToRight);
    wyborJezyka->addItem(QString(), "system");
    wyborJezyka->addItem("Polski", "pl");
    wyborJezyka->addItem("English", "en");
    QGridLayout *dol = new QGridLayout;
    dol->addWidget(new LogoStudia(this), 0, 0);
    dol->addWidget(wyborJezyka, 0, 0, Qt::AlignRight | Qt::AlignAbsolute | Qt::AlignVCenter);
    ui->MainLayout->addLayout(dol);

    const int zapisany = wyborJezyka->findData(QSettings().value("jezyk"));
    wyborJezyka->setCurrentIndex(qMax(0, zapisany)); // bez zapisu obowiązuje język systemu
    zmienJezyk();
    connect(wyborJezyka, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this] {
        QSettings().setValue("jezyk", wyborJezyka->currentData());
        zmienJezyk();
    });
}

Konwerter::~Konwerter()
{
    QCoreApplication::removeTranslator(&tlumacz);
    delete ui;
}

// Polski dla polskiego systemu, angielski dla każdego innego
QString Konwerter::jezyk(const QString &wybor, const QStringList &jezykiSystemu)
{
    if (wybor == "pl" || wybor == "en")
        return wybor;
    const QString pierwszy = jezykiSystemu.value(0).toLower();
    return pierwszy == "pl" || pierwszy.startsWith("pl-") ? "pl" : "en";
}

// Napisy w kodzie są po polsku, a angielskie są w tlumaczenia/konwerter_en.ts
void Konwerter::zmienJezyk()
{
    QCoreApplication::removeTranslator(&tlumacz);
    if (jezyk(wyborJezyka->currentData().toString(), QLocale::system().uiLanguages()) == "en"
            && tlumacz.load(":/i18n/konwerter_en.qm"))
        QCoreApplication::installTranslator(&tlumacz);

    ui->retranslateUi(this);
    setWindowTitle(tr("Konwerter Systemów Liczbowych"));
    wyborJezyka->setItemText(0, tr("Jak w systemie"));
    wyborJezyka->setAccessibleName(tr("Język programu"));
    if (wynik)
        ui->label->setText(wynik());
}

// Zapamiętuje, jak ułożyć napis z wynikiem, żeby zmiana języka objęła też jego
void Konwerter::pokazWynik(const std::function<QString()> &napis)
{
    wynik = napis;
    ui->label->setText(wynik());
}

// Zastosowanie algorytmu Euklidesa do wyznaczania największego wspólnego dzielnika
int NWD(long a, long b) {
    while(a!=b)
           if(a>b)
               a-=b;
           else
               b-=a;
        return a;
}

void Konwerter::on_BINButton_clicked()
{
    QFile file;
    file.setFileName("raport.txt");

    if (!file.open(QFile::WriteOnly | QIODevice::Append)) {
        QMessageBox::warning(this, tr("Ostrzeżenie"), tr("Plik nie został otworzony"));
    }

    bool ok;
    QTextStream out(&file);
    QString str = ui->lineEdit->text();
    long str2 = str.toLong(&ok, 10);

    if (str2 == 0) {
         pokazWynik([] { return tr("0 < Twoja liczba < 2147483648."); });
    }
    else
    {
    QString strBIN = QString::number(str2, 2);
    out << tr("Liczba podana dziesiętnie: ");
    out << str;
    out << "\n";
    out << tr("Liczba zapisana binarnie: ");
    out << strBIN;
    out << "\n\n";
    pokazWynik([=] { return tr("Liczba zapisana w systemie dwójkowym: %1 ").arg(strBIN); });
    file.flush();
    file.close();
    }
}


void Konwerter::on_OCTButton_clicked()
{
    QFile file;
    file.setFileName("raport.txt");

    if (!file.open(QFile::WriteOnly | QIODevice::Append)) { //utworzenie pliku lub dodanie danych do istniejącego już pliku bez wymazywania
        QMessageBox::warning(this, tr("Ostrzeżenie"), tr("Plik nie został otworzony"));
    }

    bool ok;
    QTextStream out(&file);
    QString str = ui->lineEdit->text();
    long str2 = str.toLong(&ok, 10);

    if (str2 == 0) {
         pokazWynik([] { return tr("0 < Twoja liczba < 2147483648."); });
    }
    else {

    QString strOCT = QString::number(str2, 8);
    out << tr("Liczba podana dziesiętnie: ");
    out << str;
    out << "\n";
    out << tr("Liczba zapisana ósemkowo: ");
    out << strOCT;
    out << "\n\n";
    pokazWynik([=] { return tr("Liczba zapisana w systemie ósemkowym: %1 ").arg(strOCT); });
    file.flush();
    file.close();
}
    }


void Konwerter::on_HEXButton_clicked()
{
    QFile file;
    file.setFileName("raport.txt");

    if (!file.open(QFile::WriteOnly | QIODevice::Append)) {
        QMessageBox::warning(this, tr("Ostrzeżenie"), tr("Plik nie został otworzony"));
    }
    bool ok;
    QTextStream out(&file);
    QString str = ui->lineEdit->text();
    long str2 = str.toLong(&ok, 10);

    if (str2 == 0) {
         pokazWynik([] { return tr("0 < Twoja liczba < 2147483648."); });
    }
    else {

    QString strHEXUpper = QString::number(str2, 16).toUpper();
    out << tr("Liczba podana dziesiętnie: ");
    out << str;
    out << "\n";
    out << tr("Liczba zapisana szesnastkowo: ");
    out << strHEXUpper;
    out << "\n\n";
    pokazWynik([=] { return tr("Liczba zapisana w systemie szesnastkowym: %1").arg(strHEXUpper); });
    file.flush();
    file.close();

}
    }


void Konwerter::on_NWDButton_clicked()
{
    QFile file;
    file.setFileName("raport.txt");

    if (!file.open(QFile::WriteOnly | QIODevice::Append)) {
        QMessageBox::warning(this, tr("Ostrzeżenie"), tr("Plik nie został otworzony"));
    }
    bool ok;
    QTextStream out(&file);
    QString str = ui->lineEdit_2->text();
    QString str2 = ui->lineEdit_3->text();
    out << tr("Podane liczby: ");
    out << str;
    out << ", ";
    out << str2;
    out << "\n";
    long str3 = str.toLong(&ok, 10);
    long str4 = str2.toLong(&ok, 10);

    if (str3 == 0 || str4 == 0) {
        pokazWynik([] { return tr("0 < Każda z Twoich liczb < 2147483648."); });
    }
    else {

    long NWDstr = NWD(str3,str4);
    out << tr("Największy wspólny dzielnik: ");
    out << NWD(str3,str4);
    out << "\n\n";
    pokazWynik([=] { return tr("Największy wspólny dzielnik wynosi: %1 ").arg(NWDstr); });
    file.flush();
    file.close();
}
    }


void Konwerter::on_NWWButton_clicked()
{
    QFile file;
    file.setFileName("raport.txt");

    if (!file.open(QFile::WriteOnly | QIODevice::Append)) {
        QMessageBox::warning(this, tr("Ostrzeżenie"), tr("Plik nie został otworzony"));

}
    bool ok;
    QTextStream out(&file);
    QString str = ui->lineEdit_2->text();
    QString str2 = ui->lineEdit_3->text();
    out << tr("Podane liczby: ");
    out << str;
    out << ", ";
    out << str2;
    out << "\n";
    long str3 = str.toLong(&ok, 10);
    long str4 = str2.toLong(&ok, 10);

    if (str3 == 0 || str4 == 0) {
        pokazWynik([] { return tr("0 < Każda z Twoich liczb < 2147483648."); });
    }
    else {

    long NWDstr = NWD(str3,str4);
    long NWWstr = str3*str4/NWDstr; //wykorzystanie zależności NWW=a*b/NWD
    out << tr("Najmniejsza wspólna wielokrotność: ");
    out << NWWstr;
    out << "\n\n";
    pokazWynik([=] { return tr("Najmniejsza wspólna wielokrotność wynosi: %1 ").arg(NWWstr); });
    file.flush();
    file.close();
}
    }


void Konwerter::on_pushButton_clicked()
{
    QFile file;
    file.setFileName("raport.txt");

    if (!file.open(QFile::WriteOnly | QIODevice::Truncate)) {
        QMessageBox::warning(this, tr("Ostrzeżenie"), tr("Plik nie został otworzony"));

    file.flush();
    file.close();
}
    }

