class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<int> dist(n, 1e9);
        dist[src] = 0;
        for(int i = 0;i<k+1;i++){
            vector<int> temp = dist;
            for(auto f : flights){
                int u = f[0];
                int v = f[1];
                int cost = f[2];
                if(dist[u] != 1e9){
                    temp[v] = min(temp[v],dist[u]+cost);
                }
            }
            dist = temp;
        }
        if(dist[dst] == 1e9)
            return -1;

        return dist[dst];
    }
};