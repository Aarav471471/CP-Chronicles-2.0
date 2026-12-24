/*
Time Complexity: O(n^3 + E)
Space Complexity :  Space Complexity: O(n^2)


LeetCode 1334 (Find the City With the Smallest Number of Neighbors at a Threshold Distance) asks for the city with the fewest reachable cities whose shortest-path
distance is at most distanceThreshold, breaking ties by returning the largest city index. Because n is small (up to 100) and all edge weights are positive, 
Floyd-Warshall computes all-pairs shortest paths cleanly in a 1D-flattened or 2D primitive array. We initialize dist[i][j] to a large sentinel 
(avoiding overflow on addition), set dist[i][i] = 0, and populate direct undirected edges using Math.min in case of parallel edges. After running the triple 
loop over intermediate nodes k, sources i, and destinations j, we count how many cities j != i satisfy dist[i][j] <= distanceThreshold for each city i. 
Finally, we pick the city i with the smallest count, using >= on the comparison so larger indices win ties.

*/

import java.util.*;

class Solution
{
    public int findTheCity(int n,int edges[][],int distanceThreshold)
    {
        int inf=1000000000;
        int dist[][]=new int[n][n];

        // Initialize all-pairs distances with a large sentinel and 0 on the diagonal
        for(int i=0;i<n;i++)
        {
            Arrays.fill(dist[i],inf);
            dist[i][i]=0;
        }

        // Populate undirected edges, keeping the minimum weight if duplicates exist
        for(int edge[]:edges)
        {
            int u=edge[0];
            int v=edge[1];
            int w=edge[2];
            dist[u][v]=Math.min(dist[u][v],w);
            dist[v][u]=Math.min(dist[v][u],w);
        }

        // Floyd-Warshall to compute shortest paths between every pair of cities
        for(int k=0;k<n;k++)
        {
            for(int i=0;i<n;i++)
            {
                if(dist[i][k]==inf)
                {
                    continue;
                }
                for(int j=0;j<n;j++)
                {
                    if(dist[k][j]!=inf&&dist[i][k]+dist[k][j]<dist[i][j])
                    {
                        dist[i][j]=dist[i][k]+dist[k][j];
                    }
                }
            }
        }

        int bestCity=-1;
        int minCount=n+1;

        // Count reachable neighbors within threshold; >= breaks ties in favor of larger index
        for(int i=0;i<n;i++)
        {
            int count=0;
            for(int j=0;j<n;j++)
            {
                if(i!=j&&dist[i][j]<=distanceThreshold)
                {
                    count++;
                }
            }
            if(count<=minCount)
            {
                minCount=count;
                bestCity=i;
            }
        }

        return bestCity;
    }
}
