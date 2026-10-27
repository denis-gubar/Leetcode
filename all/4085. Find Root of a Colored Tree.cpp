static int F[100'000][18];
class Solution {
public:
    int findColoredRoot(vector<vector<int>>& edges, string colors) {
        int const N = colors.size();
        auto getIndex = [](char c) -> int
            {
                if (c == 'R') return 0;
                if (c == 'B') return 1;
                return 2;
            };
        array const nxt = { 1, 2, 0 };
        for (int p = 0; p < 3; ++p) 
        {
            vector<int> inDeg(N), outDeg(N);
            bool isValid = true;
            for (auto& e : edges) 
            {
                int V = e[0], U = e[1];
                int cu = getIndex(colors[V]), cv = getIndex(colors[U]);
                if (nxt[cu] == cv)
                    ++outDeg[V], ++inDeg[U];
                else if (nxt[cv] == cu)
                    ++outDeg[U], ++inDeg[V];
                else 
                {
                    isValid = false;
                    break;
                }
            }
            if (!isValid)
                continue;
            int root = -1;
            bool isGood = true;
            for (int i = 0; i < N; i++)
            {
                if (inDeg[i] == 0)
                {
                    if (root != -1)
                    {
                        isGood = false;
                        break;
                    }
                    root = i;
                }
                if (outDeg[i] > 2)
                {
                    isGood = false;
                    break;
                }
            }
            if (isGood && root != -1 && getIndex(colors[root]) == p)
                return root;
        }
        return -1;
    }
};
