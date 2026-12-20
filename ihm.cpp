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

    setMinimumSize(360, 600);
    resize(360, 600);
    setStyleSheet(QStringLiteral(
        "QMainWindow { background: #373737; }"
        "QWidget#centralwidget { background: #373737; }"
        "QPushButton { border: 0; border-radius: 0; font-size: 15px; color: white; padding: 10px; }"
        "QPushButton#buttonDemarrer { background: #0a9d45; }"
        "QPushButton#buttonDemarrer:hover { background: #12b853; }"
        "QPushButton#buttonRetenir { background: #4a4a4a; color: #a0a0a0; }"
        "QPushButton#buttonRetenir:enabled { background: #555555; color: white; }"
        "QPushButton#buttonExporter { background: #3978c5; }"
        "QPushButton#buttonExporter:hover { background: #4b8bd8; }"
        "QTableView { background: #373737; color: #111111; gridline-color: #3a3a3a; "
        "selection-background-color: #46b8dc; selection-color: #111111; border: 0; }"
        "QTableView::item { background: #46b8dc; padding: 5px; }"
        "QHeaderView::section { background: #304c8d; color: white; border: 0; padding: 8px; font-weight: bold; }"
        "QTableCornerButton::section { background: #304c8d; border: 0; }"
    ));
    ui->timer->setMinimumHeight(78);
    ui->timer->setDigitCount(8);
    // Les quatre boutons ont exactement la même hauteur.
    ui->buttonDemarrer->setFixedHeight(40);
    ui->buttonRetenir->setFixedHeight(40);
    ui->buttonExporter->setFixedHeight(40);
    ui->buttonDemarrer->setStyleSheet(
        QStringLiteral("QPushButton { background-color: #0a9d45; color: white; border: none; }"
                       "QPushButton:hover { background-color: #12b853; }"));
    ui->buttonRetenir->setStyleSheet(
        QStringLiteral("QPushButton { background-color: #4a4a4a; color: #a0a0a0; border: none; }"
                       "QPushButton:enabled { background-color: #555555; color: white; }"));
    ui->buttonExporter->setStyleSheet(
        QStringLiteral("QPushButton { background-color: #3978c5; color: white; border: none; }"
                       "QPushButton:hover { background-color: #4b8bd8; }"));
    ui->horizontalLayout_2->setStretch(0, 0);
    ui->horizontalLayout_2->setStretch(1, 1);
    ui->horizontalLayout_2->setStretch(2, 0);

    auto *model = new QStandardItemModel(0, 2, this);
    model->setHeaderData(0, Qt::Horizontal, QStringLiteral("Temps"));
    model->setHeaderData(1, Qt::Horizontal, QStringLiteral("Ecart"));
    ui->tableView->setModel(model);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->verticalHeader()->setVisible(false);
    ui->tableView->verticalHeader()->setDefaultSectionSize(38);
    ui->tableView->verticalHeader()->setVisible(true);
    ui->tableView->verticalHeader()->setStyleSheet(
        QStringLiteral("QHeaderView::section { background: #304c8d; color: white; border: 0; }"));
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
    ui->buttonDemarrer->setStyleSheet(
        QStringLiteral("QPushButton { background-color: #d32f2f; color: white; border: none; }"
                       "QPushButton:hover { background-color: #e53935; }"));
    ui->buttonRetenir->setEnabled(true);
}

void Ihm::stop()
{
    ui->buttonDemarrer->setText(QStringLiteral("Démarrer"));
    ui->buttonDemarrer->setStyleSheet(
        QStringLiteral("QPushButton { background-color: #0a9d45; color: white; border: none; }"
                       "QPushButton:hover { background-color: #12b853; }"));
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
