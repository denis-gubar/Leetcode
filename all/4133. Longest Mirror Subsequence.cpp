static int const OFF = 500;
static int const W = 1001;
static bitset<W> prefix[51][26];
static bitset<W> suffix[51][26];
class Solution {
public:
    int longestMirrorSubsequence(vector<int>& nums) {
        int const N = nums.size();
        // prefix[i][j] = bitset of sums achievable by picking j elements from nums[0..i-1]
        // suffix[i][j] = bitset of sums achievable by picking j elements from nums[i..n-1]
        for (int i = 0; i <= N; ++i)
            for (int j = 0; j < 26; ++j)
                prefix[i][j] = suffix[i][j] = {};
        prefix[0][0][OFF] = 1;
        for (int i = 0; i < N; ++i) 
            for (int j = 0; j < 26; ++j) 
            {
                prefix[i + 1][j] = prefix[i][j];
                if (j > 0) {
                    int v = nums[i];
                    if (v >= 0)
                        prefix[i + 1][j] |= (prefix[i][j - 1] << v);
                    else
                        prefix[i + 1][j] |= (prefix[i][j - 1] >> (-v));
                }
            }
        suffix[N][0][OFF] = 1;
        for (int i = N - 1; i >= 0; --i)
            for (int j = 0; j < 26; ++j)
            {
                suffix[i][j] = suffix[i + 1][j];
                if (j > 0) {
                    int v = nums[i];
                    if (v >= 0)
                        suffix[i][j] |= (suffix[i + 1][j - 1] << v);
                    else
                        suffix[i][j] |= (suffix[i + 1][j - 1] >> (-v));
                }
            }
        int result = 1;
        // Even length 2m: split at p, left = nums[0..p-1], right = nums[p..n-1]
        for (int p = 0; p <= N; ++p)
            for (int m = 1; m <= 25; ++m)
            {
                if (m > p || m > N - p) 
                    continue;
                if ((prefix[p][m] & suffix[p][m]).any())
                    result = max(result, 2 * m);
            }
        // Odd length 2m+1: middle at p, left = nums[0..p-1], right = nums[p+1..n-1]
        for (int p = 0; p < N; ++p) 
            for (int m = 1; m <= 25; ++m) 
            {
                if (m > p || m > N - p - 1) 
                    continue;
                if ((prefix[p][m] & suffix[p + 1][m]).any())
                    result = max(result, 2 * m + 1);
            }

        return result;
    }
};
