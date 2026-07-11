class Solution {
public:
	using Distance = int;
	using NodeIndex = int;
	Distance dijkstra(vector<vector<pair<NodeIndex, Distance>>>& connectivity, int const source, int K, string labels)
	{
		Distance const MAX = numeric_limits<Distance>::max();
		int const N = connectivity.size();
		vector<vector<Distance>> minDistance(K + 1, vector<Distance>(N, MAX));
		minDistance[1][source] = 0;
		set<pair<Distance, NodeIndex>> activeVertices;
		activeVertices.insert({ 0, N + source });
		while (!activeVertices.empty())
		{
			int const node = activeVertices.begin()->second;
			activeVertices.erase(activeVertices.begin());
			int const V = node % N;
			int const k = node / N;
			for (auto edge : connectivity[V])
			{
				int const& U = edge.first;
				int const& W = edge.second;
				int nk = k + 1;
				if (labels[V] != labels[U])
					nk = 1;
				if (nk > K)
					continue;
				int const nNode = nk * N + U;
				if (minDistance[nk][U] > minDistance[k][V] + W)
				{
					activeVertices.erase({ minDistance[nk][U], nNode });
					minDistance[nk][U] = minDistance[k][V] + W;
					activeVertices.insert({ minDistance[nk][U], nNode });
				}
			}
		}
		Distance result = MAX;
		for (int i = 1; i <= K; ++i)
			result = min(result, minDistance[i][N - 1]);
		if (result == MAX)
			result = -1;
		return result;
	}
    int shortestPath(int N, vector<vector<int>>& edges, string labels, int K) {
        int result = 0;
		vector<vector<pair<int, int>>> connectivity(N);
		for (vector<int> const& edge : edges)
			connectivity[edge[0]].push_back({ edge[1], edge[2] });
        return dijkstra(connectivity, 0, K, labels);
    }
};
