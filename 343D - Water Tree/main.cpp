#include <iostream>
#include <vector>
#include <cstring>
#define For(i,l,r) for(int i=l;i<=r;i++)
#define p_b push_back
typedef long long ll;
using namespace std;
const int maxn=5e5+3;

vector<int> adj[maxn];
int n ,st[maxn],fn[maxn],f[4*maxn],uf[4*maxn];

int T=0;
void dfs(int v,int p){
    st[v]=++T;
    for(int u:adj[v]){
        if(u!=p){
            dfs(u,v);
        }
    }
    fn[v]=T;
}
void add(int l,int r,int val,int v=1,int tl=1,int tr=n){
    if(l>r||r<tl||tr<l){
        return;
    }
    if(l<=tl&&tr<=r){
        f[v]=val;
        return;
    }
    int mid=(tl+tr)>>1;
    add(l,r,val,v<<1,tl,mid);
    add(l,r,val,v<<1|1,mid+1,tr);
}
void rm(int pos,int val,int v=1,int tl=1,int tr=n){
    if(tl==tr){
        uf[v]=val;
        return;
    }
    int mid=(tl+tr)>>1;
    if(pos<=mid){
        rm(pos,val,v<<1,tl,mid);
    }
    else{
        rm(pos,val,v<<1|1,mid+1,tr);
    }
    uf[v]=max(uf[v<<1],uf[v<<1|1]);
}
int ask_rem(int l , int r,int v=1,int tl=1,int tr=n){
    if(l>r||r<tl||tr<l){
        return 0;
    }
    if(l<=tl&&tr<=r){
        return uf[v];
    }
    int mid=(tl+tr)>>1;
    return max(ask_rem(l,r,v<<1,tl,mid),ask_rem(l,r,v<<1|1,mid+1,tr));
}
int ask_add(int pos , int v=1,int tl=1,int tr=n){
    if(tl==tr){
        return f[v];
    }
    int mid=(tl+tr)>>1;
    if(pos<=mid){
        return max(ask_add(pos,v<<1,tl,mid) , f[v]);
    }
    else{
        return max(ask_add(pos,v<<1|1,mid+1,tr),f[v]);
    }
}
void solve(){
    cin>>n;
    For(i,1,n-1){
        int a , b;cin>>a>>b;
        adj[a].p_b(b);
        adj[b].p_b(a);
    }
    dfs(1,1);
    int q;cin>>q;
    For(i,1,q){
        int t,v;cin>>t>>v;
        if(t==1){
            add(st[v],fn[v],i);
        }
        else if(t==2){
            rm(st[v],i);
        }
        else{
            int mx_add=ask_add(st[v]);
            int mx_rm=ask_rem(st[v],fn[v]);
            if(mx_add>mx_rm){
                cout <<1<<'\n';
            }
            else {
                cout <<0<<'\n';
            }

        }
    }
}
int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    solve();
    return 0;
}
