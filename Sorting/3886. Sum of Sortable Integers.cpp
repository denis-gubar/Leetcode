static int z_function(vector<int> const& s)
{
    int N = s.size();
    vector<int> z(N);
    int result = 0;
    for (int i = 1, L = 0, R = 1; i < N; ++i)
    {
        if (i < R)
            z[i] = min(R - i, z[i - L]);
        while (i + z[i] < N && s[z[i]] == s[i + z[i]])
            ++z[i];
        if (i + z[i] > R)
            L = i, R = i + z[i];
        result = max(result, z[i]);
    }
    return result;
}
class Solution {
public:
    int sortableIntegers(vector<int>& nums) {
        int const N = nums.size();
        int result = 0;
        vector<int> A(nums);
        sort(A.begin(), A.end());
        auto calc = [&](int k) -> void
            {
                vector<int> B(nums);
                vector<int> X(3 * k);
                for (int part = 0; part < N; part += k)
                {
                    copy(A.begin() + part, A.begin() + part + k, X.begin());
                    copy(nums.begin() + part, nums.begin() + part + k, X.begin() + k + 1);
                    copy(nums.begin() + part, nums.begin() + part + k - 1, X.begin() + 2 * k + 1);
                    if (z_function(X) != k)
                        return;
                }
                result += k;
            };
        for (int k = 1; k * k <= N; ++k)
            if (N % k == 0)
            {
                if (k * k == N)
                    calc(k);
                else
                    calc(k), calc(N / k);
            }
        return result;
    }
};
