
class Solution {
public:

    int solve(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<int> next(n, 0), curr(n, 0);
        int ans = 0;

        for (int i = m - 1; i >= 0; i--) {

            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 0) {
                    curr[j] = 0;
                }
                else {
                    int left = (j > 0) ? next[j - 1] : 0;
                    int mid = next[j];
                    int right = (j + 1 < n) ? next[j + 1] : 0;

                    curr[j] = 1 + min({left, mid, right});

                    ans += curr[j] - 1;
                }
            }

            next = curr;
            fill(curr.begin(), curr.end(), 0);
        }

        return ans;
    }

    int countPyramids(vector<vector<int>>& grid) {

        int ans = solve(grid);

        reverse(grid.begin(), grid.end());

        ans += solve(grid);

        return ans;
    }
};
