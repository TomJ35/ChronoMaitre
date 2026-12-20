#ifndef CHRONO_H
#define CHRONO_H

#include <QLCDNumber>
#include <QTimer>

class Chrono : public QLCDNumber
{
    Q_OBJECT

public:
    explicit Chrono(QWidget *parent = nullptr);

public slots:
    void tic();
    void startStop();
    void lap();

signals:
    void lap(const QString &time, const QString &gap);
    void stop();
    void start();

private:
    QString formatTime(int seconds) const;

    QTimer *timer = nullptr;
    int elapsedSeconds = 0;
    int lastLapSeconds = 0;
    bool isStart = false;
};

#endif // CHRONO_H
