#include <bits/stdc++.h>
using namespace std;

// Returns max of each window of size k
vector<int> slidingWindowMax(const vector<int>& data, int k) {
    deque<int> dq;           // stores indices
    vector<int> result;

    for (int i = 0; i < data.size(); i++) {

        // Remove indices that are out of this window
        if (!dq.empty() && dq.front() <= i - k)
            dq.pop_front();

        // Maintain decreasing order in deque
        while (!dq.empty() && data[dq.back()] <= data[i])
            dq.pop_back();

        // Add current index
        dq.push_back(i);

        // Window starts producing results after k elements
        if (i >= k - 1)
            result.push_back(data[dq.front()]);
    }

    return result;
}

int main() {
    vector<int> latency = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;

    vector<int> result = slidingWindowMax(latency, k);

    cout << "Sliding window maximums:\n";
    for (int x : result)
        cout << x << " ";

    cout << endl;
    return 0;
}