class Solution {
public:
    int maxSubarray(vector<int>& nums) {
        int result = 0;
        int const N = nums.size();
        int a = 0;
        vector<int> M(501);
        auto is_invalid = [&M](int val) -> bool
            {
                for (int x = 1; x <= val / 2; ++x)
                {
                    int const y = val - x;
                    if (x == y)
                    {
                        if (M[x] >= 2)
                            return true;
                    }
                    else {
                        if (M[x] >= 1 && M[y] >= 1) return true;
                    }
                }
                for (int x = 1; x + val <= 500; ++x) 
                    if (M[x] >= 1 && M[x + val] >= 1) 
                        return true;
                return false;
            };
        for (int b = 0; b < N; ++b) 
        {
            while (is_invalid(nums[b]))
                --M[nums[a]], ++a;
            ++M[nums[b]];
            result = max(result, b - a + 1);
        }
        return result;
    }
};
