class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size();
        int m = s2.size();
        // diff ranges from -999 to +999, so we offset by 1000 -> [0, 2000]
        // dp[i][j][diff + 1000]: 0 = unvisited, 1 = false, 2 = true
        vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(m + 1, vector<int>(2005, 0)));

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m) {
                return diff == 0;
            }
            if (dp[i][j][diff + 1000] != 0) {
                return dp[i][j][diff + 1000] == 2;
            }

            bool res = false;

            // Case 1: s1[i] is a digit -> try all valid multi-digit numbers starting at i
            if (i < n && isdigit(s1[i])) {
                int val = 0;
                for (int k = i; k < n && isdigit(s1[k]); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, diff + val)) {
                        res = true;
                        break;
                    }
                }
            }
            // Case 2: s2[j] is a digit -> try all valid multi-digit numbers starting at j
            else if (j < m && isdigit(s2[j])) {
                int val = 0;
                for (int k = j; k < m && isdigit(s2[k]); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - val)) {
                        res = true;
                        break;
                    }
                }
            }
            // Case 3: Both are at letters (or end of one string) and diff == 0
            else if (diff == 0) {
                if (i < n && j < m && s1[i] == s2[j]) {
                    res = self(self, i + 1, j + 1, 0);
                }
            }
            // Case 4: s1 has buffered wildcards (diff > 0), consume one with s2[j]
            else if (diff > 0) {
                if (j < m) {
                    res = self(self, i, j + 1, diff - 1);
                }
            }
            // Case 5: s2 has buffered wildcards (diff < 0), consume one with s1[i]
            else {
                if (i < n) {
                    res = self(self, i + 1, j, diff + 1);
                }
            }

            dp[i][j][diff + 1000] = res ? 2 : 1;
            return res;
        };

        return dfs(dfs, 0, 0, 0);
    }
};