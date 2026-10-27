class Solution {
public:
    int longestSubarray(vector<int>& nums, int K) {
        int const N = nums.size();
        int result = 0;
        vector<int> A(K, -1);
        vector<int> B(K, -1);
        A[0] = 0;
        B[0] = 0;
        vector<vector<int>> NI(K);
        long long prefix_sum = 0;
        for (int i = 0; i < N; ++i)
        {
            int y = (2 * nums[i] % K + K) % K;
            NI[y].push_back(i);
            prefix_sum += nums[i];
            int x = (prefix_sum % K + K) % K;
            if (A[x] == -1)
                A[x] = i + 1;
            B[x] = i + 1;
        }
        for (int R = 0; R < K; ++R)
            if (A[R] != -1)
                result = max(result, B[R] - A[R]);
        for (int R1 = 0; R1 < K; ++R1)
        {
            int const i = A[R1];
            if (i == -1)
                continue;
            for (int R2 = 0; R2 < K; ++R2)
            {
                int const j = B[R2];
                if (j == -1 || j <= i)
                    continue;
                if (j - i <= result)
                    continue;
                int delta = R2 - R1;
                if (delta < 0)
                    delta += K;
                vector<int> const& V = NI[delta];
                if (V.empty())
                    continue;
                auto it = lower_bound(V.begin(), V.end(), i);
                if (it != V.end() && *it < j)
                    result = j - i;
            }
        }
        return result;
    }
};
