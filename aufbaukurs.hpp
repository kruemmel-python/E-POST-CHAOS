#pragma once
// Included in course. All pass conditions observe real contacts or transitions.
bool phaseDone=false;
void arrange(){
    techniques=0;heldBefore=evaded=perfect=thrown=phaseDone=false;
    auto& a=p[0];auto& b=p[1];
    if(step==25)return;
    frame=-150;
    a.x=570;b.x=615;
    if(step==17)b.x=690;
    if(step==18||step==19){
        a.ground=b.ground=-1;
        a.y=b.y=385;a.vy=b.vy=-165;
    }
    if(step==21)b.x=830;
    if(step==22)a.super=30;
    if(step==23){
        a.x=216;b.x=970;p[2].x=110;p[2].y=505;p[2].ground=-1;p[2].jumps=0;
    }
    if(step==24){b.x=955;p[2].x=500;p[2].ground=0;p[2].y=535;p[2].super=a.super=100;}
}
void coach(Keys* keys){
    if(step==25)return;
    keys[1]=keys[2]={};
    if(step==14||step==15||step==16||step==22)keys[1].hit=frame==48;
    if(step==20&&frame>=48&&frame<65){
        keys[1].move=-1;keys[1].hit=keys[1].guard=true;
    }
    if(step==21&&frame==20)shots.push_back({765,485,-240,0,1,100,1});
    heldBefore=p[1].grapple==0&&p[1].grip>0;
}
void assess(const desk::Event& e){
    using namespace technique;
    if(e.actor==1&&e.target==0&&e.effect==desk::Blocked)walk=true;
    if(e.actor!=0||e.target!=1||e.effect!=desk::Landed)return;
    const auto& a=p[0];
    int m=a.move;
    if(m==Riposte&&e.move==desk::Punch){techniques|=1;passed|=step==15&&perfect;}
    if(m==RollCut&&e.move==desk::Punch){techniques|=2;passed|=step==17;}
    if(e.move==desk::Punch&&a.ground<0){
        if(m==AirFront||m==AirUp||m==AirDown){
            techniques|=4;
            if(step==18&&m==AirFront+phase){
                if(phase<2)phaseDone=true;else passed=true;
            }
        }
        if(m==AirCombo&&a.airChain>0){techniques|=8;passed|=step==19&&first;}
        first=true;
    }
    if(e.move==desk::Throw){thrown=true;if(e.guarded)techniques|=16;}
    if(e.move==desk::Heavy&&a.strength>=20)techniques|=32;
    if(e.move==desk::Ultimate)techniques|=64;
}
void grade(){
    using namespace technique;
    const auto& a=p[0];const auto& b=p[1];
    if(a.parry==28&&a.roll){evaded=true;techniques|=128;}
    if(a.parry&&walk&&a.guarding){perfect=true;techniques|=256;}
    if(a.breakTime==300&&a.move==Free)techniques|=512;
    if(step==25){
        if(scene==Result){passed=winner==0&&successes()>=2;scene=Round;delay=150;}
        return;
    }
    if(step==14)passed=perfect;
    if(step==16)passed=evaded;
    if(step==18&&phaseDone)delay=60;
    if(step==20)passed=heldBefore&&b.grapple<0&&a.inv>=11&&!a.stun&&b.stun==10;
    if(step==21)for(const auto& s:shots)if(s.owner==0&&s.origin==desk::Object&&s.vx>0&&s.kind==1)passed=true;
    if(step==22)passed=(techniques&512)!=0;
    if(step==23)passed=a.move==Save&&a.assistTime==210&&p[2].rescue&&p[2].inv>=13;
    if(step==24)passed=a.joined&&p[2].joined&&a.move==Pair&&p[2].move==Pair;
    if(!passed&&!phaseDone&&(a.wait||b.wait||scene==Result||
       frame>(step==17||step==24?600:step==23?34:step==18||step==19?42:90))){
        delay=135;scene=Round;
    }
}
