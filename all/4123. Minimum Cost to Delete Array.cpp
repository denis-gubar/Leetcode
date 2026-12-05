class Solution {
public:
    long long minCost(vector<int>& nums) {
        long long const INF = 1LL << 50;
        long long depth0 = 0;          // Outside any interval (all closed)
        long long depth1_even = INF;   // Inside an outer interval, even number of inner endpoints chosen
        long long depth1_odd = INF;    // Inside an outer interval, odd number of inner endpoints chosen
        for (long long x : nums) 
        {
            long long next_depth0 = (depth1_even == INF) ? INF : depth1_even + x;
            long long next_depth1_even = INF;
            if (depth0 != INF) 
                next_depth1_even = min(next_depth1_even, depth0 + x);
            if (depth1_even != INF) 
                next_depth1_even = min(next_depth1_even, depth1_even);
            if (depth1_odd != INF) 
                next_depth1_even = min(next_depth1_even, depth1_odd + x);
            long long next_depth1_odd = INF;
            if (depth1_odd != INF) 
                next_depth1_odd = min(next_depth1_odd, depth1_odd);
            if (depth1_even != INF) 
                next_depth1_odd = min(next_depth1_odd, depth1_even + x);
            depth0 = next_depth0;
            depth1_even = next_depth1_even;
            depth1_odd = next_depth1_odd;
        }
        return depth0;
    }
};
