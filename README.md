# Staque — Parity-Based Doubly Linked Data Structure in C++

A C++ implementation of the Staque data structure—a hybrid container combining stack-like LIFO removal with a parity-based insertion rule—built on a custom doubly linked list with full Rule of Five memory management, exception-safe batch operations, structural integrity validation, an interactive driver, and an automated unit test suite.

# Core Concept & Behavior

A Staque organizes integers into two LIFO ends based on parity:
Even values (value % 2 == 0, including 0 and negative evens) are inserted at the front (front).
Odd values (value % 2 != 0, including negative odds) are inserted at the back (back).

# Insertion Example

Inserting {1, 3, 2, 4, 6, 8, 9} in order produces:

(front) 8 6 4 2 1 3 9 (back)

Most recently inserted even number (8) sits at front.
Most recently inserted odd number (9) sits at back.

# Removal Semantics

remove() — Removes from back if back->value is odd; otherwise removes from front. Throws std::underflow_error if empty.
remove(bool removeEven) — Removes from front when removeEven == true (requires an even value at front), or from back when removeEven == false (requires an odd value at back). Throws std::underflow_error or std::runtime_error without modifying the container if impossible.
remove(int numberOfEven, int numberOfOdd) — Strong exception guarantee: pre-validates that counts are non-negative and that enough contiguous even nodes exist at front and contiguous odd nodes exist at back before unlinking any node. If the request cannot be fulfilled, an exception is thrown and the Staque remains completely unchanged.

# Project Structure

Staque.h      - Class definition, private Node struct, Rule of Five & API declarations
Staque.cpp    - Doubly linked list pointer logic, memory management, and integrity checks
main.cpp      - Menu-driven interactive CLI with full-line integer validation
tests.cpp     - Automated test suite (11 test groups covering edge cases & invariants)
README.md     - Project documentation, complexity analysis, and trace evidence

# Build & Run
Requires a C++11 (or newer) compiler (g++ or clang++).

# Design Notes & Pointer Invariants

1) Doubly Linked Node Layout: Each Node stores { int value; Node* next; Node* previous; }. 
2) Having bidirectional pointers enables $O(1)$ unlinking at both endpoints (removeNode) and backward traversal from back when counting contiguous odd elements in remove(evens, odds).
3) In-Place Reversal (reverse()): Rather than reallocating nodes, reverse() walks from front to back, saves cur->next, swaps cur->next and cur->previous, and finally swaps the front and back pointers. 
4) Note that reversing intentionally inverts parity order until subsequent insertions occur.Why copyFrom() Does Not Call insert(): Calling insert() during a copy would re-sort values by parity and reverse the relative order of same-parity elements. 
5) Instead, copyFrom() appends nodes directly to back to preserve the exact node sequence of other.Structural Integrity Verification (validateIntegrity()): Checks front->previous == nullptr, back->next == nullptr, forward previous back-pointers, backward next forward-pointers, exact node count matching size, and guards against pointer cycles (n > size).






