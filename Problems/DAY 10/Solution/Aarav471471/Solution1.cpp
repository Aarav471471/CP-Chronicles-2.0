/*
Approach:
1. Initialize a k x k distance matrix `dist` with 1e9 and populate undirected edge weights from `edges`.
2. Run Floyd-Warshall across every intermediate vertex `l` from 0 to k - 1 to compute all-pairs shortest path distances `dist[i][j]`.
3. For each city `i`, count how many other cities `j != i` have `dist[i][j] <= distanceThreshold` and store in `city[i]`.
4. Scan `i` from 0 to k - 1 using `city[i] <= mini` so ties pick the city with the greatest index.

Time & Space Complexity:
- Time Complexity: O(k^3 + m^2) as written (O(k^3) for Floyd-Warshall all-pairs shortest paths and O(m^2) for the nested edge-loading loops, where k is the number of cities and m = edges.size()).
- Space Complexity: O(k^2) for the `dist` matrix and O(k) for the `city` count array.
*/

class Solution {
public:
    int findTheCity(int k, vector<vector<int>>& edges, int distanceThreshold) {
        int m=edges.size();
        int n=edges[0].size();
        vector<int>city(k);
        vector<vector<int>>dist(k,vector<int>(k,1e9));
        for(int i=0;i<k;i++){
            for(int j=0;j<k;j++){
                if(i==j){dist[i][j]=0;}
                dist[i][j]=1e9;
            }
        }
        for(int i=0;i<m;i++){
           for(auto it:edges){
                int x=it[0];
                int y=it[1];
                int wt=it[2];
                dist[x][y]=wt;
                dist[y][x]=wt;
           }
        }
          for(int l=0;l<k;l++){
            for(int i=0;i<k;i++){
                for(int j=0;j<k;j++){
                    if(dist[i][l]!=1e9 && dist[l][j]!=1e9){
                        dist[i][j]=min(dist[i][j],dist[i][l]+dist[l][j]);
                       
                    }
                }
            }
        }
        for(int i=0;i<k;i++){
            for(int j=0;j<k;j++){
                if(dist[i][j]<=distanceThreshold && i!=j){
                    city[i]++;
                }
            }
        }
        long long mini=1e9;
        int idx=0;
        for(int i=0;i<k;i++){
            if(city[i]<=mini){
                idx=i;
                mini=city[i];
            }
        } 
        return idx;       
    }
};