class Solution {
public:
	template<typename Distance, typename NodeIndex>
	Distance dijkstra(vector<vector<pair<NodeIndex, Distance>>>& connectivity, int const source, int const target)
	{
		Distance const MAX = numeric_limits<Distance>::max();
		int const N = connectivity.size();
		vector<Distance> minDistance(N + 1, MAX);
		minDistance[source] = 0;
		set<pair<Distance, NodeIndex>> activeVertices;
		activeVertices.insert({ 0, source });
		while (!activeVertices.empty())
		{
			int node = activeVertices.begin()->second;
			activeVertices.erase(activeVertices.begin());
			for (auto edge : connectivity[node])
				if (minDistance[edge.first] > minDistance[node] + edge.second)
				{
					activeVertices.erase({ minDistance[edge.first], edge.first });
					minDistance[edge.first] = minDistance[node] + edge.second;
					activeVertices.insert({ minDistance[edge.first], edge.first });
				}
		}
		return minDistance[target];
	}
    int minimumThreshold(int N, vector<vector<int>>& edges, int source, int target, int K) {
        auto calc = [&](int m) -> bool
            {
				vector<vector<pair<int, int>>> connectivity(N);
				for (vector<int> const& e : edges)
				{
					int const& V = e[0];
					int const& U = e[1];
					int const& W = e[2];
					connectivity[V].emplace_back(U, W > m);
					connectivity[U].emplace_back(V, W > m);
				}
				return dijkstra(connectivity, source, target) <= K;
            };
		if (!calc(1 << 30))
			return -1;
        if (calc(0))
            return 0;
		int a = 0, b = 1 << 30;
		while (a + 1 < b)
		{
			int m = (a + b) / 2;
			if (calc(m))
				b = m;
			else
				a = m;
		}
        return b;
    }
};
