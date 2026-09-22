class Solution {
public:
    bool uniformArray(vector<int>& nums1) {
        int const N = nums1.size();
        int minEven = 1'000'000'002;
        int minOdd  = 1'000'000'001;
        for (int i = 0; i < N; ++i)
            if (nums1[i] % 2 == 1)
                minOdd = min(minOdd, nums1[i]);
            else
                minEven = min(minEven, nums1[i]);
        if (max(minEven, minOdd) >= 1'000'000'001)
            return true;
        return minEven >= minOdd;
    }
};
