#ifndef CHRONO_H
#define CHRONO_H
#include <QTimer>
#include <QLCDNumber>


class Chrono : public QLCDNumber
{
public:
    Chrono(QWidget *parent);

public slots:
    void tic();
    void startStop();
    void lap();

signals:
    void lap(QString, QString);
    void stop();
    void start();

private:
    QTimer *timer;
    bool isStart = false;
};

#endif // CHRONO_H
