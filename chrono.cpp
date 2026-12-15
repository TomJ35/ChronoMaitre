#include "chrono.h"
#include <iostream>

Chrono::Chrono(QWidget *parent) : QLCDNumber(parent)
{
    timer = new QTimer(this);

    setDigitCount(8);

    connect(timer, &QTimer::timeout,
            this, &Chrono::tic);

    // Le timer ne démarre pas automatiquement.
    // Il sera démarré par startStop().
}


void Chrono::tic()
{
    if (isStart) {
        compteur++;
        display();
    }
}

void Chrono::display()
{
    int heures = compteur / 3600;
    int minutes = (compteur % 3600) / 60;
    int secondes = compteur % 60;

    QString temps = QString("%1:%2:%3")
                        .arg(heures, 2, 10, QChar('0'))
                        .arg(minutes, 2, 10, QChar('0'))
                        .arg(secondes, 2, 10, QChar('0'));

    QLCDNumber::display(temps);
}

void Chrono::startStop()
{
    if (isStart) {
        isStart = false;
        timer->stop();
        emit stop();
    } else {
        isStart = true;
        timer->start(1000);
        emit start();
    }
}

void Chrono::lap()
{
    int heures = compteur / 3600;
    int minutes = (compteur % 3600) / 60;
    int secondes = compteur % 60;

    QString temps = QString("%1:%2:%3")
                        .arg(heures, 2, 10, QChar('0'))
                        .arg(minutes, 2, 10, QChar('0'))
                        .arg(secondes, 2, 10, QChar('0'));

    // À compléter : calcul de l'écart avec le tour précédent.
    emit lap(temps, "00:00:00");
}
