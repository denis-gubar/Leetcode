static long long const MOD = 1'000'000'007;
class Solution {
public:
    struct LazySegmentTree {
        int N;
        vector<long long> sv, sq, lz;   // sum of values, sum of squares, lazy add

        LazySegmentTree(int n) : N(n), sv(4 * n), sq(4 * n), lz(4 * n) {}

        // add `val` to every element of a node covering `cnt` positions
        void apply(int node, long long val, int cnt) {
            sq[node] = (sq[node] + 2 * val % MOD * sv[node] % MOD
                + val * val % MOD * cnt % MOD) % MOD;
            sv[node] = (sv[node] + val * cnt) % MOD;
            lz[node] = (lz[node] + val) % MOD;
        }
        void push(int node, int left, int right) {
            if (!lz[node]) return;
            int mid = (left + right) / 2;
            apply(2 * node, lz[node], mid - left + 1);
            apply(2 * node + 1, lz[node], right - mid);
            lz[node] = 0;
        }
        void range_add(int node, int left, int right, int L, int R, long long val) {
            if (L > right || R < left) return;
            if (L <= left && right <= R) { apply(node, val, right - left + 1); return; }
            push(node, left, right);
            int mid = (left + right) / 2;
            range_add(2 * node, left, mid, L, R, val);
            range_add(2 * node + 1, mid + 1, right, L, R, val);
            sv[node] = (sv[2 * node] + sv[2 * node + 1]) % MOD;
            sq[node] = (sq[2 * node] + sq[2 * node + 1]) % MOD;
        }
        long long query(int node, int l, int r, int ql, int qr) {
            if (ql > r || qr < l) return 0;
            if (ql <= l && r <= qr) return sq[node];
            push(node, l, r);
            int mid = (l + r) / 2;
            return (query(2 * node, l, mid, ql, qr)
                  + query(2 * node + 1, mid + 1, r, ql, qr)) % MOD;
        }
        //[L, R]
        void add(int L, int R, long long v) { if (L > R) return; range_add(1, 0, N - 1, L, R, v); }
        long long query(int L, int R) { if (L > R) return 0; return query(1, 0, N - 1, L, R); }
    };
    int sumCounts(vector<int>& nums) {
        int const N = nums.size();
        LazySegmentTree ST(N);
        vector<int> last(100'001, -1);
        long long result = 0;
        for (int j = 0; j < N; ++j) {
            int const v = nums[j], p = last[v];
            int const l = p + 1;
            ST.add(l, j - 1, 1);   // +1 to D[i] for i in [l, j-1]
            ST.add(j, j, 1);       // D[j] = 1
            last[v] = j;
            result = (result + ST.query(0, j)) % MOD;
        }
        return (int)result;
    }
};
