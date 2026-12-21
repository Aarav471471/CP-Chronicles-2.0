/*
Time Complexity: O(n * 30)
Space Complexity: O(n * 30)

Look at what happens to the pairwise XOR of any two remaining elements a_j and a_k when you perform an operation with
x = a_i: (a_j XOR x) XOR (a_k XOR x) = a_j XOR a_k, because x XOR x = 0. This means the bitwise XOR between any two surviving elements never changes throughout 
the entire process. On the very last step, only two elements remain in the array: say the original elements corresponding to indices u and v.
When you pick one of them and remove it, the final remaining element becomes their current XOR, which is simply the original a_u XOR a_v. 
Conversely, you can choose any pair (u, v) to be the final two elements by repeatedly removing all other n - 2 elements first in any order. 
Therefore, the maximum possible value of the final element is simply the maximum value of a_u XOR a_v over all pairs 1 <= u < v <= n. 
Since n <= 3 * 10^5 and ai <= 10^9 (fitting in 30 bits), we can check all pairs directly in O(n^2) or optimize it to O(n * log(max a)) using a bitwise Trie.
*/


import java.util.Scanner;

public class Main
{
    static int nodeCount;
    static int left[];
    static int right[];

    public static void main(String args[])
    {
        Scanner sc=new Scanner(System.in);
        int t=sc.nextInt();

        while(t-->0)
        {
            int n=sc.nextInt();
            int a[]=new int[n];
            for(int i=0;i<n;i++)
            {
                a[i]=sc.nextInt();
            }

            // Two flat 1D arrays avoid allocating millions of small int[2] objects
            int maxNodes=n*30+5;
            left=new int[maxNodes];
            right=new int[maxNodes];
            nodeCount=1;

            // Insert first element into the Trie
            insert(a[0]);
            int ans=0;

            // For each element, query max XOR with previous elements, then insert it
            for(int i=1;i<n;i++)
            {
                int curXor=queryMaxXor(a[i]);
                if(curXor>ans)
                {
                    ans=curXor;
                }
                insert(a[i]);
            }

            System.out.println(ans);
        }
    }

    static void insert(int num)
    {
        int cur=0;
        for(int bit=29;bit>=0;bit--)
        {
            int b=(num>>bit)&1;
            if(b==0)
            {
                if(left[cur]==0)
                {
                    left[cur]=nodeCount++;
                }
                cur=left[cur];
            }
            else
            {
                if(right[cur]==0)
                {
                    right[cur]=nodeCount++;
                }
                cur=right[cur];
            }
        }
    }

    static int queryMaxXor(int num)
    {
        int cur=0;
        int maxXor=0;
        for(int bit=29;bit>=0;bit--)
        {
            int b=(num>>bit)&1;
            // Greedily follow the opposite bit to maximize XOR
            if(b==0)
            {
                if(right[cur]!=0)
                {
                    maxXor|=(1<<bit);
                    cur=right[cur];
                }
                else
                {
                    cur=left[cur];
                }
            }
            else
            {
                if(left[cur]!=0)
                {
                    maxXor|=(1<<bit);
                    cur=left[cur];
                }
                else
                {
                    cur=right[cur];
                }
            }
        }
        return maxXor;
    }
}
