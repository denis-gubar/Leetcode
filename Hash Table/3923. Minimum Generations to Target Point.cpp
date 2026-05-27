using T = bool;
static T F[2][7][7][7];
class Solution {
public:
    int minGenerations(vector<vector<int>>& points, vector<int>& target) {
        int const N = points.size();
        memset(F, 0, sizeof(F));
        for (vector<int> const& p : points)
            F[0][p[0]][p[1]][p[2]] = 1;
        for (int k = 1, step = 1; ; k = 1 - k, ++step)
        {
            if (F[1 - k][target[0]][target[1]][target[2]] != 0)
                return step - 1;
            bool flag = false;
            memcpy(&F[k], &F[1 - k], sizeof(F[0]));
            for (int a = 0; a < 7; ++a)
                for (int b = 0; b < 7; ++b)
                    for (int c = 0; c < 7; ++c)
                        if (F[1 - k][a][b][c] != 0)
                            for (int x = 0; x < 7; ++x)
                                for (int y = 0; y < 7; ++y)
                                    for (int z = 0; z < 7; ++z)
                                        if (F[1 - k][x][y][z] != 0)
                                            if (F[k][(a + x) / 2][(b + y) / 2][(c + z) / 2] == 0)
                                                flag = F[k][(a + x) / 2][(b + y) / 2][(c + z) / 2] = 1;
            if (!flag)
                break;
        }
        return -1;
    }
};
