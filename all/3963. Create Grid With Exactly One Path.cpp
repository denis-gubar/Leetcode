class Solution {
public:
    vector<string> createGrid(int N, int M) {
        vector<string> result(N, string(M, '.'));
        for (int i = 1; i < N; ++i)
            for (int j = 0; j < M - 1; ++j)
                result[i][j] = '#';
        return result;
    }
};
