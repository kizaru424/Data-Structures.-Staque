#include <iostream>
#include <string>
#include <stdexcept>
#include "Staque.h"
using namespace std;

//reads a whole line and only accepts it if it is a full integer
int readInt(string msg) {
    string line;
    while (true) {
        cout << msg;
        if (!getline(cin, line)) {
            cout << "\nInput ended, bye.\n";
            exit(0);
        }
        try {
            size_t pos;
            int x = stoi(line, &pos);
            while (pos < line.size() && line[pos] == ' ')
                pos++;
            if (pos == line.size())
                return x;
        }
        catch (...) {
        }
        cout << "invalid input, enter a whole number!\n";
    }
}

void showState(const Staque& s) {
    cout << s << "   size = " << s.getSize();
    cout << "   integrity: " << (s.validateIntegrity() ? "Ok" : "Broken") << endl;
}

int main() {
    Staque s;
    Staque saved;
    bool haveCopy = false;
    //my 12 number sequence for the demo(option 13)
    int mySequence[12] = { 7, -4, 0, 12, 12, 5, -9, 3, 3, 8, -6, 11 };

    while (true) {

        cout << "1) insert a number" << endl;
        cout << "2) remove one element" << endl;
        cout << "3) remove an even or odd element" << endl;
        cout << "4) remove multiple even and odd elements" << endl;
        cout << "5) remove a value" << endl;
        cout << "6) display the Staque" << endl;
        cout << "7) search for a value and count it" << endl;
        cout << "8) reverse the Staque" << endl;
        cout << "9) create and display a deep copy" << endl;
        cout << "10) compare Staque with the saved copy" << endl;
        cout << "11) clear the Staque" << endl;
        cout << "12) exit" << endl;
        cout << "13) insert my 12 number sequence" << endl;

        int choice = readInt("Choice: ");

        try {
            if (choice == 1) {
                int x = readInt("Number to insert: ");
                s.insert(x);
                showState(s);
            }
            else if (choice == 2) {
                cout << "Before: " << s << endl;
                int v = s.remove();
                cout << "Removed " << v << endl;
                showState(s);
            }
            else if (choice == 3) {
                int t = readInt("1 = remove even, 2 = remove odd: ");
                if (t != 1 && t != 2) {
                    cout << "Must be 1 or 2.\n";
                    continue;
                }
                cout << "Before: " << s << endl;
                int v = s.remove(t == 1);
                cout << "Removed " << v << endl;
                showState(s);
            }
            else if (choice == 4) {
                int e = readInt("How many even values: ");
                int o = readInt("How many odd values: ");
                cout << "Before: " << s << endl;
                int n = s.remove(e, o);
                cout << "Removed " << n << " values" << endl;
                showState(s);
            }
            else if (choice == 5) {
                int x = readInt("Value to remove: ");
                if (s.removeValue(x))
                    cout << "Removed first " << x << endl;
                else
                    cout << x << " is not in the Staque" << endl;
                showState(s);
            }
            else if (choice == 6) {
                s.display();
                showState(s);
            }
            else if (choice == 7) {
                int x = readInt("Value to search: ");
                if (s.contains(x))
                    cout << x << " found " << s.count(x) << " time(s)" << endl;
                else
                    cout << x << " not found" << endl;
            }
            else if (choice == 8) {
                cout << "Before: " << s << endl;
                s.reverse();
                showState(s);
            }
            else if (choice == 9) {
                Staque copy(s);
                cout << "Copy (copy constructor): ";
                showState(copy);
                saved = copy;
                haveCopy = true;
                cout << "Saved (assignment):      ";
                showState(saved);
            }
            else if (choice == 10) {
                if (!haveCopy) {
                    cout << "No saved copy yet, use option 9 first.\n";
                    continue;
                }
                cout << "current: " << s << endl;
                cout << "saved:   " << saved << endl;
                cout << (s == saved ? "they are equal\n" : "they are NOT equal\n");
            }
            else if (choice == 11) {
                s.clear();
                showState(s);
            }
            else if (choice == 12) {
                cout << "Bye.\n";
                break;
            }
            else if (choice == 13) {
                for (int x : mySequence) {
                    s.insert(x);
                    cout << "insert " << x << ": ";
                    showState(s);
                }
            }
            else {
                cout << "invalid choice pick 1-13!\n";
            }
        }
        catch (exception& ex) {  //failed removals land here Staque is unchanged
            cout << "Error: " << ex.what() << endl;
            showState(s);
        }
    }

}
