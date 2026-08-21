class Solution {
public:
    int nearestDrone(vector<vector<int>>& drones, vector<int>& target) {
        int result = -1;
        int best = 1 << 20;
        int const N = drones.size();        
        for (int i = 0; i < N; ++i)
        {
            if (abs(drones[i][0] - target[0]) + abs(drones[i][1] - target[1]) <= drones[i][2])
            {
                if (best > abs(drones[i][0] - target[0]) + abs(drones[i][1] - target[1]))
                    best = abs(drones[i][0] - target[0]) + abs(drones[i][1] - target[1]), result = i;
            }
        }
        return result;
    }
};
