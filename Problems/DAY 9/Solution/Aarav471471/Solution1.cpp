/*
Description about Bellman Ford algorithm:
Bellman-Ford finds shortest paths from a single source vertex to all other vertices by relaxing every edge repeatedly for up to V - 1 (or k + 1 stop-bounded) iterations. It works with negative edge weights and can detect negative cycles when distances continue to improve after V - 1 rounds.

Approach:
1. Build an adjacency list graph where each entry stores {ticket price, destination}.
2. Initialize a distance array dist of size n with INF and set dist[src] = 0.
3. Run a level-by-level BFS using a queue for at most k + 1 levels (stop <= k) so each path uses at most k intermediate stops.
4. For each node popped in the current level, relax its outgoing edges when curr + wt < dist[neigh] and push the updated {distance, neighbor} into the queue.
5. Return -1 if dist[dst] remains INF, otherwise return dist[dst].

Time & Space Complexity:
- Time Complexity: O(E * k) in the worst case, where E is the number of flights and k is the maximum allowed stops.
- Space Complexity: O(V + E) for the adjacency list, distance array, and BFS queue (V = n).
*/

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int,int>>>graph(n);
        for(int i=0;i<flights.size();i++){
            graph[flights[i][0]].push_back({flights[i][2],flights[i][1]});
        }
        long long INF=1e9;
        vector<int>dist(n,INF);
        dist[src]=0;
        queue<pair<int,int>>q;
        q.push({0,src});

        int stop=0;
        while(!q.empty() && stop<=k){

            int s=q.size();
            while(s--){

                auto f=q.front();
                int curr=f.first;
                int node=f.second;
                q.pop();
                for(auto c:graph[node]){
                    int wt=c.first;
                    int neigh=c.second;

                    if(curr+wt<dist[neigh]){
                        dist[neigh]=curr+wt;
                        q.push({dist[neigh],neigh});
                    }
                }
            }
            stop++;
        }
        if(dist[dst]==INF){return -1;}
        return dist[dst];
    }
};