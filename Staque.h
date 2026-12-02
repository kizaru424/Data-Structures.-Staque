#ifndef STAQUE_H
#define STAQUE_H

#include <iostream>
using namespace std;

//even values go to the front and odd values go to the back
class Staque {
private:
    struct Node {
        int value;
        Node* next;
        Node* previous;
    };
    Node* front;
    Node* back;
    int size;

    //helpers used by the removal functions and by copying
    void removeNode(Node* n);
    void copyFrom(const Staque& other);

public:
    Staque();
    Staque(const Staque& other);
    Staque(Staque&& other) noexcept;  //rule of five extension
    ~Staque();
    Staque& operator=(const Staque& other);
    Staque& operator=(Staque&& other) noexcept;

    void insert(int value);
    int remove();
    int remove(bool removeEven);
    int remove(int numberOfEven, int numberOfOdd);

    bool empty() const;
    int getSize() const;
    void clear();
    bool contains(int value) const;
    int count(int value) const;
    bool removeValue(int value);
    void reverse();
    void display() const;
    bool validateIntegrity() const;

    bool operator==(const Staque& other) const;
    friend ostream& operator<<(ostream& out, const Staque& s);
};

#endif
