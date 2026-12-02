#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include "Staque.h"
using namespace std;

int passed = 0;
int failed = 0;

string str(const Staque& s) {
    ostringstream out;
    out << s;
    return out.str();
}

//prints expected vs actual and counts pass/fail
void check(string name, string expected, string actual) {
    cout << "  " << name << "\n    expected: " << expected << "\n    actual:   " << actual;
    if (expected == actual) {
        cout << "   PASS\n";
        passed++;
    } else {
        cout << "   FAIL\n";
        failed++;
    }
}

void check(string name, bool ok) {
    check(name, "true", ok ? "true" : "false");
}

void insertAll(Staque& s, int a[], int n) {
    for (int i = 0; i < n; i++)
        s.insert(a[i]);
}

void testExample() {
    cout << "\ntest 1: mixed series from the assignment\n";
    Staque s;
    int a[] = {1, 3, 2, 4, 6, 8, 9};
    insertAll(s, a, 7);
    check("after inserts", "(front) 8 6 4 2 1 3 9 (back)", str(s));
    check("integrity", s.validateIntegrity());
    s.remove(2, 1);
    check("remove(2,1)", "(front) 4 2 1 3 (back)", str(s));
    check("size", "4", to_string(s.getSize()));
    check("integrity", s.validateIntegrity());
}

void testOnlyEven() {
    cout << "\ntest 2: only even values\n";
    Staque s;
    int a[] = {2, 4, 6, 8, 10};
    insertAll(s, a, 5);
    check("after inserts", "(front) 10 8 6 4 2 (back)", str(s));
    check("remove(true) returns newest even", "10", to_string(s.remove(true)));
    check("remove() with no odd takes front", "8", to_string(s.remove()));
    string before = str(s);
    bool threw = false;
    try {
        s.remove(false);
    } catch (exception& e) {
        threw = true;
    }
    check("remove(false) fails", threw);
    check("unchanged after fail", before, str(s));
    check("integrity", s.validateIntegrity());
}

void testOnlyOdd() {
    cout << "\ntest 3: only odd values\n";
    Staque s;
    int a[] = {1, 3, 5, 7, 9};
    insertAll(s, a, 5);
    check("after inserts", "(front) 1 3 5 7 9 (back)", str(s));
    check("remove(false) returns newest odd", "9", to_string(s.remove(false)));
    bool threw = false;
    try {
        s.remove(true);
    } catch (exception& e) {
        threw = true;
    }
    check("remove(true) fails", threw);
    check("state", "(front) 1 3 5 7 (back)", str(s));
    check("integrity", s.validateIntegrity());
}

void testAlternating() {
    cout << "\ntest 4: alternating even and odd\n";
    Staque s;
    int a[] = {1, 2, 3, 4, 5, 6};
    insertAll(s, a, 6);
    check("after inserts", "(front) 6 4 2 1 3 5 (back)", str(s));
    check("remove()", "5", to_string(s.remove()));
    check("remove()", "3", to_string(s.remove()));
    check("remove()", "1", to_string(s.remove()));
    check("remove() back is even now, takes front", "6", to_string(s.remove()));
    check("state", "(front) 4 2 (back)", str(s));
    check("integrity", s.validateIntegrity());
}

void testDuplicates() {
    cout << "\ntest 5: duplicates, negatives and zero\n";
    Staque s;
    int a[] = {4, 7, 4, 7, -2, 0, -3};
    insertAll(s, a, 7);
    check("after inserts", "(front) 0 -2 4 4 7 7 -3 (back)", str(s));
    check("count(4)", "2", to_string(s.count(4)));
    check("count(7)", "2", to_string(s.count(7)));
    check("contains(-3)", s.contains(-3));
    check("contains(5) is false", !s.contains(5));
    check("removeValue(7)", s.removeValue(7));
    check("after removeValue(7)", "(front) 0 -2 4 4 7 -3 (back)", str(s));
    check("removeValue(0) (front node)", s.removeValue(0));
    check("removeValue(-3) (back node)", s.removeValue(-3));
    check("removeValue(99) is false", !s.removeValue(99));
    check("state", "(front) -2 4 4 7 (back)", str(s));
    check("integrity", s.validateIntegrity());
}

void testFailedBatch() {
    cout << "\ntest 6: failed batch removal leaves Staque unchanged\n";
    Staque s;
    int a[] = {1, 3, 2, 4, 6, 8, 9};
    insertAll(s, a, 7);
    Staque before(s);  // save the state to compare after the failed request
    string msg = "none";
    try {
        s.remove(3, 4);
    } catch (exception& e) {
        msg = e.what();
    }
    cout << "    error message: " << msg << endl;
    check("exception thrown", msg != "none");
    check("same as before", str(before), str(s));
    check("operator== with saved copy", s == before);
    check("size still 7", "7", to_string(s.getSize()));
    check("integrity", s.validateIntegrity());
    bool threw = false;
    try {
        s.remove(-1, 0);
    } catch (exception& e) {
        threw = true;
    }
    check("negative count rejected", threw);
    check("still same", s == before);
}

void testEmpty() {
    cout << "\ntest 7: empty Staque\n";
    Staque s;
    check("display", "(front) (back)", str(s));
    check("empty()", s.empty());
    check("integrity", s.validateIntegrity());
    int fails = 0;
    try { s.remove(); } catch (exception& e) { fails++; }
    try { s.remove(true); } catch (exception& e) { fails++; }
    try { s.remove(false); } catch (exception& e) { fails++; }
    try { s.remove(1, 0); } catch (exception& e) { fails++; }
    check("all 4 removals fail", "4", to_string(fails));
    check("removeValue on empty", !s.removeValue(1));
    s.reverse();
    check("reverse empty", s.validateIntegrity());
    s.insert(5);
    check("one element", "(front) 5 (back)", str(s));
    s.reverse();
    check("reverse one element", "(front) 5 (back)", str(s));
    s.remove();
    check("back to empty", "(front) (back)", str(s));
    check("integrity", s.validateIntegrity());
}

void testCopy() {
    cout << "\ntest 8: copy constructor and assignment\n";
    Staque a;
    int v[] = {1, 3, 2, 4, 6, 8, 9};
    insertAll(a, v, 7);
    Staque b(a);
    check("copy is equal", b == a);
    check("copy integrity", b.validateIntegrity());
    b.insert(100);
    b.remove(false);
    check("original not changed", "(front) 8 6 4 2 1 3 9 (back)", str(a));
    check("copy changed", "(front) 100 8 6 4 2 1 3 (back)", str(b));

    Staque c;
    c.insert(55);
    c = a;
    check("assignment", str(a), str(c));
    check("assignment integrity", c.validateIntegrity());
    c.clear();
    check("original after clearing c", "(front) 8 6 4 2 1 3 9 (back)", str(a));

    Staque& same = a;
    a = same;
    check("self assignment", "(front) 8 6 4 2 1 3 9 (back)", str(a));
    check("self assignment integrity", a.validateIntegrity());

    Staque empty;
    a = empty;
    check("assign empty", "(front) (back)", str(a));
    check("integrity", a.validateIntegrity());
}

void testReverse() {
    cout << "\ntest 9: reverse\n";
    Staque s;
    int a[] = {1, 3, 2, 4, 6, 8, 9};
    insertAll(s, a, 7);
    s.reverse();
    check("reversed", "(front) 9 3 1 2 4 6 8 (back)", str(s));
    check("integrity", s.validateIntegrity());
    s.insert(10);
    s.insert(11);
    check("insert after reverse", "(front) 10 9 3 1 2 4 6 8 11 (back)", str(s));
    s.reverse();
    check("reverse again", "(front) 11 8 6 4 2 1 3 9 10 (back)", str(s));
    check("integrity", s.validateIntegrity());
}

void testMySequence() {
    cout << "\ntest 10: my 12 number sequence integrity after every step\n";
    Staque s;
    int a[] = {7, -4, 0, 12, 12, 5, -9, 3, 3, 8, -6, 11};
    bool allOk = true;
    for (int x : a) {
        s.insert(x);
        if (!s.validateIntegrity())
            allOk = false;
    }
    check("after 12 inserts", "(front) -6 8 12 12 0 -4 7 5 -9 3 3 11 (back)", str(s));
    check("integrity after each insert", allOk);
    s.remove(2, 2);
    allOk = allOk && s.validateIntegrity();
    s.removeValue(12);
    allOk = allOk && s.validateIntegrity();
    s.reverse();
    allOk = allOk && s.validateIntegrity();
    s.insert(-1);
    allOk = allOk && s.validateIntegrity();
    s.remove();
    allOk = allOk && s.validateIntegrity();
    check("after mixed operations", "(front) 3 -9 5 7 -4 0 12 (back)", str(s));
    check("integrity the whole time", allOk);
    check("size matches", "7", to_string(s.getSize()));
}

void testClearAndMove() {
    cout << "\ntest 11: clear, reuse and move (Rule of Five)\n";
    Staque s;
    int a[] = {2, 1, 4, 3};
    insertAll(s, a, 4);
    s.clear();
    check("cleared", "(front) (back)", str(s));
    check("integrity", s.validateIntegrity());
    s.insert(6);
    s.insert(7);
    check("reuse after clear", "(front) 6 7 (back)", str(s));

    Staque m(move(s));
    check("moved-to", "(front) 6 7 (back)", str(m));
    check("moved-from is empty", "(front) (back)", str(s));
    check("both valid", m.validateIntegrity() && s.validateIntegrity());
    Staque n;
    n.insert(1);
    n = move(m);
    check("move assignment", "(front) 6 7 (back)", str(n));
    check("both valid", n.validateIntegrity() && m.validateIntegrity());
}

int main() {
    testExample();
    testOnlyEven();
    testOnlyOdd();
    testAlternating();
    testDuplicates();
    testFailedBatch();
    testEmpty();
    testCopy();
    testReverse();
    testMySequence();
    testClearAndMove();
    cout << "\nPassed: " << passed << "  Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
