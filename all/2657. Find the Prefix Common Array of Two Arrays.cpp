class Solution {
public:
    vector<int> findThePrefixCommonArray(vector<int>& A, vector<int>& B) {
        int N = A.size();
        vector<int> result(N);
        unsigned long long maskA = 0, maskB = 0;
        for (int i = 0; i < N; ++i)
        {
            maskA |= 1LL << A[i];
            maskB |= 1LL << B[i];
            result[i] = popcount(maskA & maskB);
        }
        return result;
    }
};
