/*
Time Complexity: O(1)
Space Complexity: O(1)

Because Doran can move diagonally while the Krug can only move horizontally or vertically, Doran can always trap the Krug against a wall, so the answer is never -1.
To survive as long as possible, the Krug runs away from Doran toward the nearest opposite grid boundary along either axis. Since Doran moves diagonally, 
he needs rD turns to reach row 0 (if rK < rD) or n - rD turns to reach row n (if rK > rD), and similarly cD or n - cD turns along the columns. 
Because Doran can close both axes simultaneously, the Krug's exact survival time is simply the maximum of those escape 
distances: ans = max(rD if rK < rD else 0, n - rD if rK > rD else 0, cD if cK < cD else 0, n - cD if cK > cD else 0).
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
            long n=sc.nextLong();
            long rK=sc.nextLong();
            long cK=sc.nextLong();
            long rD=sc.nextLong();
            long cD=sc.nextLong();

            long ans=0;

            // If Krug is above Doran, she can flee toward row 0 (Doran needs rD moves to reach row 0)
            if(rK<rD)
            {
                ans=Math.max(ans,rD);
            }
            // If Krug is below Doran, she can flee toward row n (Doran needs n - rD moves to reach row n)
            else if(rK>rD)
            {
                ans=Math.max(ans,n-rD);
            }

            // If Krug is left of Doran, she can flee toward col 0 (Doran needs cD moves to reach col 0)
            if(cK<cD)
            {
                ans=Math.max(ans,cD);
            }
            // If Krug is right of Doran, she can flee toward col n (Doran needs n - cD moves to reach col n)
            else if(cK>cD)
            {
                ans=Math.max(ans,n-cD);
            }

            System.out.println(ans);
        }
    }
}
