#ifndef STUDIO_H
#define STUDIO_H
#include <QElapsedTimer>
#include <QTimer>
#include <QWidget>

// Logo NullPointer Studio z nazwą, małe, na dole okna programu.
class LogoStudia : public QWidget
{
public:
    explicit LogoStudia(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *) override;
};

// Ekran startowy: liczba 42 przelicza się na systemy BIN, OCT i HEX, a na dole jest logo studia.
// Leży na gotowym już oknie, więc niczego nie opóźnia. Znika sam po 0,9 s,
// a wcześniej po kliknięciu albo naciśnięciu dowolnego klawisza.
class EkranStartowy : public QWidget
{
public:
    explicit EkranStartowy(QWidget *okno);

protected:
    void showEvent(QShowEvent *) override;
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;
    bool eventFilter(QObject *obiekt, QEvent *zdarzenie) override;

private:
    void zamknij();

    QElapsedTimer zegar;
    QTimer odswiezanie;
};
#endif // STUDIO_H
