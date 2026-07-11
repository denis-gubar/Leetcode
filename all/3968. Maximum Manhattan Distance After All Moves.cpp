class Solution {
public:
    int maxDistance(string moves) {
        unordered_map<char, int> M;
        for (char c : moves)
            ++M[c];
        return abs(M['U'] - M['D']) + abs(M['L'] - M['R']) + M['_'];
    }
};
