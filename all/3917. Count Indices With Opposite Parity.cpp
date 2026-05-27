class Solution {
public:
    vector<int> countOppositeParity(vector<int>& nums) {
        int const N = nums.size();
        vector<int> result(N);
        for (int i = 0; i < N; ++i)
            for (int j = i + 1; j < N; ++j)
                result[i] += (nums[i] + nums[j]) % 2;
        return result;
    }
};
