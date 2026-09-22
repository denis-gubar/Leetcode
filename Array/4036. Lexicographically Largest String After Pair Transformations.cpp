class Solution {
public:
    vector<string> largestString(vector<int>& nums) {
        int const N = nums.size();
        vector<string> result(N);
        auto calc = [](int x) -> string
            {
                string result;
                for (int k = 25; k >= 0; --k)
                    while (x >= (1 << k))
                        x -= (1 << k), result += 'a' + k;
                return result;
            };
        for (int i = 0; i < N; ++i)
            result[i] = calc(nums[i]);
        return result;
    }
};
