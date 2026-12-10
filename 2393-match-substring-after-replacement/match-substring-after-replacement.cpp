
class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        bool adj[128][128] = {};
        
        for (int i = 0; i < 128; i++) {
            adj[i][i] = true;
        }

        for (auto &v : mappings) {
            adj[v[0]][v[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {

            bool valid = true;

            for (int j = 0; j < m; j++) {

                if (!adj[(int)sub[j]][(int)s[i + j]]) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                return true;
            }
        }

        return false;
    }
};
