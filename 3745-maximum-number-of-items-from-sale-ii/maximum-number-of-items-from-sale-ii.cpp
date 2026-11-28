
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freq(n + 1, 0);

        int minPrice = INT_MAX;

        for (auto& item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, item[1]);
        }

        vector<int> total(n + 1, 0);

        for (int f = 1; f <= n; f++) {
            for (int j = f; j <= n; j += f) {
                total[f] += freq[j];
            }
        }

        vector<pair<int, int>> v;

        for (auto& item : items) {
            int factor = item[0];
            int price = item[1];

            int gain = total[factor] - 1;

            if (gain > 0 && 1LL * price < 2LL * minPrice) {
                v.push_back({price, gain});
            }
        }

        sort(v.begin(), v.end());

        long long remaining = budget;
        long long ans = 0;

        for (auto& [price, gain] : v) {
            long long take = min(
                (long long)gain,
                remaining / price
            );

            remaining -= take * price;
            ans += take * 2;
        }

        ans += remaining / minPrice;

        return (int)ans;
    }
};
