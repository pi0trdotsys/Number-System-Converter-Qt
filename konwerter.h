#ifndef KONWERTER_H
#define KONWERTER_H
#include <QMainWindow>
#include <QStringList>
#include <QTranslator>
#include <functional>

class QComboBox;

QT_BEGIN_NAMESPACE
namespace Ui { class Konwerter; }
QT_END_NAMESPACE

class Konwerter : public QMainWindow
{
    Q_OBJECT

public:
    Konwerter(QWidget *parent = nullptr);
    ~Konwerter();

    static QString jezyk(const QString &wybor, const QStringList &jezykiSystemu);

private slots:

    void on_BINButton_clicked();

    void on_OCTButton_clicked();

    void on_HEXButton_clicked();

    void on_NWDButton_clicked();

    void on_NWWButton_clicked();

    void on_pushButton_clicked();

private:
    void zmienJezyk();
    void pokazWynik(const std::function<QString()> &napis);

    Ui::Konwerter *ui;
    QComboBox *wyborJezyka;
    QTranslator tlumacz;
    std::function<QString()> wynik;
};
#endif // KONWERTER_H
