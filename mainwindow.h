#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <functional>
#include "mylist.h"
#include "hachtable.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void computeListeSimple();
    void computeListeTriee();
    void computeHachageLetter();
    void computeHachageSum();
private slots:
    void on_actionQuitter_triggered();

    void on_wordEdit_textChanged(const QString &arg1);

    void on_generateButton_clicked();

    void on_wordEdit_returnPressed();

    void on_actionListe_simple_triggered();

    void on_actionListe_tri_e_triggered();

    void on_actionHachage_1_triggered();

    void on_actionHachage_Modulo_triggered();

private:
    enum Menus {Menu_liste_simple,Menu_liste_triee,Menu_Hachage_Lettre,Menu_Hachage_Sum};
    /**
     * @brief generate: génère les 2520 mots de 5 lettres (A^7_5), teste chacun avec "search",
     * construit la liste triée sans doublon des mots valides, l'affiche et affiche les stats
     * @param search: fonction de recherche (mot, nombre de comparaisons) -> true si le mot est valide
     */
    void generate(const std::function<bool(const QString&,unsigned int&)> &search);

    Ui::MainWindow *ui;

    MyList lstWord5;        // dictionnaire dans l'ordre du fichier (liste simple)
    MyList lstWord5Sorted;  // dictionnaire trié sans doublon (liste triée)
    HachTableLetter hachLetter; // table de hachage 1 (lettre initiale)
    HachTableSum hachSum;       // table de hachage 2 (somme modulo 26)
    int total=0;            // nombre de mots du dictionnaire
    Menus menu=Menu_liste_simple;
};
#endif // MAINWINDOW_H