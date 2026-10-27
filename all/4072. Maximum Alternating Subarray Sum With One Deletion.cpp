class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        long long const INF = -(1LL << 50);
        long long even0 = INF;
        long long odd0 = INF;
        long long even1 = INF;
        long long odd1 = INF;
        long long even = INF;
        long long odd = INF;
        long long result = INF;
        for (long long x : nums)
        {
            long long newEven0 = max(x, odd0 + x);
            long long newOdd0 = even0 - x;
            long long newEven1 = max(odd1 + x, odd + x);
            long long newOdd1 = max(even1 - x, even - x);
            result = max({ result, newEven0, newOdd0, newEven1, newOdd1 });
            even = even0;
            odd = odd0;
            even0 = newEven0;
            odd0 = newOdd0;
            even1 = newEven1;
            odd1 = newOdd1;
        }
        return result;
    }
};
