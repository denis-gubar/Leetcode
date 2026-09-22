static int A[1'000];
static int B[1'000];
class Solution {
public:
    int calc(vector<int> const& nums)
    {
        int result = 0;
        int const N = nums.size();
        A[0] = nums[0];
        B[N - 1] = nums[N - 1];
        for (int i = 1; i < N; ++i)
            A[i] = gcd(A[i - 1], nums[i]);
        for (int i = N - 2; i >= 0; --i)
            B[i] = gcd(B[i + 1], nums[i]);
        for (int i = 0; i < N - 1; ++i)
            result += A[i] == B[i + 1];
        return result;
    }
    int maxValidSplits(vector<int>& nums) {
        int result = calc(nums);
        int const N = nums.size();
        for (int i = 0; i < N; ++i)
        {
            vector<int> A = nums;
            A.erase(A.begin() + i);
            result = max(result, calc(A));
        }
        return result;
    }
};
