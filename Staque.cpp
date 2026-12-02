#include "Staque.h"
#include <stdexcept>
#include <string>
using namespace std;

Staque::Staque() {
    front = nullptr;
    back = nullptr;
    size = 0;
}

Staque::Staque(const Staque& other) {
    front = nullptr;
    back = nullptr;
    size = 0;
    copyFrom(other);
}

// move just takes the other's nodes, nothing is copied
Staque::Staque(Staque&& other) noexcept {
    front = other.front;
    back = other.back;
    size = other.size;
    other.front = nullptr;
    other.back = nullptr;
    other.size = 0;
}

Staque::~Staque() {
    clear();
}

Staque& Staque::operator=(const Staque& other) {
    if (this == &other)  //without this clear() would delete the nodes i am about to copy
        return *this;
    clear();
    copyFrom(other);
    return *this;
}

Staque& Staque::operator=(Staque&& other) noexcept {
    if (this == &other)
        return *this;
    clear();
    front = other.front;
    back = other.back;
    size = other.size;
    other.front = nullptr;
    other.back = nullptr;
    other.size = 0;
    return *this;
}

//deep copy. a new node for every value added at the back
//cant use insert() here it would put the values in a different order
void Staque::copyFrom(const Staque& other) {
    Node* cur = other.front;
    while (cur != nullptr) {
        Node* n = new Node{cur->value, nullptr, back};
        if (back == nullptr)
            front = n;
        else
            back->next = n;
        back = n;
        size++;
        cur = cur->next;
    }
}

void Staque::insert(int value) {
    Node* n = new Node{value, nullptr, nullptr};
    if (size == 0) {
        front = n;
        back = n;
    } else if (value % 2 == 0) {  // % 2 also works for negatives (-3 % 2 is -1, not 0)
        n->next = front;
        front->previous = n;
        front = n;
    } else {
        n->previous = back;
        back->next = n;
        back = n;
    }
    size++;
}

//unlinks any node fixes both neighbours moves front/back if needed and then deletes it
void Staque::removeNode(Node* n) {
    if (n->previous != nullptr)
        n->previous->next = n->next;
    else
        front = n->next;

    if (n->next != nullptr)
        n->next->previous = n->previous;
    else
        back = n->previous;

    delete n;
    size--;
}

//removes from the back if it is odd otherwise takes the newest even from the front
int Staque::remove() {
    if (empty())
        throw underflow_error("Staque is empty");
    int v;
    if (back->value % 2 != 0) {
        v = back->value;
        removeNode(back);
    } else {
        v = front->value;
        removeNode(front);
    }
    return v;
}

int Staque::remove(bool removeEven) {
    if (empty())
        throw underflow_error("Staque is empty");
    int v;
    if (removeEven) {
        if (front->value % 2 != 0)
            throw runtime_error("No even value at the front");
        v = front->value;
        removeNode(front);
    } else {
        if (back->value % 2 == 0)
            throw runtime_error("No odd value at the back");
        v = back->value;
        removeNode(back);
    }
    return v;
}

//checks everything first so nothing gets removed if the request is bad
int Staque::remove(int numberOfEven, int numberOfOdd) {
    if (numberOfEven < 0 || numberOfOdd < 0)
        throw invalid_argument("Counts can't be negative");

    //count the evens in a row at the front and the odds in a row at the back
    int evens = 0;
    Node* cur = front;
    while (cur != nullptr && cur->value % 2 == 0) {
        evens++;
        cur = cur->next;
    }
    int odds = 0;
    cur = back;
    while (cur != nullptr && cur->value % 2 != 0) {
        odds++;
        cur = cur->previous;
    }

    if (numberOfEven > evens)
        throw runtime_error("Asked for " + to_string(numberOfEven) + " even values but only " + to_string(evens) + " available");
    if (numberOfOdd > odds)
        throw runtime_error("Asked for " + to_string(numberOfOdd) + " odd values but only " + to_string(odds) + " available");

    // only reached if the whole request is valid
    for (int i = 0; i < numberOfEven; i++)
        removeNode(front);
    for (int i = 0; i < numberOfOdd; i++)
        removeNode(back);
    return numberOfEven + numberOfOdd;
}

bool Staque::empty() const {
    return size == 0;
}

int Staque::getSize() const {
    return size;
}

void Staque::clear() {
    while (front != nullptr) {
        Node* temp = front;
        front = front->next;  // move on before deleting so we don't lose the rest
        delete temp;
    }
    back = nullptr;
    size = 0;
}

bool Staque::contains(int value) const {
    return count(value) > 0;
}

int Staque::count(int value) const {
    int c = 0;
    for (Node* cur = front; cur != nullptr; cur = cur->next)
        if (cur->value == value)
            c++;
    return c;
}

bool Staque::removeValue(int value) {
    for (Node* cur = front; cur != nullptr; cur = cur->next) {
        if (cur->value == value) {
            removeNode(cur);
            return true;
        }
    }
    return false;
}

//swap next and previous in every node then swap front and back
void Staque::reverse() {
    Node* cur = front;
    while (cur != nullptr) {
        Node* temp = cur->next;  // save it, because next gets overwritten
        cur->next = cur->previous;
        cur->previous = temp;
        cur = temp;
    }
    Node* temp = front;
    front = back;
    back = temp;
}

void Staque::display() const {
    cout << *this << endl;
}

//checks size both ends and every link going forward and backward
bool Staque::validateIntegrity() const {
    if (size < 0)
        return false;
    if (size == 0)
        return front == nullptr && back == nullptr;
    if (front == nullptr || back == nullptr)
        return false;
    if (front->previous != nullptr || back->next != nullptr)
        return false;

    int n = 0;
    Node* last = nullptr;
    for (Node* cur = front; cur != nullptr; cur = cur->next) {
        n++;
        if (n > size || cur->previous != last)  // n > size also catches a loop
            return false;
        last = cur;
    }
    if (n != size || last != back)
        return false;

    n = 0;
    last = nullptr;
    for (Node* cur = back; cur != nullptr; cur = cur->previous) {
        n++;
        if (n > size || cur->next != last)
            return false;
        last = cur;
    }
    return n == size && last == front;
}

bool Staque::operator==(const Staque& other) const {
    if (size != other.size)
        return false;
    Node* a = front;
    Node* b = other.front;
    while (a != nullptr) {
        if (a->value != b->value)
            return false;
        a = a->next;
        b = b->next;
    }
    return true;
}

ostream& operator<<(ostream& out, const Staque& s) {
    out << "(front)";
    for (auto cur = s.front; cur != nullptr; cur = cur->next)
        out << " " << cur->value;
    out << " (back)";
    return out;
}
