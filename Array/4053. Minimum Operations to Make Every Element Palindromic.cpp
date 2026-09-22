class Solution {
public:
    long long createPalindrome(long long half, int length) 
    {
        long long result = half;
        if (length % 2 != 0)
            half /= 10;
        while (half > 0) 
        {
            result = result * 10 + (half % 10);
            half /= 10;
        }
        return result;
    }
    long long calc(int x)
    {
        if (x <= 9) return 0;
        vector<long long> A;
        A.reserve(100);
        int numDigits = 0;
        int a = x;
        while (a > 0)
            ++numDigits, a /= 10; 
        int halfLength = (numDigits + 1) / 2;
        long long baseHalf = x / pow(10, numDigits - halfLength);
        for (long long i = max(0LL, baseHalf - 2); i <= baseHalf + 2; ++i )
            A.push_back(createPalindrome(i, numDigits));
        long long firstDigit = baseHalf / pow(10, halfLength - 1);
        if (firstDigit > 1)
        {
            long long b = firstDigit * pow(10, halfLength - 1) - 1;
            A.push_back(createPalindrome(b, numDigits));
        }
        if (firstDigit < 9)
        {
            long long b = (firstDigit + 1) * pow(10, halfLength - 1);
            A.push_back(createPalindrome(b, numDigits));
        }
        if (numDigits > 1)
        {
            int prevHalfLength = numDigits / 2;
            long long maxPrevHalf = pow(10, prevHalfLength) - 1;            
            A.push_back(createPalindrome(maxPrevHalf, numDigits - 1));
            long long eightPrevHalf = maxPrevHalf - pow(10, prevHalfLength - 1);
            A.push_back(createPalindrome(eightPrevHalf, numDigits - 1));
        }
        int nextHalfLength = (numDigits + 2) / 2;
        long long minNextHalf = pow(10, nextHalfLength) - 1;
        A.push_back(createPalindrome(minNextHalf, numDigits + 1));
        A.push_back(createPalindrome(minNextHalf + 1, numDigits + 1));
        long long result = LLONG_MAX;
        int const xParity = x % 2;
        for (long long p : A)
            if (p > 0 && (p % 2 == xParity)) 
            {
                long long currentOps = abs(x - p) / 2;
                if (currentOps < result)
                    result = currentOps;
            }
        return result;
    }
    long long minOperations(vector<int>& nums) {
        long long result = 0;
        for (int x : nums)
            result += calc(x);
        return result;
    }
};
