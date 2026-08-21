class Solution {
public:
    int maximumWidth(vector<int>& planks) {
        int result = 0;
        unordered_map<int, int> M, A;
        for (int x : planks)
            ++M[x], ++A[x];
        set<int> S;
        for (auto [key, value] : M)
            S.insert(key);
        int const N = S.size();
        vector<int> W;
        W.reserve(N);
        for (auto x : S)
            W.push_back(x);
        for (int i = 0; i < N; ++i)
        {
            A[W[i] * 2] += M[W[i]] / 2;
            for (int j = i + 1; j < N; ++j)
                A[W[i] + W[j]] += min(M[W[i]], M[W[j]]);
        }
        for (auto [key, value] : A)
            result = max(result, value);
        return result;
    }
};
