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

private:
    Ui::Ihm *ui;
};
#endif // IHM_H
