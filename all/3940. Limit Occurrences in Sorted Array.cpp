class Solution {
public:
    vector<int> limitOccurrences(vector<int>& nums, int k) {
        vector<int> result;
        map<int, int> M;
        for (int x : nums)
            ++M[x];
        for (auto [key, value] : M)
            for (int x = 0; x < min(value, k); ++x)
                result.push_back(key);
        return result;
    }
};
