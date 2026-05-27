static int A[100'000];
static int B[100'001];
class Solution {
public:
    vector<int> maxValue(vector<int>& nums) {
        int const N = nums.size();
        vector<int> result(N);
        for (int i = 0; i < N; ++i)
            if (i > 0)
                A[i] = max(A[i - 1], nums[i]);
            else
                A[i] = nums[i];
        B[N] = nums.back();
        for (int i = N - 1; i >= 0; --i)
            B[i] = min(B[i + 1], nums[i]);
        for (int i = 0; i < N; ++i)
        {
            int j = i;
            while (j < N - 1 && A[j] > B[j + 1])
                ++j;
            for(int k = i; k <= j; ++k)
                result[k] = A[j];
            i = j;
        }
        return result;
    }
};
