#ifndef MYLIST_H
#define MYLIST_H
#include "element.h"

class MyList
{
public:
    MyList();
    ~MyList();
    // une liste ne se copie pas (elle contient des pointeurs bruts)
    MyList(const MyList&) = delete;
    MyList& operator=(const MyList&) = delete;
    /**
     * @brief clear: supprime toute la liste
     */
    void clear();
    /**
     * @brief insert: insert le mot "newWord" après "prev".
     * @param newWord : mot à insérer
     * @param prev : l'élément placé juste avant le nouvel élément (nullptr = en tête de liste)
     * @return pointeur sur le nouvel élément
     */
    Element* insert(const QString &newWord,Element *prev);
    /**
     * @brief print: retourne la liste des mots dans une chaines
     * @return la chaine de caractères
     */
    QString print();
    /**
     * @brief loadFile Charge la liste des mots du fichier fileName
     * @param fileName: nom du fichier
     * @return true si le fichier a été trouvé
     */
    bool loadFile(const QString &fileName);
    /**
     * @brief loadFileSorted Charge le fichier en plaçant chaque mot à sa place (liste triée)
     * @param fileName: nom du fichier
     * @return true si le fichier a été trouvé
     */
    bool loadFileSorted(const QString &fileName);
    /**
     * @brief find: recherche l'élément searched dans la liste (non triée)
     * @param searched: mot cherché
     * @param count: nombre de comparaisons effectuées
     * @return l'élément si trouvé, nullptr sinon
     */
    Element* find(const QString &searched,unsigned int &count);
    /**
     * @brief findSorted: recherche dans une liste TRIÉE, s'arrête dès qu'on dépasse le mot
     * @param searched: mot cherché
     * @param count: nombre de comparaisons effectuées
     * @return l'élément si trouvé, nullptr sinon
     */
    Element* findSorted(const QString &searched,unsigned int &count);
    /**
     * @brief insertPlaced: insère le mot à sa place (ordre croissant) sans doublon
     * @param newWord: mot à insérer
     * @return l'élément contenant le mot (nouveau, ou déjà existant)
     */
    Element* insertPlaced(const QString &newWord);

    /**
     * @brief getFirst: retourne le premier élément (pour parcourir la liste de l'extérieur)
     */
    Element* getFirst() const { return first; }
    /**
     * @brief countIt: nombre d'éléments de la liste (version itérative)
     */
    int countIt() const;
    /**
     * @brief countRec: nombre d'éléments de la liste (version récursive)
     */
    int countRec() const;
    /**
     * @brief size: nombre d'éléments de la liste
     */
    unsigned int size() const { return countIt(); }

private:
    static int countRecFrom(const Element *e);
    Element *first;
};

#endif // MYLIST_H