#pragma once
// Inputs arrive as edges (griffe::read, or K packets). Store intent only on
// the simulator. The remaining budget counts active ticks, not wall time.
namespace edge {
enum Action {None,Jump,Hit,Special,Throw,Counter,Air,RollStrike,Charge};
enum Reason {Ready,Queued,Expired,Interrupted,Changed,NoJump,Recovering,NoTarget};
int window(){return combatAuthority?5:clamp(combatBuffer,0,8);}
void cancel(int i){p[i].intent={};}
void reset(){for(int i=0;i<4;i++)cancel(i);}
bool human(const Fighter& f){return f.mode>0&&f.mode!=3&&f.hp&&!f.wait;}
bool applicable(){
    return !modi::onWheels()&&rule!=DeskGames&&rule!=Bowling&&rule!=Olympics&&
           rule!=Detective&&rule!=SalaryTalk&&rule!=Inventory&&rule!=Hide;
}
bool outsideZone(const Fighter& f){return f.ground<0&&(f.x<185||f.x>1095||f.y>535);}
bool target(int i,int dir){
    for(int j=0;j<4;j++)if(j!=i&&active(j)&&enemy(i,j)&&!p[j].inv&&!p[j].roll&&
        abs(p[i].y-p[j].y)<65&&abs(p[i].x-p[j].x)<65&&dir*(p[j].x-p[i].x)>=0)return true;
    return false;
}
int classify(const Fighter& f,const Keys& k){
    if(k.special)return Special;
    if(k.hit){
        if(f.roll&&opt.modern)return RollStrike;
        if(!k.guard&&f.parry>1)return Counter;
        if(f.ground<0&&(k.guard||k.jump||k.move))return Air;
        return k.guard?Throw:Hit;
    }
    return k.jump?Jump:k.heavy?Charge:None;
}
void note(Fighter& f,int reason,int what){
    f.inputNote=reason;f.inputFrame=frame;f.inputAction=what;
}
bool pulse(Keys k){return k.hit||k.jump||k.special;}
bool finale(const Fighter& f){return f.super>=100||f.buff==7;}
bool legalContext(int i,const PendingAction& a){
    auto& f=p[i];const auto& k=a.command;
    if(f.mode!=a.mode||f.k!=a.role||!human(f)||f.held||f.charge||f.stun||f.grip||f.ledge)return false;
    if(a.kind==Jump)return !f.roll&&!k.guard;
    if(a.air!=(f.ground<0))return false;
    if(a.kind==Special)return !f.glitch&&!outsideZone(f)&&a.ultimate==finale(f);
    if(a.kind==RollStrike)return f.roll>1;
    if(a.kind==Throw)return !f.fatigue&&f.ground>=0&&target(i,k.move?k.move:f.face);
    return a.counter==(f.parry>1);
}
bool ready(const Fighter& f,int kind){
    if(kind==Jump)return f.jumps>0&&f.roll<=1&&f.move!=2;
    if(kind==RollStrike)return f.roll<=11&&f.roll>1&&f.cd<=1;
    return f.roll<=1&&f.attack<=1&&f.cd<=1;
}
void skip(int i,const Keys& k){
    auto& f=p[i];
    if(window()&&human(f)&&applicable()&&frame>=0&&pulse(k)&&!k.heavy&&!(k.hit&&k.guard&&k.move))
        f.intent={k,window(),f.mode,f.k,classify(f,k),f.ground<0,finale(f),f.parry>1,true};
}
void prepare(int i,Keys& k){
    auto& f=p[i];auto& a=f.intent;
    if(!human(f)||!applicable()){a={};return;}
    if(!window())a={};
    if(pulse(k)||k.heavy){
        a={};
        int kind=classify(f,k);
        note(f,Ready,kind);
        if(!window()||k.heavy||f.stun||f.held||f.charge||f.grip||f.ledge||f.wallRun||
           (k.hit&&k.guard&&k.move)||(k.special&&outsideZone(f))||
           (k.special&&f.k==devId&&(k.guard||k.hit||k.jump))||
           (k.jump&&k.hit&&k.guard)||(!k.special&&k.hit&&k.jump&&f.ground>=0))return;
        if(ready(f,kind))return;
        PendingAction next{k,window(),f.mode,f.k,kind,f.ground<0,finale(f),f.parry>1,false};
        if(!legalContext(i,next)){note(f,kind==Throw?NoTarget:Changed,kind);return;}
        if(kind==Jump&&f.jumps==0&&f.ground<0&&f.vy<0){note(f,NoJump,kind);return;}
        // Preserve the immediate input, including legal cancels and air chains.
        a=next;note(f,Queued,kind);
    }else if(a.kind){
        if(!legalContext(i,a)){note(f,Changed,a.kind);a={};return;}
        if(a.skipped||ready(f,a.kind)){
            if(a.kind==Jump)k.jump=true;
            else k=a.command;
            a.skipped=false;
        }
        --a.remaining;
    }
}
void finish(int i,unsigned serial,int jumps,bool charged){
    auto& f=p[i];auto& a=f.intent;
    if(!a.kind)return;
    if(desk::sheet.line[i].serial!=serial||f.jumps<jumps||(!charged&&(f.charge||f.held))){
        note(f,Ready,a.kind);a={};
    }else if(a.remaining<=0){
        note(f,a.kind==Jump?NoJump:Expired,a.kind);a={};
    }
}
}
