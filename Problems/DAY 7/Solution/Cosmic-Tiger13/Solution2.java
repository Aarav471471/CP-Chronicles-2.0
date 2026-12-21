/*
Time Complexity: O(n)
Space Complexity: O(n)

Having the XOR of odd-indexed elements equal the XOR of even-indexed elements is equivalent to making the XOR of the entire array equal to 0.
We fill the first n - 3 slots with 1, 2, ..., n - 3, whose values stay well below 2^18 and never touch bits 29 or 30. We set the last three elements 
to 1 << 29, 1 << 30, and (totalXor ^ (1 << 29) ^ (1 << 30)) so that the overall XOR cancels to 0. Because their high-bit patterns differ from each other
and from every earlier number, all n elements remain distinct and strictly less than 2^31
*/

import java.util.*;

public class Main
{
    public static void main(String args[])
    {
        Scanner sc=new Scanner(System.in);
        int test=sc.nextInt();

        while(test-->0)
        {
            int n=sc.nextInt();
            int ar[]=new int[n];

            // Fill first n-3 elements with 1, 2, ..., n-3
            int totalXor=0;
            for(int i=0;i<n-3;i++)
            {
                ar[i]=i+1;
                totalXor^=ar[i];
            }

            // Use bits 29 and 30 so the last 3 numbers can never collide with 1..n-3 or each other
            int bitA=1<<29;
            int bitB=1<<30;

            ar[n-3]=bitA;
            ar[n-2]=bitB;
            ar[n-1]=totalXor^bitA^bitB;

            for(int i=0;i<n;i++)
            {
                System.out.print(ar[i]+" ");
            }
            System.out.println();
        }
    }
}
