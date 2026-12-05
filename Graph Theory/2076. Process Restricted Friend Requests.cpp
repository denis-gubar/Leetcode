class Solution {
public:
	struct UnionFind
	{
		vector<int> id;
		vector<int> sz;
		vector<unordered_set<int>> blocked; // blocked[r] = roots that group r cannot merge with

		UnionFind(int N, vector<vector<int>>& restrictions)
			: id(vector<int>(N)), sz(vector<int>(N, 1)), blocked(vector<unordered_set<int>>(N))
		{
			for (int i = 0; i < N; ++i)
				id[i] = i;
			for (auto const& r : restrictions)
			{
				blocked[r[0]].insert(r[1]);
				blocked[r[1]].insert(r[0]);
			}
		}

		int root(int i)
		{
			while (i != id[i])
			{
				id[i] = id[id[i]];
				i = id[i];
			}
			return i;
		}

		bool canUnite(int p, int q)
		{
			int rp = root(p), rq = root(q);
			if (rp == rq) return true;
			return blocked[rp].find(rq) == blocked[rp].end();
		}

		void unite(int p, int q)
		{
			int i = root(p), j = root(q);
			if (i == j) return;
			if (sz[i] < sz[j]) swap(i, j);

			// Merge blocked sets into i
			blocked[i].insert(blocked[j].begin(), blocked[j].end());
			blocked[i].erase(j);
			blocked[i].erase(i);
			blocked[j].clear();

			// Redirect all other groups' references from j to i
			for (int k = 0; k < (int)id.size(); ++k)
			{
				if (k == i || k == j) continue;
				if (blocked[k].find(j) != blocked[k].end())
				{
					blocked[k].erase(j);
					blocked[k].insert(i);
				}
			}

			id[j] = i;
			sz[i] += sz[j];
		}
	};

	vector<bool> friendRequests(int N, vector<vector<int>>& restrictions, vector<vector<int>>& requests)
	{
		UnionFind uf(N, restrictions);
		vector<bool> result;
		for (vector<int> const& req : requests)
		{
			int const& x = req[0];
			int const& y = req[1];
			bool current = uf.canUnite(x, y);
			if (current)
				uf.unite(x, y);
			result.push_back(current);
		}
		return result;
	}
};