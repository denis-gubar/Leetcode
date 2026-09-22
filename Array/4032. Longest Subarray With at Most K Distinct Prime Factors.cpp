static int M[100'001];
class Solution {
public:
    int longestSubarray(vector<int>& nums, int K) {
        int result = 0;
        int const N = nums.size();
        int a = 0, b = 0;
        vector<vector<pair<int, int>>> divs(N);
        for (int i = 0; i < N; ++i)
        {
            int x = nums[i];
            for(int k = 2; k * k <= x; ++k)
                if (x % k == 0)
                {
                    int count = 0;
                    while (x % k == 0)
                        ++count, x /= k;
                    divs[i].push_back({k, count});
                }
            if (x > 1)
                divs[i].push_back({ x, 1 });
        }
        memset(M, 0, sizeof(M));
        int distinctCount = 0;
        while (b < N)
        {
            for (pair<int, int> p : divs[b])
            {
                if (M[p.first] == 0)
                    ++distinctCount;
                M[p.first] += p.second;
            }
            while (distinctCount > K)
            {
                for (pair<int, int> p : divs[a])
                {
                    M[p.first] -= p.second;
                    if (M[p.first] == 0)
                        --distinctCount;                    
                }
                ++a;
            }
            ++b;
            result = max(result, b - a);
        }
        return result;
    }
};
