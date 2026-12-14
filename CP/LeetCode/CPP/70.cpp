// 70. Climbing Stairs
class Solution {
public:
    int climbStairs(int n){int first=1,second=1;for(int i=1;i<n;i++){int next=first+second;first=second;second=next;}return second;}
};
