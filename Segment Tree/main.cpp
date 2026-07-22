#include <bits/stdc++.h>
using namespace std;
const int maxn=2e5,maxk=1e6;
int seg[maxn],a[maxn];
int n;
void build(int v=1,int tl=1 , int tr=n ){
    if(tl==tr){
        seg[v]=a[tl];
        return;
    }
    int mid=(tl+tr)>>1;
    build(v*2,tl,mid);
    build(v<<1|1,mid+1,tr);
    seg[v]=min(seg[v<<1],seg[v<<1|1]);
}
int query( int ql, int qr,int v=1 , int tl=1 , int tr=n  ){
    if(ql>qr||ql>tr||qr<tl){
        return 1e9;
    }
    if(ql<=tl&&tr<=qr){
        return seg[v];
    }
    int mid=(tl+tr)>>1;
    return min(
            query(ql,qr ,v<<1,tl,mid),
            query(ql,qr , v<<1|1,mid+1, tr)
            );
}
void update(int idx , int val , int v=1,int tl=1,int tr=n){
    if(tl==tr){
        a[idx]=seg[v]=val;
        return;
    }
    int mid=(tl+tr)>>1;
    if(idx<=mid){
        update(idx,val,v<<1,tl,mid);
    }
    else{
        update(idx,val,v<<1|1,mid+1,tr);
    }
    seg[v]=min(seg[v<<1],seg[v<<1|1]);
}
int main(){
    int Q;
    cin>>n>>Q;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    build();

    while(Q--){
        char type;cin>>type;
        if(type=='q'){
            int l , r;cin>>l>>r;
            cout <<query(l,r)<<endl;
        }
        else {
            int ind,val;cin>>ind>>val;
            update(ind,val);
        }
    }
    return 0;
}