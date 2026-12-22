class Solution {
public:
    struct UnionFind
    {
        vector<int> id, groupSize;
        UnionFind(int N) : id(vector<int>(N)), groupSize(vector<int>(N, 1))
        {
            iota(id.begin(), id.end(), 0);
        }
        int root(int x)
        {
            while (x != id[x])
                x = id[x] = id[id[x]];
            return x;
        }
        bool find(int p, int q)
        {
            return root(p) == root(q);
        }
        void unite(int p, int q)
        {
            p = root(p), q = root(q);
            if (groupSize[p] < groupSize[q])
                id[p] = q, groupSize[q] += groupSize[p];
            else
                id[q] = p, groupSize[p] += groupSize[q];
        }
        void checkedUnite(int p, int q)
        {
            if (!find(p, q))
                unite(p, q);
        }
    };
    int minOperations(vector<int>& nums) {
        int const N = nums.size();
        unordered_map<int, int> M;
        int UN = 0;
        for (int x : nums)
            if (M.find(x) == M.end())
                M[x] = UN, ++UN;
        UnionFind UF(UN);
        for (int i = 0; i < N / 2; ++i) 
        {
            int j = N - 1 - i;
            if (nums[i] != nums[j])
                UF.checkedUnite(M[nums[i]], M[nums[j]]);
        }
        int result = 0;
        for (int i = 0; i < UN; ++i)
            if (UF.root(i) == i && UF.groupSize[i] > 1)
                result += UF.groupSize[i] - 1;
        return result;
    }
};
