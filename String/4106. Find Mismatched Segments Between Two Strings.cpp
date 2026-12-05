class Solution {
public:
    vector<vector<string>> findMismatchedSegments(string s1, string s2) {
        vector<vector<string>> result;
        int const N = s1.size();
        bool flag = false;
        for (int i = 0; i < N; ++i)
        {
            if (s1[i] != s2[i])
            {
                if (!flag)
                    result.push_back({ "", "" });
                result.back()[0] += s1[i];
                result.back()[1] += s2[i];
                flag = true;
            }
            else
                flag = false;
        }
        return result;
    }
};
