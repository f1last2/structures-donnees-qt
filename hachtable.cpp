#include "hachtable.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

HachTable::HachTable(int p_size):size(p_size) {
    // définit la taille de la table : "size" listes vides
    table = new MyList[size];
}

HachTable::~HachTable() {
    // delete[] appelle le destructeur de chaque MyList (qui vide la liste)
    delete [] table;
}

bool HachTable::find(const QString &word,unsigned int &count) {
    // retourne vrai si le mot est trouvé dans la liste
    // associée à la cellule "getKey(word)" de la table
    // c'est à dire celle associé au hachage de word
    // les listes sont triées (insertPlaced) donc on utilise findSorted
    return (table[getKey(word)].findSorted(word,count)!=nullptr);
}

bool HachTable::loadFile(const QString &fileName) {
    // vider toutes les listes
    for (int i=0; i<size; i++) {
        table[i].clear();
    }

    qDebug() << "Open "<< fileName;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) return false;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString word=in.readLine().trimmed();
        if (!word.isEmpty()) table[getKey(word)].insertPlaced(word);
    }
    // affiche la liste des tailles de ma table (pour la figure 3)
    for (int i=0; i<size; i++) {
        qDebug() << "Table[" << i << "].size=" << table[i].size();
    }
    return true;
}