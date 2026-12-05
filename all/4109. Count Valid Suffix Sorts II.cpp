static int F[100'001];
class Solution {
public:
    vector<int> z_function(vector<int> const& s)
    {
        int N = s.size();
        vector<int> z(N);
        for (int i = 1, L = 0, R = 1; i < N; ++i)
        {
            if (i < R)
                z[i] = min(R - i, z[i - L]);
            while (i + z[i] < N && s[z[i]] == s[i + z[i]])
                ++z[i];
            if (i + z[i] > R)
                L = i, R = i + z[i];
        }
        return z;
    }
    vector<int> countSuffix(vector<int>& nums, vector<int>& target) {
        int const N = nums.size(), M = target.size();
        vector<int> combined;
        combined.reserve(N + 1 + M);
        for (int x : nums) combined.push_back(x);
        combined.push_back(0);
        for (int x : target)
            combined.push_back(x);
        int total = combined.size();
        vector<int> z = z_function(combined);
        vector<int> sorted_fragment(M);
        for (int j = 1; j < M; j++)
            if (target[j - 1] >= target[j])
                sorted_fragment[j] = sorted_fragment[j - 1];
            else
                sorted_fragment[j] = j;
        memset(F, 0, sizeof(F));
        int non_zero = 0;
        for (int j = 0; j < N; j++)
        {
            ++F[nums[j]];
            --F[target[j]];
        }
        for (int i = 1; i <= 100'000; i++)
            if (F[i] != 0)
                ++non_zero;
        vector<int> result(M - N + 1);
        for (int k = 0; k <= M - N; k++)
        {
            if (non_zero == 0) {
                int LCP_K = min(z[N + 1 + k], N);
                int MIN_I = max(0, sorted_fragment[k + N - 1] - k);
                int MAX_I = min(LCP_K, N - 1);
                result[k] = max(0, MAX_I - MIN_I + 1);
            }
            if (k < M - N)
            {
                int const& old_val = target[k];
                int const& new_val = target[k + N];
                if (F[old_val] == 0)
                    ++non_zero;
                ++F[old_val];
                if (F[old_val] == 0)
                    --non_zero;
                if (F[new_val] == 0)
                    ++non_zero;
                --F[new_val];
                if (F[new_val] == 0)
                    --non_zero;
            }
        }
        return result;
    }
};
