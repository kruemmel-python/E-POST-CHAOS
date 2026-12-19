// Part of the real KR translation unit. Baseline records failures, candidate requires every check.
static int failures;
void require(bool ok,const string& name){
    if(!ok){++failures;std::cerr<<"FAIL "<<name<<"\n";}
}
void directTests(){
 for(int a=0;a<4;a++)for(int b=a+1;b<4;b++){
    int trade=0,ba=0,bb=0,first=0;
    for(int k=0;k<castSize;k++)for(int side:{1,-1}){
        auto start=[&]{
            opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;cpuShow=false;
            for(int j=0;j<4;j++){mode[j]=j==a||j==b?1:0;slot[j]=k;}
            begin();frame=0;
            for(int j:{a,b}){auto& f=p[j];f.face=j==a?side:-side;f.x=640-f.face*30;f.y=535;f.ground=0;}
        };
        auto strike=[&](int defender,int guard,int steps){
            start();
            for(int n=0;n<steps;n++){
                Keys in[4]{};
                for(int j:{a,b}){in[j].hit=j!=defender&&!n;in[j].guard=j==defender&&n>=guard;}
                tick(in);
            }
        };
        strike(-1,0,4);
        first+=p[b].stress>0&&!p[a].stress;
        trade+=p[a].stress>0&&p[a].stress==p[b].stress&&p[a].vx*side<0&&p[b].vx*side>0&&
               p[a].vx==-p[b].vx&&p[a].vy==p[b].vy&&run.stats[a].hits==1&&run.stats[b].hits==1;
        for(int d:{a,b}){
            strike(d,3,4);
            (d==a?ba:bb)+=!p[d].stress&&p[d].block>=16&&!run.stats[d==a?b:a].hits;
            strike(d,4,5);require(p[d].stress>0,"late block");
            strike(d,99,4);require(p[d].stress>0,"unprotected");
            start();Keys in[4]{};in[a].guard=in[b].guard=in[d==a?b:a].hit=true;
            tick(in);require(p[d].stress>0,"throw");
            start();Keys block[4]{};block[d].guard=true;
            for(int n=0;n<89;n++)tick(block);
            require(p[d].guarding&&!p[d].stun&&p[d].block==89,"block 89");
            tick(block);require(!p[d].guarding&&p[d].stun==32,"break 90");
        }
    }
    std::cout<<a+1<<b+1<<" mutual="<<trade<<" first="<<first<<" blocks="<<ba<<","<<bb<<"\n";
    constexpr int expected=2*castSize; // two sides per role for every pair of seats
    require(trade==expected&&ba==expected&&bb==expected,"simultaneous "+to_string(a)+to_string(b));
 }
}
