#include "studio.h"

#include <QApplication>
#include <QEvent>
#include <QFontMetricsF>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QTransform>

namespace {

const int CZAS = 900; // ms

// Postęp od 0 do 1 między dwiema chwilami, z łagodnym początkiem i końcem
qreal postep(qreal ms, qreal poczatek, qreal koniec)
{
    const qreal t = qBound(qreal(0), (ms - poczatek) / (koniec - poczatek), qreal(1));
    return t * t * (3 - 2 * t);
}

QFont czcionkaCyfr(int piksele)
{
    QFont czcionka("Consolas");
    czcionka.setStyleHint(QFont::Monospace); // gdy w systemie nie ma Consolas
    czcionka.setPixelSize(piksele);
    return czcionka;
}

// Logo z nazwą studia na środku prostokąta
void rysujLogo(QPainter &p, const QRectF &miejsce, qreal wysokosc, const QColor &kolor)
{
    const QString nazwa = "NullPointer Studio";
    const qreal k = wysokosc / 180; // logo jest narysowane w polu 240 x 180
    const QFont czcionka = czcionkaCyfr(qRound(wysokosc * 0.62));
    const qreal szerokosc = 290 * k + QFontMetricsF(czcionka).horizontalAdvance(nazwa);

    p.save();
    p.translate(miejsce.center().x() - szerokosc / 2, miejsce.center().y() - wysokosc / 2);
    p.setFont(czcionka);
    p.setPen(kolor);
    p.drawText(QRectF(290 * k, 0, szerokosc, wysokosc), Qt::AlignLeft | Qt::AlignVCenter, nazwa);

    QPainterPath klamra(QPointF(54, 8));
    klamra.quadTo(32, 8, 32, 30);
    klamra.lineTo(32, 68);
    klamra.quadTo(32, 90, 10, 90);
    klamra.quadTo(32, 90, 32, 112);
    klamra.lineTo(32, 150);
    klamra.quadTo(32, 172, 54, 172);
    QPainterPath litera(QPointF(68, 153));
    litera.lineTo(68, 33);
    litera.lineTo(172, 153);
    litera.lineTo(172, 33);

    p.scale(k, k);
    p.setPen(QPen(kolor, 14, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.drawPath(klamra);
    p.drawPath(QTransform(-1, 0, 0, 1, 240, 0).map(klamra)); // prawa klamra to odbicie lewej
    p.drawPath(litera);
    p.setPen(Qt::NoPen);
    p.setBrush(kolor);
    p.drawEllipse(QPointF(172, 163), 10, 10);
    p.restore();
}

} // namespace

LogoStudia::LogoStudia(QWidget *parent)
    : QWidget(parent)
{
    setLayoutDirection(Qt::LeftToRight); // okno programu jest ustawione od prawej do lewej
    setAccessibleName("NullPointer Studio");
    setFixedHeight(30);
}

void LogoStudia::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    rysujLogo(p, rect(), 24, QColor("#4a4a4a"));
}

EkranStartowy::EkranStartowy(QWidget *okno)
    : QWidget(okno)
{
    setLayoutDirection(Qt::LeftToRight);
    setGeometry(okno->rect());
    raise();
    connect(&odswiezanie, &QTimer::timeout, this, [this] { update(); });
    qApp->installEventFilter(this);
}

void EkranStartowy::showEvent(QShowEvent *)
{
    // Koniec zależy tylko od czasu, więc ekran zniknie także wtedy, gdy coś się źle narysuje.
    zegar.start();
    odswiezanie.start(15);
    QTimer::singleShot(CZAS, this, [this] { zamknij(); });
}

void EkranStartowy::zamknij()
{
    odswiezanie.stop();
    hide();
    deleteLater();
}

void EkranStartowy::mousePressEvent(QMouseEvent *)
{
    zamknij();
}

bool EkranStartowy::eventFilter(QObject *obiekt, QEvent *zdarzenie)
{
    if (zdarzenie->type() == QEvent::KeyPress)
        zamknij(); // klawisz trafia dalej, do pola z liczbą
    else if (zdarzenie->type() == QEvent::Resize && obiekt == parentWidget())
        setGeometry(parentWidget()->rect());
    return QWidget::eventFilter(obiekt, zdarzenie);
}

void EkranStartowy::paintEvent(QPaintEvent *)
{
    const qreal ms = zegar.elapsed();
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setOpacity(1 - postep(ms, 740, CZAS));

    QLinearGradient tlo(0, 0, width(), height());
    tlo.setColorAt(0, QColor("#050505"));
    tlo.setColorAt(1, QColor("#3c3c3c"));
    p.fillRect(rect(), tlo);

    const qreal widoczne = p.opacity();
    const qreal k = qMin(width() / 640.0, height() / 420.0);

    p.setOpacity(widoczne * postep(ms, 100, 340));
    rysujLogo(p, QRectF(0, height() - 60 * k, width(), 30 * k), 26 * k, Qt::white);

    // Podana liczba, a pod nią te same trzy systemy, co na przyciskach
    p.translate(width() / 2.0, height() * 0.47);
    p.scale(k, k);
    const int liczba = 42;
    const qreal wejscie = postep(ms, 0, 150);
    p.setOpacity(widoczne * wejscie);
    p.setPen(Qt::white);
    p.setFont(czcionkaCyfr(qRound(60 + 44 * wejscie)));
    p.drawText(QRectF(-200, -170, 400, 130), Qt::AlignCenter, QString::number(liczba));

    struct System { const char *nazwa; int podstawa; qreal x; qreal start; };
    const System systemy[] = {{"BIN", 2, -200, 300}, {"OCT", 8, 0, 440}, {"HEX", 16, 200, 520}};
    QFont napis("Arial");
    napis.setPixelSize(26);
    napis.setItalic(true);
    const QFont cyfry = czcionkaCyfr(44);
    const qreal cyfra = QFontMetricsF(cyfry).horizontalAdvance('0');

    for (const System &s : systemy) {
        // Kreska od liczby do systemu, potem jego nazwa
        const QPointF od(s.x * 0.12, -38), dokad(s.x, 4);
        const qreal kreska = postep(ms, 130, 280);
        p.setOpacity(widoczne * kreska);
        p.setPen(QPen(QColor("#ff0000"), 2.5, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(od, od + (dokad - od) * kreska);
        p.setFont(napis);
        p.drawText(QRectF(s.x - 90, 10, 180, 36), Qt::AlignCenter, s.nazwa);

        // Cyfry wyniku szybko się zmieniają i zatrzymują po kolei od lewej
        const QString wynik = QString::number(liczba, s.podstawa).toUpper();
        p.setFont(cyfry);
        for (int i = 0; i < wynik.size(); ++i) {
            const bool gotowa = ms >= s.start + i * (250.0 / wynik.size());
            const int losowa = (int(ms / 45) * 5 + i * 3) % s.podstawa;
            const QString znak = gotowa ? QString(wynik[i]) : QString::number(losowa, s.podstawa).toUpper();
            p.setPen(gotowa ? QColor(Qt::white) : QColor("#8c8c8c"));
            p.drawText(QRectF(s.x + (i - wynik.size() / 2.0) * cyfra, 50, cyfra, 56), Qt::AlignCenter, znak);
        }
    }
}
