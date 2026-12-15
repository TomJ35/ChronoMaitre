#include "ihm.h"
#include "ui_ihm.h"
#include <QStandardItemModel>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include "chrono.h"

Ihm::Ihm(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Ihm)
{
    ui->setupUi(this);

    // Création du modèle du tableau
    QStandardItemModel *model = new QStandardItemModel(0, 2, this);
    model->setHeaderData(0, Qt::Horizontal, "Temps");
    model->setHeaderData(1, Qt::Horizontal, "Ecart");

    ui->tableView->setModel(model);

    // Connexion du bouton démarrer / arrêter
    connect(ui->buttonDemarrer, &QPushButton::clicked,
            ui->timer, &Chrono::startStop);

    // Connexion des signaux du chronomètre vers l'IHM
    connect(ui->timer, &Chrono::start,
            this, &Ihm::start);

    connect(ui->timer, &Chrono::stop,
            this, &Ihm::stop);

    connect(ui->timer, &Chrono::lap,
            this, &Ihm::lap);

    // Connexion du bouton pour retenir un tour
    connect(ui->buttonRetenir, &QPushButton::clicked,
            ui->timer, &Chrono::lap);

    // Connexion du bouton d'exportation
    connect(ui->buttonExporter, &QPushButton::clicked,
            this, &Ihm::save);
}

Ihm::~Ihm()
{
    delete ui;
}

void Ihm::lap(QString time, QString gap)
{
    QPair<QString, QString> item(time, gap);

    QList<QStandardItem *> rowItems;
    rowItems << new QStandardItem(item.first)
             << new QStandardItem(item.second);

    // Aligner le contenu de la première colonne
    rowItems.at(0)->setTextAlignment(Qt::AlignCenter);

    // Aligner le contenu de la deuxième colonne
    rowItems.at(1)->setTextAlignment(Qt::AlignCenter);

    QStandardItemModel *standardModel =
        qobject_cast<QStandardItemModel *>(ui->tableView->model());

    standardModel->appendRow(rowItems);
}

void Ihm::save()
{
    QString filePath = QFileDialog::getSaveFileName(
        this,
        "Enregistrer le fichier",
        QDir::homePath(),
        "Fichiers texte (*.txt);;Tous les fichiers (*)"
    );

    if (!filePath.isEmpty()) {
        QFile file(filePath);

        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);

            QAbstractItemModel *model = ui->tableView->model();

            if (model) {
                int rowCount = model->rowCount();
                int colCount = model->columnCount();

                for (int row = 0; row < rowCount; row++) {
                    for (int col = 0; col < colCount; col++) {
                        QModelIndex index = model->index(row, col);

                        QVariant data = model->data(index, Qt::DisplayRole);
                        QString cellText = data.toString();

                        out << cellText;

                        if (col < colCount - 1)
                            out << " ";
                    }

                    out << Qt::endl;
                }
            }

            file.close();
        }
    }
}
