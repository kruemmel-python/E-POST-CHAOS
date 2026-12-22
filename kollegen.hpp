#pragma once
// Simulated minutes and physiological time have independent clocks.
enum Duty { DutyWork, DutyRest, DutyCare, DutyCoffee, DutyMeet, DutyExplore, DutyFix, DutyTravel, DutyVisit, DutyClean };
const char* activity[]={"Arbeitet","Macht Pause","Erholt sich","Holt Kaffee","Trifft Freunde","Erkundet","Repariert","Unterwegs","Zu Besuch","Wischt"};
struct Colleague {
    int aim=0,task=0,next=0,contact=-1;
    double curiosity=0,strain=0,drive=0;
};
struct Workday {
    std::array<Colleague,castSize> crew{};
    int pinned=-1,following=-1,forced=-1,caller=-1,errand=-1,source=-1,completed=0;
    int decisions=0,visits=0,cleaned=0,repairs=0,talks=0,customers=0,shift=0;
    float effect=0,walkToX=-1,walkToY=-1,feedback=0;
    bool useAfter=false,wasWalking=false,tracking=false;
    int lastUser=-1;
    float resultTime=0,resultDuration=5;
    int animationRoom=-1;
    string resultTitle,resultLine;
} world;
int publicDesk(int j){return j<40?j:(j/10)*10+(j+3)%10;}
int job(int);
namespace stadt::zeitung {int target(int);}
void planShift(int k){
    auto& e=employees[k];auto& role=world.crew[k];auto& m=leben::view.values[k];
    auto q=data.temperament[k];
    int h=data.minutes/60;
    // Need, learning and social appraisal each alter the next decision.
    role.strain=clamp(.42*m.distress+.27*m.threat+.15*m.sympathetic+.16*m.caution,0.,1.);
    role.curiosity=clamp(.36*m.novelty+.24*m.initiative+.4*q[10]/100.,0.,1.);
    role.drive=clamp(.35*m.initiative+.18*m.safety+.15*m.forecast+.17*q[5]/100.+.15*q[11]/100.-.25*role.strain,0.,1.);
    auto choose=[&](int duty,int target,int hold){
        role.task=duty;role.aim=target;role.next=world.shift+hold;world.decisions++;
    };
    if(data.injury[k]||m.distress>.78||role.strain>.64){
        if(role.task!=DutyCare||role.next<=world.shift)choose(DutyCare,24,8);
        return;
    }
    if(world.forced==k){choose(DutyVisit,data.roomId,1);return;}
    if(k==3&&holiday){choose(DutyRest,90,1);return;}
    if(k==5&&data.dirt>0){choose(DutyClean,data.roomId,1);return;}
    if(k==1&&data.faults>0){choose(DutyFix,1,1);return;}
    if(int site=stadt::zeitung::target(k);site>=0){if(role.aim!=site||role.task!=DutyRest)choose(DutyRest,site,60);return;}
    if(cityPlan[k].hour==h){choose(DutyVisit,cityPlan[k].target,1);return;}
    if(role.next>world.shift&&data.minutes%60!=0)return;
    const unsigned roll=scramble(781u*k+data.elapsedDays*1951u+data.minutes/10);
    int assigned=job(k);
    bool night=(k%5==1||k==devId),onCall=(k%5==2);
    if((h<5||h>=23)&&!night&&!onCall){choose(DutyRest,60+k%10,18);return;}
    if((h<5||h>=23)&&(night||onCall)){choose(DutyWork,(k/5*2+int(night)+data.elapsedDays)%40,18);return;}
    if(h==5){choose(DutyTravel,40+k%10,15);return;}
    if((k==0||e.need>95-q[8]/5)&&data.stock>0){choose(DutyCoffee,k==0?2:std::array<int,4>{2,20,51,59}[k%4],12);return;}
    if(h==12){choose(DutyRest,50+k%10,18);return;}
    if(h==18){choose(DutyRest,70+k%10,15);return;}
    if(data.enemies[k]&&m.caution>.34&&employees[data.enemies[k]-1].room==assigned){choose(DutyRest,21,10);return;}
    if(data.friends[k]&&(h==20||int(roll%100)<q[3]/5+int(role.drive*15))){
        choose(DutyMeet,90+(k+data.friends[k]-1)%10,17);return;
    }
    if(h==19||h==21||int((roll>>8)%100)<int(role.curiosity*33)){
        choose(DutyExplore,40+(roll>>12)%60,18);return;
    }
    if(h==22&&!night){choose(DutyRest,60+k%10,18);return;}
    if(role.strain>.37||e.need>88){choose(DutyRest,4+(k%2)*11,10);return;}
    if(k==3&&h>=18&&h<22){choose(DutyVisit,data.roomId,7);return;}
    choose(DutyWork,assigned,12+int(role.drive*9));
}
int schedule(int k){
    planShift(k);
    auto& role=world.crew[k];
    if(role.task==DutyWork)role.aim=roster::workplace(k,role.aim);
    return people::destination(k,role.aim);
}
string duty(int k){
    auto& c=world.crew[k];
    return employees[k].room!=c.aim?string("→ ")+names[c.aim]:string(activity[c.task]);
}
void reactAtDesk(int k){
    auto& e=employees[k];auto& role=world.crew[k];
    if(e.room!=role.aim)return;
    if(role.task==DutyRest||role.task==DutyCare||role.task==DutyCoffee)e.need=max(0,e.need-6);
    if(role.task==DutyFix&&data.faults&&world.shift%4==0){
        data.faults--;data.repairs++;world.repairs++;
        leben::signal(k,epclife::Success,-1,e.room);
    }
    if(role.task==DutyClean&&data.dirt&&world.shift%3==0){data.dirt=max(0,data.dirt-5);world.cleaned++;}
    if(role.task==DutyCoffee&&data.stock&&e.need>40&&world.shift%10==k%10){
        --data.stock;e.need=0;world.customers++;leben::signal(k,epclife::Success,-1,e.room);
    }
    if(role.task==DutyWork&&(world.shift+k)%30==0&&role.drive>.21){
        data.output=min(1000000000,data.output+1+int(role.drive*4));world.visits++;
    }
}
void pinPerson(int k){
    world.pinned=k;leben::watched=k;
    note=roles[k].name+"   /   "+duty(k);
}
void askDelivery(){
    if(online::inRoom()){note="Lokale Aufträge gibt es außerhalb der Online-Tour.";return;}
    if(world.errand>=0){destination=world.errand;map=false;autoWalk=false;world.following=-1;note="Auf dem Weg nach "+string(names[destination]);return;}
    int k=focus>=0?focus:world.pinned;
    if(k<0||k==actorId||employees[k].room!=data.roomId){
        double best=-1;
        for(int i=0;i<castSize;++i)if(i!=actorId){
            double score=world.crew[i].strain+.23*world.crew[i].drive+(employees[i].room==data.roomId?2.:0.)+(data.friends[i]==actorId+1?.16:0);
            if(score>best){best=score;k=i;}
        }
    }
    world.caller=k;world.source=data.roomId;
    auto& c=world.crew[k];
    int target=c.strain>.36?24:employees[k].need>60?2:data.faults?1:job(k);
    if(target==data.roomId)target=(target+17+k%4)%100;
    world.errand=target;
    note=roles[k].name+" braucht Hilfe   /   "+tasks[target]+"   •   R für die Route";
}
void deliver(){
    if(world.errand!=data.roomId||world.caller<0||online::inRoom())return;
    int k=world.caller;
    ++world.completed;world.errand=world.caller=-1;data.errands++;data.favors[k]++;
    data.bonds[k]=min(20,data.bonds[k]+1);data.cash=min(999999,data.cash+35);dirty=true;
    if(k!=actorId){data.friends[k]=actorId+1;if(data.enemies[k]==actorId+1)data.enemies[k]=0;}
    leben::signal(k,epclife::Rescue,actorId,data.roomId);
    leben::signal(actorId,epclife::Praise,k,data.roomId);
    note=roles[k].name+" bedankt sich!   +35 Euro   •   "+to_string(world.completed)+" Aufträge";
    world.feedback=5;
}
void takePlace(int j){
    int n=0;
    for(int k=0;k<castSize;k++)if(employees[k].room==j&&k!=actorId){
        auto& e=employees[k];int place=n++;
        e.u=146+(place%8)*141+(place/8%2)*29;e.v=357+(place/8%3)*78;
    }
}
