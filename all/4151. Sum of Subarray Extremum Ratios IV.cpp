static int const MAX_N = 100'000;
static int L_MAX[MAX_N], L_MIN[MAX_N], R_MAX[MAX_N], R_MIN[MAX_N];
static long long PREF_R_RATIO[MAX_N + 1];
class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        return solve(0, nums.size() - 1, nums);
    }
    long long solve(int L, int R, vector<int> const& nums) {
        if (L == R) return 1;
        int const mid = L + (R - L) / 2;
        long long result = solve(L, mid, nums) + solve(mid + 1, R, nums);
        int const left_length = mid - L + 1, right_length = R - mid;
        L_MAX[0] = L_MIN[0] = nums[mid];
        for (int i = 1; i < left_length; ++i)
            L_MAX[i] = max(L_MAX[i - 1], nums[mid - i]), L_MIN[i] = min(L_MIN[i - 1], nums[mid - i]);
        R_MAX[0] = R_MIN[0] = nums[mid + 1];
        for (int j = 1; j < right_length; ++j)
            R_MAX[j] = max(R_MAX[j - 1], nums[mid + 1 + j]), R_MIN[j] = min(R_MIN[j - 1], nums[mid + 1 + j]);
        PREF_R_RATIO[0] = 0;
        for (int b = 0; b < right_length; ++b)
            PREF_R_RATIO[b + 1] = PREF_R_RATIO[b] + R_MAX[b] / R_MIN[b];
        int p_max = 0, p_min = 0;
        // cache for the two mixed sums (keyed by C, lo, hi)
        int cDec = -1, decLo = -1, decHi = -1;
        long long decVal = 0;
        int cC = -1, cLo = -1, cHi = -1;
        long long cVal = 0;
        for (int i = 0; i < left_length; ++i)
        {
            while (p_max < right_length && R_MAX[p_max] <= L_MAX[i])
                ++p_max;
            while (p_min < right_length && R_MIN[p_min] >= L_MIN[i])
                ++p_min;
            int const c1_end = min(p_max, p_min), c2_start = max(p_max, p_min);
            if (c1_end > 0)
                result += 1LL * c1_end * (L_MAX[i] / L_MIN[i]);
            if (c2_start < right_length)
                result += PREF_R_RATIO[right_length] - PREF_R_RATIO[c2_start];
            if (p_min < p_max)
            {
                if (L_MAX[i] == cDec && p_min == decLo && p_max == decHi) 
                    result += decVal;
                else
                {
                    decVal = sumDivByDec(L_MAX[i], R_MIN, p_min, p_max);
                    result += decVal;
                }
            }
            if (p_max < p_min)
            {
                if (L_MIN[i] == cC && p_max == cLo && p_min == cHi) 
                    result += cVal;
                else
                {
                    cVal = sumDivByC(L_MIN[i], R_MAX, p_max, p_min);
                    cC = L_MIN[i]; cLo = p_max; cHi = p_min; 
                    result += cVal;
                }
            }
        }
        return result;
    }
    // non-increasing A; sum floor(C / A[b]) for b in [lo, hi)
    long long sumDivByDec(int C, int* A, int lo, int hi) {
        long long result = 0;
        if (hi - lo <= 64) 
        {
            for (int b = lo; b < hi; ++b) 
                result += C / A[b];
            return result;
        }
        int b = lo;
        while (b < hi)
        {
            int q = C / A[b];
            int xLo = C / (q + 1) + 1;          // smallest x with floor(C/x) == q
            int b2 = b, r = hi;                 // first idx in [b,hi) with A[idx] < xLo
            while (b2 < r)
            {
                int m = (b2 + r) / 2;
                if (A[m] < xLo) r = m; else b2 = m + 1;
            }
            result += 1LL * q * (b2 - b);
            b = b2;
        }
        return result;
    }
    // non-decreasing A; sum floor(A[b] / C) for b in [lo, hi)
    long long sumDivByC(int C, int* A, int lo, int hi) {
        long long result = 0;
        if (hi - lo <= 64) 
        {
            for (int b = lo; b < hi; ++b) 
                result += A[b] / C;
            return result;
        }
        int b = lo;
        while (b < hi)
        {
            int q = A[b] / C;
            int xHi = (q + 1) * C - 1;          // largest x with floor(x/C) == q
            int b2 = b, r = hi;                 // first idx in [b,hi) with A[idx] > xHi
            while (b2 < r)
            {
                int m = (b2 + r) / 2;
                if (A[m] > xHi) r = m; else b2 = m + 1;
            }
            result += 1LL * q * (b2 - b);
            b = b2;
        }
        return result;
    }
};
