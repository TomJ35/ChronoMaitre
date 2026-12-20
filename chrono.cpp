#include "chrono.h"

Chrono::Chrono(QWidget *parent)
    : QLCDNumber(parent)
{
    timer = new QTimer(this);
    timer->setInterval(1000);
    setDigitCount(8);
    display(formatTime(elapsedSeconds));
    connect(timer, &QTimer::timeout, this, &Chrono::tic);
}

QString Chrono::formatTime(int seconds) const
{
    const int hours = seconds / 3600;
    const int minutes = (seconds % 3600) / 60;
    const int remainingSeconds = seconds % 60;
    return QStringLiteral("%1:%2:%3")
        .arg(hours, 2, 10, QLatin1Char('0'))
        .arg(minutes, 2, 10, QLatin1Char('0'))
        .arg(remainingSeconds, 2, 10, QLatin1Char('0'));
}

void Chrono::tic()
{
    if (!isStart) return;
    ++elapsedSeconds;
    display(formatTime(elapsedSeconds));
}

void Chrono::startStop()
{
    if (isStart) {
        isStart = false;
        timer->stop();
        emit stop();
    } else {
        // Le prochain démarrage repart toujours de zéro.
        elapsedSeconds = 0;
        lastLapSeconds = 0;
        display(formatTime(elapsedSeconds));
        isStart = true;
        timer->start();
        emit start();
    }
}

void Chrono::lap()
{
    if (!isStart) return;
    const QString time = formatTime(elapsedSeconds);
    const QString gap = formatTime(elapsedSeconds - lastLapSeconds);
    lastLapSeconds = elapsedSeconds;
    emit lap(time, gap);
}
