class Solution {
public:
	template<typename Distance, typename NodeIndex>
	Distance dijkstra(vector<int> const& prices, vector<vector<pair<NodeIndex, Distance>>>& connectivity, int const source)
	{
		int const N = connectivity.size();
		Distance result = prices[source];
		vector<Distance> minDistance(N, result);
		minDistance[source] = 0;
		minDistance[source + N / 2] = 0;
		set<pair<Distance, NodeIndex>> activeVertices;
		activeVertices.insert({ 0LL, source + N / 2 });
		activeVertices.insert({ 0LL, source });
		while (!activeVertices.empty())
		{
			int const node = activeVertices.begin()->second;
			activeVertices.erase(activeVertices.begin());
			if (node >= N / 2)
			{
				if (prices[node - N / 2] + minDistance[node - N / 2] + minDistance[node] < result)
					result = prices[node - N / 2] + minDistance[node - N / 2] + minDistance[node];
			}
			for (auto edge : connectivity[node])
				if (minDistance[edge.first] > minDistance[node] + edge.second)
				{
					activeVertices.erase({ minDistance[edge.first], edge.first });
					minDistance[edge.first] = minDistance[node] + edge.second;
					if (minDistance[edge.first] < result)
						activeVertices.insert({ minDistance[edge.first], edge.first });
				}
		}
		return result;
	}
    vector<int> minCost(int N, vector<int>& prices, vector<vector<int>>& roads) {
        vector<int> result(N);
		vector<vector<pair<int, long long>>> connectivity(2 * N);
		for (vector<int> const& r : roads)
		{
			int const& V = r[0];
			int const& U = r[1];
			int const& COST = r[2];
			int const& TAX = r[3];
			connectivity[V].push_back({ U, 1LL * COST });
			connectivity[U].push_back({ V, 1LL * COST });
			connectivity[V + N].push_back({ U + N, 1LL * COST * TAX });
			connectivity[U + N].push_back({ V + N, 1LL * COST * TAX });
		}
		for (int V = 0; V < N; ++V)
			result[V] = dijkstra(prices, connectivity, V);
        return result;
    }
};
