#include<bits/stdc++.h>
#define int long long
using namespace std;

const int N=2e5+5;
const int INF=1e17;
int n,m;
vector<vector<pair<int,int>>>mat;
int ans=-1e17;
int dp[N][5];

void dfs(int u,int p){
    vector<long long> f(4, -INF);
    f[0] = 0;//f记录旧的从u跳0-3步的最优 

    for(auto i:mat[u]){
        int v=i.first;
        int w=i.second;
        if(v==p)continue;
        dfs(v,u);

        for(int j=0;j<=3;j++){
            for(int k=1;k<=3;k++){
                if(k+j==3){
                    if(f[k-1]!=-INF&&dp[v][j-k]!=-INF){
                        ans=max(ans,f[j]+w+dp[v][k-1]);
                    }
                }
            }
        }

        for(int j=3;j>=1;j--){
            for(int k=1;k<=j;k++){
                if(f[k-1]!=-INF&&dp[v][j-k]!=-INF){
                    f[j]=max(f[j],f[k-1]+w+dp[v][j-k]);
                }
            }
        }
        for(int i=0;i<=3;i++){
            dp[u][i]=f[i];
        }
    }
}


void solve(){
    cin>>n;
    for(int i=1;i<=n-1;i++){
        int u=i+1;
        int v,w;
        cin>>v>>w;
        mat[u].push_back({v,w});
        mat[v].push_back({u,w});        
    }
    dfs(1,0);
    cout<<ans;
    
}


signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int tt=1;
    //cin>>tt;
    for(int i=1;i<=tt;i++){
        solve();
    }
    return 0;

}