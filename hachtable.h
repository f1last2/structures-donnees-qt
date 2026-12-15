#ifndef HACHTABLE_H
#define HACHTABLE_H
#include <QString>
#include "mylist.h"

class HachTable {
public:
    /**
     * @brief HachTable: constructeur
     * @param p_size: la taille de la table
     */
    HachTable(int p_size);
    virtual ~HachTable();
    // une table ne se copie pas (elle possède un tableau alloué dynamiquement)
    HachTable(const HachTable&) = delete;
    HachTable& operator=(const HachTable&) = delete;
    /**
     * @brief getKey: retourne la clé de hachage pour la chaine "word", virtuel pure donc doit être redéfini dans toutes les classes filles.
     * @param word
     * @return the key between 0 and size-1
     */
    virtual int getKey(const QString &word) const =0;
    /**
     * @brief find: retourne vrai si le mot est dans la liste associée à sa clé
     * @param word: mot cherché
     * @param count: nombre de comparaisons effectuées
     * @return true si le mot est trouvé
     */
    bool find(const QString &word,unsigned int &count);
    bool loadFile(const QString &title);
protected:
    int size;
    MyList* table;
};

class HachTableLetter: public HachTable {
public :
    HachTableLetter():HachTable(26) {}
    int getKey(const QString &word) const override {
        // 'A....'->0, 'B....'->1,...
        if (word.isEmpty()) return 0;
        int key=word.at(0).toLatin1()-'A';
        if (key<0 || key>=size) key=0; // caractère inattendu
        return key;
    }
};

class HachTableSum: public HachTable {
public :
    HachTableSum():HachTable(26) {}
    int getKey(const QString &word) const override {
        // (somme des codes ASCII des lettres) modulo 26
        unsigned int sum=0;
        for (int i=0; i<word.size(); i++) {
            sum+=word.at(i).toLatin1();
        }
        return static_cast<int>(sum%static_cast<unsigned int>(size));
    }
};

#endif // HACHTABLE_H