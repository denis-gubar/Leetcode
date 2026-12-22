class Solution {
public:
    int calculateScore(string word, string chars, vector<int>& limits) {
        int result = 0;
        int const N = chars.size();
        vector<int> visited(N);
        for (char c : word)
            if (int i = chars.find(c); i != string::npos && ++visited[i] <= limits[i])
                ++result;
        return result;
    }
};
