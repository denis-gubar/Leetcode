class Solution {
public:    
    long long countMagicalPairs(string s) {
        int N = s.size();
        vector<vector<int>> pos(26);
        for (int i = 0; i < N; i++)
            pos[s[i] - 'a'].push_back(i);
        vector<int> left(26, -1), right(26, 0);
        left[s[0] - 'a'] = 0;
        for (int c = 0; c < 26; c++)
            right[c] = lower_bound(pos[c].begin(), pos[c].end(), 1) - pos[c].begin();
        long long result = 0;
        for (int j = 0; j < N - 1; j++)
        {
            vector<int> L, R;
            for (int c = 0; c < 26; c++)
            {
                if (left[c] >= 0)
                    L.push_back(pos[c][left[c]]);
                if (right[c] < (int)pos[c].size())
                    R.push_back(pos[c][right[c]]);
            }
            sort(L.begin(), L.end());
            sort(R.begin(), R.end());
            int NM = L.size(), NR = R.size();
            long long countL[27], countR[27];
            memset(countL, 0, sizeof(countL));
            memset(countR, 0, sizeof(countR));
            countL[NM] = L[0] + 1;
            for (int t = 0; t < NM - 1; t++)
                countL[NM - 1 - t] = L[t + 1] - L[t];
            for (int t = 0; t < NR - 1; t++)
                countR[t + 1] = R[t + 1] - R[t];
            countR[NR] = N - R[NR - 1];
            for (int d = 1; d <= 26; d++)
                result += countL[d] * countR[d];
            int next_c = s[j + 1] - 'a';
            ++left[next_c];
            if (right[next_c] < (int)pos[next_c].size() && pos[next_c][right[next_c]] == j + 1)
                ++right[next_c];
        }
        return result;
    }
};
