class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 6);

        set<int> st;

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if (cnt > presses || (presses - cnt) % 2 != 0)
                continue;

            int state = 0;

            for (int i = 0; i < n; i++) {
                int on = 1;

                if (mask & 1) on ^= 1;
                if ((mask >> 1) & 1 && (i + 1) % 2 == 0) on ^= 1;
                if ((mask >> 2) & 1 && (i + 1) % 2 == 1) on ^= 1;
                if ((mask >> 3) & 1 && (i + 1) % 3 == 1) on ^= 1;

                if (on) state |= (1 << i);
            }

            st.insert(state);
        }

        return st.size();
    }
};