class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        int result = 0;
        unordered_map<int, int> M;
        for (int x : nums)
            ++M[x];
        for (auto [key, value] : M)
            result += value - 1;
        return result;
    }
};
