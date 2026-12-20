#pragma once
void managerAction();
#include "modikern.hpp"
void applyBossHit(int damage){
    auto& b=run.chief;b.health=max(0,b.health-damage);b.flash=10;
    burst(b.x,b.y-26,red,"-"+to_string(damage));tone(118,55,.09f);shake=max(shake,5);
}
void finishTarget(){
    burst(run.tx,run.ty,gold,"ERLEDIGT!",22);tone(660,1140,.11f);
    if(++run.count<10)positionTarget();
}
void objectiveHit(int i,float x,float y,float reach,float height,int damage,int& mask){
    if(i<0||(mask&16))return;
    if(rule>=Cup)modi::strike(i,x,y,reach,height,damage,mask);
    if(rule==Targets&&abs(run.tx-x)<reach+15&&abs(run.ty-y)<height+7){
        mask|=16;
        if(gathering)targetClaimed=true;else finishTarget();
    }
    auto& b=run.chief;
    if(rule==Chief&&!b.flash&&abs(x-b.x)<reach+70&&abs(y-b.y)<height+59){
        mask|=16;if(gathering)bossDamage+=damage;else applyBossHit(damage);
        p[i].super=min(100,p[i].super+damage);run.stats[i].hits++;
    }
}
void managerAction(){
    auto& b=run.chief;
    if(b.flash)--b.flash;
    b.phase=b.health*2<b.maximum;
    int speed=b.cycle<90?2:1;
    b.cycle+=speed;
    // Give the chair a wider route and vary how fast it crosses the platforms.
    b.x=640+sin(frame*.021f+.38f*sin(frame*.033f))*347;
    b.y=427+sin(frame*.041f)*47;
    if(b.cycle>=90&&b.cycle<90+speed){
        b.cycle=90;
        b.aim=b.x;
        float nearest=10000;
        for(int i=0;i<4;i++)if(active(i)&&(abs(p[i].x-b.x)<nearest||(abs(p[i].x-b.x)==nearest&&p[i].x<b.aim))){
            nearest=abs(p[i].x-b.x);b.aim=p[i].x;
        }
        tone(215,675,.16f);
    }
    if(b.cycle<(b.phase?144:162))return;
    if(b.action==0){
        burst(b.aim,488,red,"ABGELEHNT!",32);shake=13;
        for(int i=0;i<4;i++)if(abs(p[i].x-b.aim)<91)hit(i,sign(p[i].x-b.aim),18,117,true);
    }else if(b.action==1){
        for(int j=0;j<7;j++)shots.push_back({215.f+j*142,-36.f-(j%2)*118,0,480,-1,135,2});
    }else{
        for(int d:{-1,1})shots.push_back({b.x,496,490.f*d,0,-1,150,6});
    }
    tone(121,33,.19f);b.cycle=0;b.action=(b.action+1+rnd(2))%3;
}
void fall(int i){
    const string lines[]={"Erfolgreich ausgestempelt.","Zurück an den Absender!","Empfänger nicht angetroffen.","Die Sendung wurde umgeleitet."};
    if(p[i].credit&&timed())radio::add(lines[(max(0,frame)+i)%4],1,150);
    auto& f=p[i];f.hp--;f.wait=70;
    auto& s=run.stats[i];s.falls++;
    if(f.credit&&f.last>=0){
        auto& a=run.stats[f.last];a.kos++;
        if(rule==Clocked)a.points++;
    }
    if(rule==Clocked)--s.points;
    if(rule==Collect)s.points/=2;
    if(rule==Practice||timed()){f.hp=1;f.wait=rule==Practice?24:60;}
    if(rule==Survival&&i==1){run.count++;f.hp=1;f.wait=60;}
    if(rule>=Cup)modi::dropped(i);
    desk::lost(i);
}
void objectives(){
    shiftPlatforms();
    if(rule>=Cup)modi::advance();
    if(rule==Chief)managerAction();
    if(rule==Collect){
        if(frame%75==1){
            auto d=decks[rnd(4)];
            run.coins.push_back({d.x+25+rnd(int(d.w)-50),d.y-44,510});
        }
        for(auto& c:run.coins){
            c.life--;
            int i=claimant(c.x,c.y,44,55);if(i>=0){
                run.stats[i].points++;c.life=0;tone(700,1070,.07f);burst(c.x,c.y,gold,"+1",4);
            }
        }
        std::erase_if(run.coins,[](auto c){return c.life<=0;});
    }
}
int wind(){return rule!=DeskGames&&opt.hazards&&stage==3&&frame>0&&frame%510>332?((frame/510)%2?-1:1):0;}
int bestScore(){
    int best=-100000,idx=-1;
    for(int i=0;i<4;i++)if(p[i].mode){
        int n=run.stats[i].points;
        if(n>best){idx=i;best=n;}
        else if(n==best)idx=-1;
    }
    return idx;
}
void evaluate(){
    if(rule==Practice||desk::sheet.frozen)return;
    if(rule>=Cup){
        if(!modi::done())return;
    }else if(rule==Targets){
        if(run.count<10&&frame<limit)return;
        if(run.count>=10)winner=0;
    }else if(rule==Chief){
        if(run.chief.health>0&&living())return;
        if(!run.chief.health)for(int i=0;i<4;i++)if(p[i].hp){winner=i;break;}
    }else if(rule==Survival){
        if(p[0].hp)return;
    }else if(timed()){
        if(frame<limit)return;
        winner=bestScore();
    }else{
        int last=-1;
        for(int i=0;i<4;i++)if(p[i].hp){
            if(last>=0&&enemy(i,last))return;
            last=i;
        }
        winner=last;
    }
    if(rule<Cup)run.passed=winner==0&&opt.rule==Tour;
    if(opt.rule==Tour&&onlyBots()&&!(run.passed&&chapter==5))autoNext=240;
    radio::result(rule==Chief?(winner<0?"Urlaub abgelehnt!":"Der Chef macht jetzt Pause."):
        winner>=0?wardrobe::lineFor(p[winner].k):"Morgen ist auch noch eine Schicht.");
    run.shift.invoice=shiftFX::damage;desk::finish();scene=Result;tone(350,940,.49f);
    if(testBench||course::step>=0||cpuShow||rule==Sandbox||customSession)return;
    bool human=false;
    for(int i=0;i<4;i++)if(p[i].mode&&p[i].mode!=3&&p[i].mode!=8){
        auto& l=desk::sheet.line[i];
        book.earned[p[i].k]|=int(l.entry)|2*int(l.tech)|4*int(l.master);
        human=true;records.kos+=run.stats[i].kos;
        if(p[i].k<64)records.heroes|=uint64_t(1)<<p[i].k;else records.heroesHigh|=1ULL<<(p[i].k-64);
        if(rule==Collect)records.stamps=max(records.stamps,run.stats[i].points);
    }
    if(human){
        records.rounds++;if(stage<64)records.arenas|=uint64_t(1)<<stage;else records.arenasHigh|=1ULL<<(stage-64);
        if(rule==Chief&&winner>=0)records.chiefs++;
        if(rule==Targets&&winner==0&&(!records.targetTime||frame<records.targetTime))records.targetTime=frame;
        if(rule==Survival)records.wave=max(records.wave,run.count);
        if(opt.rule==Tour&&run.passed&&p[0].mode!=3&&p[0].mode!=8){
            if(chapter==5&&progress.next!=6)records.cups++;
            if(chapter+1>=progress.next)progress={chapter+1,p[0].k,opt};
        }
        bookDirty=true;
    }
}
string durationText(int ticks){
    int sec=(max(0,ticks)+59)/60;
    return to_string(sec/60)+":"+(sec%60<10?"0":"")+to_string(sec%60);
}
