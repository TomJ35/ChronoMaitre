#include "ihm.h"
#include "ui_ihm.h"
#include <QStandardItemModel>
#include <QFileDialog>

Ihm::Ihm(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Ihm)
{
    ui->setupUi(this);

    QStandardItemModel *model = new QStandardItemModel(0, 2);
    model->setHeaderData(0, Qt::Horizontal, "Temps");
    model->setHeaderData(1, Qt::Horizontal, "Ecart");
    ui->tableView->setModel(model);
    ui->tableView->viewport()->update();

    connect(ui->buttonDemarrer, SIGNAL(clicked), Chrono, SLOT(startStop()));
    connect(ui->buttonRetenir, SIGNAL(clicked), Chrono, SLOT(lap()));
    connect(ui->timer, SIGNAL(timeout), Chrono, SLOT(tic()));

    connect(ui->buttonExporter, SIGNAL(clicked), this, SLOT(save()));
}

Ihm::~Ihm()
{
    delete ui;
}

void Ihm::lap(QString time, QString gap){
    QPair<QString, QString> item = QPair<QString, QString>(time, gap);
    QList<QStandardItem *> rowItems;
    rowItems << new QStandardItem(item.first) << new QStandardItem(item.second);
    // Aligner le contenu de la 1ère colonne
    rowItems.at(0)->setTextAlignment(Qt::AlignCenter);
    // Aligner le contenu de la 2ème colonne
    rowItems.at(1)->setTextAlignment(Qt::AlignCenter);
    QStandardItemModel *standardModel = qobject_cast<QStandardItemModel *>(ui->tableView->model());
    standardModel->appendRow(rowItems);
}

void Ihm::save(){
    QString filePath = QFileDialog::getSaveFileName(this, "Enregistrer le fichier", QDir::homePath(), "Fichiers texte (*.txt);;Tous les fichiers (*)");
    if (! filePath.isEmpty()) {
        QFile file(filePath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            QAbstractItemModel *model = ui->tableView->model();
            if (model) {
                int rowCount = model->rowCount(); // Obtention le nombre de lignes dans le modèle
                int colCount = model->columnCount(); // Obtention le nombre de colonnes dans le modèle
                for (int row = 0; row < rowCount; row++) {
                    for (int col = 0; col < colCount; col++) {
                        QModelIndex index = model->index(row, col); // première colonne
                        // Obtention de la donnée de l'index avec le rôle Qt::DisplayRole
                        QVariant data = model->data(index, Qt::DisplayRole);
                        QString cellText = data.toString();
                        out << cellText;
                        if (col < colCount -1) out << " ";
                    }
                    out << Qt::endl;
                }
            }
        }
        file.close();
    }
}
