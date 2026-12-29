class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);

        for (auto& e : edges) {
            pre[e[1]] |= (1 << e[0]);
        }

        int total = 1 << n;
        vector<long long> dp(total, LLONG_MIN);
        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {
            if (dp[mask] == LLONG_MIN) continue;

            int pos = __builtin_popcount((unsigned)mask) + 1;

            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) continue;

                if ((pre[i] & mask) == pre[i]) {
                    int nextMask = mask | (1 << i);
                    dp[nextMask] = max(dp[nextMask],
                        dp[mask] + 1LL * score[i] * pos);
                }
            }
        }

        return dp[total - 1];
    }
};