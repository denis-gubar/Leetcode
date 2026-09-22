class Solution {
public:
    int countSpecialIntegers(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        unordered_map<int, vector<int>> M;
        for (int i = 0; i < N; ++i)
            M[nums[i]].push_back(i);
        for (auto [key, value] : M)
            if (value.size() == 3 && value[1] - value[0] == value[2] - value[1])
                ++result;
        return result;
    }
};
