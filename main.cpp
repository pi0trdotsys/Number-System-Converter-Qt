#include "konwerter.h"
#include "studio.h"
#include <QApplication>
#include <QStyle>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setOrganizationName("NullPointer Studio"); // pod tymi nazwami zapisują się ustawienia
    a.setApplicationName("Number System Converter");
    Konwerter w;
    if (w.style()->styleHint(QStyle::SH_Widget_Animation_Duration) > 0) // nie, gdy animacje są wyłączone
        new EkranStartowy(&w); // usuwa się sam
    w.show();
    return a.exec();
}
