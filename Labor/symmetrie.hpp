#pragma once
void extended(){
    std::array<int,4> permutation={0,1,2,3};
    int checked=0;
    for(int count=2;count<=4;count++){
        string expected;
        do{
            for(bool rev:{false,true})for(int signX:{1,-1}){
                reverseOrder=rev;
                rng.seed(444);opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;cpuShow=false;
                std::fill_n(mode,4,0);std::fill_n(slot,4,0);
                for(int n=0;n<count;n++)mode[permutation[n]]=1;
                begin();frame=0;
                for(int n=0;n<count;n++){
                    auto& f=p[permutation[n]];f.x=640+(n*30-15*(count-1))*signX;
                    f.face=n<count/2?signX:-signX;f.y=535;f.ground=0;
                }
                std::ostringstream result;
                for(int step=0;step<18;step++){
                    Keys input[4]{};
                    for(int n=0;n<count;n++)input[permutation[n]].hit=step==0;
                    tick(input);
                    for(int n=0;n<count;n++){
                        int j=permutation[n];auto& f=p[j];
                        result<<int(std::round(signX*(f.x-640)*4096))<<' '<<int(std::round(f.vx*signX))<<' '<<f.y<<' '<<f.vy<<' '
                              <<f.hp<<' '<<f.stress<<' '<<f.inv<<' '<<f.stun<<' '<<f.super<<' '<<run.stats[j].hits<<' ';
                    }
                }
                if(expected.empty())expected=result.str();
                if(result.str()!=expected&&!failures){
                    auto actual=result.str();size_t pos=0;while(pos<expected.size()&&pos<actual.size()&&actual[pos]==expected[pos])++pos;
                    auto off=pos>30?pos-30:0;std::cerr<<"at "<<pos<<" ref "<<expected.substr(off,85)<<" got "<<actual.substr(off,85)<<"\\n";
                }
                require(result.str()==expected,"world permutation "+to_string(count));checked++;
            }
        }while(std::next_permutation(permutation.begin(),permutation.end()));
    }
    reverseOrder=false;
    cout<<"Permutation, mirror, loop order: "<<checked<<" checks\n";
    auto reset=[](int k=0){
        opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;cpuShow=false;
        for(int j=0;j<4;j++){mode[j]=j<2?1:0;slot[j]=k;}
        begin();frame=0;p[0].x=604;p[1].x=676;
    };
    for(int k=0;k<castSize;k++){
        for(bool close:{true,false}){
            reset(k);p[0].super=100;
            if(!close){p[0].x=900;p[1].x=190;}
            Keys in[4]{};in[0].special=true;tick(in);in[0]={};
            for(int j=0;j<16;j++)tick(in);
            require(!p[1].stress,"telegraph "+to_string(k));
            for(int j=0;j<155;j++)tick(in);
            require((run.stats[0].hits>0)==close,"final contact "+to_string(k)+" "+to_string(close));
            require(!p[0].attack&&shots.empty(),"final ended");
            begin();require(!p[0].super&&!p[0].move&&shots.empty(),"final reset");
        }
        cout<<"Final "<<k<<" warn, hit, miss, end, reset checked\n";
    }
    reset();Keys in[4]{};in[0].guard=in[1].guard=in[0].hit=in[1].hit=true;
    p[1].x=656;tick(in);require(p[0].stress==13&&p[1].stress==13,"double throw");
    reset();p[0].ground=-1;p[0].x=140;p[0].super=100;movePlayer(0,{0,false,false,true});
    require(p[0].super==100&&!p[0].rescue&&p[0].move==2,"rescue before final");
    reset();p[0].charge=25;hit(0,1,10,90,false,1);require(!p[0].charge,"charge interrupted");
    reset();p[0].roll=1;hit(0,1,10,90,false,1);require(!p[0].stress,"roll");
    reset();drop={640,493,1,9};Keys neutral[4]{};tick(neutral);require(drop.id==1,"tied pickup");
    reset();rule=Collect;run.coins={{640,491,10}};frame=10;tick(neutral);require(run.coins.size()==1&&!run.stats[0].points&&!run.stats[1].points,"tied stamp");
    reset();p[0].hp=p[1].hp=1;p[0].x=-100;p[1].x=1400;tick(neutral);require(scene==Result&&winner==-1,"draw");
    for(int k:{2,10}){
        reset(k);p[1].x=802;Keys use[4]{};use[0].special=true;tick(use);
        int away=0,back=0;
        for(int j=0;j<78;j++){
            if(!shots.empty()&&j==19){away=run.stats[0].hits;p[1].x=790;p[1].vx=p[1].vy=0;p[1].y=535;p[1].ground=0;}
            tick(neutral);back=run.stats[0].hits;
        }
        require(away==1&&back==2,"return contact "+to_string(k)+" "+to_string(away)+" "+to_string(back));
    }
    for(float x:{0.f,640.f,1280.f})for(float y:{-95.f,260.f,702.f}){
        reset();for(auto& f:p){f.hp=1;f.mode=1;f.x=x;f.y=y;}
        auto a=markers();
        for(int i=0;i<4;i++){
            require(a[i].x>=25&&a[i].x<=1255&&a[i].y>=15&&a[i].y<599,"inside");
            for(int j=0;j<i;j++)require(abs(a[i].x-a[j].x)>=44||abs(a[i].y-a[j].y)>=28,"markers");
        }
    }
    mode[0]=1;mode[1]=2;mode[2]=mode[3]=3;
    int seen[4][4]{};
    for(int seed=1;seed<=256;seed++){
        opt={};rng.seed(seed);begin();auto starts=spawnPoint;
        rng.seed(seed);begin();require(starts==spawnPoint,"reproducible draw");
        for(int i=0;i<4;i++){
            int pos=starts[i];seen[i][pos]++;
            require(p[i].ground==(pos<2?0:3)&&p[i].mode==mode[i],"spawn assignment");
            spawn(i,false);require(p[i].x==600+26*pos,"return point");
        }
        std::sort(starts.begin(),starts.end());
        require(starts==std::array<int,4>{0,1,2,3},"spawn permutation");
    }
    for(auto& row:seen)for(int count:row)require(count>0,"all spawn points reachable");
    cout<<"Spawn draw: 256 seeds, 4 positions per seat, respawns checked\n";
    opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;
    for(int count:{2,3,4}){
        for(int i=0;i<4;i++){mode[i]=i<count?1:0;slot[i]=0;}
        begin();frame=5;p[0].x=-100;tick(neutral);
        require(p[0].wait==70,"normal return before elimination");
        p[1].hp=1;p[1].x=-100;tick(neutral);
        require(p[0].wait==(count==4?30:69),"return after elimination");
        if(count==4){
            for(int j=0;j<30;j++)tick(neutral);
            require(active(0)&&p[0].inv==48,"return protection");
        }
    }
    opt.rule=Teams;begin();frame=5;p[0].x=-100;p[1].x=-100;p[1].hp=1;tick(neutral);
    require(p[0].wait==70,"team return unchanged");
    // Vest duration is independent of the four-player return protection cap.
    for(int when:{-1,0,20,110,999}){
        opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;cpuShow=false;
        for(int i=0;i<4;i++){mode[i]=1;slot[i]=0;}
        rng.seed(27);begin();frame=5;
        for(int i=0;i<4;i++){p[i].x=240+240*i;p[i].y=535;p[i].ground=0;}
        auto eliminate=[](){p[3].hp=1;p[3].x=-100;};
        if(when<0){eliminate();tick(neutral);}
        if(!when)eliminate();
        drop={p[0].x,p[0].y-42,2,100};tick(neutral);
        require(p[0].inv==210&&drop.id==-1,"vest collected");
        int n=0;
        for(;n<=211;n++){
            hit(0,1,12,100,false,1);
            if(p[0].stress)break;
            if(when==n+1)eliminate();
            tick(neutral);
        }
        require(n==210,"vest duration with elimination "+to_string(when));
    }
    cout<<"Errors "<<failures<<"\n";
}
