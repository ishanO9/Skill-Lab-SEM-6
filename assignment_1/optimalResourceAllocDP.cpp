#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    int N;
    cin >> N;

    vector<vector<int>> cost(N, vector<int>(N));

    // Input cost matrix
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> cost[i][j];

    int FULL_MASK = (1 << N);
    vector<int> dp(FULL_MASK, INF);

    dp[0] = 0; // no workers assigned → cost 0

    for (int mask = 0; mask < FULL_MASK; mask++) {
        int task = __builtin_popcount(mask); // which task to assign next

        for (int worker = 0; worker < N; worker++) {
            if ((mask & (1 << worker)) == 0) {
                int newMask = mask | (1 << worker);
                dp[newMask] = min(
                    dp[newMask],
                    dp[mask] + cost[worker][task]
                );
            }
        }
    }

    cout << "Minimum total cost: "
         << dp[FULL_MASK - 1] << endl;

    return 0;
}