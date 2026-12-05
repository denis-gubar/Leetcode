static int const B = 17;
static unsigned int const fullMask = (1 << B) - 1;
static unsigned int F[1 << B];
class Solution {
public:
    int minSetBits(vector<int>& nums, int K) {
        int const N = nums.size();
        vector<int> andVals;
        andVals.reserve(N);
        memset(F, 0, sizeof(F));
        vector<int> bitCount(B, 0);
        for (int i = 0; i < N; ++i) 
        {
            for (int b = 0; b < B; ++b)
                if (nums[i] & (1 << b))
                    ++bitCount[b];
            if (i >= K)
                for (int b = 0; b < B; ++b)
                    if (nums[i - K] & (1 << b)) 
                        --bitCount[b];
            if (i >= K - 1) 
            {
                int val = 0;
                for (int b = 0; b < B; ++b)
                    if (bitCount[b] == K)
                        val |= (1 << b);
                andVals.push_back(val);
            }
        }
        for (unsigned int x : andVals)
            if (x == 0) 
                return -1;
        for (unsigned int x : andVals)
            ++F[(~x) & fullMask];
        for (int b = 0; b < B; ++b) 
            for (unsigned int mask = 0; mask < (1 << B); ++mask)
                if ((mask & (1 << b)) == 0)
                    F[mask] += F[mask | (1 << b)];
        int result = B + 1;
        for (unsigned int mask = 1; mask < (1 << B); ++mask)
            if (F[mask] == 0)
                result = min(result, popcount(mask));
        return result > B ? -1 : result;
    }
};
