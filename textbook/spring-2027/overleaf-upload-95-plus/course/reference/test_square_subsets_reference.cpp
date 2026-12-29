#include "square_subsets_reference.h"
#include <cassert>
#include <cmath>
#include <vector>
static int brute(const std::vector<int>& a){int ans=0;for(int m=1;m<(1<<a.size());++m){long long p=1;for(int i=0;i<(int)a.size();++i)if(m>>i&1)p*=a[i];long long r=llround(sqrt((long double)p));ans+=r*r==p;}return ans;}
int main(){for(int n=1;n<=18;++n){std::vector<int>a(n);for(int i=0;i<n;++i)a[i]=1+(i*17+n*3)%20;assert(course_ref::square_subset_count(a)==brute(a));}}
