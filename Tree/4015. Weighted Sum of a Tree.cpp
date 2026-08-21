class Solution {
public:
    long long weightedSum(vector<int>& parent, vector<int>& nums) {
        int const N = parent.size();
        vector<vector<int>> children(N);
        for (int V = 1; V < N; ++V)
            children[parent[V]].push_back(V);
        auto calcHeight = [&](this const auto& self, int V, int depth) -> int
            {
                int result = depth;
                for (int U : children[V])
                    result = max(result, self(U, depth + 1));
                return result;
            };
        int H = calcHeight(0, 1);
        auto dfs = [&](this const auto& self, int V, int depth) -> long long
            {
                long long result = 1LL * nums[V] * (H - depth + 1);
                for (int U : children[V])
                    result += self(U, depth + 1);
                return result;
            };
        return dfs(0, 1);
    }
};
