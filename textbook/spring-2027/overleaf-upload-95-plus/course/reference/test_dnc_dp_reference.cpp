#include "dnc_dp_reference.h"
#include <cassert>
#include <limits>
#include <vector>

static long long brute(const std::vector<std::vector<int>>& u, int k) {
    int n = int(u.size());
    std::vector<std::vector<long long>> cost(n, std::vector<long long>(n));
    for (int l=0;l<n;++l) for(int r=l;r<n;++r)
        for(int i=l;i<=r;++i) for(int j=i+1;j<=r;++j) cost[l][r]+=u[i][j];
    const long long inf=std::numeric_limits<long long>::max()/4;
    std::vector<std::vector<long long>> dp(k+1,std::vector<long long>(n+1,inf)); dp[0][0]=0;
    for(int g=1;g<=k;++g) for(int r=g;r<=n;++r) for(int s=g-1;s<r;++s)
        dp[g][r]=std::min(dp[g][r],dp[g-1][s]+cost[s][r-1]);
    return dp[k][n];
}
int main(){
    for(int n=1;n<=16;++n){
        std::vector<std::vector<int>> u(n,std::vector<int>(n));
        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) u[i][j]=u[j][i]=(i*17+j*31)%10;
        for(int k=1;k<=n;++k) assert(course_ref::gondola_min_unfamiliarity(u,k)==brute(u,k));
    }
}
