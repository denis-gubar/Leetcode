class Solution {
public:
    string encode(string s) {
        int const N = s.size();
        vector<vector<string>> F(N, vector<string>(N));
        auto update = [](string& x, string const& prefix, string const& suffix)
            {
                if (x.empty() || x.size() > prefix.size() + suffix.size())
                    x = prefix + suffix;
            };
        for (int start = N - 1; start >= 0; --start)
        {
            F[start][start] = string(1, s[start]);
            for (int length = 1; length <= N - start; ++length)
            {
                for (int end = start + length; end < N; ++end)
                    update(F[start][end], F[start][start + length - 1], F[start + length][end]);
                for (int end = start + length, count = 2; end + length <= N; end += length, ++count)
                {
                    if (F[start][start + length - 1] != F[end][end + length - 1])
                        break;
                    if (F[start][end + length - 1].size() > to_string(count).size() + F[start][start + length - 1].size() + 2)
                        F[start][end + length - 1] = to_string(count) + "[" + F[start][start + length - 1] + "]";
                }
            }
        }
        return F[0][N - 1];
    }
};
