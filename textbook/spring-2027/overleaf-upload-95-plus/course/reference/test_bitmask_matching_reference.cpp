#include "bitmask_matching_reference.h"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>
static int brute(const std::vector<std::vector<int>>& a){int n=int(a.size()),ans=0;std::vector<int> p(n);std::iota(p.begin(),p.end(),0);do{bool ok=true;for(int i=0;i<n;++i)ok&=a[i][p[i]];ans+=ok;}while(std::next_permutation(p.begin(),p.end()));return ans;}
int main(){for(int n=1;n<=9;++n){std::vector<std::vector<int>> a(n,std::vector<int>(n));for(int i=0;i<n;++i)for(int j=0;j<n;++j)a[i][j]=((i*13+j*7+n)%4)!=0;assert(course_ref::perfect_matching_count(a)==brute(a));}}
