// Reuse the full finals, migration and prediction suite.
#define main validation140
#include "figuren140.cpp"
#undef main
void staff150(){
    static_assert(std::size(technique::forms)==9&&std::size(technique::tint)==9);
    for(int k=80;k<100;k++)for(int dir:{-1,1})for(bool rev:{false,true}){
        reverseOrder=rev;arena(k,true,dir);
        auto title=roles[k].name+" "+to_string(dir);
        steps(1,skill);check(!shots.empty()&&shots[0].kind==k+18&&p[0].move==k+70,"Berufstrick "+title);
        steps(47);check(p[1].stress>0&&shots.empty(),"Treffer und Ende "+title);
        arena(k,true,dir);p[0].super=100;
        p[0].x=640-dir*355;p[1].x=640+dir*355;steps(1,skill);steps(171);
        check(!run.stats[0].hits,"Finale aus sicherer Entfernung "+title);
        for(int variant=1;variant<=3;variant++){
            arena(k,true,dir);p[0].skillMode=variant;steps(1,skill);
            check(p[0].move==ArtA+variant-1,"Alternative "+title);
            steps(54);check(!p[0].attack&&shots.empty(),"Alternative beendet "+title);
        }
        arena(k,true,dir);p[0].finishMode=1;p[0].super=100;steps(1,skill);
        check(p[0].move==Encore&&!p[0].super,"Zweites Finale "+title);
        steps(89);check(p[1].stress&&shots.empty(),"Zweites Finale trifft "+title);
    }
    reverseOrder=false;
}
void research150(){
    arena();p[1].x=905;
    for(int j=1;j<=8;j++){
        steps(1,{0,true,true,false,true});check(p[0].form==j,"Form "+to_string(j));steps(21);
    }
    steps(45);check(p[0].debugBoxes&&p[0].compiler>=4,"Developer Mode");
    steps(1,{0,true,true,false,true});check(p[0].form==1,"Formenumlauf");
    arena();p[0].form=6;p[0].formTime=601;p[0].cd=24;
    steps(4);check(p[0].cd==19,"Multicore verkürzt Regeneration");
    arena();p[0].form=7;p[0].formTime=151;p[1].x=880;steps(1);
    check(shots.size()==1&&shots[0].kind==19,"Robotik");
    arena();p[0].form=8;p[0].formTime=600;p[0].super=100;
    steps(1,skill);check(p[0].move==Rebuild&&p[0].rebuild>0&&!p[0].super,"Developer-Finale");
    steps(68);check(!p[1].stress,"Rebuild Warnung");steps(2);
    check(p[1].stress>0,"Rebuild trifft");
    for(int d:{-1,1}){
        arena(devId,true,d);p[1].x=p[0].x+133*d;
        steps(1,{0,true,true,true,true});check(p[0].move==Beard,"Bart & Drop");
        steps(6);check(p[1].stress>0&&(p[1].x-p[0].x)*d<0,"Seitenwechsel");
    }
}
void team150(){
    for(int n:{3,4}){
        arena();rule=Chief;
        for(int j=0;j<n;j++){auto& f=p[j];f.mode=1;f.k=80+j;f.hp=1;f.x=540+42*j;f.y=535;f.ground=0;f.super=100;}
        Keys inputs[]={skill,skill,skill,skill};
        tick(inputs);for(int j=0;j<n;j++)check(p[j].joined==n&&p[j].move==Pair&&!p[j].super,"Gruppenfinale "+to_string(n));
        steps(18);for(int j=0;j<n;j++)check(p[j].joined==n&&!p[j].stress,"Gruppenfinale nach Warnung "+to_string(n));
    }
    arena(2);p[2]=p[1];p[2].k=85;p[2].x=702;
    steps(1,{1,false,true,false,true});steps(1,{1});
    check(p[1].stress&&p[1].last==0,"Wurf trifft");steps(8);
    check(p[2].stress>0&&p[2].last==0&&desk::sheet.cause[2].move==desk::Object,"Domino trifft Dritten");
}
void pressure150(){
    for(int d:{-1,1}){
        arena(81,true,d);
        shots.push_back({p[0].x+34*d,p[0].y-44,-555.f*d,0,1,25,117});
        a::pressure(0,1,d*56.f,0,false,16);check(p[0].ai.guard,"Zeitwächter");
        shots.clear();auto& f=p[0];auto& b=p[1];
        f.ai={};f.ground=-1;f.airClock=11;f.airChain=1;f.cd=8;
        a::pressure(0,1,d*56.f,0,false,17);check(f.ai.hit&&f.ai.move==d,"Parallel-Ich");
        f.ai={};f.ground=0;b.stress=145;b.stun=8;f.cd=0;f.super=61;
        a::pressure(0,1,d*56.f,0,false,18);check(f.ai.hit&&f.ai.heavy,"Kernelmodus");
        f.ai={};b.stun=0;b.attack=18;
        a::pressure(0,1,d*56.f,0,false,19);check(f.ai.guard&&f.ai.move==d,"Ralf Prime");
    }
}
int main(){
    validation140();
    staff150();research150();team150();pressure150();
    std::cout<<"Gesamt "<<tests<<" Prüfungen, "<<fails<<" Fehler\n";
    return fails?1:0;
}
