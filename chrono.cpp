#include "chrono.h"
#include <iostream>

Chrono::Chrono(QWidget *parent): QLCDNumber(parent)
{
    timer = new QTimer(this);
    timer->start(1000);

    connect(timer, SIGNAL(timeout()), this, SLOT(&Chrono::tic()));
    //connect(parent, SLOT(&Ihm::stop()));
}


void Chrono::tic() {

}

void Chrono::startStop() {
    if (isStart){
        isStart = false;
        //emit stop();
    } else{
        isStart = true;
        //emit start();
    }
    std::cout << "isStart : " << isStart;
}

void Chrono::lap() {

}
