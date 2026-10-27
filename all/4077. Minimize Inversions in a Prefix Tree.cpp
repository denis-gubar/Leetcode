class Solution {
public:
    struct TrieNode {
        TrieNode* children[10] = { nullptr };
        int index = -1;
    };
    struct Data {
        vector<short> sorted_pos;
        long long min_inv = 0;
    };
    Data calc(TrieNode* node, vector<short> const& pos) {
        if (!node)
            return { {}, 0 };
        vector<TrieNode*> active_children;
        //total inversions
        long long result = 0;
        vector<Data> child_results;
        for (int i = 0; i < 10; ++i) 
            if (node->children[i]) 
            {
                active_children.push_back(node->children[i]);
                child_results.push_back(calc(node->children[i], pos));
                result += child_results.back().min_inv;
            }
        int K = active_children.size();
        // cross_inv[i][j] = inversions if child i comes before child j
        vector<vector<long long>> cross_inv(K, vector<long long>(K, 0));
        for (int i = 0; i < K; ++i)
            for (int j = 0; j < K; ++j) 
            {
                if (i == j) continue;
                vector<short> const& LI = child_results[i].sorted_pos;
                vector<short> const& LJ = child_results[j].sorted_pos;
                //inversion count
                long long current = 0;
                int a = 0;
                for (int val_i : LI) 
                {
                    while (a < LJ.size() && LJ[a] < val_i)
                        ++a;
                    current += a;
                }
                cross_inv[i][j] = current;
            }
        vector<long long> F(1 << K, LLONG_MAX);
        F[0] = 0;
        for (int mask = 0; mask < (1 << K); ++mask) 
        {
            if (F[mask] == LLONG_MAX) continue;
            for (int next_child = 0; next_child < K; ++next_child)
                if ((mask & (1 << next_child)) == 0) 
                {
                    long long new_cost = F[mask];
                    for (int prev_child = 0; prev_child < K; ++prev_child)
                        if (mask & (1 << prev_child))
                            new_cost += cross_inv[prev_child][next_child];
                    F[mask | (1 << next_child)] = min(F[mask | (1 << next_child)], new_cost);
                }
        }
        if (K > 0)
            result += F[(1 << K) - 1];
        vector<short> merged;
        for (Data const& ch : child_results)
            if (merged.empty())
                merged = ch.sorted_pos;
            else
            {
                vector<short> temp;
                temp.reserve(merged.size() + ch.sorted_pos.size());
                merge(merged.begin(), merged.end(), ch.sorted_pos.begin(), ch.sorted_pos.end(), back_inserter(temp));
                merged = move(temp);
            }
        if (node->index != -1) 
        {
            int node_pos = pos[node->index];
            auto it = lower_bound(merged.begin(), merged.end(), node_pos);
            result += it - merged.begin();
            merged.insert(it, node_pos);
        }
        return { move(merged), result };
    }
    int minInversions(vector<string>& words, vector<int>& target) {
        int const N = words.size();
        vector<short> pos(N);
        for (int i = 0; i < N; ++i)
            pos[target[i]] = i;
        TrieNode Trie;
        for (int i = 0; i < N; ++i) 
        {
            TrieNode* node = &Trie;
            for (char c : words[i]) 
            {
                int idx = c - 'a';
                if (!node->children[idx])
                    node->children[idx] = new TrieNode();
                node = node->children[idx];
            }
            node->index = i;
        }
        return calc(&Trie, pos).min_inv;
    }
};
