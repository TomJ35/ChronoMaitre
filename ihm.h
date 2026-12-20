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
    explicit Ihm(QWidget *parent = nullptr);
    ~Ihm();

private slots:
    void start();
    void stop();
    void lap(const QString &time, const QString &gap);
    void save();

private:
    Ui::Ihm *ui;
};

#endif // IHM_H
