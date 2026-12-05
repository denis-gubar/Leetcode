class Solution {
public:
    vector<long long> earliestActivationTimes(int N, vector<vector<int>>& edges, vector<int>& requiredSignals) {
        vector<vector<pair<int, int>>> connectivity(N);
        for (auto& e : edges)
        {
            int const& V = e[0];
            int const& U = e[1];
            int const& DELAY = e[2];
            connectivity[V].push_back({ U, DELAY });
        }
        vector<priority_queue<long long>> heaps(N);
        // Min-heap: (activation time, node)
        using HEAP = pair<long long, int>;
        priority_queue<HEAP, vector<HEAP>, greater<HEAP>> PQ;
        PQ.push({ 0, 0 });
        vector<long long> result(N, -1);
        vector<bool> activated(N);
        while (!PQ.empty()) 
        {
            auto const [time, V] = PQ.top(); PQ.pop();
            if (activated[V]) 
                continue;
            activated[V] = true;
            result[V] = time;
            for (auto [U, delay] : connectivity[V]) 
            {
                long long arrival = time + 1LL * delay;
                int k = requiredSignals[U];
                if (heaps[U].size() < k)
                    heaps[U].push(arrival);
                else if (arrival < heaps[U].top()) 
                    heaps[U].pop(), heaps[U].push(arrival);
                if (heaps[U].size() == k)
                    PQ.push({ heaps[U].top(), U });
            }
        }
        return result;
    }
};
