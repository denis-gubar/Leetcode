class Solution {
public:
    vector<string> createGrid(int N, int M, int K) {
        vector<string> result(N, string(M, '#'));
        if ((N == 1 || M == 1) && K > 1)
            return {};
        if (K == 1)
        {
            result = vector<string>(N, string(M, '.'));
            for (int i = 1; i < N; ++i)
                for (int j = 0; j < M - 1; ++j)
                    result[i][j] = '#';
            return result;
        }
        if (K == 2)
        {
            result[N - 2][M - 2] = result[N - 2][M - 1] = '.';
            result[N - 1][M - 2] = result[N - 1][M - 1] = '.';
            for (int x = N - 3; x >= 0; --x)
                result[x][M - 2] = '.';
            for (int y = M - 3; y >= 0; --y)
                result[0][y] = '.';
            return result;
        }
        if (K == 3)
        {
            if (N == 2 && M == 2)
                return {};
            if (N >= 3)
            {
                result[N - 3][M - 2] = result[N - 3][M - 1] = '.';
                result[N - 2][M - 2] = result[N - 2][M - 1] = '.';
                result[N - 1][M - 2] = result[N - 1][M - 1] = '.';
                for (int x = N - 4; x >= 0; --x)
                    result[x][M - 2] = '.';
                for (int y = M - 3; y >= 0; --y)
                    result[0][y] = '.';
                return result;
            }
            result[N - 2][M - 3] = result[N - 2][M - 2] = result[N - 2][M - 1] = '.';
            result[N - 1][M - 3] = result[N - 1][M - 2] = result[N - 1][M - 1] = '.';
            for (int x = N - 3; x >= 0; --x)
                result[x][M - 3] = '.';
            for (int y = M - 4; y >= 0; --y)
                result[0][y] = '.';
            return result;
        }
        if (N == 3 && M == 3)
        {
            result[N - 3][M - 3] = '.'; result[N - 3][M - 2] = '.'; result[N - 3][M - 1] = '#';
            result[N - 2][M - 3] = '.'; result[N - 2][M - 2] = '.'; result[N - 2][M - 1] = '.';
            result[N - 1][M - 3] = '#'; result[N - 1][M - 2] = '.'; result[N - 1][M - 1] = '.';
            for (int x = N - 4; x >= 0; --x)
                result[x][M - 3] = '.';
            for (int y = M - 4; y >= 0; --y)
                result[0][y] = '.';
            return result;
        }
        if (N >= 4)
        {
            result[N - 4][M - 2] = result[N - 4][M - 1] = '.';
            result[N - 3][M - 2] = result[N - 3][M - 1] = '.';
            result[N - 2][M - 2] = result[N - 2][M - 1] = '.';
            result[N - 1][M - 2] = result[N - 1][M - 1] = '.';
            for (int x = N - 5; x >= 0; --x)
                result[x][M - 2] = '.';
            for (int y = M - 3; y >= 0; --y)
                result[0][y] = '.';
            return result;
        }
        if (M >= 4)
        {
            result[N - 2][M - 4] = result[N - 2][M - 3] = result[N - 2][M - 2] = result[N - 2][M - 1] = '.';
            result[N - 1][M - 4] = result[N - 1][M - 3] = result[N - 1][M - 2] = result[N - 1][M - 1] = '.';
            for (int x = N - 3; x >= 0; --x)
                result[x][M - 4] = '.';
            for (int y = M - 5; y >= 0; --y)
                result[0][y] = '.';
            return result;
        }
        return {};
    }
};
