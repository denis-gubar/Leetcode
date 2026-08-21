static int F[5'030];
static string SOURCE;
static string TARGET;
class Solution {
public:
    struct Trie
    {
        unordered_map<short, Trie*> children;
        int cost = 0;
        void add(string const& s, string const& t, int cost)
        {
            Trie* root = this;
            int const N = s.size();
            for (int i = 0; i < N; ++i)
            {
                short hash = (s[i] << 8) | t[i];
                if (root->children.find(hash) == root->children.end())
                    root->children[hash] = new Trie();
                root = root->children[hash];
                root->cost = cost;
            }
            
            if (root->children.find('*') == root->children.end())
            {
                root->children['*'] = new Trie();
                root->children['*']->cost = cost;
            }
            else if (root->children['*']->cost > cost)
                root->children['*']->cost = cost;
        }
        int find(int i)
        {
            int result = 1'000'000'000;
            if (this->children.find('*') != this->children.end())
                result = this->children['*']->cost + F[i];
            short hash = (SOURCE[i] << 8) | TARGET[i];
            if (this->children.find(hash) != this->children.end())
                result = min(result, this->children[hash]->find(i + 1));
            hash = ('*' << 8) | TARGET[i];
            if (this->children.find(hash) != this->children.end())
                result = min(result, this->children[hash]->find(i + 1));
            return result;
        }
    };
    int minCost(string source, string target, vector<vector<string>>& rules, vector<int>& costs) {
        int const N = source.size(), R = rules.size();
        SOURCE = source + string(25, '$');
        TARGET = target + string(25, '$');
        memset(F, 0, sizeof(F));
        int result = 1'000'000'000;
        auto update = [&result](int value)
            {
                if (result == -1 || result > value)
                    result = value;
            };
        for (int j = 0; j < R; ++j)
            costs[j] += count(rules[j][0].begin(), rules[j][0].end(), '*');
        Trie T;
        for (int i = 0; i < R; ++i)
            T.add(rules[i][0], rules[i][1], costs[i]);
        for (int i = N - 1; i >= 0; --i)
        {
            int current = 1'000'000'000;
            if (source[i] == target[i])
                current = F[i + 1];
            F[i] = min(current, T.find(i));
        }
        result = F[0];
        if (result >= 1'000'000'000)
            result = -1;
        return result;
    }
};
