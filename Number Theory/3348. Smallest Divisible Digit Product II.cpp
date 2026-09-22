static constexpr int count_divisors(int8_t x, int8_t d) {
    int8_t result = 0;
    while (x > 0 && x % d == 0)
        ++result, x /= d;
    return result;
}
static constexpr auto generate_divisor_table() {
    array<array<int8_t, 8>, 10> result{};
    for (int8_t x = 1; x <= 9; ++x)
        for (int8_t d = 2; d <= 7; ++d)
            if (d != 4 && d != 6)
                result[x][d] = count_divisors(x, d);
    return result;
}
static constexpr auto D = generate_divisor_table();
class Solution {
public:
    struct Data
    {
        int m2, m3, m5, m7;
        Data(int m2, int m3, int m5, int m7) : m2(m2), m3(m3), m5(m5), m7(m7)
        {
        }
        Data(vector<int> const& M)
        {
            m2 = M[2], m3 = M[3], m5 = M[5], m7 = M[7];
        }
        Data remove(int8_t d)
        {
            return {
                max(0, m2 - D[d][2]),
                max(0, m3 - D[d][3]),
                max(0, m5 - D[d][5]),
                max(0, m7 - D[d][7])
            };
        }
        Data add(int8_t d)
        {
            return {
                max(0, m2 + D[d][2]),
                max(0, m3 + D[d][3]),
                max(0, m5 + D[d][5]),
                max(0, m7 + D[d][7])
            };
        }
        int minimum() const
        {
            return (m2 + 2) / 3 + (m3 + 1) / 2 + m5 + m7 - (m2 % 3 == 1 && m3 % 2 == 1);
        }
    };
    string smallestNumber(string num, long long t) {
        string result;
        vector<int> M(8);
        for (int d = 2; d < 8; ++d)
            while (t % d == 0)
                ++M[d], t /= d;
        if (t > 1)
            return "-1";
        int const N = num.size();
        Data X(M);
        int MN = X.minimum();
        result.reserve(max(N, MN) + 1);
        if (MN > N)
        {
            int8_t d = 2;
            while (true)
            {
                if (X.minimum() == 0)
                    break;
                Data const Y = X.remove(d);
                if (result.size() + 1 + Y.minimum() > MN)
                {
                    ++d;
                    continue;
                }
                result += '0' + d;
                X = Y;
            }
            return result;
        }
        int targetN = N;
        bool isB = true;
        if (MN == N)
        {
            int8_t d = 9;
            while (true)
            {
                if (X.minimum() == 0)
                    break;
                Data const Y = X.remove(d);
                if (result.size() + 1 + Y.minimum() > MN)
                {
                    --d;
                    continue;
                }
                result += '0' + d;
                X = Y;
            }
            if (result < num)
                ++targetN, result.clear(), result += '1', isB = false;
            else
                result.clear();
            X = Data{ M };
        }
        auto dfs = [&](this const auto& self, int i, Data X, bool isB) -> bool
            {
                if (result.size() == targetN)
                    return X.minimum () == 0;
                for (int8_t d = max(1, isB ? (num[i] - '0') : 1); d < 10; isB = isB ? ((num[i] - '0') == d) : false, ++d)
                {
                    Data const NX = X.remove(d);
                    if (result.size() + 1 + NX.minimum() > targetN)
                        continue;
                    result += '0' + d;
                    if (self(i + 1, NX, isB && (num[i] - '0') == d))
                        return true;
                    result.pop_back();
                }
                return false;
            };
        if (dfs(0, X, isB))
            return result;
        result.clear(), result += '1', ++targetN;
        dfs(0, X, false);
        return result;
    }
};
