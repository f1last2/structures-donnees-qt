#ifndef ELEMENT_H
#define ELEMENT_H
#include <QString>

class Element {
public:
    Element(const QString &p_word,Element *p_next):
        word(p_word),next(p_next) {}
    inline QString getWord() const { return word; }
    inline Element *getNext() const { return next; }
    inline void setNext(Element *p_next) { next = p_next;}
private:
    QString word; // mot stocké dans l'élément
    Element* next; // pointeur vers le suivant
};

#endif // ELEMENT_H