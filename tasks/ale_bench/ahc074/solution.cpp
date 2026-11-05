// Common-overlay / complementary-palette factorization.
// Transactional online planner compares cache shielding and free-prefix layers.
// Hypothetical plans are checked for legal visibility and exact display before
// commitment. No future requests are read or used in planning.
// M palette sheets + (64+M) common pair cards + (128-2M) singleton cards
// represent all 256 menus. A signed-dominance compatibility graph determines
// which pairs share each complementary palette word; blossom matching avoids
// fixing groups prematurely. There is no universal data chain in this design.
// Main cards have nested main-bank handles and may cover every private palette
// handle. An opaque persistent palette fills data holes behind the active card.
// Layout selection uses the initial menu and synthetic requests only. Actual
// requests are read strictly online, after printing and flushing the design.
// Construction uses twelve fixed-work layout options and a synthetic stream.
// Online choices include lazy outgoing-card retention and target-aware cache
// normalization, restoring visible cached cards in physical top-to-bottom order.
// Every candidate is visibility/display validated and transaction-compiled;
// the deterministic all-menu continuation model ranks successor states.
// No synthetic probe consumes a real interactive request.
#include <bits/stdc++.h>
#include <thread>
#include <mutex>
#include <atomic>
#ifndef MAXOPTIONS
#define MAXOPTIONS 12
#endif
#ifndef THREADS
#define THREADS 12
#endif
#ifndef STREAMLEN
#define STREAMLEN 32768
#endif
#ifndef BREAK
#define BREAK 450
#endif
#ifndef CONSTRUCTION_MS
#define CONSTRUCTION_MS 1000
#endif
#ifndef POLICIES
#define POLICIES 24
#endif
#ifndef FORECASTS
#define FORECASTS 4
#endif
#ifndef STREAMSEED
#define STREAMSEED 9124673
#endif
#ifndef TOPK
#define TOPK 1
#endif
#ifndef EXTRA
#define EXTRA 0
#endif
static uint32_t streamSeed=STREAMSEED;
#ifndef FUTUREWEIGHT
#define FUTUREWEIGHT 1.
#endif
#ifndef CACHEPRICE
#define CACHEPRICE .55
#endif
#ifndef FUTUREMODE
#define FUTUREMODE 2
#endif
#ifndef FULLFORECAST
#define FULLFORECAST 0
#endif
#ifndef BEAMWIDTH
#define BEAMWIDTH 64
#endif
#ifndef BEAMDEPTH
#define BEAMDEPTH 6
#endif
#ifndef REUSEMODE
#define REUSEMODE 0
#endif
static thread_local int reuseThreshold=2;
using namespace std;using U=uint64_t;
static constexpr int N=64,K=192,P=256;
static thread_local int D=28, HP=4, HC=32;
using Clock=chrono::steady_clock;
static Clock::time_point deadline;
static bool expired(){return Clock::now()>deadline;}
struct Factors {int M=0;vector<array<int,2>> pairs;vector<int> singles,group;vector<U> x;int errors=1000000;};
struct Matching {
 int n=256;vector<vector<int>> adj;vector<int> match,base,parent,queue;vector<bool> used,flower;
 Matching(vector<vector<int>> a):adj(move(a)),match(n,-1),base(n),parent(n),queue(n),used(n),flower(n){}
 int lca(int a,int b){vector<bool> seen(n);while(true){a=base[a];seen[a]=true;if(match[a]<0)break;a=parent[match[a]];}while(true){b=base[b];if(seen[b])return b;b=parent[match[b]];}}
 void mark(int v,int b,int child){while(base[v]!=b){flower[base[v]]=flower[base[match[v]]]=true;parent[v]=child;child=match[v];v=parent[match[v]];}}
 int path(int root){fill(used.begin(),used.end(),false);fill(parent.begin(),parent.end(),-1);iota(base.begin(),base.end(),0);int head=0,tail=0;queue[tail++]=root;used[root]=true;
  while(head<tail){int v=queue[head++];for(int u:adj[v]){if(base[v]==base[u]||match[v]==u)continue;if(u==root||(match[u]>=0&&parent[match[u]]>=0)){int b=lca(v,u);fill(flower.begin(),flower.end(),false);mark(v,b,u);mark(u,b,v);for(int i=0;i<n;i++)if(flower[base[i]]){base[i]=b;if(!used[i]){used[i]=true;queue[tail++]=i;}}}
  else if(parent[u]<0){parent[u]=v;if(match[u]<0)return u;u=match[u];used[u]=true;queue[tail++]=u;}}}return -1;}
 int solve(int limit=128){int count=0;for(int i=0;i<n;i++)if(match[i]<0){int v=path(i);if(v<0)continue;count++;while(v>=0){int pv=parent[v],nv=pv<0?-1:match[pv];match[v]=pv;if(pv>=0)match[pv]=v;v=nv;}if(count>=limit)break;}return count;}
};
// Primal-dual weighted blossom. The large cardinality bonus makes every
// augmentation the cheapest matching of its cardinality.
struct WeightedMatching {
 struct E {int u=0,v=0,w=0;};
 int n,nx,timer=0; vector<vector<E>> g; vector<int> lab,match,slack,st,pa,S,vis;vector<vector<int>> flower,from;queue<int> que;
 WeightedMatching(int n):n(n),nx(n),g(2*n+1,vector<E>(2*n+1)),lab(2*n+1),match(2*n+1),slack(2*n+1),st(2*n+1),pa(2*n+1),S(2*n+1),vis(2*n+1),flower(2*n+1),from(2*n+1,vector<int>(n+1)) {
  for(int u=1;u<=n;u++){st[u]=u;from[u][u]=u;for(int v=1;v<=n;v++)g[u][v]={u,v,0};}
 }
 void edge(int u,int v,int w){++u;++v;g[u][v]={u,v,w};g[v][u]={v,u,w};}
 int delta(E e){return lab[e.u]+lab[e.v]-2*e.w;}
 void update(int u,int x){if(!slack[x]||delta(g[u][x])<delta(g[slack[x]][x]))slack[x]=u;}
 void setSlack(int x){slack[x]=0;for(int u=1;u<=n;u++)if(g[u][x].w>0&&st[u]!=x&&S[st[u]]==0)update(u,x);}
 void push(int x){if(x<=n)que.push(x);else for(int y:flower[x])push(y);}
 void setSt(int x,int b){st[x]=b;if(x>n)for(int y:flower[x])setSt(y,b);}
 int position(int b,int xr){int p=find(flower[b].begin(),flower[b].end(),xr)-flower[b].begin();if(p&1){reverse(flower[b].begin()+1,flower[b].end());return int(flower[b].size())-p;}return p;}
 void setMatch(int u,int v){
  match[u]=g[u][v].v;if(u<=n)return;
  E e=g[u][v];int xr=from[u][e.u],p=position(u,xr);
  for(int i=0;i<p;i++)setMatch(flower[u][i],flower[u][i^1]);
  setMatch(xr,v);rotate(flower[u].begin(),flower[u].begin()+p,flower[u].end());
 }
 void augment(int u,int v){int x=st[match[u]];setMatch(u,v);if(!x)return;setMatch(x,st[pa[x]]);augment(st[pa[x]],x);}
 int lca(int u,int v){++timer;for(;u||v;swap(u,v))if(u){if(vis[u]==timer)return u;vis[u]=timer;u=st[match[u]];if(u)u=st[pa[u]];}return 0;}
 void blossom(int u,int root,int v){
  int b=n+1;while(b<=nx&&st[b])b++;if(b>nx)nx++;lab[b]=0;S[b]=0;match[b]=match[root];flower[b].clear();flower[b].push_back(root);
  for(int x=u,y;x!=root;x=st[pa[y]]){flower[b].push_back(x);flower[b].push_back(y=st[match[x]]);push(y);}
  reverse(flower[b].begin()+1,flower[b].end());
  for(int x=v,y;x!=root;x=st[pa[y]]){flower[b].push_back(x);flower[b].push_back(y=st[match[x]]);push(y);}
  setSt(b,b);for(int x=1;x<=nx;x++)g[b][x].w=g[x][b].w=0;fill(from[b].begin(),from[b].end(),0);
  for(int xs:flower[b]){
   for(int x=1;x<=nx;x++)if(g[xs][x].w>0&&(!g[b][x].w||delta(g[xs][x])<delta(g[b][x]))){g[b][x]=g[xs][x];g[x][b]=g[x][xs];}
   for(int x=1;x<=n;x++)if(from[xs][x])from[b][x]=xs;
  }setSlack(b);
 }
 void expand(int b){
  for(int x:flower[b])setSt(x,x);int xr=from[b][g[b][pa[b]].u],p=position(b,xr);
  for(int i=0;i<p;i+=2){int x=flower[b][i],y=flower[b][i+1];pa[x]=g[y][x].u;S[x]=1;S[y]=0;slack[x]=0;setSlack(y);push(y);}
  S[xr]=1;pa[xr]=pa[b];for(int i=p+1;i<(int)flower[b].size();i++){int x=flower[b][i];S[x]=-1;setSlack(x);}st[b]=0;
 }
 bool found(E e){
  int u=st[e.u],v=st[e.v];if(S[v]==-1){pa[v]=e.u;S[v]=1;int nu=st[match[v]];slack[v]=slack[nu]=0;S[nu]=0;push(nu);}
  else if(S[v]==0){int root=lca(u,v);if(!root){augment(u,v);augment(v,u);return true;}blossom(u,root,v);}return false;
 }
 bool step(){
  fill(S.begin(),S.end(),-1);fill(slack.begin(),slack.end(),0);que=queue<int>();
  for(int x=1;x<=nx;x++)if(st[x]==x&&!match[x]){pa[x]=0;S[x]=0;push(x);}if(que.empty())return false;
  while(true){
   while(!que.empty()){int u=que.front();que.pop();if(S[st[u]]==1)continue;
    for(int v=1;v<=n;v++)if(g[u][v].w>0&&st[u]!=st[v]){if(!delta(g[u][v])){if(found(g[u][v]))return true;}else update(u,st[v]);}
   }
   int d=INT_MAX;for(int b=n+1;b<=nx;b++)if(st[b]==b&&S[b]==1)d=min(d,lab[b]/2);
   for(int x=1;x<=nx;x++)if(st[x]==x&&slack[x]){int dd=delta(g[slack[x]][x]);if(S[x]==-1)d=min(d,dd);else if(S[x]==0)d=min(d,dd/2);}
   if(d==INT_MAX)return false;
   for(int u=1;u<=n;u++){if(S[st[u]]==0){if(lab[u]<=d)return false;lab[u]-=d;}else if(S[st[u]]==1)lab[u]+=d;}
   for(int b=n+1;b<=nx;b++)if(st[b]==b){if(S[b]==0)lab[b]+=2*d;else if(S[b]==1)lab[b]-=2*d;}
   que=queue<int>();for(int x=1;x<=nx;x++)if(st[x]==x&&slack[x]&&st[slack[x]]!=x&&!delta(g[slack[x]][x]))if(found(g[slack[x]][x]))return true;
   for(int b=n+1;b<=nx;b++)if(st[b]==b&&S[b]==1&&!lab[b])expand(b);
  }
 }
 vector<int> solve(int limit){int w=0;for(int u=1;u<=n;u++)for(int v=1;v<=n;v++)w=max(w,g[u][v].w);for(int u=1;u<=n;u++)lab[u]=w;for(int k=0;k<limit;k++)if(!step())break;vector<int> ans(n,-1);for(int u=1;u<=n;u++)if(match[u])ans[u-1]=match[u]-1;return ans;}
};

struct FactorSearch {
 vector<U> a;U data=(1ull<<D)-1;mt19937 rng{619247};U dif[P][P];
 FactorSearch(vector<U> a,uint32_t seed):a(a),rng(seed){for(int i=0;i<P;i++)for(int j=0;j<P;j++)dif[i][j]=a[i]^a[j];}
 Factors greedy(int M,int candidates,int rounds){
  int G=M/2,Q=64+M;vector<U> xs(G);vector<int> matching(P,-1);int score=0;
  auto compatible=[&](int i,int j,U x,int g){U m=dif[i][j]&(data|(1ull<<(D+HC+g%HP)));return !((a[i]^x)&m)||!((a[j]^x)&m);};
  auto graphFor=[&](const vector<U>& x,int skip,int upto){vector<vector<int>> adj(P);for(int i=0;i<P;i++)for(int j=i+1;j<P;j++){bool good=false;for(int g=0;g<upto;g++)if(g!=skip&&compatible(i,j,x[g],g)){good=true;break;}if(good){adj[i].push_back(j);adj[j].push_back(i);}}return adj;};
  for(int cycle=0;cycle<rounds;cycle++)for(int g=0;g<G;g++){
   if(expired())return Factors{};
   int upto=cycle?G:g;auto base=graphFor(xs,g,upto);Matching initial(base);initial.solve();vector<int> unmatched;for(int i=0;i<P;i++)if(initial.match[i]<0)unmatched.push_back(i);if(unmatched.size()<20){unmatched.resize(P);iota(unmatched.begin(),unmatched.end(),0);}
   int best=-1,bquality=-1;U bx=xs[g];vector<int> bm;
   for(int trial=0;trial<candidates;trial++){
    if(expired())return Factors{};
    U fixed=0,x=(U(rng())<<32|rng())&data;vector<bool> used(P);
    if(trial%4!=0)for(int step=0;step<12;step++){
      int bi=-1,bj=-1,bc=100000;U bits=0;
      for(int attempt=0;attempt<160;attempt++){
       int i=unmatched[rng()%unmatched.size()],j=unmatched[rng()%unmatched.size()];if(i==j||used[i]||used[j])continue;U dm=dif[i][j]&data,key=1ull<<(D+HC+g%HP);int ai=i,aj=j;
       bool gi=!((a[ai]^x)&dm&fixed)&&(!(dif[ai][aj]&key)||!(a[ai]&key));
       bool gj=!((a[aj]^x)&dm&fixed)&&(!(dif[ai][aj]&key)||!(a[aj]&key));
       if(!gi&&!gj)continue;
       if(!gi||(gj&&(rng()&1)))swap(ai,aj);
       int cost=popcount(dm)*4-popcount(dm&fixed)+2*popcount((dif[i][j]>>D)&((1ull<<HC)-1));if(cost<bc){bc=cost;bi=ai;bj=aj;bits=dm;}
      }
      if(bi<0)break;
      x=(x&~bits)|(a[bi]&bits);fixed|=bits;used[bi]=used[bj]=true;
    }
    auto adj=base;for(int i=0;i<P;i++)for(int j=i+1;j<P;j++)if(compatible(i,j,x,g)){adj[i].push_back(j);adj[j].push_back(i);}
    int quality=0;for(auto &v:adj)quality+=min(4,int(v.size()));Matching mt(move(adj));int s=mt.solve();if(s>best||(s==best&&quality>bquality)){best=s;bquality=quality;bx=x;bm=mt.match;}
    if(s>=Q){xs[g]=x;matching=mt.match;score=s;goto done;}
   }
#ifndef REFINE
#define REFINE 8
#endif
   for(int refine=0;refine<REFINE;refine++){
    if(expired())return Factors{};
    U old=bx;
    for(int bit=0;bit<D;bit++){
     U x=old^(1ull<<bit);auto adj=base;for(int i=0;i<P;i++)for(int j=i+1;j<P;j++)if(compatible(i,j,x,g)){adj[i].push_back(j);adj[j].push_back(i);}
     int quality=0;for(auto &v:adj)quality+=min(4,int(v.size()));Matching mt(move(adj));int s=mt.solve();
     if(s>best||(s==best&&quality>bquality)){best=s;bquality=quality;bx=x;bm=mt.match;}
     if(s>=Q){xs[g]=x;matching=mt.match;score=s;goto done;}
    }
    if(old==bx)break;
   }
   xs[g]=bx;matching=bm;score=best;
  }
 done:
  Factors ans;ans.M=M;ans.errors=max(0,Q-score);if(ans.errors)return ans;
  // Refine the palettes themselves against a repair-priced matching objective.
  // Merely maximizing the number of comparable pairs chooses data-neighbours
  // whose remaining handle words are unnecessarily far apart.
  int edgeCost[P][P]{};unsigned allowed[P][P]{};
  for(int i=0;i<P;i++)for(int j=i+1;j<P;j++){
   int value=0;for(int bit=0;bit<HC;bit++)if(dif[i][j]>>(D+bit)&1)value+=HC-bit;for(int bit=0;bit<HP;bit++)if(dif[i][j]>>(D+HC+bit)&1)value+=HC;
   edgeCost[i][j]=edgeCost[j][i]=value;
  }
  vector<unsigned> masks(P*P);vector<int> activeEdges,index(P*P,-1);
  auto setMask=[&](int id,unsigned mask){
   if(!masks[id]&&mask){index[id]=activeEdges.size();activeEdges.push_back(id);}
   else if(masks[id]&&!mask){int at=index[id],last=activeEdges.back();activeEdges[at]=last;index[last]=at;activeEdges.pop_back();index[id]=-1;}
   masks[id]=mask;
  };
  for(int i=0;i<P;i++)for(int j=i+1;j<P;j++){
   unsigned mask=0;for(int g=0;g<G;g++)if(compatible(i,j,xs[g],g))mask|=1u<<g;
   setMask(i*P+j,mask);
  }
  auto pricedMatching=[&](){
   vector<array<int,3>> edges;edges.reserve(activeEdges.size());
   for(int id:activeEdges){int i=id/P,j=id%P;edges.push_back({edgeCost[i][j],i,j});}
   sort(edges.begin(),edges.end());vector<vector<int>> adj(P);
   for(auto e:edges){adj[e[1]].push_back(e[2]);adj[e[2]].push_back(e[1]);}
   Matching mt(move(adj));int count=0;
   for(auto e:edges)if(mt.match[e[1]]<0&&mt.match[e[2]]<0){mt.match[e[1]]=e[2];mt.match[e[2]]=e[1];count++;if(count==Q)break;}
   if(count<Q)count+=mt.solve(Q-count);
   int value=count<Q?10000000+(Q-count)*100000:0;
   for(int i=0;i<P;i++)if(mt.match[i]>i)value+=edgeCost[i][mt.match[i]];
   return pair<int,vector<int>>(value,move(mt.match));
  };
#ifndef PALETTE_REFINE
#define PALETTE_REFINE 12
#endif
  if(PALETTE_REFINE){
   auto [value,mt]=pricedMatching();matching=mt;
   for(int pass=0;pass<PALETTE_REFINE;pass++){
    bool any=false;
    for(int g=0;g<G;g++){int best=value,bg=-1,bb=-1;vector<int> bm,changes;
     if(expired())break;
     vector<vector<int>> change(D),two(D*D);
     U key=1ull<<(D+HC+g%HP);
     for(int i=0;i<P;i++)for(int j=i+1;j<P;j++){
      U dm=dif[i][j]&(data|key),mi=(a[i]^xs[g])&dm,mj=(a[j]^xs[g])&dm;
      int id=i*P+j;
      if(!mi||!mj){if(popcount(dm)>1){U bits=dm&data;while(bits){int b=countr_zero(bits);bits&=bits-1;change[b].push_back(id);}}}
      else {
       if(has_single_bit(mi)&&(mi&data))change[countr_zero(mi)].push_back(id);if(has_single_bit(mj)&&(mj&data))change[countr_zero(mj)].push_back(id);
       for(U m:{mi,mj})if(popcount(m)==2&&!(m&~data)){int b=countr_zero(m);m&=m-1;int c=countr_zero(m);two[b*D+c].push_back(id);}
      }
     }
     for(int b=0;b<D;b++)if(!change[b].empty()){ 
      for(int id:change[b])setMask(id,masks[id]^(1u<<g));
      auto [nv,nm]=pricedMatching();
      if(nv<best){best=nv;bg=g;bb=b;bm=move(nm);changes=change[b];}
      for(int id:change[b])setMask(id,masks[id]^(1u<<g));
     }
     vector<int> stamp(P*P);int epoch=0;
     for(int trial=0;trial<2*D;trial++){
      int b=rng()%D,c=rng()%D;if(b==c)continue;if(b>c)swap(b,c);++epoch;
      U word=xs[g]^(1ull<<b)^(1ull<<c);vector<int> delta;
      auto visit=[&](const vector<int>& ids){for(int id:ids)if(stamp[id]!=epoch){stamp[id]=epoch;bool before=masks[id]>>g&1,after=compatible(id/P,id%P,word,g);if(before!=after)delta.push_back(id);}};
      visit(change[b]);visit(change[c]);visit(two[b*D+c]);
      if(delta.empty())continue;
      for(int id:delta)setMask(id,masks[id]^(1u<<g));
      auto [nv,nm]=pricedMatching();
      if(nv<best){best=nv;bg=g;bb=b+D*(c+1);bm=move(nm);changes=delta;}
      for(int id:delta)setMask(id,masks[id]^(1u<<g));
     }
     if(bg>=0){any=true;xs[bg]^=1ull<<(bb%D);if(bb>=D)xs[bg]^=1ull<<(bb/D-1);for(int id:changes)setMask(id,masks[id]^(1u<<bg));value=best;matching=move(bm);}
    }
    if(!any)break;
   }
  }
  // Alternating exact matching and coordinate ordering: construction sorts
  // handles by commonality, so edge prices must use that same ordering.
  vector<int> prices(HC);for(int b=0;b<HC;b++)prices[b]=HC-b;
  long long bestJoint=LLONG_MAX;vector<int> bestMatching=matching;
  for(int pass=0;pass<8;pass++){
   WeightedMatching exact(P);
   for(int id:activeEdges){int i=id/P,j=id%P,value=0;
    for(int bit=0;bit<HC;bit++)if(dif[i][j]>>(D+bit)&1)value+=prices[bit];
    for(int bit=0;bit<HP;bit++)if(dif[i][j]>>(D+HC+bit)&1)value+=HC;
    exact.edge(i,j,100000-value);
   }
   auto mt=exact.solve(Q);int count=0;for(int i=0;i<P;i++)count+=mt[i]>i;
   if(count!=Q)break;
   vector<int> freq(HC),ranks(HC);iota(ranks.begin(),ranks.end(),0);long long value=0;
   for(int i=0;i<P;i++)if(mt[i]>i){U diff=dif[i][mt[i]];
    for(int bit=0;bit<HC;bit++)freq[bit]+=int(diff>>(D+bit)&1);
    value+=HC*popcount(diff>>(D+HC));
   }
   stable_sort(ranks.begin(),ranks.end(),[&](int a,int b){return freq[a]<freq[b];});
   for(int j=0;j<HC;j++)value+=(HC-j)*freq[ranks[j]];
   if(value<bestJoint){bestJoint=value;bestMatching=mt;}
   vector<int> np(HC);for(int j=0;j<HC;j++)np[ranks[j]]=HC-j;
   if(np==prices)break;prices=move(np);
  }
  matching=move(bestMatching);
  ans.x=xs;
  for(int i=0;i<P;i++)for(int j=i+1;j<P;j++)allowed[i][j]=allowed[j][i]=masks[i*P+j];
  vector<array<int,3>> edges;for(int i=0;i<P;i++)if(matching[i]>i)edges.push_back({edgeCost[i][matching[i]],i,matching[i]});sort(edges.begin(),edges.end());vector<int> used(P),load(G),v;
  for(int q=0;q<Q;q++){int i=edges[q][1],j=edges[q][2];v.push_back(i);v.push_back(j);used[i]=used[j]=true;}for(int i=0;i<P;i++)if(!used[i])v.push_back(i);
  for(int q=0;q<Q;q++){int i=v[2*q],j=v[2*q+1],b=-1;for(int g=0;g<G;g++)if(allowed[i][j]>>g&1){int n=2*((G+HP-1-g%HP)/HP);if(b<0||n*100+load[g]<2*((G+HP-1-b%HP)/HP)*100+load[b])b=g;}ans.pairs.push_back({i,j});ans.group.push_back(b);load[b]++;}
  ans.singles.assign(v.begin()+2*Q,v.end());
#ifdef LOCAL
  int dd=0,hh=0,ec=0;for(auto p:ans.pairs){dd+=popcount(dif[p[0]][p[1]]&data);hh+=popcount((dif[p[0]][p[1]]>>D)&((1ull<<HC)-1));}for(int i=0;i<P;i++)for(int j=i+1;j<P;j++)ec+=allowed[i][j]!=0;
  cerr<<"pairs="<<Q<<" datahd="<<double(dd)/Q<<" handlehd="<<double(hh)/Q<<" edges="<<ec<<"\n";
#endif
  return ans;
 }
};
struct Edge{int to,rev,cap,cost;};
struct Design {
 int d=0,hc=0,hp=0,M=0;bool valid=false;
 vector<int> win,bank,weight,itemSheet,itemPalette;
 vector<U> menu,cov,col;
};
Design construct(const vector<U>& raw,int width,int privateBanks,uint32_t seed){
 D=width;HP=privateBanks;HC=64-D-HP;
 vector<int> win(N);iota(win.begin(),win.end(),0);
 // Data uses the lower-entropy coordinates; independent handles remain balanced.
 int bias[N]{};for(int j=0;j<N;j++){for(U a:raw)bias[j]+=(a>>j&1)?1:-1;}
 stable_sort(win.begin(),win.end(),[&](int i,int j){return abs(bias[i])>abs(bias[j]);});
 vector<U> menu(P);for(int a=0;a<P;a++)for(int j=0;j<N;j++)menu[a]|=((raw[a]>>win[j])&1)<<j;
 FactorSearch search(menu,seed);Factors f;
 for(int M:{2*HP,2*HP+4,2*HP+8,2*HP+16}){f=search.greedy(M,48,2);
#ifdef LOCAL
 cerr<<"M="<<M<<" errors="<<f.errors<<"\n";
#endif
 if(f.errors==0)break;}
 if(f.errors)return Design{};
 int M=f.M,G=M/2,Q=f.pairs.size(),C=K-M;U dataMask=(1ull<<D)-1;
#ifndef SORTHANDLES
#define SORTHANDLES 1
#endif
 if(SORTHANDLES){vector<int> h(HC);iota(h.begin(),h.end(),0);int agree[64]{};for(auto p:f.pairs)for(int j=0;j<HC;j++)agree[j]+=!((menu[p[0]]^menu[p[1]])>>(D+j)&1);stable_sort(h.begin(),h.end(),[&](int i,int j){return agree[i]>agree[j];});auto old=win;for(int j=0;j<HC;j++)win[D+j]=old[D+h[j]];U mask=((1ull<<HC)-1)<<D;for(U &a:menu){U b=a&~mask;for(int j=0;j<HC;j++)b|=((a>>(D+h[j]))&1)<<(D+j);a=b;}}
 vector<vector<int>> groups;vector<int> pg;
 for(int q=0;q<Q;q++){groups.push_back({f.pairs[q][0],f.pairs[q][1]});pg.push_back(f.group[q]);}
 for(int a:f.singles){groups.push_back({a});pg.push_back(-1);}
 assert((int)groups.size()==C);
 vector<U> common(C,~0ull);for(int c=0;c<C;c++)for(int a:groups[c])common[c]&=~(menu[a]^menu[groups[c][0]]);
 vector<int> cap(HC,1);for(int i=HC;i<C/2;i++){int b=0;for(int j=1;j<HC;j++)if(4*cap[j]-j<=4*cap[b]-b)b=j;cap[b]++;}
 int source=C+2*HC,sink=source+1,V=sink+1;vector<vector<Edge>> graph(V);
 auto add=[&](int a,int b,int capacity,int cost){graph[a].push_back({b,(int)graph[b].size(),capacity,cost});graph[b].push_back({a,(int)graph[a].size()-1,0,-cost});};
 for(int c=0;c<C;c++){add(source,c,1,0);for(int b=0;b<HC;b++)if(common[c]>>(D+b)&1){int z=2*b+int(menu[groups[c][0]]>>(D+b)&1);U prefix=((1ull<<(b+1))-1)<<D;int covered=popcount(common[c]&prefix);add(c,C+z,1,int(groups[c].size())*(2*cap[b]-1-covered));}}
 for(int b=0;b<HC;b++)for(int bit=0;bit<2;bit++)add(C+2*b+bit,sink,cap[b],0);
 for(int flow=0;flow<C;flow++){
  vector<int> dist(V,1000000),pa(V),pe(V),inq(V);queue<int> q;dist[source]=0;q.push(source);inq[source]=1;
  while(!q.empty()){int x=q.front();q.pop();inq[x]=0;for(int i=0;i<(int)graph[x].size();i++){auto e=graph[x][i];if(e.cap&&dist[e.to]>dist[x]+e.cost){dist[e.to]=dist[x]+e.cost;pa[e.to]=x;pe[e.to]=i;if(!inq[e.to]){q.push(e.to);inq[e.to]=1;}}}}
  if(dist[sink]==1000000)return Design{};
  for(int x=sink;x!=source;x=pa[x]){auto &e=graph[pa[x]][pe[x]];--e.cap;++graph[x][e.rev].cap;}
 }
 vector<vector<int>> bins(2*HC);for(int c=0;c<C;c++)for(auto e:graph[c])if(e.to>=C&&e.to<C+2*HC&&!e.cap)bins[e.to-C].push_back(c);
 vector<vector<int>> ring(HC);vector<int> groupBank(C),itemGroup(P);
  for(int b=0;b<HC;b++)for(int j=0;j<2*cap[b];j++){int c=bins[2*b+(j&1)][j/2];ring[b].push_back(c);groupBank[c]=b;for(int a:groups[c])itemGroup[a]=c;}
   // Incremental stationary-cost layout search, including capacity transfers.
   vector<array<int,3>> counts(HC);
   auto category=[&](int c,int home,int b,int bit){
    if(home==b)return -1;
    if(home>b&&(common[c]>>(D+b)&1))return 2;
    return int(menu[groups[c][bit]]>>(D+b)&1);
   };
   for(int c=0;c<C;c++)for(int b=0;b<HC;b++)for(int t=0;t<(int)groups[c].size();t++){
    int k=category(c,groupBank[c],b,t);if(k>=0)counts[b][k]++;
   }
   auto expectedBank=[&](int b){
    const double ip=1./P;int n=ring[b].size(),W=0;
    for(int c:ring[b])W+=groups[c].size();
    const auto& Uc=counts[b];
    double alpha[2]={Uc[1]*ip,Uc[0]*ip},den[2]={W*ip+alpha[0],W*ip+alpha[1]};
    double injection[192],prob[192];fill(injection,injection+n,0.);
    for(int j=0;j<n;j++){int w=groups[ring[b][j]].size(),front=Uc[j&1]+(w*n>W?Uc[2]:0);injection[j]+=w*front*ip*ip;injection[(j+1)%n]+=w*(P-W-front)*ip*ip;}
    double slope=1,intercept=0;for(int j=0;j<n;j++){double a=alpha[(j&1)^1]/den[j&1],z=injection[j]/den[j&1];slope*=a;intercept=a*intercept+z;}
    double previous=intercept/(1-slope);
    for(int j=0;j<n;j++){prob[j]=(alpha[(j&1)^1]*previous+injection[j])/den[j&1];previous=prob[j];}
     int Wp[200];double A=0;Wp[0]=0;
     for(int j=0;j<n;j++){int w=groups[ring[b][j]].size();Wp[j+1]=Wp[j]+w;A+=double(w)*j;}
     auto F=[&](int h){return A-double(h)*W+double(n)*Wp[h];};
     double total=0,t2=0,t3=0;
     for(int h=0;h<n;h++){total+=prob[h]*alpha[h&1];t2+=prob[h]*F(h);int wh=Wp[h+1]-Wp[h];t3+=wh*(F(h+1==n?0:h+1)-double(wh)*(n-1));}
     total+=ip*t2+ip*ip*t3;
    return total;
   };
   auto relocate=[&](int c,int from,int to){
    for(int b=min(from,to);b<=max(from,to);b++)for(int t=0;t<(int)groups[c].size();t++){
     int old=category(c,from,b,t),now=category(c,to,b,t);
     if(old>=0)counts[b][old]--;if(now>=0)counts[b][now]++;
    }
    groupBank[c]=to;
   };
#ifndef RINGIT
#define RINGIT 800000
#endif
   mt19937 ringRng(seed^958721);vector<double> bankCost(HC);
   double value=0;for(int b=0;b<HC;b++){bankCost[b]=expectedBank(b);value+=bankCost[b];}
   double bestValue=value;auto bestRing=ring;auto bestWin=win;auto bestMenu=menu;auto bestCommon=common;
   int iterations=0;
    for(int it=0;it<RINGIT;it++){
     iterations=it+1;
    if(it%128==0&&expired())break;
    int b=ringRng()%HC,c=ringRng()%HC;
     if(it%128==0){
      b=ringRng()%(HC-1);c=b+1;
      auto swapBits=[&](U x){U d=((x>>(D+b))^(x>>(D+c)))&1;return x^(d<<(D+b))^(d<<(D+c));};
      auto exchange=[&](){
       swap(win[D+b],win[D+c]);
       for(U &x:menu)x=swapBits(x);
       for(U &x:common)x=swapBits(x);
       swap(ring[b],ring[c]);
       for(int x:ring[b])groupBank[x]=b;
       for(int x:ring[c])groupBank[x]=c;
       for(int k:{b,c}){
        counts[k]={0,0,0};
        for(int x=0;x<C;x++)for(int t=0;t<(int)groups[x].size();t++){
         int z=category(x,groupBank[x],k,t);if(z>=0)counts[k][z]++;
        }
       }
      };
      exchange();double vb=expectedBank(b),vc=expectedBank(c),delta=vb+vc-bankCost[b]-bankCost[c];
      double temp=.012*pow(.0001,double(it)/RINGIT);
      if(delta<=0||generate_canonical<double,32>(ringRng)<exp(-delta/temp)){
       value+=delta;bankCost[b]=vb;bankCost[c]=vc;
      }else exchange();
      if(value<bestValue){bestValue=value;bestRing=ring;bestWin=win;bestMenu=menu;bestCommon=common;}
      continue;
     }
     bool transfer=(ringRng()%4==0)&&b!=c&&ring[b].size()>2&&ring[c].size()<16;
    int i=ringRng()%ring[b].size(),j=ringRng()%ring[c].size();
    auto oldB=ring[b],oldC=ring[c];
    vector<array<int,3>> moves;
    if(transfer){
     i&=~1;j&=~1;int a=ring[b][i],z=ring[b][i+1];
     if(!(common[a]>>(D+c)&1)||!(common[z]>>(D+c)&1))continue;
     if((menu[groups[a][0]]>>(D+c)&1)||(menu[groups[z][0]]>>(D+c)&1)!=1)continue;
     ring[b].erase(ring[b].begin()+i,ring[b].begin()+i+2);
     ring[c].insert(ring[c].begin()+j,{a,z});moves={{a,b,c},{z,b,c}};
    }else{
     if(b==c&&i==j)continue;
     int a=ring[b][i],z=ring[c][j];
     if(!(common[a]>>(D+c)&1)||!(common[z]>>(D+b)&1))continue;
     if(int(menu[groups[a][0]]>>(D+c)&1)!=(j&1)||int(menu[groups[z][0]]>>(D+b)&1)!=(i&1))continue;
     swap(ring[b][i],ring[c][j]);moves={{a,b,c},{z,c,b}};
    }
    for(auto m:moves)relocate(m[0],m[1],m[2]);
    int lo=min(b,c),hi=max(b,c);double delta=0;vector<double> costs;
    for(int k=lo;k<=hi;k++){double v=expectedBank(k);costs.push_back(v);delta+=v-bankCost[k];}
    double temp=.012*pow(.0001,double(it)/RINGIT);
    if(delta<=0||generate_canonical<double,32>(ringRng)<exp(-delta/temp)){
     value+=delta;for(int k=lo;k<=hi;k++)bankCost[k]=costs[k-lo];
    }else{
     ring[b]=oldB;if(c!=b)ring[c]=oldC;
     for(auto m:moves)relocate(m[0],m[2],m[1]);
    }
    if(value<bestValue){bestValue=value;bestRing=ring;bestWin=win;bestMenu=menu;bestCommon=common;}
   }
   
#ifdef PROFILE
 fprintf(stderr,"PROF ring seed=%u d=%d iterations=%d objective=%.9f\n",seed,D,iterations,bestValue);
#endif
 ring=bestRing;win=bestWin;menu=bestMenu;common=bestCommon;for(auto &v:bins)v.clear();for(int b=0;b<HC;b++){cap[b]=ring[b].size()/2;for(int j=0;j<(int)ring[b].size();j++)bins[2*b+(j&1)].push_back(ring[b][j]);}
  vector<U> cov(K),col(K);vector<int> bank(K),weight(K),itemSheet(P),itemPalette(P,-1),paletteSheet(G*2);
 vector<vector<int>> paletteRing(HP);
 int next=0;
 for(int b=0;b<HP;b++)for(int g=b;g<G;g+=HP)for(int bit=0;bit<2;bit++){
  int s=next++;bank[s]=HC+b;paletteSheet[2*g+bit]=s;paletteRing[b].push_back(s);cov[s]=dataMask|(1ull<<(D+HC+b));col[s]=(bit?~f.x[g]:f.x[g])&dataMask;col[s]|=U(bit)<<(D+HC+b);weight[s]=1;
 }
 for(int b=0;b<HC;b++)for(int j=0;j<2*cap[b];j++){
  int c=bins[2*b+(j&1)][j/2],s=next++;bank[s]=b;weight[s]=groups[c].size();U mainPrefix=((1ull<<(b+1))-1)<<D;U paletteMask=~0ull<< (D+HC);cov[s]=common[c]&(dataMask|mainPrefix|paletteMask);col[s]=menu[groups[c][0]]&cov[s];
  for(int a:groups[c]){itemSheet[a]=s;if(pg[c]>=0){int g=pg[c],pb=g%HP;U mask=(menu[groups[c][0]]^menu[groups[c][1]])&(dataMask|(1ull<<(D+HC+pb)));int bit=popcount((menu[a]^f.x[g])&mask)?1:0;assert(((menu[a]^(bit?~f.x[g]:f.x[g]))&mask)==0);itemPalette[a]=paletteSheet[2*g+bit];}}
 }
 assert(next==K);
 return Design{D,HC,HP,M,true,move(win),move(bank),move(weight),move(itemSheet),move(itemPalette),move(menu),move(cov),move(col)};
}
// Main helpers stay below the palette block: their data cannot leak through
// holes of the active common card. Every ordinary bank ring alternates colours
// at its own handle, so one head rotation fixes one exposed bad handle.
long long serve(const Design& z,int R,bool simulate){
 D=z.d;HC=z.hc;HP=z.hp;int M=z.M;
 const auto &cov=z.cov,&col=z.col,&menu=z.menu;
 const auto &bank=z.bank,&weight=z.weight,&itemSheet=z.itemSheet,&itemPalette=z.itemPalette;
  int bankWeight[64]{},bankCount[64]{};for(int s=M;s<K;s++){bankWeight[bank[s]]+=weight[s];bankCount[bank[s]]++;}
 mt19937 synthetic(streamSeed);int previous=-1;long long operations=0;
 vector<int> order(K);iota(order.begin(),order.end(),0);int active=-1;vector<int> helpers;
 long long totalMain=0,totalPalette=0,totalRepair=0,totalHelper=0;
  long long policyTrials=0,forecastTrials=0,uniqueTrials=0,resetCount=0;
   int round=0;bool forecasting=false;
  bool thresholdRelevant=false;
   struct RepairMemo {vector<int> begin,helpersBegin,end,helpersEnd;vector<pair<int,int>> ops;int mode,act;};
   vector<RepairMemo> repairMemo;
   auto process=[&](int a,int policy,bool &valid) -> vector<pair<int,int>> {
    bool retain=policy>=6;if(retain)policy-=6;
    bool normalize=retain&&policy>=6;if(normalize){retain=false;policy-=6;}
    try {
   valid=true;
   int wanted=itemSheet[a],wantedPalette=itemPalette[a];vector<pair<int,int>> out;
  auto move=[&](int s,int dest){
   if(dest<0||dest>=K)throw 1;
   if(order[dest]==s)return;
   if(!simulate){U covered=0;bool visible=false;for(int x:order){if(x==s){visible=(cov[x]&~covered)!=0;break;}covered|=cov[x];}if(!visible)throw 1;}
#ifdef LOCAL
   if(policy==0&&!valid&&!forecasting){cerr<<"invisible move round="<<round<<" sheet="<<s<<" dest="<<dest<<"\n";assert(false);}
#endif
   auto it=find(order.begin(),order.end(),s);order.erase(it);order.insert(order.begin()+dest,s);out.push_back({s,dest});};
  auto rotate=[&](int s){int last=-1;for(int i=0;i<K;i++)if(bank[order[i]]==bank[s])last=i;move(s,last);};
  auto restore=[&](int s){int b=bank[s];bool front;
    if(wanted==s)front=true;
    else if((cov[wanted]>>(D+b))&1){front=weight[s]*bankCount[b]>bankWeight[b];}
    else front=!((col[s]^menu[a])>>(D+b)&1);
     if(policy==5)front=true;
    if(front){int first=-1;for(int i=0;i<K;i++)if(order[i]!=s&&bank[order[i]]==b){first=i;break;}move(s,first-1);}else rotate(s);
  };
  // An independently legal normalized option is retained alongside lazy cache
  // transitions. It avoids paying a K-move reset after a trapped cache state.
  if(normalize){
   if(active>=0){helpers.push_back(active);active=-1;}
   vector<int> pending(K);for(int s:helpers)pending[s]=1;
   while(!helpers.empty()){
    int h=-1;for(int s:order)if(pending[s]){h=s;break;}
    if(h<0)throw 1;restore(h);pending[h]=0;
    helpers.erase(find(helpers.begin(),helpers.end(),h));
   }
  }
  int recycled=-1;
  if(active>=0&&retain){helpers.push_back(active);active=-1;}
  if(active>=0){
   int s=active,bs=bank[s];U hm=((1ull<<HC)-1)<<D;
   U wrong=(col[s]^menu[a])&cov[s]&~cov[wanted]&hm;
   int start=wrong?64-countl_zero(wrong)-D:0;
   if(cov[s]>>(D+bank[wanted])&1)start=max(start,bank[wanted]+1);
   U bg=0,cc=0;for(int t:order)if(t!=s){bg|=col[t]&~cc;cc|=cov[t];}
   U useful=(bg^menu[a])&cov[s]&~cov[wanted]&hm;
   int usefulness=popcount(useful&(~0ull<<(D+start)));
    if(start<=bs&&usefulness==2)thresholdRelevant=true;
    if(start<=bs&&usefulness>=reuseThreshold){
    int dest=-1;for(int i=1;i<K;i++)if(bank[order[i]]<HC&&bank[order[i]]>=start&&find(helpers.begin(),helpers.end(),order[i])==helpers.end()){dest=i-1;break;}
    if(dest<0)throw 1;move(s,dest);recycled=s;
   }else restore(s);
   totalMain++;active=-1;
  }
  // A cache entry is invalid only when one of its ACTUALLY VISIBLE pixels is
  // wrong.  Holes, earlier bank heads and the incoming active card can shield
  // all of its other pixels.  Remove entries lazily as they become exposed.
  if(recycled>=0)helpers.push_back(recycled);
  U handleMask=((1ull<<HC)-1)<<D;
  vector<int> cached(K);for(int s:helpers)cached[s]=1;
   vector<int> protect(K);int protectedCount=0;
   while(true){
    int remove=-1;U key=1ull<<(D+bank[wanted]);
   for(int s:order)if(cov[s]&key){if(cached[s]&&s!=wanted)remove=s;break;}
   if(remove<0){
    U covered=cov[wanted]|~handleMask;
    for(int s:order){U visible=cov[s]&~covered;covered|=cov[s];
      if(cached[s]&&((col[s]^menu[a])&visible)){
       if(protect[s])continue;
       if(policy && (policy==2 || policy==4 || protectedCount==0)){protect[s]=1;protectedCount++;continue;}
       remove=s;break;
      }
    }
   }
   if(remove<0)break;
   int s=remove,bs=bank[s];
   U wrong=(col[s]^menu[a])&cov[s]&~cov[wanted]&handleMask;
   int start=wrong?64-countl_zero(wrong)-D:0;
   if(cov[s]>>(D+bank[wanted])&1)start=max(start,bank[wanted]+1);
   U bg=0,cc=0;for(int t:order)if(t!=s){bg|=col[t]&~cc;cc|=cov[t];}
   U useful=(bg^menu[a])&cov[s]&~cov[wanted]&handleMask;
   bool reused=false;
   int usefulness=popcount(useful&(~0ull<<(D+start)));
    if(start<=bs&&usefulness==2)thresholdRelevant=true;
    if(start<=bs&&usefulness>=reuseThreshold){
    int from=find(order.begin(),order.end(),s)-order.begin(),dest=-1;
    for(int i=0;i<K;i++)if(order[i]!=s&&!cached[order[i]]&&bank[order[i]]<HC&&bank[order[i]]>=start){dest=i-(from<i);break;}
    if(dest<0)throw 1;move(s,dest);reused=true;
   }
   if(!reused){restore(s);cached[s]=0;helpers.erase(find(helpers.begin(),helpers.end(),s));}
   totalHelper++;
  }
  if(cached[wanted]){cached[wanted]=0;helpers.erase(find(helpers.begin(),helpers.end(),wanted));}
  int b=bank[wanted];
  for(int guard=0;;guard++){if(guard>=K)throw 1;int h=-1;for(int s:order)if(bank[s]==b){h=s;break;}if(h==wanted)break;rotate(h);totalMain++;}
  if(wantedPalette>=0){
   U missing=((1ull<<D)-1)&~cov[wanted];int rank[64]{},bestCost=100000,chosen=-1;
   for(int i=0;i<K;i++){int s=order[i];if(bank[s]<HC)continue;int b=bank[s];int steps=rank[b]++;
    if((col[s]^menu[a])&missing)continue;
    U key=1ull<<(D+b);if(!(cov[wanted]&key)&&((col[s]^menu[a])&key))continue;
    int cost=steps+(i!=0);if(cost<bestCost){bestCost=cost;chosen=s;}
   }
   if(chosen<0)throw 1;wantedPalette=chosen;int pb=bank[wantedPalette];
   while(true){int h=-1;for(int s:order)if(bank[s]==pb){h=s;break;}if(h==wantedPalette)break;rotate(h);totalPalette++;}
   move(wantedPalette,0);totalPalette++;
  }
  active=wanted;bool raised=false;
  int memoMode=(policy>=3)*2+(policy!=0)+8*protectedCount;
   vector<int> memoBegin,memoHelpers;int memoOps=out.size();
   if(!simulate){
    for(const auto& m:repairMemo)if(m.mode==memoMode&&m.act==active&&m.begin==order&&m.helpersBegin==helpers){
     order=m.end;helpers=m.helpersEnd;out.insert(out.end(),m.ops.begin(),m.ops.end());return out;
    }
    memoBegin=order;memoHelpers=helpers;
   }
  vector<int> isHelper(K);for(int s:helpers)isHelper[s]=1;
  struct HeadList {int a[K],n=0;void push_back(int s){a[n++]=s;}int size()const{return n;}bool empty()const{return !n;}int operator[](int i)const{return a[i];}};HeadList heads[64];for(int s:order)if(s!=active&&bank[s]<HC&&!isHelper[s])heads[bank[s]].push_back(s);
  U shown=0,covered=0;for(int s:order){shown|=col[s]&~covered;covered|=cov[s];}
  shown=(shown&~cov[active])|col[active];
  int owner[64];fill(owner,owner+64,-1);U seen=0;for(int s:order){U mask=(cov[s]&~seen)>>D;while(mask){int b=countr_zero(mask);mask&=mask-1;owner[b]=s;}seen|=cov[s];}
  int bad[HC]{};bool exposed[HC]{},available[HC]{};for(int b=0;b<HC;b++){exposed[b]=!(cov[active]>>(D+b)&1);available[b]=!heads[b].empty()&&owner[b]==heads[b][0];bad[b]=exposed[b]&&((shown^menu[a])>>(D+b)&1);}
  struct Plan{int start=-1,steps=0,sheet=-1,lower=-1,lowerSteps=0;};double dp[HC+1];Plan choice[HC+1];fill(dp,dp+HC+1,1e9);dp[0]=0;
  U badMask=0,expMask=0,cm[K]{},wm[K]{};
  for(int b=0;b<HC;b++){badMask|=U(bad[b])<<b;expMask|=U(exposed[b])<<b;}
  for(int s=M;s<K;s++){cm[s]=(cov[s]>>D)&((1ull<<HC)-1);wm[s]=((col[s]^menu[a])>>D)&cm[s]&expMask;}
  for(int b=0;b<HC;b++){
    dp[b+1]=dp[b]+(bad[b]&&!available[b]?1e6:bad[b]);choice[b+1]={b,0,-1};if(!available[b])continue;
   for(int q=0;q<(int)heads[b].size();q++){int s=heads[b][q];if(exposed[b]&&((col[s]^menu[a])>>(D+b)&1))continue;double cost=q+1.5;
    for(int t=b;t>=0;t--){if(exposed[t]){if(cov[s]>>(D+t)&1){if((col[s]^menu[a])>>(D+t)&1)break;}else cost+=bad[t];}
     if(dp[t]+cost<dp[b+1]-1e-9){dp[b+1]=dp[t]+cost;choice[b+1]={t,q,s};}
     if(!simulate){
      U interval=((1ull<<(b+1))-1)&(~0ull<<t);
      U need=badMask&interval&~cm[s];
      if(popcount(need)<2)continue;
      for(int c=t;c<b;c++)if(available[c])for(int lq=0;lq<min(3,int(heads[c].size()));lq++){
       int l=heads[c][lq];if(wm[l]&interval&~cm[s])continue;
       double delta=lq+1.5-popcount(need&cm[l]);
       if(delta<0&&dp[t]+cost+delta<dp[b+1]-1e-9){dp[b+1]=dp[t]+cost+delta;choice[b+1]={t,q,s,l,lq};}
      }
     }
    }
   }
  }
   // Search layered overlays, not just disjoint intervals. Earlier overlays
   // can shield bad pixels of later ones, and holes can interleave arbitrarily.
    if(protectedCount)dp[HC]=1e9;
    // Natural shields include the cached overlays already above an insertion
    // boundary. The front boundary can also shield an invalid retained cache.
    U natural[64]{};
    for(int t=0;t<HC;t++){
     if(policy==0||t==0)continue;
     U shield=0;
     for(int s:order){
      if(s!=active&&bank[s]<HC&&!isHelper[s]&&bank[s]>=t)break;
      shield|=(cov[s]>>D)&((1ull<<HC)-1);
     }
     natural[t]=shield;
    }
    struct Layer {int sheet,steps,start;};
   vector<Layer> layered; U layeredFix=0;
       if(policy<3){
if(!simulate && (!forecasting||FULLFORECAST) && badMask){
    struct State { U shield=0,used=0,fix=0; double cost=0; vector<Layer> layers; };
     vector<State> beam(1); State bestState; double bestValue=1e9;
     U unavailable=0;for(int b=0;b<HC;b++)if(!available[b])unavailable|=1ull<<b;
     if(!(badMask&unavailable)){bestValue=popcount(badMask);bestState.fix=badMask;}
    struct Candidate {int s,q,b; U cover,wrong;}; vector<Candidate> candidates;
    for(int b=0;b<HC;b++)if(available[b])for(int q=0;q<(int)heads[b].size();q++){
     int s=heads[b][q];if(q+1.5>=popcount(badMask)+.01)continue;
     candidates.push_back({s,q,b,cm[s],wm[s]});
    }
    for(int depth=0;depth<24&&!beam.empty();depth++){
     vector<State> next;
     for(const State& st:beam){
      U remaining=badMask&~st.shield;
       double upper=st.cost+popcount(remaining);
       if(!(remaining&unavailable)&&upper<bestValue-1e-9){bestValue=upper;bestState=st;bestState.fix|=remaining;}
      if(!remaining||st.cost+1>=bestValue)continue;
      int t=countr_zero(remaining); U shield=st.shield|((1ull<<t)-1);
      // Commit the first remaining bit to its ordinary bank head.
       if(available[t]){
        State skip=st;skip.shield=shield|(1ull<<t);skip.fix|=1ull<<t;skip.cost++;
        next.push_back(std::move(skip));
       }
      for(const Candidate& c:candidates){
        if(c.b<t||(st.used>>c.b&1)||(c.wrong&~(shield|natural[t])))continue;
        U effective=c.cover&~natural[t];
        U gain=remaining&effective;int saved=popcount(gain);
       if(saved==0||c.q+1.5>saved+1.01)continue;
       State ns=st;ns.shield=shield|effective;ns.used|=1ull<<c.b;ns.cost+=c.q+1.5;
       if(ns.cost>=bestValue)continue;
       ns.layers.push_back({c.s,c.q,t});next.push_back(std::move(ns));
      }
     }
     sort(next.begin(),next.end(),[&](const State& a,const State& b){
      double x=a.cost+popcount(badMask&~a.shield),y=b.cost+popcount(badMask&~b.shield);
      if(x!=y)return x<y;return a.cost<b.cost;
     });
     beam.clear();
     for(auto& ns:next){
      bool duplicate=false;for(const auto& st:beam)if(st.shield==ns.shield&&st.used==ns.used){duplicate=true;break;}
      if(!duplicate){beam.push_back(std::move(ns));if(beam.size()==BEAMWIDTH)break;}
     }
    }
     if(bestValue<dp[HC]-1e-9){layered=std::move(bestState.layers);layeredFix=bestState.fix;}
     else if(protectedCount){valid=false;return out;}
   }
}else{
if(!simulate && (!forecasting||FULLFORECAST) && badMask){
     // Pick layers in physical top-to-bottom order. Every lower insertion
     // protects all preceding coordinates for free; unlike the old search,
     // the first bad coordinate need not be fixed before choosing a layer.
     struct LayerState {U shield=0,used=0,fix=0;double cost=0;int start=0;vector<Layer> layers;};
     struct Candidate {int s,q,b;U cover,wrong;};vector<Candidate> candidates;
     for(int b=0;b<HC;b++)if(available[b])for(int q=0;q<(int)heads[b].size();q++){
      int s=heads[b][q];if(q+1.5>popcount(badMask)+.01)continue;
      candidates.push_back({s,q,b,cm[s],wm[s]});
     }
     vector<LayerState> beam(1);LayerState bestState;double bestValue=1e9;
     U unavailable=0;for(int b=0;b<HC;b++)if(!available[b])unavailable|=1ull<<b;
     for(int depth=0;depth<BEAMDEPTH&&!beam.empty();depth++){
      vector<LayerState> next;
      for(const auto& st:beam){
       U remaining=badMask&~st.shield;
       double upper=st.cost+popcount(remaining);
       if(!(remaining&unavailable)&&upper<bestValue-1e-9){bestValue=upper;bestState=st;bestState.fix|=remaining;}
       if(!remaining||st.cost+1>=bestValue)continue;
       for(const auto& c:candidates){
        if(st.used>>c.b&1)continue;
        int t=st.start;
        U wrong=c.wrong&~st.shield;
        if(wrong)t=max(t,64-countl_zero(wrong));
        if(t>c.b)continue;
        U prefix=(1ull<<t)-1;
        U skip=remaining&prefix;
        if(skip&unavailable)continue;
        U effective=c.cover&~natural[t]&~prefix;
        if((c.wrong&~(st.shield|prefix|natural[t])))continue;
        U gain=remaining&effective;int saved=popcount(gain);
        if(saved==0||c.q+1.5>saved+.01)continue;
        LayerState ns=st;
        ns.shield|=prefix|effective;ns.fix|=skip;ns.used|=1ull<<c.b;
        ns.cost+=popcount(skip)+c.q+1.5;ns.start=t;
        if(ns.cost>=bestValue)continue;
        ns.layers.push_back({c.s,c.q,t});next.push_back(std::move(ns));
       }
      }
      sort(next.begin(),next.end(),[&](const auto& x,const auto& y){
       double a=x.cost+popcount(badMask&~x.shield),b=y.cost+popcount(badMask&~y.shield);
       if(a!=b)return a<b;return x.cost<y.cost;
      });
      beam.clear();
      for(auto& ns:next){bool duplicate=false;for(const auto& st:beam)if(st.shield==ns.shield&&st.used==ns.used&&st.start==ns.start){duplicate=true;break;}
       if(!duplicate){beam.push_back(std::move(ns));if(beam.size()==BEAMWIDTH*5/4)break;}
      }
     }
     if(bestValue<dp[HC]-1e-9){layered=std::move(bestState.layers);layeredFix=bestState.fix;}
     else if(protectedCount){valid=false;return out;}
    }
}
   vector<pair<int,Plan>> plans;for(int b=HC;b>0;){plans.push_back({b-1,choice[b]});b=choice[b].start;}reverse(plans.begin(),plans.end());
  struct Fetch{int sheet=-1,steps=0,start=0,below=-1;};Fetch fetch[HC];bool fix[HC]{};
  for(auto [b,p]:plans){
   if(p.sheet<0){fix[b]=bad[b];continue;}
   U overlay=cov[p.sheet]|(p.lower>=0?cov[p.lower]:0);
   for(int j=p.start;j<b;j++)if(exposed[j]&&!(overlay>>(D+j)&1)&&bad[j])fix[j]=true;
   fetch[b]={p.sheet,p.steps,p.start,p.lower};
   if(p.lower>=0)fetch[bank[p.lower]]={p.lower,p.lowerSteps,p.start,-1};
  }
  vector<int> layerRank(K,-1);
  if(!layered.empty()){
   fill(fix,fix+HC,false);for(int b=0;b<HC;b++){fetch[b]=Fetch{};fix[b]=layeredFix>>b&1;}
   for(int i=0;i<(int)layered.size();i++){auto p=layered[i];fetch[bank[p.sheet]]={p.sheet,p.steps,p.start,-1};layerRank[p.sheet]=i;}
  }
  // Fetch every helper before any higher-prefix card can hide its handle.
  for(int b=0;b<HC;b++){
   if(b==bank[active]){move(active,0);raised=true;totalMain++;}
   if(fix[b]){
    if(heads[b].empty())throw 1;
     if((col[heads[b][0]]^menu[a])>>(D+b)&1){rotate(heads[b][0]);totalRepair++;}
    // Safety net: if the ring's colour alternation is disturbed (helpers or
    // overlays interleaved), one rotation may not flip the exposed bank bit.
    // Keep rotating the topmost ordinary card of that bank until it is right.
    if(!simulate&&!forecasting)for(int guard=0;guard<8;guard++){
     int h=-1;for(int s:order)if(bank[s]==b&&!isHelper[s]&&layerRank[s]<0){h=s;break;}
     if(h<0||!((col[h]^menu[a])>>(D+b)&1))break;
     rotate(h);totalRepair++;
    }
   }
   auto p=fetch[b];if(p.sheet<0)continue;
   for(int q=0;q<p.steps;q++){rotate(heads[b][q]);totalRepair++;}
   int dest=-1;
   if(p.below>=0)dest=find(order.begin(),order.end(),p.below)-order.begin();
   else for(int i=0;i<K;i++)if(order[i]!=active&&!isHelper[order[i]]&&bank[order[i]]<HC&&bank[order[i]]>=p.start){dest=i;break;}
    if(policy&&p.start==0)dest=0;
    if(layerRank[p.sheet]>=0)for(int i=0;i<K;i++)if(layerRank[order[i]]>layerRank[p.sheet]&&isHelper[order[i]]){dest=min(dest,i);break;}
   move(p.sheet,dest);helpers.push_back(p.sheet);isHelper[p.sheet]=1;totalHelper++;
  }
  if(!raised)throw 1;
  sort(helpers.begin(),helpers.end(),[&](int i,int j){return bank[i]<bank[j];});
  for(int pb=0;pb<HP;pb++)if(!(cov[active]>>(D+HC+pb)&1)){
    int head=-1;for(int s:order)if(bank[s]==HC+pb){head=s;break;}
    if((col[head]^menu[a])>>(D+HC+pb)&1){if(head==wantedPalette)throw 1;rotate(head);totalRepair++;}
  }
if(!simulate){shown=0;covered=0;for(int s:order){shown|=col[s]&~covered;covered|=cov[s];}if(shown!=menu[a]||out.size()>384)valid=false;
 if(valid)repairMemo.push_back({std::move(memoBegin),std::move(memoHelpers),order,helpers,vector<pair<int,int>>(out.begin()+memoOps,out.end()),memoMode,active});
}
#ifdef LOCAL
  if(policy==0&&!valid&&!forecasting){cerr<<"Wrong order "<<round<<" differing="<<popcount(shown^menu[a])<<"\n";assert(false);}
#endif
   return out;
   }catch(int){valid=false;return {};}
  };
   auto optimize=[&](const vector<int>& requestOrder, vector<int>& order, vector<pair<int,int>>& out,int a){
   // Optimize the emitted move sequence, not merely its high-level plan.
   // Delete operations whose removal still leaves every later move legal and
   // the final barcode exact; restart locally to expose dependent redundancy.
   if(!out.empty()){
    auto finishOrder=order;
    // Undo insertions to recover the state before this request. Each trial
    // below starts from the original order captured by the portfolio.
    auto replay=[&](const vector<int>& begin,const vector<pair<int,int>>& ops,vector<int>& end){
     end=begin;
     for(auto [sheet,dest]:ops){
      U covered=0;bool visible=false;
      for(int s:end){if(s==sheet){visible=bool(cov[s]&~covered);break;}covered|=cov[s];}
      if(!visible)return false;
      auto it=find(end.begin(),end.end(),sheet);end.erase(it);end.insert(end.begin()+dest,sheet);
     }
     U shown=0,covered=0;for(int s:end){shown|=col[s]&~covered;covered|=cov[s];}
     return shown==menu[a]&&end==finishOrder;
    };
    vector<int> final;
    for(int j=0;j<(int)out.size();){
     auto trial=out;trial.erase(trial.begin()+j);
     if(replay(requestOrder,trial,final)){
      out=std::move(trial);order=final;j=0;
     }else j++;
    }
   }
   // Recompile insertions by their relative final order. With each removed
   // operation, absolute destinations must change; the remaining operations
   // insert before the first final successor that will not be moved later.
   if(out.size()>1){
    const auto target=order;int rank[K];for(int i=0;i<K;i++)rank[target[i]]=i;
    auto compile=[&](const vector<pair<int,int>>& seq,vector<pair<int,int>>& result){
     auto state=requestOrder;int future[K]{};for(auto [s,d]:seq)future[s]++;
     int last=-1;for(int t:requestOrder)if(!future[t]){if(rank[t]<last)return false;last=rank[t];}
     result.clear();
     for(auto [s,unused]:seq){
      U seen=0;bool visible=false;
      for(int t:state){if(t==s){visible=bool(cov[t]&~seen);break;}seen|=cov[t];}
      if(!visible)return false;
      future[s]--;
      int right=-1;for(int i=rank[s]+1;i<K;i++)if(future[target[i]]==0){right=target[i];break;}
      state.erase(find(state.begin(),state.end(),s));
      int dest=right<0?K-1:int(find(state.begin(),state.end(),right)-state.begin());
      state.insert(state.begin()+dest,s);result.push_back({s,dest});
     }
     return state==target;
    };
    vector<pair<int,int>> improved;
    for(int j=0;j<(int)out.size();){
     auto seq=out;seq.erase(seq.begin()+j);
     if(compile(seq,improved)){out=improved;j=0;}else j++;
    }
   }
    // Compile the chosen transaction to a shorter legal permutation edit.
    // A longest common subsequence is stationary; each other sheet is inserted
    // only once, at its final position relative to stationary/finished sheets.
    if(out.size()>1){
     const auto target=order;
     int rank[K];for(int i=0;i<K;i++)rank[target[i]]=i;
     vector<int> tails,tailIndex,parent(K,-1);
     for(int i=0;i<K;i++){
      int k=lower_bound(tails.begin(),tails.end(),rank[requestOrder[i]])-tails.begin();
      parent[i]=k?tailIndex[k-1]:-1;
      if(k==(int)tails.size()){tails.push_back(rank[requestOrder[i]]);tailIndex.push_back(i);}
      else{tails[k]=rank[requestOrder[i]];tailIndex[k]=i;}
     }
     bool stationary[K]{};for(int i=tailIndex.back();i>=0;i=parent[i])stationary[requestOrder[i]]=true;
     if(K-(int)tails.size()<(int)out.size()){ 
      vector<int> pending;for(int s:requestOrder)if(!stationary[s])pending.push_back(s);
      int attempts=8;
      for(int attempt=0;attempt<attempts;attempt++){
       auto state=requestOrder;auto left=pending;bool fixed[K];copy(stationary,stationary+K,fixed);
       vector<pair<int,int>> compiled;
       while(!left.empty()){
        U covered=0;bool visible[K]{};for(int s:state){visible[s]=bool(cov[s]&~covered);covered|=cov[s];}
        int chosen=-1;double best=-1e9;
        for(int s:left)if(visible[s]){
         double key=attempt==0?-rank[s]:attempt==1?rank[s]:double(((s+1)*11939u+(compiled.size()+1)*317u+(attempt+1)*19217u)*2654435761u%65536);
         if(key>best){best=key;chosen=s;}
        }
        if(chosen<0)break;
        int right=-1;for(int i=rank[chosen]+1;i<K;i++)if(fixed[target[i]]){right=target[i];break;}
        auto it=find(state.begin(),state.end(),chosen);state.erase(it);
        int dest=right<0?K-1:int(find(state.begin(),state.end(),right)-state.begin());
        state.insert(state.begin()+dest,chosen);compiled.push_back({chosen,dest});fixed[chosen]=true;
        left.erase(find(left.begin(),left.end(),chosen));
       }
       if(left.empty()&&state==target){out=std::move(compiled);break;}
      }
     }
    }
   };
  // Palette compatibility depends only on the published design, not on the
  // changing stack. Cache it once rather than testing all M sheets for every
  // item in every continuation evaluation.
  vector<vector<int>> compatiblePalettes(P);
  for(int a=0;a<P;a++)if(itemPalette[a]>=0){
   int wanted=itemSheet[a];U missing=((1ull<<D)-1)&~cov[wanted];
   for(int s=0;s<M;s++)if(!((col[s]^menu[a])&missing)){
    U key=1ull<<(D+bank[s]);
    if(!(cov[wanted]&key)&&((col[s]^menu[a])&key))continue;
    compatiblePalettes[a].push_back(s);
   }
  }
  // Deterministic full-support bank-state continuation model.
  auto stateValue=[&](int current){
   int ranks[K]{},count[64]{},head[64];fill(head,head+64,-1);
   bool helper[K]{};for(int s:helpers)helper[s]=true;
   for(int s:order)if(s!=active&&!helper[s]){int b=bank[s];ranks[s]=count[b]++;if(head[b]<0)head[b]=s;}
   U ordinary=0;for(int b=0;b<HC+HP;b++)if(head[b]>=0)ordinary|=col[head[b]]&(1ull<<(D+b));
   const U hm=((1ull<<HC)-1)<<D;
   vector<int> orderedHelpers;for(int s:order)if(helper[s])orderedHelpers.push_back(s);
   double total=0;
   for(int a=0;a<P;a++)if(a!=current){
    int wanted=itemSheet[a],b=bank[wanted],bs=bank[active];U desired=menu[a];
    bool front;
    if(wanted==active)front=true;
    else if(cov[wanted]>>(D+bs)&1)front=weight[active]*bankCount[bs]>bankWeight[bs];
    else front=!((col[active]^desired)>>(D+bs)&1);
    U shown=ordinary;
    if(front)shown=(shown&~(1ull<<(D+bs)))|(col[active]&(1ull<<(D+bs)));
    double cost=1;
    if(wanted!=active&&!helper[wanted])cost+=ranks[wanted]+(front&&b==bs);
    U missing=((1ull<<D)-1)&~cov[wanted];
    if(itemPalette[a]>=0){
     int best=10000;
     for(int s:compatiblePalettes[a])best=min(best,ranks[s]+int(order[0]!=s));
     cost+=best;
    }
    U bad=(shown^desired)&~cov[wanted]&hm;
    U covered=cov[wanted];
    for(int s:orderedHelpers)if(s!=wanted){
     U visible=cov[s]&hm&~covered;
     U wrong=(col[s]^desired)&visible;
     if(wrong)cost+=.65;
     else {bad&=~visible;covered|=visible;}
    }
    cost+=.72*popcount(bad);
    total+=cost;
   }
   return total/(P-1)+.30*helpers.size();
  };
  auto relocate=[&](const vector<int>& requestOrder,vector<pair<int,int>>& out,int a){
#ifndef RELOCATE_COMPILE
#define RELOCATE_COMPILE 1
#endif
    if(!simulate&&RELOCATE_COMPILE&&out.size()>2&&out.size()<30){
     // Delete a repair and compensate by relocating an already fetched card.
     // Paint-mask screening enumerates every insertion destination; a compiler
     // proves the shorter transaction legal from the actual request state.
     struct Anchor {int sheet,right;};
     auto reconstruct=[&](const vector<int>& state,vector<int>& cache){
      cache.clear();int low=HC;bool paletteBelow=false;int ordinary[64]{};
      for(int i=K-1;i>=0;i--){int s=state[i];if(s==active)continue;
       if(bank[s]>=HC){paletteBelow=true;continue;}
       if(paletteBelow||bank[s]>low)cache.push_back(s);
       else {low=bank[s];ordinary[low]++;}
      }
      for(int b=0;b<HC;b++)if(!ordinary[b])return false;
      sort(cache.begin(),cache.end(),[&](int s,int t){return bank[s]<bank[t];});return true;
     };
     auto compileTarget=[&](const vector<Anchor>& seq,const vector<int>& target,
                           vector<pair<int,int>>& moves){
      int rank[K],future[K]{};for(int i=0;i<K;i++)rank[target[i]]=i;
      for(auto x:seq)future[x.sheet]++;
      int last=-1;for(int t:requestOrder)if(!future[t]){if(rank[t]<last)return false;last=rank[t];}
      auto state=requestOrder;moves.clear();
      for(auto x:seq){int s=x.sheet;U seen=0;bool visible=false;
       for(int t:state){if(t==s){visible=bool(cov[t]&~seen);break;}seen|=cov[t];}
       if(!visible)return false;future[s]--;
       int right=-1;for(int i=rank[s]+1;i<K;i++)if(!future[target[i]]){right=target[i];break;}
       int old=find(state.begin(),state.end(),s)-state.begin();state.erase(state.begin()+old);
       int d=right<0?K-1:int(find(state.begin(),state.end(),right)-state.begin());
       state.insert(state.begin()+d,s);if(d!=old)moves.push_back({s,d});
      }
      return state==target;
     };
     double currentValue=0;bool priced=false;int tested=0;
     for(int pass=0;pass<1;pass++){
      vector<Anchor> seq;auto state=requestOrder;
      for(auto [s,d]:out){state.erase(find(state.begin(),state.end(),s));
       seq.push_back({s,d==K-1?-1:state[d]});state.insert(state.begin()+d,s);}
      bool improved=false;
      for(int drop=0;drop<(int)seq.size()&&!improved;drop++){
       auto shorter=seq;shorter.erase(shorter.begin()+drop);auto base=requestOrder;
       bool anchored=true;
       for(auto x:shorter){base.erase(find(base.begin(),base.end(),x.sheet));
        int d=x.right<0?K-1:int(find(base.begin(),base.end(),x.right)-base.begin());
        if(d>=K){anchored=false;break;}base.insert(base.begin()+d,x.sheet);}
       if(!anchored)continue;
       bool used[K]{};
       for(int k=(int)shorter.size()-1;k>=0&&!improved;k--){
        int s=shorter[k].sheet;if(used[s])continue;used[s]=true;
        if(s<M||s==active||find(helpers.begin(),helpers.end(),s)==helpers.end())continue;
        auto rest=base;int old=find(rest.begin(),rest.end(),s)-rest.begin();rest.erase(rest.begin()+old);
        U pc[K]{},pv[K]{},sv[K]{};
        for(int i=0;i<K-1;i++){pc[i+1]=pc[i]|cov[rest[i]];pv[i+1]=pv[i]|(col[rest[i]]&~pc[i]);}
        for(int i=K-2;i>=0;i--)sv[i]=col[rest[i]]|(sv[i+1]&~cov[rest[i]]);
        vector<int> destinations;
        for(int d=0;d<K;d++)if(d!=old){
         if((pv[d]|(col[s]&~pc[d])|(sv[d]&~(pc[d]|cov[s])))!=menu[a])continue;
         if(d&&d<K-1&&bank[rest[d-1]]==bank[rest[d]]&&d!=old-1&&d!=old+1)continue;
         destinations.push_back(d);
        }
        stable_sort(destinations.begin(),destinations.end(),[&](int i,int j){return abs(i-old)<abs(j-old);});
        int local=0;
        for(int d:destinations){
         if(local++>=2||tested>=16)break;tested++;
         auto target=rest;target.insert(target.begin()+d,s);vector<int> cache;vector<pair<int,int>> moves;
         if(!reconstruct(target,cache)||!compileTarget(shorter,target,moves)||moves.size()>=out.size())continue;
         if(!priced){currentValue=out.size()+stateValue(a);priced=true;}
          auto savedOrder=order,savedHelpers=helpers;order=target;helpers=cache;
         double value=moves.size()+stateValue(a);
         if(value<currentValue-.5){out=std::move(moves);currentValue=value;improved=true;break;}
         order=std::move(savedOrder);helpers=std::move(savedHelpers);
        }
       }
      }
      if(!improved||tested>=16)break;
     }
    }
  };
  auto semanticCompile=[&](const vector<int>& requestOrder, vector<pair<int,int>>& out,int a){
   double best=out.size()+stateValue(a);
if(out.size()>1){
      // Bind moves to successors, then prune by exact display semantics.
      struct Anchored {int sheet,right;};vector<Anchored> sequence;
      auto physical=requestOrder;
      for(auto [s,d]:out){physical.erase(find(physical.begin(),physical.end(),s));
       int right=d==K-1?-1:physical[d];sequence.push_back({s,right});physical.insert(physical.begin()+d,s);}
      auto replay=[&](const vector<Anchored>& seq,vector<int>& result,vector<pair<int,int>>& moves,vector<int>& cache){
        int next[K+1],prev[K+1];
        auto init=[&](){next[K]=requestOrder[0];prev[K]=requestOrder.back();for(int i=0;i<K;i++){int s=requestOrder[i];prev[s]=i?requestOrder[i-1]:K;next[s]=i+1<K?requestOrder[i+1]:K;}};
        auto insert=[&](int s,int right){next[prev[s]]=next[s];prev[next[s]]=prev[s];if(right<0)right=K;next[prev[right]]=s;prev[s]=prev[right];next[s]=right;prev[right]=s;};
        init();for(auto [s,right]:seq)insert(s,right);
        U shown=0,covered=0;for(int s=next[K];s!=K&&covered!=~0ull;s=next[s]){shown|=col[s]&~covered;covered|=cov[s];}if(shown!=menu[a])return false;
        result.clear();for(int s=next[K];s!=K;s=next[s])result.push_back(s);
        cache.clear();int low=HC;bool paletteBelow=false;int ordinary[64]{};
        for(int i=K-1;i>=0;i--){int s=result[i];if(s==active)continue;if(bank[s]>=HC){paletteBelow=true;continue;}if(paletteBelow||bank[s]>low)cache.push_back(s);else{low=bank[s];ordinary[low]++;}}
        for(int b=0;b<HC;b++)if(!ordinary[b])return false;
        sort(cache.begin(),cache.end(),[&](int s,int t){return bank[s]<bank[t];});
        init();for(auto [s,right]:seq){U seen=0;int t=next[K];while(t!=s&&t!=K&&seen!=~0ull){seen|=cov[t];t=next[t];}if(t!=s||!(cov[s]&~seen))return false;insert(s,right);}
        auto physical=requestOrder;moves.clear();
        for(auto [s,right]:seq){int old=find(physical.begin(),physical.end(),s)-physical.begin();physical.erase(physical.begin()+old);int d=right<0?K-1:int(find(physical.begin(),physical.end(),right)-physical.begin());physical.insert(physical.begin()+d,s);if(d!=old)moves.push_back({s,d});}
        return true;
       };
auto originalOrder=order,originalHelpers=helpers;auto originalOut=out;
      vector<int> result,cache;vector<pair<int,int>> moves;bool changed=false;
      for(int j=0;j<(int)sequence.size();){
       auto trial=sequence;trial.erase(trial.begin()+j);
       if(replay(trial,result,moves,cache)){
        sequence=std::move(trial);order=result;helpers=cache;out=moves;changed=true;j=0;
       }else j++;
      }
      // Jointly redundant moves can be individually necessary: remove pairs
      // to cross that dependency barrier, then resume singleton elimination.
      for(int pass=0;changed&&pass<1;pass++){
       bool found=false;
       for(int j=0;j<(int)sequence.size()&&!found;j++)for(int k=j+1;k<(int)sequence.size();k++){
        auto trial=sequence;trial.erase(trial.begin()+k);trial.erase(trial.begin()+j);
        if(replay(trial,result,moves,cache)){
         sequence=std::move(trial);order=result;helpers=cache;out=moves;changed=found=true;break;
        }
       }
       if(!found)break;
      }
      if(changed){double value=out.size()+stateValue(a);
       if(value>best-1e-9){order=std::move(originalOrder);helpers=std::move(originalHelpers);out=std::move(originalOut);}
      }
     }
  };
  // Free successor optimization: a restoration's destination is not fixed.
  // Reinsert already-moved ordinary cards anywhere in their own bank, keeping
  // the current display and a legal transaction. This changes future retrieval
  // ranks without adding operations, unlike helper-only deletion/relocation.
  auto polishBanks=[&](const vector<int>& begin, vector<pair<int,int>>& ops,int a){
   if(ops.size()<2||ops.size()>32)return;
   int moved[K]{};for(auto [s,d]:ops)moved[s]++;
   bool helper[K]{};for(int s:helpers)helper[s]=true;
   auto compile=[&](const vector<int>& target, vector<pair<int,int>>& result){
    int rank[K],future[K]{};for(int i=0;i<K;i++)rank[target[i]]=i;
    for(auto [s,d]:ops)future[s]++;
    auto state=begin;result.clear();
    for(auto [s,unused]:ops){
     U seen=0;bool visible=false;
     for(int t:state){if(t==s){visible=bool(cov[t]&~seen);break;}seen|=cov[t];}
     if(!visible)return false;future[s]--;
     int right=-1;for(int i=rank[s]+1;i<K;i++)if(!future[target[i]]){right=target[i];break;}
     int old=find(state.begin(),state.end(),s)-state.begin();state.erase(state.begin()+old);
     int d=right<0?K-1:int(find(state.begin(),state.end(),right)-state.begin());
     state.insert(state.begin()+d,s);if(d!=old)result.push_back({s,d});
    }
    return state==target;
   };
   // Only retrieval ranks and the ordinary head colour change. Price them
   // exactly as the continuation surrogate, without a full all-menu scan for
   // every possible destination.
   double bitPrice[64][2]{};
   vector<int> orderedHelpers;for(int s:order)if(helper[s])orderedHelpers.push_back(s);
   const U hm=((1ull<<HC)-1)<<D;
   for(int next=0;next<P;next++)if(next!=a){
    int wanted=itemSheet[next],bs=bank[active];U desired=menu[next];
    U covered=cov[wanted];
    for(int s:orderedHelpers)if(s!=wanted){U visible=cov[s]&hm&~covered;if(!((col[s]^desired)&visible))covered|=visible;}
    bool front=wanted==active?true:((cov[wanted]>>(D+bs)&1)?weight[active]*bankCount[bs]>bankWeight[bs]:!((col[active]^desired)>>(D+bs)&1));
    if(front)covered|=1ull<<(D+bs);
    U exposed=hm&~covered;
    while(exposed){int b=countr_zero(exposed)-D;exposed&=exposed-1;bitPrice[b][int(desired>>(D+b)&1)^1]+=.72/(P-1);}
   }
   auto localValue=[&](const vector<int>& state,int b){
    double v=0;int rank=0,first[2]={K,K};
    for(int s:state)if(bank[s]==b&&s!=active&&!helper[s]){
     int bit=int(col[s]>>(D+b)&1);first[bit]=min(first[bit],rank);
     v+=double(weight[s])*rank/(P-1);rank++;
    }
    // Price entire same-colour runs, not just the current head mismatch.
    for(int bit=0;bit<2;bit++)v+=bitPrice[b][bit^1]*first[bit];
    return v;
   };
   double best=0;
   for(int s=0;s<K;s++)if(moved[s]&&s!=active&&bank[s]<HC&&!helper[s]){
    auto original=order;best=ops.size()+localValue(order,bank[s]);int old=find(order.begin(),order.end(),s)-order.begin();
    auto rest=order;rest.erase(rest.begin()+old);
    vector<int> destinations;
    for(int i=0;i<K-1;i++)if(bank[rest[i]]==bank[s]&&!helper[rest[i]]&&rest[i]!=active){destinations.push_back(i);destinations.push_back(i+1);}
    sort(destinations.begin(),destinations.end());destinations.erase(unique(destinations.begin(),destinations.end()),destinations.end());
    vector<int> bestOrder;vector<pair<int,int>> bestOps;
    for(int d:destinations)if(d!=old){
     auto target=rest;target.insert(target.begin()+d,s);
     U shown=0,seen=0;for(int t:target){shown|=col[t]&~seen;seen|=cov[t];}if(shown!=menu[a])continue;
     // Ordinary cards remain a monotone-bank suffix below all palettes.
     int last=-1;bool ordinary=false,ok=true;
     for(int t:target)if(t!=active&&!helper[t]){if(bank[t]>=HC){if(ordinary)ok=false;}else{ordinary=true;if(bank[t]<last)ok=false;last=bank[t];}}
     if(!ok)continue;
     double value=ops.size()+localValue(target,bank[s]);
     if(value>=best-1e-8)continue;
     vector<pair<int,int>> result;if(!compile(target,result)||result.size()>ops.size())continue;
     value=result.size()+value-ops.size();
     if(value<best-1e-8){best=value;bestOrder=move(target);bestOps=move(result);}
    }
    if(!bestOrder.empty()){order=move(bestOrder);ops=move(bestOps);}
   }
  };
  for(int r=0;r<R;r++){
   round=r;repairMemo.clear(); int a;
   if(simulate){a=synthetic()%(P-(previous>=0));if(previous>=0&&a>=previous)a++;previous=a;}
   else if(!(cin>>a)||a<0)return 0;
   bool valid; vector<pair<int,int>> out;auto requestOrder=order;
   if(simulate) out=process(a,0,valid);
   else {
    auto initialOrder=order, initialHelpers=helpers; int initialActive=active;
    struct Option {vector<pair<int,int>> out;vector<int> order,helpers;int active;double value;};
    vector<Option> choices;
    bool relevant[6]{};
     for(int policy=0;policy<POLICIES;policy++){
      if(policy==20||policy==22)continue; // normalized cache is empty: protection twins coincide
       if(policy>=6&&policy<12&&!relevant[policy%6])continue;
      thresholdRelevant=false;
     order=initialOrder;helpers=initialHelpers;active=initialActive;
     ++policyTrials;reuseThreshold=policy>=6&&policy<12?3:2;
      auto trial=process(a,policy<12?policy%6:policy-6,valid);reuseThreshold=2;
      if(policy<6)relevant[policy]=thresholdRelevant;
     if(!valid)continue;
     bool duplicate=false;
     for(const auto& x:choices)if(x.order==order){duplicate=true;break;}
     if(!duplicate){++uniqueTrials;
#ifndef COMPILE_CHOICES
#define COMPILE_CHOICES 1
#endif
       if(COMPILE_CHOICES)optimize(requestOrder,order,trial,a);relocate(requestOrder,trial,a);choices.push_back({std::move(trial),order,helpers,active,0});}
    }
    if(choices.empty()){++resetCount;
      // Reset any stack to the published canonical order in K legal moves.
      // Pending cards stay in a prefix; its top card always has visible ink.
      // Finished cards form an ID-sorted suffix below that prefix.
      order=initialOrder;helpers.clear();active=-1;
      vector<pair<int,int>> reset;vector<int> suffix;
      for(int i=0;i<K;i++){
       int sheet=order[0];order.erase(order.begin());
       auto it=lower_bound(suffix.begin(),suffix.end(),sheet);
       int dest=K-1-(int)suffix.size()+(it-suffix.begin());
       order.insert(order.begin()+dest,sheet);suffix.insert(it,sheet);
       reset.push_back({sheet,dest});
      }
      auto trial=process(a,0,valid);
      if(valid&&reset.size()+trial.size()<=2*K){
       reset.insert(reset.end(),trial.begin(),trial.end());
       choices.push_back({std::move(reset),order,helpers,active,0});
      }
     }
     assert(!choices.empty());
    // Display equivalence, not only permutation equivalence: compile all
    // competitive states before ranking the portfolio.
    size_t minMoves=K;for(const auto& x:choices)minMoves=min(minMoves,x.out.size());
    for(auto& x:choices)if(x.out.size()<=minMoves+2){
     order=x.order;helpers=x.helpers;active=x.active;
     semanticCompile(requestOrder,x.out,a);x.order=order;x.helpers=helpers;
    }
    double best=1e9;int chosen=0;
    for(int j=0;j<(int)choices.size();j++){
     auto &x=choices[j];double value=x.out.size();
      // Future move cost is nonnegative. Dominated immediate plans cannot win.
      if(value>=best)continue;
     order=x.order;helpers=x.helpers;active=x.active;
     if(choices.size()>1)value+=stateValue(a);
     forecasting=true;
     for(int sample=0;false&&choices.size()>1&&sample<FORECASTS;sample++){
      // Stratified full-support pseudo-requests, independent of real input.
      int next=(r*73+sample*103+19)%255;if(next>=a)next++;
      order=x.order;helpers=x.helpers;active=x.active;
      ++forecastTrials;auto future=process(next,0,valid);
      double futureCost=future.size();
       if(FUTUREMODE==1){
        int rank[K],tails[K],nt=0;for(int i=0;i<K;i++)rank[order[i]]=i;
        for(int t:x.order){int pos=lower_bound(tails,tails+nt,rank[t])-tails;tails[pos]=rank[t];nt=max(nt,pos+1);}
        futureCost=K-nt;
       }
       if(FUTUREMODE==2){optimize(x.order,order,future,next);futureCost=future.size();}
       value+=FUTUREWEIGHT*(futureCost+CACHEPRICE*helpers.size())/FORECASTS;
     }
     forecasting=false;x.value=value;
     if(value<best){best=value;chosen=j;}
    }
    auto &x=choices[chosen];out=std::move(x.out);order=std::move(x.order);helpers=std::move(x.helpers);active=x.active;
#ifndef SEMANTIC_PRUNE
#define SEMANTIC_PRUNE 1
#endif
     if(SEMANTIC_PRUNE&&out.size()>1){
      // Bind moves to successors, then prune by exact display semantics.
      struct Anchored {int sheet,right;};vector<Anchored> sequence;
      auto physical=requestOrder;
      for(auto [s,d]:out){physical.erase(find(physical.begin(),physical.end(),s));
       int right=d==K-1?-1:physical[d];sequence.push_back({s,right});physical.insert(physical.begin()+d,s);}
             auto replay=[&](const vector<Anchored>& seq,vector<int>& result,vector<pair<int,int>>& moves,vector<int>& cache){
        int next[K+1],prev[K+1];
        auto init=[&](){next[K]=requestOrder[0];prev[K]=requestOrder.back();for(int i=0;i<K;i++){int s=requestOrder[i];prev[s]=i?requestOrder[i-1]:K;next[s]=i+1<K?requestOrder[i+1]:K;}};
        auto insert=[&](int s,int right){next[prev[s]]=next[s];prev[next[s]]=prev[s];if(right<0)right=K;next[prev[right]]=s;prev[s]=prev[right];next[s]=right;prev[right]=s;};
        init();for(auto [s,right]:seq)insert(s,right);
        U shown=0,covered=0;for(int s=next[K];s!=K&&covered!=~0ull;s=next[s]){shown|=col[s]&~covered;covered|=cov[s];}if(shown!=menu[a])return false;
        result.clear();for(int s=next[K];s!=K;s=next[s])result.push_back(s);
        cache.clear();int low=HC;bool paletteBelow=false;int ordinary[64]{};
        for(int i=K-1;i>=0;i--){int s=result[i];if(s==active)continue;if(bank[s]>=HC){paletteBelow=true;continue;}if(paletteBelow||bank[s]>low)cache.push_back(s);else{low=bank[s];ordinary[low]++;}}
        for(int b=0;b<HC;b++)if(!ordinary[b])return false;
        sort(cache.begin(),cache.end(),[&](int s,int t){return bank[s]<bank[t];});
        init();for(auto [s,right]:seq){U seen=0;int t=next[K];while(t!=s&&t!=K&&seen!=~0ull){seen|=cov[t];t=next[t];}if(t!=s||!(cov[s]&~seen))return false;insert(s,right);}
        auto physical=requestOrder;moves.clear();
        for(auto [s,right]:seq){int old=find(physical.begin(),physical.end(),s)-physical.begin();physical.erase(physical.begin()+old);int d=right<0?K-1:int(find(physical.begin(),physical.end(),right)-physical.begin());physical.insert(physical.begin()+d,s);if(d!=old)moves.push_back({s,d});}
        return true;
       };
auto originalOrder=order,originalHelpers=helpers;auto originalOut=out;
      vector<int> result,cache;vector<pair<int,int>> moves;bool changed=false;
      for(int j=0;j<(int)sequence.size();){
       auto trial=sequence;trial.erase(trial.begin()+j);
       if(replay(trial,result,moves,cache)){
        sequence=std::move(trial);order=result;helpers=cache;out=moves;changed=true;j=0;
       }else j++;
      }
      // Jointly redundant moves can be individually necessary: remove pairs
      // to cross that dependency barrier, then resume singleton elimination.
      for(int pass=0;pass<1;pass++){
       bool found=false;
       for(int j=0;j<(int)sequence.size()&&!found;j++)for(int k=j+1;k<(int)sequence.size();k++){
        auto trial=sequence;trial.erase(trial.begin()+k);trial.erase(trial.begin()+j);
        if(replay(trial,result,moves,cache)){
         sequence=std::move(trial);order=result;helpers=cache;out=moves;changed=found=true;break;
        }
       }
       if(!found)break;
      }
      if(changed){double value=out.size()+stateValue(a);
       if(value>best-1e-9){order=std::move(originalOrder);helpers=std::move(originalHelpers);out=std::move(originalOut);}
      }
     }
   }
    if(!simulate)polishBanks(requestOrder,out,a);
     if(!simulate&&!COMPILE_CHOICES)optimize(requestOrder,order,out,a);
   operations+=out.size();
   if(!simulate){cout<<out.size()<<'\n';for(auto [s,d]:out)cout<<s<<' '<<d<<'\n';cout<<flush;}
  }
#ifdef LOCAL
 cerr<<"main="<<totalMain<<" palette="<<totalPalette<<" repair="<<totalRepair<<" helper="<<totalHelper<<"\n";
#endif
 #ifdef PROFILE
 if(!simulate)fprintf(stderr,"PROF trials=%lld unique=%lld forecasts=%lld resets=%lld\n",policyTrials,uniqueTrials,forecastTrials,resetCount);
#endif
 return operations;
}

// A complete legal fallback for an unusually difficult initial menu. Disjoint
// two-colour singleton pairs need at most 64 operations per request.
void universal(const vector<U>& menu,int R){
 for(int s=0;s<K;s++){string out(64,'.');if(s<128)out[s/2]='0'+s%2;cout<<out<<'\n';}cout<<flush;
 U shown=0;for(int r=0;r<R;r++){int a;if(!(cin>>a)||a<0)return;U diff=shown^menu[a];cout<<popcount(diff)<<'\n';while(diff){int j=countr_zero(diff);diff&=diff-1;cout<<2*j+int(shown>>j&1)<<' '<<K-1<<'\n';}shown=menu[a];cout<<flush;}
}
int main(){
 ios::sync_with_stdio(false);cin.tie(nullptr);int n,k,p,R;if(!(cin>>n>>k>>p>>R))return 0;
 vector<U> raw(P);for(U &x:raw){string s;cin>>s;for(int j=0;j<N;j++)if(s[j]=='1')x|=1ull<<j;}
 auto started=Clock::now();deadline=started+chrono::milliseconds(CONSTRUCTION_MS);

 Design best;long long bestScore=LLONG_MAX;
 vector<pair<long long,Design>> cand;
 vector<tuple<int,int,uint32_t>> options;
 {const int dh[][2]={{28,4},{26,4},{27,4},{29,4},{28,5},{29,5},{30,6},{27,5},{29,6},{28,6}};
  uint32_t seeds[]={619247,1382371,918273,445566,1029384,77123,5551212,31337,424242,987654,13579,24680,111,222,333,444,555,666,777,888,999,1212,3434,5656,7878,9090,1357,2468};
  int dhs[]={0,1,2,3,4,5,6,7,8,9};
  for(uint32_t sd:seeds)for(int q:dhs){ if(q==3&&sd!=619247)continue; options.push_back({dh[q][0],dh[q][1],sd});}
 }
 int nth=min<int>(THREADS,thread::hardware_concurrency());if(nth<4)nth=1;
 mutex mu;atomic<int> nextOpt{0};atomic<int> doneOpt{0};atomic<long long> consUs{0},simUs{0};
 const long long STREAM=STREAMLEN;
 auto worker=[&](){
  while(true){
   int o=nextOpt++;if(o>=min((int)options.size(),MAXOPTIONS))break;
   if(Clock::now()>started+chrono::milliseconds(BREAK))break;
   auto [d,hp,seed]=options[o];
   auto tC=Clock::now();
   Design z=construct(raw,d,hp,seed);if(!z.valid)continue;
   auto tS=Clock::now();
   long long score=serve(z,STREAM,true);
   consUs+=(long long)chrono::duration_cast<chrono::microseconds>(tS-tC).count();
   simUs+=(long long)chrono::duration_cast<chrono::microseconds>(Clock::now()-tS).count();
   ++doneOpt;
   lock_guard<mutex> lk(mu);
#ifdef LOCAL
   cerr<<"design o="<<o<<" D="<<d<<" HP="<<hp<<" M="<<z.M<<" synthetic="<<score<<"\n";
#endif
   if((int)cand.size()<TOPK||score<cand.back().first){
    auto at=cand.begin();while(at!=cand.end()&&at->first<=score)++at;
    cand.insert(at,{score,move(z)});
    if((int)cand.size()>TOPK)cand.pop_back();
   }
  }
 };
 {vector<thread> ts;for(int i=1;i<nth;i++)ts.emplace_back(worker);worker();for(auto&t:ts)t.join();}
#ifdef PROFILE
 fprintf(stderr,"PROF construct_ms=%lld options=%d cons_us=%lld sim_us=%lld\n",(long long)chrono::duration_cast<chrono::milliseconds>(Clock::now()-started).count(),(int)doneOpt.load(),consUs.load()/max(1,(int)doneOpt.load()),simUs.load()/max(1,(int)doneOpt.load()));
#endif
 if(!cand.empty()){
  sort(cand.begin(),cand.end(),[](const auto&a,const auto&b){return a.first<b.first;});
  int K2=(int)cand.size();
  vector<long long> extra(K2,0);
  int pick=0;long long bestTotal=LLONG_MAX;
  for(int i=0;i<K2;i++){long long tot=cand[i].first+extra[i];if(tot<bestTotal){bestTotal=tot;pick=i;}}
  best=move(cand[pick].second);bestScore=cand[pick].first;
#ifdef PROFILE
  fprintf(stderr,"PROF pick_i=%d pick_stage1=%lld extra=%lld K2=%d\n",pick,bestScore,extra[pick],K2);
#endif
 }
 if(!best.valid){universal(raw,R);return 0;}
#ifdef LOCAL
 cerr<<"selected D="<<best.d<<" M="<<best.M<<" synthetic="<<bestScore<<"\n";
#endif
 for(int s=0;s<K;s++){string out(N,'.');for(int j=0;j<N;j++)if(best.cov[s]>>j&1)out[best.win[j]]='0'+int(best.col[s]>>j&1);cout<<out<<'\n';}cout<<flush;
 auto serveStart=Clock::now();
 long long total=serve(best,R,false);
#ifdef PROFILE
 fprintf(stderr,"PROF serve_ms=%lld total_ops=%lld total_ms=%lld\n",(long long)chrono::duration_cast<chrono::milliseconds>(Clock::now()-serveStart).count(),total,(long long)chrono::duration_cast<chrono::milliseconds>(Clock::now()-started).count());
#endif
}