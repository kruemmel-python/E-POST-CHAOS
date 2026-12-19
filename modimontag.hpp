#pragma once
// Shared by the CPU, HUD, local and server game loop. No private inputs are read here.
constexpr int mondayScore[]={22,4,50,12,35,3,7,10,14,4,8,4,12,0,3,0};
constexpr float mondayDesk(int j){return 311.f+329*(j%3);}
const string ingredients[]{"Bohne","Milch","Zucker"};
const string deskJobs[]{"Versand","IT","Kantine"};
const string interviewQuestions[]={"Wie viele Hände hat Ralf?","Wie oft wird Freitag gefeiert?","Mäuse von Ralf plus seine Brille?","Wie viele Montage hat eine Woche?","Ein Paar Arbeitsschuhe hat ...","Wie viele Türen hat ein Dreitürer?","Zwei Kaffee plus ein Kaffee?","Wie viele Nasen hat Klaus?"};
constexpr int correctDesk[]={1,0,2,0,1,2,2,0};
int nextDesk(int i){
    auto& s=run.shift.room;
    if(rule==Interview)return correctDesk[s.index%8];
    if(rule==Brew)return (s.level[i]+2*run.stats[i].points+i)%3;
    if(rule==ShiftBoss)return (s.level[i]*7+i+1)%3;
    return s.index%3;
}
float spotlight(){return 640+373*sin(frame*.024f);}
float furniture(int i){return (run.stats[i].points+i)%2?996.f:284.f;}
float camera(int i){return 273.f+i*244;}
int beat(){return (max(frame,0)+40)%80-40;}
void mondaySetup(int* ids){
    auto& d=run.shift;auto& s=d.room;
    d.leader=ids[0];limit=rule==Twins||rule==DeveloperWar?7200:4200;
    d.x=640;d.y=493;
    s.index=roundKey%3;
    if(rule==MailAll){d.field.value=10;d.field.token=1;}
    if(rule==RemoteHell)for(int i=0;i<4;i++)s.tail[i]=155+54*i;
    if(rule==ParcelStack)for(int i=0;i<4;i++)s.tail[i]=72+26*i;
}
void scoreMonday(int i,int amount,const string& msg){
    run.stats[i].points=max(0,run.stats[i].points+amount);
    burst(p[i].x,p[i].y-92,amount>0?gold:red,msg,8);
}
void replyTick(){
    auto& w=run.shift.field;
    if(frame%93==1)w.token=min(4,w.token+1);
    for(int j=0;j<4;j++){
        auto& mail=w.npc[j];
        if(!mail.hp&&w.token){
            --w.token;mail.hp=1;mail.x=(roundKey+j+frame)%2?203:1077;
            mail.y=489;mail.vx=(mail.x<640?1:-1)*(1.77f+.12f*j);
        }
        if(!mail.hp)continue;
        mail.x+=mail.vx;
        int sender=-1;
        for(int i=0;i<4;i++)if(active(i)&&p[i].attack&&abs(p[i].x-mail.x)<94&&p[i].y>426){
            sender=i;break;
        }
        if(sender>=0){
            mail.hp=0;++run.count;scoreMonday(sender,1,"ANTWORT");
            // Reply-all always leaves a successor. Every third reply forks an extra copy.
            w.token=min(8,w.token+1+int(run.count%3==0));
        }else if(abs(mail.x-640)<5){mail.hp=0;w.value=max(0,w.value-1);burst(640,471,red,"SPAM!",8);}
    }
}
void officeTick(){
    auto& d=run.shift;auto& s=d.room;
    if(rule==MailAll){replyTick();return;}
    if(rule==Twins)return;
    if(rule==DeveloperWar){
        auto& f=p[d.leader];
        if(active(d.leader)&&frame%305==1){f.super=min(100,f.super+24);burst(f.x,f.y-84,gold,"HOTFIX",10);}
        return;
    }
    if(rule==Negotiate&&frame%60==0)for(int j=0;j<3;j++){
        int group=0;
        for(int i=0;i<4;i++)if(arrived(i,mondayDesk(j)))group+=side(i)?-1:1;
        if(!group)continue;
        int g=group<0;++d.score[g];s.sector[j]=g+1;
        for(int i=0;i<4;i++)if(side(i)==g&&arrived(i,mondayDesk(j)))++run.stats[i].points;
    }
    if(rule==PaperRoll){
        if(d.lock)--d.lock;
        if(d.owner<0&&!d.lock){int who=claimant(d.x,d.y,48,69);if(who>=0)d.owner=who;}
        if(d.owner>=0){
            int i=d.owner;auto& f=p[i];
            if(!active(i)||f.stun){d.x=clamp(f.x,243.f,1037.f);d.owner=-1;d.lock=16;}
            else if(arrived(i,postGate(i%2))){scoreMonday(i,1,"PAUSE");d.owner=-1;d.x=640;d.lock=40;}
            else d.x=f.x;
        }
    }
    if(rule==MadMonday){
        if(d.lock)--d.lock;
        else for(int i=0;i<4;i++)if(arrived(i,mondayDesk(s.index))){
            s.level[i]=(s.level[i]+1)%3;s.index=(s.index+1+int(frame%2))%3;
            scoreMonday(i,1,"KAFFEE!");d.lock=47;break;
        }
    }
    if(rule==SecretParty&&frame%80==0)s.index=(frame/80+roundKey)%3;
    if(rule==Interview&&frame%226==0){
        s.index=(s.index+1)%8;
        std::fill_n(s.tools,4,0);
    }
    for(int i=0;i<4;i++)if(p[i].mode){
        auto& f=p[i];
        if(s.cool[i])--s.cool[i];
        if(s.tail[i])--s.tail[i];
        if(!active(i)){s.tools[i]=0;continue;}
        if(rule==MovingDay){
            if(f.stun)s.tools[i]=0;
            if(!s.tools[i]&&!f.stun&&arrived(i,640))s.tools[i]=1;
            if(s.tools[i]&&arrived(i,furniture(i))){scoreMonday(i,1,"EINGEZOGEN");s.tools[i]=0;}
        }
        if(rule==RemoteHell){
            if(!s.tail[i]&&arrived(i,640)&&f.attack){s.tail[i]=190;burst(640,380,gold,"ONLINE",4);}
            if(s.tail[i]&&arrived(i,camera(i))&&frame%30==0)++run.stats[i].points;
            if(!s.tail[i]&&frame%103==0)shots.push_back({f.x,-12,0,440,-1,125,2});
        }
        if(rule==ParcelStack){
            if(!s.tail[i]){
                int col=(s.level[i]*7+2*i)%3;
                if(arrived(i,mondayDesk(col))){
                    ++s.sector[i*3+col];scoreMonday(i,1,"SORTIERT");
                    if(s.level[i]%3==2&&s.sector[i*3]&&s.sector[i*3+1]&&s.sector[i*3+2]){
                        std::fill_n(s.sector+i*3,3,0);
                        for(int j=0;j<4;j++)if(i!=j&&active(j)){shots.push_back({p[j].x,31,0,559,-1,106,2});s.cool[j]=55;}
                        burst(f.x,356,milk,"REIHE!",12);
                    }
                }
                ++s.level[i];s.tail[i]=137+s.cool[i];
            }
        }
        if(rule==MopRun){
            if(abs(f.x-spotlight())<70&&f.y>446&&!s.cool[i]){
                s.cool[i]=68;scoreMonday(i,-1,"NASS");hit(i,sign(f.x-640),9,90,true);
            }
            if(frame%90==0&&f.ground==0&&!s.cool[i])++run.stats[i].points;
        }
        if(rule==Theft||rule==FakeSick){
            bool spotted=abs(f.x-spotlight())<91&&f.y>443&&!f.guarding&&!f.roll;
            if(spotted&&s.tools[i]){s.tools[i]=0;s.cool[i]=59;burst(f.x,434,red,"ERWISCHT",8);}
            if(!spotted&&!s.cool[i]&&arrived(i,982))s.tools[i]=1;
            if(s.tools[i]&&arrived(i,296)){
                if(rule==FakeSick&&frame%220<94)continue;
                scoreMonday(i,1,rule==Theft?"BEUTE":"KRANK");s.tools[i]=0;
            }
        }
    }
}
void officeInput(int i,Keys& k){
    auto& d=run.shift;auto& s=d.room;auto& w=d.field;auto& f=p[i];
    if(rule==Twins||rule==DeveloperWar)return;
    if(rule==MadMonday&&f.mode!=3){
        if(s.level[i]==1)k.move=-k.move;
        if(s.level[i]==2)std::swap(k.jump,k.hit);
    }
    if(f.mode==3){
        float x=640;bool attack=false;
        switch(rule){
            case MailAll:{float best=1e6f;for(auto& u:w.npc)if(u.hp&&abs(u.x-f.x)<best){best=abs(u.x-f.x);x=u.x;}attack=true;break;}
            case MovingDay:x=s.tools[i]?furniture(i):640;attack=true;break;
            case Negotiate:x=mondayDesk((i+frame/540)%3);attack=true;break;
            case MadMonday:x=mondayDesk(s.index);break;
            case RemoteHell:x=s.tail[i]?camera(i):640;attack=!s.tail[i];break;
            case PaperRoll:x=d.owner==i?postGate(i%2):d.x;attack=d.owner>=0&&d.owner!=i;break;
            case ParcelStack:x=mondayDesk((s.level[i]*7+2*i)%3);break;
            case MopRun:x=f.x<640?372:908;break;
            case Theft:case FakeSick:x=s.tools[i]?296:982;break;
            default:x=mondayDesk(nextDesk(i));break;
        }
        chase(i,k,x,535,attack);
        if((rule==Theft||rule==FakeSick||rule==MopRun)&&f.ground==0){
            float dx=spotlight()-f.x,closing=(f.vx/60-8.95f*cos(frame*.024f))*sign(dx);
            if(rule==MopRun){if(abs(dx)<91+max(0.f,closing)*8)k.jump=true;}
            else if(s.tools[i]&&abs(dx)<103+max(0.f,closing)*2){
                if(f.block>=60)k.jump=true;
                else{k.guard=true;k.move=dx<0&&f.x>340?-1:0;}
            }
        }
        if((rule==ShiftBoss||rule==Brew||rule==Interview||rule==SecretParty)&&arrived(i,x)){
            k.hit=rule!=SecretParty||abs(beat())<=10;k.move=0;
        }
    }
    if((rule!=ShiftBoss&&rule!=Brew&&rule!=Interview&&rule!=SecretParty)||!k.hit||s.cool[i]||f.stun)return;
    for(int j=0;j<3;j++)if(arrived(i,mondayDesk(j))){
        if(rule==Interview&&s.tools[i])return;
        if(rule==SecretParty&&abs(beat())>12)return;
        s.cool[i]=28;bool right=j==nextDesk(i);
        if(rule==Interview)s.tools[i]=1;
        if(!right){scoreMonday(i,-1,"IRRTUM");s.level[i]=0;return;}
        if(rule==Brew){
            if(++s.level[i]!=3){burst(f.x,413,gold,ingredients[j],5);return;}
            s.level[i]=0;
            for(int other=0;other<4;other++)if(i!=other&&active(other)&&abs(p[other].x-f.x)<350)
                hit(other,sign(p[other].x-f.x),17,142,true,i);
        }
        if(rule==ShiftBoss)++s.level[i];
        scoreMonday(i,1,rule==SecretParty?"IM TAKT!":rule==Brew?"ESPRESSO!":"RICHTIG!");
        return;
    }
}
bool officeEnd(){
    auto& d=run.shift;
    if(rule==Twins||rule==DeveloperWar)return stockDone();
    int goal=mondayScore[rule-MailAll];
    if(rule==MailAll){
        if(run.count<goal&&d.field.value&&living()&&frame<limit)return false;
        run.passed=run.count>=goal;winner=run.passed?firstSeat():-1;return true;
    }
    if(rule==Negotiate){if(max(d.score[0],d.score[1])<goal&&frame<limit)return false;winner=compareTeams();return true;}
    if(frame<limit&&std::none_of(std::begin(run.stats),std::end(run.stats),[&](Stats a){return a.points>=goal;}))return false;
    winner=topScorer();return true;
}
