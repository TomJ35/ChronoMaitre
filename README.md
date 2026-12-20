# TP Qt 2 – ChronoMaître

Ce TP a pour objectif de mettre en œuvre l'**héritage**.

---

## 1 - Conception de l'interface

### Maquettes de l'interface

> **[Image – Capture de l'application terminée « ChronoMaitre »]**
> Fenêtre sombre intitulée *ChronoMaitre*. De haut en bas :
> - un grand affichage LCD rouge sur fond noir indiquant **00 : 00 : 15** ;
> - deux boutons : **Démarrer** (vert, actif) à gauche et **Retenir** (grisé, inactif) à droite ;
> - un tableau à deux colonnes, **Temps** et **Ecart**, avec deux lignes :
>   - ligne 1 : `00:00:06` | `-`
>   - ligne 2 : `00:00:15` | `00:00:09`
> - en bas, un bouton bleu **Exporter CSV** occupant toute la largeur.

> **[Image – Schéma filaire (wireframe) de l'interface]**
> Esquisse de la même fenêtre avec les noms des composants Qt à utiliser :
> - en haut, un **QLCDNumber** affichant `00:00:15` ;
> - en dessous, deux **QPushButton** côte à côte (Démarrer / Retenir) ;
> - au centre, un **QTableView** à deux colonnes (*Temps*, *Ecart*) contenant les lignes `1 – 00:00:06 – -` et `2 – 00:00:15 – 00:00:09`, avec des lignes vides alternées en gris ;
> - en bas, un **QPushButton** (Exporter CSV).

### 1. Utilisation d'un QLCDNumber

L'affichage du temps doit se faire dans un `QLCDNumber` sous la forme **HH:MM:SS**.

Le widget `QLCDNumber`, comme indiqué dans la documentation, n'est capable que d'afficher un nombre limité de caractères :

```
0/O, 1, 2, 3, 4, 5/S, 6, 7, 8, 9/g, -, .,
A, B, C, D, E, F, h, H, L, o, P, r, u, U, Y, :, °
```

L'affichage dans le `QLCDNumber` se fait en invoquant la méthode :

```cpp
display(const QString &s)
```

Cela suppose que le texte passé en paramètre doit déjà être formaté.

Une manière de formater du texte, mais pas la seule, consiste à utiliser la méthode `arg` de `QString` :

```cpp
arg(int a, int fieldWidth = 0, int base = 10, QChar fillChar = u' ') const
```

- `a` représente l'entier à formater
- `fieldWidth` représente la longueur du champ
- `base` représente le système de numération
- `fillChar` représente le caractère de remplissage

comme dans l'exemple suivant :

```cpp
QString("%1:%L2:%L3")
    .arg(0, 2, 10, '0')
    .arg(13, 2, 10, '0')
    .arg(55, 2, 10, '0');
```

### 2. Utilisation d'un QTableView

Le composant destiné à contenir les différents temps est un `QTableView`.

La création d'un modèle de données personnalisées pour le `QTableView` se fait avec :

```cpp
// 0 lignes, 2 colonnes
QStandardItemModel *model = new QStandardItemModel(0, 2);
model->setHeaderData(0, Qt::Horizontal, "Temps");
model->setHeaderData(1, Qt::Horizontal, "Ecart");
ui->tableView->setModel(model);
ui->tableView->viewport()->update();
```

L'ajout d'une ligne dans un `QTableView` peut se faire avec :

```cpp
QPair<QString, QString> item = QPair<QString, QString>(time, gap);
QList<QStandardItem *> rowItems;
rowItems << new QStandardItem(item.first)
         << new QStandardItem(item.second);
// Aligner le contenu de la 1ère colonne
rowItems.at(0)->setTextAlignment(Qt::AlignCenter);
// Aligner le contenu de la 2ème colonne
rowItems.at(1)->setTextAlignment(Qt::AlignCenter);
QStandardItemModel *standardModel =
    qobject_cast<QStandardItemModel *>(ui->tableView->model());
standardModel->appendRow(rowItems);
```

`time` et `gap` dans cet exemple sont 2 chaînes de caractères représentant le temps et l'écart.

### 3. Sauvegarde dans un fichier CSV

```cpp
QString filePath = QFileDialog::getSaveFileName(this, "Enregistrer le fichier", QDir::homePath(), "Fichiers texte (*.txt);;Tous les fichiers (*)");
if (! filePath.isEmpty()) {
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        QAbstractItemModel *model = ui->tableView->model();
        if (model) {
            int rowCount = model->rowCount();    // Obtention le nombre de lignes dans le modèle
            int colCount = model->columnCount(); // Obtention le nombre de colonnes dans le modèle
            for (int row = 0; row < rowCount; row++) {
                for (int col = 0; col < colCount; col++) {
                    QModelIndex index = model->index(row, col); // première colonne
                    // Obtention de la donnée de l'index avec le rôle Qt::DisplayRole
                    QVariant data = model->data(index, Qt::DisplayRole);
                    QString cellText = data.toString();
                    out << cellText;
                    if (col < colCount - 1) out << " ";
                }
                out << Qt::endl;
            }
        }
        file.close();
    }
}
```

---

## 2 - Logique de l'application

### Diagramme de classes

> **[Image – Diagramme de classes UML]**
> Le diagramme montre les classes et leurs relations :
> - `IHM` **hérite** de `QWidget` (flèche d'héritage à tête creuse) ;
> - `Chrono` **hérite** de `QLCDNumber` (flèche d'héritage à tête creuse) ;
> - `IHM` est en **composition** avec `QPushButton` (0..n boutons, rôle `qpushbutton`) ;
> - `IHM` est en **composition** avec `QTableView` (0..1, rôle `qtableview`) ;
> - `IHM` est en **composition** avec `Chrono` (0..1 côté `qwidget`, 1 côté `chrono`) ;
> - `Chrono` est en **composition** avec `QTimer` (0..1 côté `chrono`, 1 côté `qtimer`).

Pour faciliter la mise en œuvre, vous aurez besoin de définir une classe (`Chrono` par exemple) qui hérite de `QLCDNumber` et, lorsque vous placerez le `QLCDNumber` sur l'interface avec QtDesigner, vous devrez le « **promouvoir** » en `Chrono`.

L'affichage dans le `QLCDNumber` sera rythmé par un `QTimer`. Cet objet émet un signal `timeout()` à chaque fois que le `QTimer` arrive à expiration.

Il sera donc nécessaire de connecter le signal à un slot `tic()` par exemple.

Ce slot sera chargé d'incrémenter un compteur de secondes et d'actualiser l'affichage.

### Comportement des boutons et des signaux

- Le bouton **« Démarrer »**, qui devient **« Arrêter »** quand on clique dessus, devra démarrer/arrêter le chronomètre. Pour cela il faudra connecter le signal `clicked()` du bouton à un slot `startStop()` du `Chrono`.
- Le bouton **« Retenir »** est par défaut **inactif**. Il ne devient actif que lorsque le chrono a démarré.
- On pourra avoir la classe `Chrono` qui émet respectivement les signaux `start()` et `stop()` au démarrage et à l'arrêt du `QTimer`. Ces signaux devront être connectés à des slots `start()` et `stop()` de la classe `IHM` qui seront chargés de modifier l'aspect de l'IHM (bouton Démarrer qui devient Arrêter par exemple).
- Le bouton **« Retenir »** devra inscrire le temps instantané dans le `QTableView` avec son écart avec le temps précédent. Pour cela, il faudra connecter le signal `clicked()` du bouton à un slot `lap()` du `Chrono`. Ce slot calculera l'écart et émettra un signal `lap()` qu'il faudra connecter à un slot `lap()` de la classe `IHM`.
- Le signal `clicked()` du bouton **« Exporter CSV »** devra être connecté à un slot `save()` de la classe `IHM`.

La classe `IHM` évoquée précédemment est celle qui gère l'interface.

### Schéma proposé de circulation des signaux

> **[Image – Schéma de circulation des signaux]**
> Schéma en blocs reliés par des flèches, indiquant pour chaque objet ses signaux et ses slots. Les boutons et le timer envoient leurs signaux vers `Chrono` et `IHM`, et `Chrono` renvoie ses propres signaux vers `IHM`.

| Objet | Signaux émis | Slots |
|---|---|---|
| Bouton **Démarrer** | `clicked()` | – |
| Bouton **Retenir** | `clicked()` | – |
| Bouton **Enregistrer** (Exporter CSV) | `clicked()` | – |
| **Timer** (`QTimer`) | `timeout()` | – |
| **Chrono** | `lap(QString, QString)`, `stop()`, `start()` | `tic()`, `startStop()`, `lap()` |
| **IHM** | `tableViewFull()` | `start()`, `stop()`, `lap(QString, QString)`, `save()` |

Connexions à réaliser :

```
Bouton Démarrer  --clicked()-->  Chrono::startStop()
Bouton Retenir   --clicked()-->  Chrono::lap()
Bouton Exporter  --clicked()-->  IHM::save()
QTimer           --timeout()-->  Chrono::tic()
Chrono           --start()----->  IHM::start()
Chrono           --stop()------>  IHM::stop()
Chrono           --lap(QString,QString)-->  IHM::lap(QString,QString)
```