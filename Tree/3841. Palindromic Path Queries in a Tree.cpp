static unsigned int const MAX_N = 50'000;
static unsigned int const LOG = bit_width(MAX_N);
static int tin[MAX_N + 1], tout[MAX_N + 1], depth[MAX_N + 1];
static int F[MAX_N + 1][LOG];
class Solution {
public:
    template<typename T>
    struct FenwickTree
    {
        FenwickTree(size_t N) : N(N)
        {
            tree.assign(N, {});
        }
        FenwickTree(vector<T> const& A) : FenwickTree(A.size())
        {
            for (size_t position = 0; position < N; ++position)
                add(position, A[position]);
        }
        void add(size_t position, T value)
        {
            for (size_t x = position; x < N; x |= x + 1)
                tree[x] ^= value;
        }
        T sum(size_t position)
        {
            T result{};
            for (size_t x = position; x > 0; x &= x - 1)
                result ^= tree[x - 1];
            return result;
        }
        T sum(size_t left, size_t right)
        {
            return sum(right) ^ sum(left);
        }
        size_t N;
        vector<T> tree;
    };
    vector<bool> palindromePath(int N, vector<vector<int>>& edges, string s, vector<string>& queries) {
        vector<unsigned int> mask(N);
        for (int i = 0; i < N; ++i)
            mask[i] = 1u << (s[i] - 'a');
        FenwickTree<unsigned int> FT(2 * N);
        vector<vector<int>> connectivity(N);
        for (int i = 0; i < N - 1; ++i)
        {
            int const& V = edges[i][0];
            int const& U = edges[i][1];
            connectivity[V].push_back(U);
            connectivity[U].push_back(V);
        }
        int timer = 0;
        auto dfsEuler = [&](this const auto& self, int V, int P) -> void
            {
                tin[V] = ++timer;
                FT.add(tin[V], mask[V]);
                for (int U : connectivity[V])
                    if (U != P)
                    {
                        depth[U] = depth[V] + 1;
                        F[U][0] = V;
                        self(U, V);
                    }
                tout[V] = ++timer;
                FT.add(tout[V], mask[V]);
            };
        dfsEuler(0, -1);
        for (int k = 1; k < LOG; ++k)
            for (int V = 0; V < N; ++V)
                F[V][k] = F[F[V][k - 1]][k - 1];
        auto getLCA = [&](int V, int U)
            {
                if (depth[V] < depth[U]) swap(V, U);
                for (int k = LOG - 1; k >= 0; --k)
                    if (depth[V] - (1 << k) >= depth[U])
                        V = F[V][k];
                if (V == U) return V;
                for (int k = LOG - 1; k >= 0; --k)
                    if (F[V][k] != F[U][k])
                    {
                        V = F[V][k];
                        U = F[U][k];
                    }
                return F[V][0];
            };
        auto pathXor = [&](int V, int U)
            {
                int const W = getLCA(V, U);
                return FT.sum(tin[V] + 1) ^ FT.sum(tin[U] + 1) ^ mask[W];
            };
        vector<bool> result;
        result.reserve(queries.size());
        for (string const& query : queries)
        {
            istringstream stream(query);
            string type;
            stream >> type;
            if (type == "update")
            {
                int V;
                char c;
                stream >> V >> c;
                unsigned int const newMask = 1u << (c - 'a');
                unsigned int const delta = mask[V] ^ newMask;
                mask[V] = newMask;
                FT.add(tin[V], delta);
                FT.add(tout[V], delta);
            }
            else
            {
                int V, U;
                stream >> V >> U;
                result.push_back(popcount(pathXor(V, U)) < 2);
            }
        }
        return result;
    }
};
