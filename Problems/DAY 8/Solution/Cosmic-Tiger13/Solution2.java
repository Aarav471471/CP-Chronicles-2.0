/*
Time Complexity: O(n)
Space Complexity: O(n)

Because Bob can end the game on his very next turn, Alice effectively gets at most one swap to improve f(a) before Bob stops it, or she can end immediately 
for 0 gain. Swapping two indices of the same parity leaves the alternating sum unchanged and only adds (r - l) to cost, so Alice's best same-parity swap adds
at most n - 1 (for odd n) or n - 2 (for even n). Swapping an odd index i and an even index j changes f(a) by (r - l) + 2 * (a_even - a_odd), where the sign of 
the alternating-sum change depends on which index is smaller. Splitting into i < j and j < i lets us rewrite the gain as differences of (2 * a[x] +/- x), 
which we maximize in a single linear pass. Adding this maximum non-negative gain to the initial alternating sum gives the optimal value of f(a).

*/

import java.util.*;

public class Main
{
    public static void main(String args[])
    {
        Scanner sc=new Scanner(System.in);
        int t=sc.nextInt();

        while(t-->0)
        {
            int n=sc.nextInt();
            long a[]=new long[n+1];
            long init=0;

            for(int i=1;i<=n;i++)
            {
                a[i]=sc.nextLong();
                if(i%2==1)
                {
                    init+=a[i];
                }
                else
                {
                    init-=a[i];
                }
            }

            // Alice can always end the game immediately (gain = 0)
            long maxGain=0;

            // Same-parity swap adds (r - l) to cost without changing the alternating sum
            // Largest same-parity distance is n - 1 (odd n) or n - 2 (even n)
            if(n>=3)
            {
                if(n%2==1)
                {
                    maxGain=Math.max(maxGain,n-1);
                }
                else
                {
                    maxGain=Math.max(maxGain,n-2);
                }
            }

            // Case 1: odd i < even j -> gain = (j - i) + 2*(a[j] - a[i]) = (2*a[j] + j) - (2*a[i] + i)
            long minOdd=Long.MAX_VALUE;
            for(int i=1;i<=n;i++)
            {
                if(i%2==1)
                {
                    minOdd=Math.min(minOdd,2*a[i]+i);
                }
                else if(minOdd!=Long.MAX_VALUE)
                {
                    maxGain=Math.max(maxGain,(2*a[i]+i)-minOdd);
                }
            }

            // Case 2: even j < odd i -> gain = (i - j) + 2*(a[j] - a[i]) = (2*a[j] - j) - (2*a[i] - i)
            long maxEven=Long.MIN_VALUE;
            for(int i=1;i<=n;i++)
            {
                if(i%2==0)
                {
                    maxEven=Math.max(maxEven,2*a[i]-i);
                }
                else if(maxEven!=Long.MIN_VALUE)
                {
                    maxGain=Math.max(maxGain,maxEven-(2*a[i]-i));
                }
            }

            System.out.println(init+maxGain);
        }
    }
}
