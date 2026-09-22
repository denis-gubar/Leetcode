class Solution {
public:
    int countSpecialIntegers(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        unordered_map<int, vector<int>> M;
        for (int i = 0; i < N; ++i)
            M[nums[i]].push_back(i);
        for (auto [key, value] : M)
        {
            if (value.size() < 3)
                continue;
            bool flag = true;
            for (int i = 1; flag && i < value.size(); ++i)
                if (value[1] - value[0] != value[i] - value[i - 1])
                    flag = false;
            result += flag;
        }
        return result;
    }
};
