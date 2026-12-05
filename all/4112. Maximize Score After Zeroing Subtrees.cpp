class Solution {
public:
    int maxScore(vector<int>& parent, vector<int>& op, vector<int>& score) {
        int const N = parent.size();
        vector<vector<int>> children(N);
        for (int V = 1; V < N; ++V)
            children[parent[V]].push_back(V);
        auto dfs = [&](this const auto& self, int V) -> int {
            if (children[V].empty())
                return score[V];
            int sum = 0;
            int min_child = INT_MAX;
            for (int U : children[V])
            {
                int child_val = self(U);
                sum += child_val;
                min_child = min(min_child, child_val);
            }
            if (op[V] == 1)
                return score[V] + sum - min_child;
                return score[V] + sum - min(0, min_child);
            };
        return dfs(0);
    }
};
