/*
Time Complexity: O(n^3 + m * n^2)
Space Complexity : O(n^2)

Run Floyd-Warshall to get all-pairs shortest distances dist[i][j]. An undirected edge (u, v) with weight w lies on some shortest path iff some pair (i, j) satisfies 
dist[i][u] + w + dist[v][j] == dist[i][j] (or the reversed direction), so count all edges where no such pair exists.
*/

import java.util.*;

public class Main
{
    public static void main(String args[])
    {
        Scanner sc=new Scanner(System.in);
        int n=sc.nextInt();
        int m=sc.nextInt();

        int u[]=new int[m];
        int v[]=new int[m];
        int c[]=new int[m];

        int inf=1000000000;
        int dist[][]=new int[n+1][n+1];

        // Initialize distance matrix with a large sentinel and 0 on the diagonal
        for(int i=1;i<=n;i++)
        {
            Arrays.fill(dist[i],inf);
            dist[i][i]=0;
        }

        // Read undirected edges and populate direct distances
        for(int i=0;i<m;i++)
        {
            u[i]=sc.nextInt();
            v[i]=sc.nextInt();
            c[i]=sc.nextInt();
            dist[u[i]][v[i]]=Math.min(dist[u[i]][v[i]],c[i]);
            dist[v[i]][u[i]]=Math.min(dist[v[i]][u[i]],c[i]);
        }

        // Compute all-pairs shortest paths using Floyd-Warshall
        for(int k=1;k<=n;k++)
        {
            for(int i=1;i<=n;i++)
            {
                if(dist[i][k]==inf)
                {
                    continue;
                }
                for(int j=1;j<=n;j++)
                {
                    if(dist[k][j]!=inf&&dist[i][k]+dist[k][j]<dist[i][j])
                    {
                        dist[i][j]=dist[i][k]+dist[k][j];
                    }
                }
            }
        }

        int unused=0;

        // An edge (u[e], v[e]) is used in some shortest path iff dist[i][u]+c+dist[v][j]==dist[i][j]
        // (or dist[i][v]+c+dist[u][j]==dist[i][j]) for some pair (i, j)
        for(int e=0;e<m;e++)
        {
            boolean used=false;
            for(int i=1;i<=n&&!used;i++)
            {
                for(int j=1;j<=n;j++)
                {
                    if(dist[i][u[e]]+c[e]+dist[v[e]][j]==dist[i][j]||
                       dist[i][v[e]]+c[e]+dist[u[e]][j]==dist[i][j])
                    {
                        used=true;
                        break;
                    }
                }
            }
            if(!used)
            {
                unused++;
            }
        }

        System.out.println(unused);
    }
}
