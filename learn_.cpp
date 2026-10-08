#include<bits/stdc++.h>
using namespace std;

int s(int x){
    int st=1,end=x;
    while(st<=end){
        int mid=st+(end-st)/2;
        if(mid*mid==x) return mid;
        else if(mid*mid<x) st=mid+1;
        else end=mid-1;
    }
    return -1;
}

int main(){
    return 0;
}