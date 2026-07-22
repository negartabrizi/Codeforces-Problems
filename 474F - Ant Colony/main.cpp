#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N = 1e5 + 10;

ll nums[N], g;
ll treegcd[4*N];
pair<ll,ll> treemin[4*N], mn;

ll GCD(ll a,ll b) {
    if (a < b) swap(a,b);
    if (b == 0) return a;
    return GCD(a%b,b);
}

void build(ll v,ll tl,ll tr) {
    if (tl == tr) {
        treemin[v] = {nums[tl],1};
        treegcd[v] = nums[tl];
        return;
    }
    ll mid = (tl+tr)/2;
    build(2*v,tl,mid);
    build(2*v+1,mid+1,tr);
    treegcd[v] = GCD(treegcd[2*v],treegcd[2*v+1]);
    treemin[v].first = min(treemin[2*v].first,treemin[2*v+1].first);
    if (treemin[2*v].first == treemin[v].first) {
        treemin[v].second += treemin[2*v].second;
    }
    if (treemin[2*v+1].first == treemin[v].first) {
        treemin[v].second += treemin[2*v+1].second;
    }
}

void ask(ll v,ll tl,ll tr,ll ql,ll qr) {
    if(ql>qr||ql>tr||qr<tl){
        return;
    }
    if(ql<=tl&&tr<=qr){
        if (treemin[v].first < mn.first) {
            mn = treemin[v];
        } else if (treemin[v].first == mn.first) {
            mn.second += treemin[v].second;
        }
        if (g == -1) {
            g = treegcd[v];
        } else {
            g = GCD(g,treegcd[v]);
        }
        return;
    }
    ll mid = (tl+tr)/2;
    ask(2*v,tl,mid,ql,qr);
    ask(2*v+1,mid+1,tr,ql,qr);
}


void solve() {
    int n;
    cin >> n;
    for (int i = 1;i <= n;i++) {
        cin >> nums[i];
    }
    build(1,1,n);
    int t;
    cin >> t;
    while(t--) {
        int ql, qr;
        cin >> ql >> qr;
        g = -1;
        mn = {1e9+1,0};
        ask(1,1,n,ql,qr);
        if (g % mn.first == 0) {
            cout << qr-ql+1-mn.second << endl;
        } else {
            cout << qr-ql+1 << endl;
        }
    }
}


int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    solve();
}

