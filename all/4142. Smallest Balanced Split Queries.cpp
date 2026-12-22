class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries) {
        int const N = s.size();

        // prefix[i][c] = 1 if letter c appears in s[0..i]
        // suffix[i][c] = 1 if letter c appears in s[i..n-1]
        vector<vector<bool>> prefix(N, vector<bool>(26));
        vector<vector<bool>> suffix(N, vector<bool>(26));

        for (int i = 0; i < N; ++i) 
        {
            if (i > 0) 
                prefix[i] = prefix[i - 1];
            prefix[i][s[i] - 'a'] = 1;
        }
        for (int i = N - 1; i >= 0; --i) 
        {
            if (i < N - 1) 
                suffix[i] = suffix[i + 1];
            suffix[i][s[i] - 'a'] = 1;
        }
        vector<int> result;
        result.reserve(queries.size());
        for (auto& q : queries) 
        {
            int lo = q[0] - 'a';
            int hi = q[1] - 'a';

            // Binary search: smallest i in [0, n-2] where left_count >= right_count
            int a = 0, b = N - 2, x = -1;
            while (a <= b) {
                int m = (a + b) / 2;
                int left_count = 0, right_count = 0;
                for (int c = lo; c <= hi; ++c) 
                {
                    left_count += prefix[m][c];
                    right_count += suffix[m + 1][c];
                }
                if (left_count >= right_count) 
                {
                    x = m;
                    b = m - 1;
                }
                else
                    a = m + 1;
            }
            if (x == -1)
                result.push_back(-1);
            else 
            {
                int left_count = 0, right_count = 0;
                for (int c = lo; c <= hi; ++c) 
                {
                    left_count += prefix[x][c];
                    right_count += suffix[x + 1][c];
                }
                result.push_back(left_count == right_count ? x : -1);
            }
        }
        return result;
    }
};
