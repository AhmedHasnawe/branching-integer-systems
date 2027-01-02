// Linux test driver: ./hyb a b b sign L | ./nrep   -> CSV report
#include "nreport.hpp"
#include <cstdio>
#include <iostream>
#include <sstream>
int main(){ std::string line; std::map<std::pair<long long,long long>,FamilyTable> TT; std::cout<<csvHeader();
  while(std::getline(std::cin,line)){ if(line.size()<2||(line[0]!='W'&&line[0]!='Q')) continue; if(line[0]=='Q'){ std::istringstream is(line.substr(1)); long long a,b; is>>a>>b; Word Q; int q; while(is>>q) Q.push_back(q); std::cout<<csvRow(a,b,makeReport(a,b,1,Q,familyTable(a,b))); continue; } std::istringstream is(line.substr(1)); long long a,b; int s,t,k; is>>a>>b>>s>>t>>k; Word Q(t); for(int i=0;i<t;i++) is>>Q[i];
    auto key=std::make_pair(a,b); if(!TT.count(key)) TT[key]=familyTable(a,b);
    // negative cycles: hyb reads x=|n| under (a x - b)/2^v; the same letters describe n=-x under a n + b, word from min |n|.
    Report R=makeReport(a,b,s,Q,TT[key]); std::cout<<csvRow(a,b,R); } }
