class Solution {
public:
    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {
        int const N = nums.size();
        int const P = pre.size();
        auto encode = [&](vector<int> const& p) -> string
            {
                string result;
                for (int x : p)
                    result += char('0' + x);
                return result;
            };
        vector<int> target(N);
        iota(target.begin(), target.end(), 0);
        string targetStr = encode(target);
        string startStr = encode(nums);
        if (startStr == targetStr) 
            return 0;
        unordered_map<string, int> M;
        // Min-heap: (cost, encoded permutation)
        priority_queue<
            pair<int, string>,
            vector<pair<int, string>>,
            greater<pair<int, string>>
        > PQ;
        M[startStr] = 0;
        PQ.push({ 0, startStr });
        while (!PQ.empty()) 
        {
            auto [d, curStr] = PQ.top();
            PQ.pop();
            if (curStr == targetStr) 
                return d;
            if (M[curStr] < d) 
                continue;
            vector<int> cur(N);
            for (int i = 0; i < N; ++i) 
                cur[i] = curStr[i] - '0';
            for (int i = 0; i < P; ++i) 
            {
                int k = pre[i];
                vector<int> next = cur;
                reverse(next.begin(), next.begin() + k);
                string const nextStr = encode(next);
                int const nd = d + cost[i];
                if (!M.count(nextStr) || M[nextStr] > nd) 
                {
                    M[nextStr] = nd;
                    PQ.push({ nd, nextStr });
                }
            }
        }
        return -1;
    }
};
