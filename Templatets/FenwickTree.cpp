#include <iostream>
#include <vector>
#include <numeric>

// Using long long for 'int' is a common competitive programming practice.
#define int long long
#define FAST_IO std::ios_base::sync_with_stdio(false); std::cin.tie(NULL);

using namespace std;

class FenwickTree {
public:
    // The array that stores the Fenwick Tree.
    vector<int> bit;
    // The size of the Fenwick Tree (and the original array).
    int n;

    // Constructor to initialize the Fenwick Tree.
    // Note: Fenwick Trees are typically 1-indexed for easier calculations.
    FenwickTree(int size) {
        n = size;
        bit.assign(n + 1, 0); // Use n+1 for 1-based indexing.
    }

    // Constructor to build the Fenwick Tree from an existing array.
    // This is an O(N) construction method.
    FenwickTree(const vector<int>& arr) : FenwickTree(arr.size()) {
        // Copy array elements to build the tree.
        for (int i = 0; i < n; i++) {
            bit[i + 1] = arr[i];
        }

        // For each element, propagate its value to its parent.
        // This builds the cumulative structure correctly.
        for (int i = 1; i <= n; i++) {
            int parent = i + (i & -i); // Find the next responsible node
            if (parent <= n) {
                bit[parent] += bit[i];
            }
        }
    }

    /**
     * @brief Adds a 'delta' value to the element at 'index'.
     * @param index The 0-based index in the original array to update.
     * @param delta The value to add (can be negative).
     *
     * Time Complexity: O(log N)
     */
    void update(int index, int delta) {
        index++; // Switch to 1-based indexing.
        while (index <= n) {
            bit[index] += delta;
            // Move to the next node that is responsible for this index.
            // (i & -i) gives the value of the last set bit.
            index += index & -index;
        }
    }

    /**
     * @brief Queries the prefix sum up to 'index'.
     * @param index The 0-based index to query up to (inclusive).
     * @return The sum of the range [0...index].
     *
     * Time Complexity: O(log N)
     */
    int query(int index) {
        index++; // Switch to 1-based indexing.
        int sum = 0;
        while (index > 0) {
            sum += bit[index];
            // Move to the parent node in the Fenwick Tree structure.
            index -= index & -index;
        }
        return sum;
    }

    /**
     * @brief Queries the sum of a specific range [l...r].
     * @param l The 0-based left index of the range.
     * @param r The 0-based right index of the range.
     * @return The sum of the elements in the range.
     *
     * Time Complexity: O(log N)
     */
    int range_query(int l, int r) {
        if (l > r) {
            return 0;
        }
        if (l == 0) {
            return query(r);
        }
        // The sum of [l, r] is (sum up to r) - (sum up to l-1).
        return query(r) - query(l - 1);
    }
};

// Example usage of the Fenwick Tree
void solve() {
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8};
    int n = arr.size();

    // Initialize Fenwick Tree from the array
    FenwickTree ft(arr);


    // Get sum of the first 5 elements (index 0 to 4)
    // Should be 1+2+3+4+5 = 15
    cout << "Sum of range [0, 4]: " << ft.query(4) << endl;

    // Get sum of range [2, 5]
    // Should be 3+4+5+6 = 18
    cout << "Sum of range [2, 5]: " << ft.range_query(2, 5) << endl;

    // Add 10 to the element at index 3 (which is currently 4)
    ft.update(3, 10); // arr[3] becomes 14

    // Get the new sum of range [2, 5]
    // Should be 3 + (4+10) + 5 + 6 = 28
    cout << "New sum of range [2, 5] after update: " << ft.range_query(2, 5) << endl;
}

signed main() {
    FAST_IO;
    solve();
    return 0;
}
