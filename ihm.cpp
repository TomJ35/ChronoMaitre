#include "ihm.h"
#include "ui_ihm.h"
#include "chrono.h"

#include <QAbstractItemView>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QHeaderView>
#include <QStandardItemModel>
#include <QTextStream>

Ihm::Ihm(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Ihm)
{
    ui->setupUi(this);

    // Les quatre boutons ont exactement la même hauteur.

    auto *model = new QStandardItemModel(0, 2, this);
    model->setHeaderData(0, Qt::Horizontal, QStringLiteral("Temps"));
    model->setHeaderData(1, Qt::Horizontal, QStringLiteral("Ecart"));
    ui->tableView->setModel(model);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->verticalHeader()->setVisible(false);
    ui->tableView->verticalHeader()->setDefaultSectionSize(38);
    ui->tableView->verticalHeader()->setVisible(true);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->buttonRetenir->setEnabled(false);

    connect(ui->buttonDemarrer, &QPushButton::clicked, ui->timer, &Chrono::startStop);
    connect(ui->buttonRetenir, &QPushButton::clicked, ui->timer,
            static_cast<void (Chrono::*)()>(&Chrono::lap));
    connect(ui->buttonExporter, &QPushButton::clicked, this, &Ihm::save);
    connect(ui->timer, &Chrono::start, this, &Ihm::start);
    connect(ui->timer, &Chrono::stop, this, &Ihm::stop);
    connect(ui->timer,
            static_cast<void (Chrono::*)(const QString &, const QString &)>(&Chrono::lap),
            this, &Ihm::lap);
}

Ihm::~Ihm()
{
    delete ui;
}

void Ihm::start()
{
    // Un nouveau chronométrage commence avec un tableau vide.
    auto *model = qobject_cast<QStandardItemModel *>(ui->tableView->model());
    if (model) {
        model->removeRows(0, model->rowCount());
    }

    ui->buttonDemarrer->setText(QStringLiteral("Arrêter"));
    ui->buttonDemarrer->setProperty("running", true);
    ui->buttonDemarrer->style()->unpolish(ui->buttonDemarrer);
    ui->buttonDemarrer->style()->polish(ui->buttonDemarrer);
    ui->buttonDemarrer->update();
    ui->buttonRetenir->setEnabled(true);
}

void Ihm::stop()
{
    ui->buttonDemarrer->setText(QStringLiteral("Démarrer"));
    ui->buttonDemarrer->setProperty("running", false);
    ui->buttonDemarrer->style()->unpolish(ui->buttonDemarrer);
    ui->buttonDemarrer->style()->polish(ui->buttonDemarrer);
    ui->buttonDemarrer->update();
    ui->buttonRetenir->setEnabled(false);
}

void Ihm::lap(const QString &time, const QString &gap)
{
    auto *model = qobject_cast<QStandardItemModel *>(ui->tableView->model());
    if (!model) return;
    const QString displayedGap = model->rowCount() == 0
        ? QStringLiteral("-")
        : gap;
    QList<QStandardItem *> rowItems;
    rowItems << new QStandardItem(time) << new QStandardItem(displayedGap);
    for (QStandardItem *item : rowItems) item->setTextAlignment(Qt::AlignCenter);
    model->appendRow(rowItems);
}

void Ihm::save()
{
    const QString filePath = QFileDialog::getSaveFileName(
        this, QStringLiteral("Exporter les temps"),
        QDir::home().filePath(QStringLiteral("chronomaitre.csv")),
        QStringLiteral("Fichiers CSV (*.csv);;Tous les fichiers (*)"));
    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << "Temps;Ecart\n";
    const auto *model = ui->tableView->model();
    for (int row = 0; row < model->rowCount(); ++row) {
        out << model->data(model->index(row, 0), Qt::DisplayRole).toString()
            << ';'
            << model->data(model->index(row, 1), Qt::DisplayRole).toString()
            << '\n';
    }
}
