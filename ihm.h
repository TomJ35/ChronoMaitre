#ifndef IHM_H
#define IHM_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class Ihm; }
QT_END_NAMESPACE

class Ihm : public QMainWindow
{
    Q_OBJECT

public:
    Ihm(QWidget *parent = nullptr);
    ~Ihm();
    void lap(QString time, QString lap);
    void save();

public slots:
    void lap(QString time, QString gap);
    void save();
    void start();
    void stop();

private:
    Ui::Ihm *ui;
};
#endif // IHM_H
