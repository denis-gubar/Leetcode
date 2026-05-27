static bool isInit = false;
static vector<bool> isPrime(50'001, 1);
static void init()
{
    if (!isInit)
    {
        isInit = true;
        isPrime[1] = isPrime[0] = 0;
        for (int i = 2; i * i < 50'001; ++i)
            if (isPrime[i])
                for (int k = i * i; k < 50'001; k += i)
                    isPrime[k] = 0;
    }
}
class Solution {
public:
    int primeSubarray(vector<int>& nums, int K) {
        init();
        int const N = nums.size();
        int result = 0;
        for (int& x : nums)
            x *= isPrime[x];
        multiset<int> S1, S2;
        for (int left = 0, right1 = 0, right2 = 0; left < N; ++left)
        {
            while (right1 < N && S1.size() < 2)
            {
                if (nums[right1] > 0)
                    S1.insert(nums[right1]);
                ++right1;
            }
            while (right2 < N && S2.size() < 2)
            {
                if (nums[right2] > 0)
                    S2.insert(nums[right2]);
                ++right2;
            }
            while(right2 < N && (nums[right2] == 0 || max(*prev(S2.end()), nums[right2]) - min(*S2.begin(), nums[right2]) <= K))
            {
                if (nums[right2] > 0)
                    S2.insert(nums[right2]);
                ++right2;
            }
            if (S2.size() > 1 && *prev(S2.end()) - *S2.begin() <= K)
                result += right2 - right1 + 1;
            if (nums[left] > 0)
            {
                S1.erase(S1.find(nums[left]));
                S2.erase(S2.find(nums[left]));
            }
        }
        return result;
    }
};
