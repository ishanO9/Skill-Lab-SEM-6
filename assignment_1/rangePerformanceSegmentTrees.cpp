#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
    int n;
    vector<int> tree;

    // Build the tree
    void build(const vector<int>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
            return;
        }

        int mid = (start + end) / 2;
        build(arr, 2 * node, start, mid);
        build(arr, 2 * node + 1, mid + 1, end);

        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }

    // Update index
    void update(int node, int start, int end, int idx, int value) {
        if (start == end) {
            tree[node] = value;
            return;
        }

        int mid = (start + end) / 2;
        if (idx <= mid)
            update(2 * node, start, mid, idx, value);
        else
            update(2 * node + 1, mid + 1, end, idx, value);

        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }

    // Query max in range [l, r]
    int queryMax(int node, int start, int end, int l, int r) {
        if (r < start || end < l)
            return INT_MIN;   // no overlap

        if (l <= start && end <= r)
            return tree[node]; // complete overlap

        int mid = (start + end) / 2;
        int leftMax = queryMax(2 * node, start, mid, l, r);
        int rightMax = queryMax(2 * node + 1, mid + 1, end, l, r);

        return max(leftMax, rightMax);
    }

public:
    SegmentTree(const vector<int>& arr) {
        n = arr.size();
        tree.resize(4 * n);
        build(arr, 1, 0, n - 1);
    }

    void update(int index, int value) {
        update(1, 0, n - 1, index, value);
    }

    int queryMax(int left, int right) {
        return queryMax(1, 0, n - 1, left, right);
    }
};

int main() {
    // Initial stock prices
    vector<int> prices = {10, 20, 15, 30, 40, 25};

    SegmentTree st(prices);

    cout << "Max price [1, 4]: "
         << st.queryMax(1, 4) << endl;  // 40

    // Update price at index 2
    st.update(2, 50);

    cout << "After update (index 2 = 50)\n";
    cout << "Max price [1, 4]: "
         << st.queryMax(1, 4) << endl;  // 50

    return 0;
}