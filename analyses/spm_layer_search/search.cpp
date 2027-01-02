// Exact finite layer search for primitive cycles. Requires GMP and C++17.
#include <gmpxx.h>
#include <numeric>
#include <iostream>
#include <set>
#include <vector>
#include <stdexcept>
using namespace std;
static mpz_class power(unsigned long n, unsigned long t){
    mpz_class y; mpz_ui_pow_ui(y.get_mpz_t(),n,t); return y;
}
static void run(int r,int L,int s,int Z) {
    const int a=(1<<r)-1,T=L/2;
    // Certify m/b <= Z for every possible period by exact powers.
    mpz_class at=1,zt=1,vt=1;
    int last=0;
    for(int t=1;t<=T;t++){
        at*=a;
        int f=mpz_sizeinbase(at.get_mpz_t(),2)-1;
        int k=(s>0?f+1:min(f,L-t));
        if(s>0 && k>L-t) break;
        if(k<t) continue;
        zt*=Z; vt*=a*Z+s;
        if((s>0 && (zt<<k)<vt)||(s<0 && (zt<<k)>vt))
            throw runtime_error("Increase Z");
        last=t;
        // For the minus sign the admissible periods start at one, with no gaps.
        // Once the smallest next state factor cannot fit, no later t can fit.
        if(s<0 && a>256 && power(a-255,t)>(mpz_class(1)<<(L-t))) break;
    }
    long long count=0,steps=0,drops=0,tall=0,limit=0,hits=0;
    for(int b=1;b<=255;b+=2) if(gcd(a,b)==1){
        set<int> starts;
        int v=(s>0?b:a-b);
        for(int j=0;j<r;j++){
            starts.insert(v%2?v:v+a);
            v=2*v%a;
        }
        for(int v0:starts) for(int m=v0;m<=Z*b;m+=2*a){
            count++;
            mpz_class n=m;
            int k=0;
            for(int t=1;;t++){
                steps++;
                n=n*a+s*b;
                if(n<=0)throw runtime_error("Invalid sign domain");
                int q=mpz_scan1(n.get_mpz_t(),0);
                n>>=q; k+=q;
                if(k+t>L){limit++;break;}
                if(n<m){drops++;break;}
                if(n==m){
                    cout<<r<<","<<s<<","<<b<<","<<m<<","<<t<<","<<k<<"\n";
                    hits++;break;
                }
                if(t>=last){limit++;break;}
            }
        }
    }
    if(count!=drops+tall+limit+hits)throw runtime_error("Accounting");
    cerr<<r<<","<<s<<","<<L<<","<<Z<<","<<last<<","<<count<<","<<steps<<","
        <<drops<<","<<tall<<","<<limit<<","<<hits<<endl;
}
int main(){
    cout<<"r,sign,b,minimum_abs,t,k\n";
    cerr<<"r,sign,L,Z,T,starts,steps,drop,height,limit,cycles\n";
    run(8,10000,1,2619);run(8,10000,-1,1794);
    run(9,10000,1,781);run(9,10000,-1,7944);
    run(10,10000,1,1260);run(10,10000,-1,1627);
    run(11,20000,1,1819);run(11,20000,-1,6487);
    run(12,40000,1,13162);run(12,40000,-1,3620);
}
