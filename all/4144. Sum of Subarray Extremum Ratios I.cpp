static int const MAX_N = 50'000;
static int L_MAX[MAX_N], L_MIN[MAX_N], R_MAX[MAX_N], R_MIN[MAX_N];
static double pref_r_ratio[MAX_N + 1], pref_r_max[MAX_N + 1], pref_r_inv_min[MAX_N + 1];
class Solution
{
public:
    double extremumRatioSum(vector<int>& nums)
    {
        return solve(0, nums.size() - 1, nums);
    }
    double solve(int L, int R, vector<int> const& nums)
    {
        if (L == R) 
            return 1.0;
        int const mid = L + (R - L) / 2;
        double result = solve(L, mid, nums) + solve(mid + 1, R, nums);
        int const left_length = mid - L + 1, right_length = R - mid;
        L_MAX[0] = L_MIN[0] = nums[mid];
        for (int i = 1; i < left_length; ++i)
            L_MAX[i] = max(L_MAX[i - 1], nums[mid - i]), L_MIN[i] = min(L_MIN[i - 1], nums[mid - i]);
        R_MAX[0] = R_MIN[0] = nums[mid + 1];
        for (int j = 1; j < right_length; ++j)
            R_MAX[j] = max(R_MAX[j - 1], nums[mid + 1 + j]), R_MIN[j] = min(R_MIN[j - 1], nums[mid + 1 + j]);
        pref_r_ratio[0] = pref_r_max[0] = pref_r_inv_min[0] = 0.0;
        for (int j = 0; j < right_length; ++j)
        {
            int const& rm = R_MAX[j], rn = R_MIN[j];
            pref_r_ratio[j + 1] = pref_r_ratio[j] + 1.0 * rm / rn, pref_r_max[j + 1] = pref_r_max[j] + rm, pref_r_inv_min[j + 1] = pref_r_inv_min[j] + 1.0 / rn;
        }
        int p_max = 0, p_min = 0;
        for (int i = 0; i < left_length; ++i)
        {
            while (p_max < right_length && R_MAX[p_max] <= L_MAX[i])
                ++p_max;
            while (p_min < right_length && R_MIN[p_min] >= L_MIN[i])
                ++p_min;
            int const c1_end = min(p_max, p_min), c2_start = max(p_max, p_min);
            if (c1_end > 0)
                result += 1.0 * c1_end * (1.0 * L_MAX[i] / L_MIN[i]);
            if (c2_start < right_length)
                result += pref_r_ratio[right_length] - pref_r_ratio[c2_start];
            if (p_min < p_max)
                result += 1.0 * L_MAX[i] * (pref_r_inv_min[p_max] - pref_r_inv_min[p_min]);
            if (p_max < p_min)
                result += 1.0 * (pref_r_max[p_min] - pref_r_max[p_max]) / L_MIN[i];
        }
        return result;
    }
};
