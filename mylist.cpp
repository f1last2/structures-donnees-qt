#include "mylist.h"
#include <QFile>
#include <QDebug>
#include <QTextStream>

MyList::MyList() {
    first=nullptr; // créer une liste vide
}

// quand je quitte l'objet MyList
// je dois supprimer tous les éléments
MyList::~MyList() {
    clear();
}

void MyList::clear() {
    Element *tmp;
    while (first!=nullptr) {
        tmp = first;
        first=first->getNext();
        delete tmp;
    }
    first=nullptr;
}

Element* MyList::insert(const QString &newWord,Element *prev) {
    // if prev==null ?
    if (prev==nullptr) {
        first=new Element(newWord,first);
        return first;
    } else {
        // cas général
        prev->setNext(new Element(newWord,prev->getNext()));
        return prev->getNext();
    }
}

QString MyList::print() {
    QString res;
    auto ptr=first;
    while (ptr!=nullptr) {
        res+=ptr->getWord()+",";
        ptr=ptr->getNext();
    }

    return res;
}

bool MyList::loadFile(const QString &fileName) {
    // lire le fichier et ajouter le mot de chaque
    // ligne avec fonction
    clear();
    qDebug() << "Open "<< fileName;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) return false;
    QTextStream in(&file);
    Element* ptrPrecedent=nullptr;
    while (!in.atEnd()) {
        QString line=in.readLine().trimmed();
        if (line.isEmpty()) continue; // on ignore les lignes vides
        if (ptrPrecedent==nullptr || ptrPrecedent->getWord()!=line) {
            ptrPrecedent=insert(line,ptrPrecedent);
        }
    }
    return true;
}

bool MyList::loadFileSorted(const QString &fileName) {
    // même chose que loadFile mais chaque mot est placé à sa place
    clear();
    qDebug() << "Open "<< fileName;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) return false;
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line=in.readLine().trimmed();
        if (!line.isEmpty()) insertPlaced(line);
    }
    return true;
}

Element* MyList::find(const QString &searched,unsigned int &count) {
    auto ptr=first;
    count=0;
    while (ptr!=nullptr) {
        count++; // une comparaison de plus
        if (ptr->getWord()==searched) return ptr;
        ptr=ptr->getNext();
    }
    return nullptr;
}

Element* MyList::findSorted(const QString &searched,unsigned int &count) {
    auto ptr=first;
    count=0;
    // la liste est triée : on s'arrête dès que le mot courant n'est plus < au mot cherché
    while (ptr!=nullptr && ptr->getWord()<searched) {
        count++;
        ptr=ptr->getNext();
    }
    if (ptr!=nullptr) {
        count++; // la comparaison qui a arrêté la boucle
        if (ptr->getWord()==searched) return ptr;
    }
    return nullptr;
}

Element* MyList::insertPlaced(const QString &newWord) {
    Element *prev=nullptr;
    Element *current=first;
    // je cherche la position : prev = dernier élément plus petit que newWord
    while (current!=nullptr && current->getWord()<newWord) {
        prev=current;
        current=current->getNext();
    }
    if (current!=nullptr && current->getWord()==newWord) {
        return current; // le mot existe déjà : on n'insère pas de doublon
    }
    return insert(newWord,prev); // si prev==nullptr : insertion en première position
}

int MyList::countIt() const {
    int n=0;
    auto ptr=first;
    while (ptr!=nullptr) {
        n++;
        ptr=ptr->getNext();
    }
    return n;
}

int MyList::countRecFrom(const Element *e) {
    if (e==nullptr) return 0;            // T(vide) = 0
    return 1+countRecFrom(e->getNext()); // head(L) + T(next(L))
}

int MyList::countRec() const {
    return countRecFrom(first);
}