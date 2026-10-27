class Solution {
public:
    long long maximizeSum(vector<int>& nums, int K) {
        long long result = accumulate(nums.begin(), nums.end(), 0LL);
        int const N = nums.size();
        vector<long long> A(N);
        auto calc = [](int x) -> long long
            {
                string s = to_string(x);
                sort(s.begin(), s.end(), greater{});
                return stoll(s) - x;
            };
        for (int i = 0; i < N; ++i)
            A[i] = calc(nums[i]);
        sort(A.begin(), A.end());
        for (int i = N - 1, k = 0; k < K; ++k, --i)
            result += A[i];
        return result;
    }
};
