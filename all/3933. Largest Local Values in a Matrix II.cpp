class Solution {
public:
    int countLocalMaximums(vector<vector<int>>& matrix) {
        int result = 0;
        int const N = matrix.size(), M = matrix[0].size();
        vector<tuple<int, int, int>> A;
        A.reserve(N * M);
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j)
                if (matrix[i][j])
                    A.emplace_back(-matrix[i][j], i, j);
        sort(A.begin(), A.end());
        int const K = A.size();
        for (int i = 0; i < K; )
        {
            int j = i;
            while (j < K && get<0>(A[j]) == get<0>(A[i]))
                ++j;
            for (int k = i; k < j; ++k)
            {
                int const v = -get<0>(A[k]);
                int const& x = get<1>(A[k]);
                int const& y = get<2>(A[k]);
                bool isGood = true;
                for (int z = 0; isGood && z < i; ++z)
                {
                    int const& zx = get<1>(A[z]);
                    int const& zy = get<2>(A[z]);
                    if (abs(x - zx) <= v && abs(y - zy) <= v && (abs(x - zx) < v || abs(y - zy) < v))
                        isGood = false;
                }
                result += isGood;
            }
            i = j;
        }
        return result;
    }
};
