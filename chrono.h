#ifndef CHRONO_H
#define CHRONO_H
#include <QTimer>
#include <QLCDNumber>


class Chrono : public QLCDNumber
{
public:
    Chrono();

public slots:
    void tic();
    void startStop();
    void lap();

signals:
    void lap(QString, QString);
    void stop();
    void start();

private:
    QTimer timer;
};

#endif // CHRONO_H
