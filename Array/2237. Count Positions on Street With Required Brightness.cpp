static int F[100'001];
class Solution {
public:
    int meetRequirement(int N, vector<vector<int>>& lights, vector<int>& requirement) {
        memset(F, 0, sizeof(F));
        int result = 0;
        for (vector<int> const& L : lights)
        {
            int const& POSITION = L[0];
            int const& RANGE = L[1];
            ++F[max(0, POSITION - RANGE)];
            --F[min(N, POSITION + RANGE + 1)];
        }
        int balance = 0;
        for (int i = 0; i < N; ++i)
        {
            balance += F[i];
            result += balance >= requirement[i];
        }
        return result;
    }
};
