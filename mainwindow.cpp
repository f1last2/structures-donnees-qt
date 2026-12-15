#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QActionGroup>
#include <QApplication>
#include "permutation.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // force le premier menu à être coché
    ui->actionListe_simple->setChecked(true);
    // créer un groupe pour l'exclusion mutuelle
    auto group = new QActionGroup(this);
    group->addAction(ui->actionListe_simple);
    group->addAction(ui->actionListe_tri_e);
    group->addAction(ui->actionHachage_1);
    group->addAction(ui->actionHachage_Modulo);
    group->addAction(ui->actionBST);

    // chargement du dictionnaire dans les différentes structures
    // DICO_PATH est défini dans le .pro (chemin complet de words5.txt)
    const QString dicoFile = DICO_PATH;
    bool ok=lstWord5.loadFile(dicoFile);
    lstWord5Sorted.loadFileSorted(dicoFile);
    hachLetter.loadFile(dicoFile);
    hachSum.loadFile(dicoFile);
    total=lstWord5.countIt();
    if (!ok) {
        ui->statusbar->showMessage("Erreur : fichier introuvable : "+dicoFile);
    }
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_actionQuitter_triggered() {
    QApplication::quit();
}

void MainWindow::on_wordEdit_textChanged(const QString &arg1) {
    // on force les majuscules (sans relancer la fonction inutilement)
    if (arg1!=arg1.toUpper()) ui->wordEdit->setText(arg1.toUpper());
    ui->generateButton->setEnabled(arg1.length()==7);
}


void MainWindow::on_generateButton_clicked() {
    if (total==0) { // dictionnaire non chargé
        ui->statusbar->showMessage("Erreur : dictionnaire vide");
        return;
    }
    ui->listWidget->clear(); // vider la liste courante
    switch (menu) {
    case Menu_liste_simple:
        computeListeSimple();
        break;
    case Menu_liste_triee:
        computeListeTriee();
        break;
    case Menu_Hachage_Lettre:
        computeHachageLetter();
        break;
    case Menu_Hachage_Sum:
        computeHachageSum();
        break;
    }
}

void MainWindow::generate(const std::function<bool(const QString&,unsigned int&)> &search) {
    QString text = ui->wordEdit->text();
    // je construis un tableau de 7 caractère avec la chaine text
    char res[7]={'X','X','X','X','X','X','X'};
    for (int i=0; i<7; i++) {
        res[i]=text.at(i).toLatin1();
    }
    Permutation<7> perm(res);
    int n=7*6*5*4*3; // A^7_5
    ui->progressBar->setRange(0,n-1);

    // on bloque la saisie pendant le calcul
    ui->wordEdit->setEnabled(false);
    ui->generateButton->setEnabled(false);

    MyList result; // liste ordonnée sans doublon des mots valides
    unsigned int count=0,countMin=static_cast<unsigned int>(total),countMax=0;
    double countSum=0;
    for (int i=0; i<n; i++) {
        perm.word(5,i,res);
        res[5]=0;
        QString word(res);

        if (search(word,count)) {
            result.insertPlaced(word); // trié et sans doublon
        }
        if (count<countMin) countMin =count;
        if (count>countMax) countMax =count;
        countSum+=count;
        ui->progressBar->setValue(i);
        if (i%20==0) QApplication::processEvents(); // laisse la barre se redessiner
    }

    // affichage de la liste dans la zone de texte
    for (Element *e=result.getFirst(); e!=nullptr; e=e->getNext()) {
        ui->listWidget->addItem(e->getWord());
    }

    // statistiques : percent = 100 * tested / total
    auto pct=[this](double v) { return QString::number(100.0*v/total,'f',2)+"%"; };
    double moy=countSum/n;
    ui->statusbar->showMessage("Stats: min="+pct(countMin)+
                               " max="+pct(countMax)+
                               " moy="+pct(moy)+
                               "   ("+QString::number(countMin)+
                               "/"+QString::number(countMax)+
                               "/"+QString::number(moy,'f',0)+
                               " comparaisons, "+QString::number(result.countIt())+" mots)");

    ui->wordEdit->setEnabled(true);
    ui->generateButton->setEnabled(ui->wordEdit->text().length()==7);
}

void MainWindow::computeListeSimple() {
    generate([this](const QString &word,unsigned int &count) {
        return lstWord5.find(word,count)!=nullptr;
    });
}

void MainWindow::computeListeTriee() {
    generate([this](const QString &word,unsigned int &count) {
        return lstWord5Sorted.findSorted(word,count)!=nullptr;
    });
}

void MainWindow::computeHachageLetter() {
    generate([this](const QString &word,unsigned int &count) {
        return hachLetter.find(word,count);
    });
}

void MainWindow::computeHachageSum() {
    generate([this](const QString &word,unsigned int &count) {
        return hachSum.find(word,count);
    });
}

void MainWindow::on_wordEdit_returnPressed() {
    if (ui->wordEdit->text().size()==7) on_generateButton_clicked();
}

void MainWindow::on_actionListe_simple_triggered() {
    menu = Menu_liste_simple;
}

void MainWindow::on_actionListe_tri_e_triggered() {
    menu = Menu_liste_triee;
}

void MainWindow::on_actionHachage_1_triggered() {
    menu = Menu_Hachage_Lettre;
}

void MainWindow::on_actionHachage_Modulo_triggered() {
    menu = Menu_Hachage_Sum;
}