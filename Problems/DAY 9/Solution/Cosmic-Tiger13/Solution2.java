/*
Time Complexity: O(n * m)
Space Complexity: O(n + m)

Use Bellman-Ford to relax all edges for n - 1 rounds to find the maximum score to each room (initializing dist[] to a very small negative long, and dist[1] = 0). 
A positive cycle only makes the answer -1 if it is both reachable from room 1 AND can reach room n. To check this cleanly, we run a DFS/BFS on the original graph 
from room 1 to mark vis1[] and on the reversed graph from room n to mark visN[]. Then we do one extra relaxation pass (the n-th round)
over all edges: if any edge (u -> v) can still improve dist[v] while vis1[u] and visN[v] are both true, there is a usable positive cycle, so we print -1; 
otherwise we print dist[n]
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
        long w[]=new long[m];

        ArrayList<Integer> adj[]=new ArrayList[n+1];
        ArrayList<Integer> rev[]=new ArrayList[n+1];
        for(int i=1;i<=n;i++)
        {
            adj[i]=new ArrayList<>();
            rev[i]=new ArrayList<>();
        }

        for(int i=0;i<m;i++)
        {
            u[i]=sc.nextInt();
            v[i]=sc.nextInt();
            w[i]=sc.nextLong();
            adj[u[i]].add(v[i]);
            rev[v[i]].add(u[i]);
        }

        // Find all rooms reachable from 1 and all rooms that can reach n
        boolean vis1[]=new boolean[n+1];
        boolean visN[]=new boolean[n+1];
        dfs(1,adj,vis1);
        dfs(n,rev,visN);

        long negInf=-(long)1e18;
        long dist[]=new long[n+1];
        Arrays.fill(dist,negInf);
        dist[1]=0;

        // Bellman-Ford for n - 1 rounds to maximize scores
        for(int i=1;i<=n-1;i++)
        {
            for(int j=0;j<m;j++)
            {
                if(dist[u[j]]!=negInf&&dist[u[j]]+w[j]>dist[v[j]])
                {
                    dist[v[j]]=dist[u[j]]+w[j];
                }
            }
        }

        // Check for a positive cycle on a valid path from 1 to n
        boolean hasPosCycle=false;
        for(int j=0;j<m;j++)
        {
            if(dist[u[j]]!=negInf&&dist[u[j]]+w[j]>dist[v[j]])
            {
                if(vis1[u[j]]&&visN[v[j]])
                {
                    hasPosCycle=true;
                    break;
                }
            }
        }

        if(hasPosCycle)
        {
            System.out.println(-1);
        }
        else
        {
            System.out.println(dist[n]);
        }
    }

    static void dfs(int node,ArrayList<Integer> graph[],boolean vis[])
    {
        vis[node]=true;
        for(int next:graph[node])
        {
            if(!vis[next])
            {
                dfs(next,graph,vis);
            }
        }
    }
}
