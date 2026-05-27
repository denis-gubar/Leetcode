class Solution {
public:
    long long minArraySum(vector<int>& nums) {
        long long result = 0;
        int const N = nums.size();
        vector<bool> A(100'001);
        for (int x : nums)
            A[x] = true;
        if (A[1])
            return N;
        for (int x : nums)
        {
            int found = x;
            for (int d = 2; d * d <= x; ++d)
                if (x % d == 0)
                {
                    if (A[d])
                    {
                        found = d;
                        break;
                    }
                    if (A[x / d])
                        found = x / d;
                }
            result += found;
        }
        return result;
    }
};
