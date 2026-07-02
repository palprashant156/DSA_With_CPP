#include <iostream>
#include <vector>
#include <algorithm> // for std::sort, std::find etc.

using namespace std;

// Function to print a vector's elements along with size and capacity
void printVectorInfo(const string& name, const vector<int>& vec) {
    cout << name << " -> Elements: [ ";
    for (int x : vec) {
        cout << x << " ";
    }
    cout << "] | Size: " << vec.size() << " | Capacity: " << vec.capacity() << endl;
}

int main() {
    cout << "=========================================================" << endl;
    cout << "            C++ std::vector COMPLETE GUIDE               " << endl;
    cout << "=========================================================" << endl;

    /*
     * THEORY 1: WHAT IS A VECTOR?
     * - A std::vector is a sequence container representing a dynamic array.
     * - Unlike standard arrays, vectors can resize themselves dynamically when elements are inserted or deleted.
     * - Memory is allocated contiguously, meaning elements can be accessed using offsets/pointers (O(1) access).
     * - Time Complexity:
     *   - Random access: O(1)
     *   - Insertion/Deletion at the end: O(1) amortized
     *   - Insertion/Deletion at the beginning/middle: O(N) (requires shifting elements)
     */

    cout << "\n--- 1. INITIALIZATION & DECLARATION ---" << endl;
    
    // 1.1 Empty vector declaration
    vector<int> v1;
    printVectorInfo("v1 (Empty)", v1);

    // 1.2 Initialize with size and default value (default is 0 for int)
    vector<int> v2(5);
    printVectorInfo("v2 (Size 5, default 0)", v2);

    // 1.3 Initialize with size and specific initial value
    vector<int> v3(5, 10); // 5 elements, all initialized to 10
    printVectorInfo("v3 (Size 5, default 10)", v3);

    // 1.4 Initializer list (C++11 and onwards)
    vector<int> v4 = {1, 2, 3, 4, 5};
    printVectorInfo("v4 (Initializer List)", v4);

    // 1.5 Copy initialization
    vector<int> v5(v4);
    printVectorInfo("v5 (Copy of v4)", v5);

    // 1.6 Range-based initialization (using iterators from another vector or array)
    int arr[] = {10, 20, 30, 40};
    vector<int> v6(arr, arr + 4);
    printVectorInfo("v6 (Range from array)", v6);


    /*
     * THEORY 2: CAPACITY VS SIZE
     * - Size: The actual number of elements currently stored in the vector.
     * - Capacity: The amount of storage space currently allocated for the vector (always >= size).
     * - When size exceeds capacity, the vector automatically reallocates a larger block of memory 
     *   (typically doubling the capacity), copies/moves existing elements, and deallocates the old memory.
     */

    cout << "\n--- 2. CAPACITY & MEMORY MANAGEMENT ---" << endl;
    vector<int> v_cap;
    cout << "Initial: Size = " << v_cap.size() << ", Capacity = " << v_cap.capacity() << endl;
    
    // Push elements to see how capacity grows dynamically
    for (int i = 1; i <= 5; ++i) {
        v_cap.push_back(i);
        cout << "Pushed " << i << " -> Size = " << v_cap.size() 
             << ", Capacity = " << v_cap.capacity() << endl;
    }

    // reserve(n): Request that the vector capacity be at least enough to contain n elements.
    // It avoids multiple reallocations if we know the final size in advance.
    v_cap.reserve(20);
    cout << "After reserve(20): Size = " << v_cap.size() << ", Capacity = " << v_cap.capacity() << endl;

    // shrink_to_fit(): Requests the container to reduce its capacity to fit its size.
    v_cap.shrink_to_fit();
    cout << "After shrink_to_fit(): Size = " << v_cap.size() << ", Capacity = " << v_cap.capacity() << endl;

    // empty(): Returns whether the vector is empty (size == 0)
    cout << "Is v_cap empty? " << (v_cap.empty() ? "Yes" : "No") << endl;


    /*
     * THEORY 3: ELEMENT ACCESS
     * - operator[]: Accesses element without bounds checking (faster, but unsafe).
     * - at(): Accesses element with bounds checking (throws std::out_of_range exception if invalid).
     * - front(): Returns reference to the first element.
     * - back(): Returns reference to the last element.
     * - data(): Returns a direct pointer to the underlying array.
     */

    cout << "\n--- 3. ELEMENT ACCESS ---" << endl;
    vector<int> v_access = {100, 200, 300, 400};
    cout << "First element (front()): " << v_access.front() << endl;
    cout << "Last element (back()): " << v_access.back() << endl;
    cout << "Element at index 2 (operator[]): " << v_access[2] << endl;
    cout << "Element at index 2 (at()): " << v_access.at(2) << endl;
    
    // Demonstrating bounds checking safety of at()
    try {
        cout << v_access.at(10) << endl; // Out of bounds
    } catch (const out_of_range& e) {
        cout << "Caught exception using at(): " << e.what() << endl;
    }

    // Direct pointer access using data()
    int* ptr = v_access.data();
    cout << "Value at pointer ptr[1]: " << ptr[1] << endl;


    /*
     * THEORY 4: MODIFIERS
     * - push_back(val): Appends element to the end.
     * - pop_back(): Removes the last element.
     * - insert(pos, val): Inserts element before pos (iterator). O(N) complexity.
     * - erase(pos) or erase(start, end): Removes element(s) in a range. O(N) complexity.
     * - emplace_back(args...): Constructs element in-place at the end (avoids extra copy/move).
     * - clear(): Removes all elements, size becomes 0. Capacity may remain the same.
     */

    cout << "\n--- 4. MODIFIERS ---" << endl;
    vector<int> v_mod = {10, 20, 30};
    printVectorInfo("Initial v_mod", v_mod);

    // push_back & pop_back
    v_mod.push_back(40);
    printVectorInfo("After push_back(40)", v_mod);
    v_mod.pop_back();
    printVectorInfo("After pop_back()", v_mod);

    // Insert at specific position (inserting 15 at index 1)
    // v_mod.begin() returns iterator to start
    v_mod.insert(v_mod.begin() + 1, 15);
    printVectorInfo("After insert 15 at index 1", v_mod);

    // Erase element at index 2 (which is 20)
    v_mod.erase(v_mod.begin() + 2);
    printVectorInfo("After erasing index 2", v_mod);

    // emplace_back constructs the element directly in the vector's allocated memory
    v_mod.emplace_back(50);
    printVectorInfo("After emplace_back(50)", v_mod);

    // clear all elements
    v_mod.clear();
    printVectorInfo("After clear()", v_mod);


    /*
     * THEORY 5: ITERATORS
     * - Iterators are pointer-like objects used to point to container elements and traverse them.
     * - begin() / end(): Standard forward iterators.
     * - rbegin() / rend(): Reverse iterators to traverse from end to beginning.
     * - cbegin() / cend() / crbegin() / crend(): Const counterparts (prevent modifications).
     */

    cout << "\n--- 5. ITERATORS & TRAVERSAL ---" << endl;
    vector<int> v_iter = {1, 2, 3, 4, 5};

    // 5.1 Using normal iterator
    cout << "Forward traversal: ";
    for (vector<int>::iterator it = v_iter.begin(); it != v_iter.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    // 5.2 Using reverse iterator
    cout << "Reverse traversal: ";
    for (auto rit = v_iter.rbegin(); rit != v_iter.rend(); ++rit) {
        cout << *rit << " ";
    }
    cout << endl;

    // 5.3 Range-based for loop (modern C++)
    cout << "Range-based loop: ";
    for (const auto& val : v_iter) {
        cout << val << " ";
    }
    cout << endl;


    /*
     * THEORY 6: 2D VECTORS (VECTORS OF VECTORS)
     * - Useful for representing dynamic matrices, graphs, grids, etc.
     * - Rows and columns can both be of dynamic lengths.
     */

    cout << "\n--- 6. 2D VECTORS ---" << endl;
    // Declaring a 3x4 2D vector initialized with 0
    vector<vector<int>> matrix(3, vector<int>(4, 0));

    // Modifying elements
    matrix[0][1] = 5;
    matrix[1][2] = 9;
    matrix[2][3] = 7;

    cout << "2D Grid contents:" << endl;
    for (int i = 0; i < matrix.size(); ++i) {
        for (int j = 0; j < matrix[i].size(); ++j) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }

    // Creating a jagged 2D vector (rows of different lengths)
    vector<vector<int>> jagged;
    jagged.push_back({1, 2});
    jagged.push_back({3, 4, 5});
    jagged.push_back({6});

    cout << "Jagged 2D Vector contents:" << endl;
    for (const auto& row : jagged) {
        for (int val : row) {
            cout << val << " ";
        }
        cout << endl;
    }

    cout << "=========================================================" << endl;
    return 0;
}







git init
git add .
git commit -m "Add vector-related files"
git remote add origin git@github.com:palprashant156/DSA_With_CPP.git
git push -u origin main