/*
Time Complexity: O(k * E)
Space Complexity: O(n)

Explanation
We want the cheapest price from src to dst using at most k intermediate stops, which means at most k + 1 flights (edges). Standard Bellman-Ford relaxes every edge
in each round, where round i finds the minimum cost to reach every city using at most i edges. To prevent a single round from chaining multiple flights together
and violating the stop limit, we read old costs from dist[] and write updates into a temporary copy temp[]. After running exactly k + 1 rounds, dist[dst] holds
the cheapest valid path cost within k stops, or -1 if it remains unreachable.

*/


import java.util.*;

class Solution
{
    public int findCheapestPrice(int n,int flights[][],int src,int dst,int k)
    {
        int inf=1000000000;
        int dist[]=new int[n];
        Arrays.fill(dist,inf);
        dist[src]=0;

        // At most k stops means at most k + 1 edges
        for(int i=0;i<=k;i++)
        {
            // Copy previous round distances so updates do not chain in the same round
            int temp[]=Arrays.copyOf(dist,n);

            for(int flight[]:flights)
            {
                int u=flight[0];
                int v=flight[1];
                int w=flight[2];

                // Relax edge (u -> v) only if u was reachable in previous rounds
                if(dist[u]!=inf&&dist[u]+w<temp[v])
                {
                    temp[v]=dist[u]+w;
                }
            }

            // Commit the updated distances for this round
            dist=temp;
        }

        // Return -1 if dst is still unreachable
        return dist[dst]==inf?-1:dist[dst];
    }
}
