#pragma once
// Each chapter has its own moving set and foreground prop. Simulation stays paused.
void filmObject(int n,float x,float y,float a){
    switch(n){
        case 0:
            box(x-68,y-54,136,104,ink);box(x-62,y-48,124,91,0x174753);
            label("+300 %",x,y-14,30,0x5dffc6);
            box(x-51,y+11,102,12,ink);box(x-50,y+12,100*min(1.f,a*2),10,gold);
            break;
        case 1:
            box(x-58,y-62,116,132,ink);box(x-51,y-54,102,114,0xc46147);
            box(x-34,y-38,68,31,ink);label("LEER",x,y-22,20,gold);
            box(x-38,y+6,76,45,ink);box(x-18,y+28,36,21,milk);
            oval(x,y+5+20*std::fmod(a*5,1.f),4,5,0xa38c65);
            break;
        case 2:{
            float gap=35*abs(sin(tau*a));
            for(int j:{-1,1}){
                box(x+j*gap+(j>0?0:-51),y-58,51,112,0xa0b2c5);
                box(x+j*gap+(j>0?0:-5),y-58,5,112,gold);
            }
            parcel(x,y+43,21);break;
        }
        case 3:case 5:case 6:case 8:case 11:case 13:case 14:
            machineSprite(seasonTwo[n].boss,x,y+11*sin(tau*a),a>.8f);
            break;
        case 4:
            for(int h:{-1,1})box(x+h*51,y+12,11,45,ink);
            box(x-68,y,142,15,gold);tool(0,x+40*sin(tau*a),y-9,0);
            envelope(x-27,y-48+16*cos(a*tau),58);
            break;
        case 7:
            for(int j=-1;j<=1;j++){
                float h=y+j*41;
                box(x-65,h-17,130,38,ink);
                for(int v=0;v<6;v++)box(x-51+18*v,h-6,9,13,(v+int(9*a))%3?0x63ffe1:red);
            }
            break;
        case 9:
            box(x-45,y+45,93,9,ink);
            for(int j:{-1,1})caster(x+31*j,y+47,9,pale);
            box(x-30,y-54,59,76,ink);box(x-25,y-48,49,60,0x3e5976);
            box(x-39,y+6,78,13,gold);box(x-6,y+14,12,29,ink);
            line(x+21,y+22,x+42+24*sin(a*tau),y+53,3,pale);
            pcMouse(x+42+24*sin(a*tau),y+53,red,false);
            break;
        case 10:
            actor(devId,x,y+69,1.31f,-1,0,abs(sin(tau*a)),0);
            for(int j:{-1,1})pcMouse(x+57*j,y-27+24*j*cos(tau*a),j>0?red:0x42ebdb,false);
            break;
        case 12:
            for(int j=0;j<4;j++)caster(x-48+32*j,y+37,16,0x667a8b);
            box(x-68,y+14,135,13,gold);
            parcel(x-49+96*std::fmod(2*a,1.f),y-13,25);
            break;
    }
}
void sceneStrip(int n){
    C color[]={0x36557d,0x563f67,0x205d61,0x465577,0x5d4260};
    float a=viewOptions.calm()?.62f:std::fmod(max(0.f,t-beganAt),8.f)/8.f;
    float phase=min(1.f,4*a);
    box(68,184,464,248,ink);box(74,190,452,236,color[n%5]);
    for(int j=0;j<7;j++){
        float x=82+63*j;
        box(x,198,55,147,0x183048,156);
        for(int k=0;k<6;k++){
            float y=207+22*k;
            box(x+5,y,45,14,0x7897ad,124);
            if((j+2*k+int(a*5))%5==1)box(x+7,y+3,23,4,0x88f6dd);
        }
    }
    for(int j=0;j<3;j++){
        float x=118+164*j;
        poly(milk,{{x-29,197},{x+24,197},{x+76,359},{x-61,359}},23);
        box(x-31,196,61,6,milk);
    }
    box(74,352,452,74,0x1d2b48);box(74,351,452,5,0x79a1b5);
    for(int j=0;j<11;j++)stripe(74+j*41,392,20,11,gold,9);
    float x=135+56*phase;
    int k=slot[max(0,nextLocal(-1))];
    actor(k,x,379,1.19f,1,a<.25f?sin(12*tau*a):0,a>.77f,0,a>.57f&&a<.7f);
    if(n==3||n==5||n==8||n==13)for(int j=0;j<4;j++){
        float xx=241+j*73.f,yy=211+146*std::fmod(2*a+j*.61f,1.f);
        if(n==5)parcel(xx,yy,12);else envelope(xx,yy,29);
    }
    filmObject(n,380,309,a);
    if(a>.52f&&a<.86f)star(262,277,19+7*sin(6*tau*a),gold,7,a*tau);
    stripe(81,198,187,27,ink);label(stages[min(arenaCount-1,seasonTwo[n].room)],178,211,16,milk,1,0,171);
    int second=int(a*14.8f);
    string stamp=n==0?"05:59:"+string(second<10?"0":"")+to_string(second):"PLUS 300";
    label(stamp,445,211,17,gold,1);
    box(74,416,452,4,ink);box(74,416,452*a,4,0x75edcf);
}
void dialogLine(const string& s,float y,C color){
    if(s.size()<52){label(s,876,y+12,20,color,1,0,622);return;}
    auto i=s.find(' ',s.size()/2-7);
    if(i==string::npos){label(s,876,y,20,color,1,0,622);return;}
    label(s.substr(0,i),876,y,20,color,1,0,624);
    label(s.substr(i+1),876,y+25,20,color,1,0,624);
}
void secondPage(){
    auto& q=file().second;
    bool complete=!resetting&&q.chapter==15;
    int id=resetting?0:min(14,q.chapter);
    auto& chapter=seasonTwo[id];
    for(int j=0;j<15;j++){
        float x=115+75*j;
        if(j)line(x-57,144,x-16,144,3,j<=id?gold:pale);
        disc(x,144,16,16,j==id?gold:j<id?0x55e6c6:0x435877);
        label(to_string(j+1),x,144,16,j<=id?ink:milk);
        if(!resetting&&(q.secrets&(1<<j)))star(x+14,132,7,0xcea0ff,5);
    }
    box(539,184,674,248,0x263855);sceneStrip(id);
    label(chapter.name,876,213,30,gold,0,0,625);
    dialogLine(chapter.opening,257,milk);
    dialogLine(chapter.voice,317,pale);
    label(eventGoal(id),876,374,19,0x79f5cf,1,0,623);
    if(complete){
        Field completed;completed.signs=q.votes;completed.jobs=q.tasks;completed.secrets=q.secrets;
        label(outcomes[endings(completed)],876,407,17,gold,1,0,630);
    }else{
        int quests=resetting?0:std::popcount(unsigned(q.tasks)),rooms=resetting?0:std::popcount(unsigned(q.secrets));
        label("Nebenaufträge   "+to_string(quests)+" / 15     •     Geheimarchive   "+to_string(rooms)+" / 6",876,407,17,0xe1baff,1);
    }
    for(int j=0;j<2;j++){
        float x=355+566*j;
        stripe(x-260,453,511,113,j==focus?gold:0x374766,16);
        C tint=j==focus?ink:milk;
        label(j?chapter.fast:chapter.team,x,489,24,tint,0,0,473);
        label(j?(chapter.boss?"+3 Schaden pro Treffer":"Schnellere Schalter oder Lieferung"):"Schutz für alle und eine Teamstimme",x,534,18,tint,1,0,453);
    }
}
void thirdPage(){
    auto& q=file().third;
    int id=resetting?0:min(24,q.chapter);
    auto& ep=returns[id];
    for(int j=0;j<25;j++){
        float x=100+45*j;
        if(j)line(x-31,142,x-15,142,3,j<=id?gold:pale);
        disc(x,142,15,15,j==id?gold:j<id?0x62dcbf:0x394765);
        label(to_string(j+1),x,142,15,j<=id?ink:milk);
        if(!resetting&&(q.secrets&(1<<j)))star(x+11,127,7,0xc799ff,5);
    }
    float age=viewOptions.calm()?2.45f:std::fmod(max(0.f,t-beganAt),7.f);
    float open=clamp((age-1.08f)*2.1f,0.f,1.f);
    box(75,179,446,251,0x243450);
    static constexpr C palette[]={0x456296,0x684089,0x22556b,0x713e4a,0x805930};
    C tint=palette[(ep.room+id)%5];
    box(80,184,436,232,tint);
    for(int j=0;j<8;j++){
        float x=89+53*j;
        box(x,221,47,146,ink,117);
        for(int z=0;z<6;z++)box(x+6,231+21*z,32,12,(id+j+z)%4?pale:gold,85);
    }
    box(80,365,436,51,ink);
    label(stages[ep.room],297,201,18,milk,1,0,395);
    float x=139+72*clamp(age,0.f,1.f);
    int protagonist=id?slot[max(0,nextLocal(-1))]:0;
    actor(protagonist,x,368,1.08f,1,age<1?sin(24*age):0,age>1&&age<1.38f,0);
    if(ep.boss)machineSprite(ep.boss,393,303+11*sin(age*4),false);
    else{
        float y=339-16*sin(age*5)*open;
        box(333,y-33,107,63,ink);box(337,y-28,99,54,0xc78c51);
        box(376,y-28,24,54,0xf5c775);
        for(int side:{-1,1})line(386+side*49,y-31,386+side*(4+80*open),y-31-open*43,8,0xf1ba7d);
        if(open>.06f){
            float sy=y-28-63*open;
            star(387,sy,45*open,gold,9,age);
            if(id==0||id==23){disc(387,sy,25,25,ink);label(id?"15:58":"KI",387,sy,16,red);}
            else if(ep.parcel)envelope(387,sy,55);
            else {disc(387,sy,24,24,ink);label("×"+to_string(ep.targets),387,sy,17,milk);}
        }
    }
    if(!id){
        label("ACHTUNG! NICHT ÖFFNEN!",298,380,15,gold);
        label("INHALT WURDE BEREITS DREIMAL REKLAMIERT!",298,400,14,milk,1,0,416);
    }else{
        int rooms=resetting?0:std::popcount(unsigned(q.secrets));
        label("Geheimarchive   "+to_string(rooms)+" / 9     •     Enden   "+to_string(std::popcount(unsigned(file().seen)))+" / 8",298,391,18,0xe6c6ff,1);
    }
    box(80,416,436*age/7,5,gold);
    box(539,179,675,251,0x263855);
    label(ep.name,876,208,29,gold,0,0,623);
    dialogLine(ep.opening,248,milk);dialogLine(ep.voice,305,pale);
    label(returnGoal(id),876,363,20,0x79f5cf,1,0,622);
    for(int j=0;j<3;j++){
        int hearts=trust(q.votes,id,j);
        label(allies[j]+"  "+to_string(hearts)+(hearts>=8?"   Partner":" / 8"),656+j*218,402,19,hearts>=8?gold:0xe1baff,1);
    }
    for(int j=0;j<2;j++){
        float center=354+565*j;int who=(id+j)%3;
        stripe(center-259,453,509,113,j==focus?gold:0x354b69,16);
        C tint=j==focus?ink:milk;
        label(j?ep.fast:ep.team,center,485,23,tint,0,0,465);
        label(allies[who]+" +1     /     "+(j?"Tempo oder Boss-Schaden":"Schutz für alle"),center,533,18,tint,1,0,467);
    }
    label("Ab 4 Vertrauen     •     Rita heilt     •     Torsten gibt einen Sprung     •     Ralf verstärkt Treffer",640,593,18,pale,1);
}
void endGallery(){
    int seen=file().seen;
    label("Eure Freitage   "+to_string(std::popcount(unsigned(seen)))+" / 8",640,144,31,milk);
    label("Mit acht Vertrauenspunkten kommt ein Partner ins Finale. Jede Kombination hat ein eigenes Ende.",640,184,19,pale,1);
    for(int id=0;id<8;id++){
        bool shown=(seen&(1<<id))!=0;
        float x=353+id%2*575,y=246+99*(id/2);
        stripe(x-272,y-39,541,85,shown?0x484068:0x263855,10);
        if(shown)star(x-232,y,26,gold,7,viewOptions.calm()?0:t*.42f);
        else{disc(x-232,y-5,10,14,pale,4);box(x-248,y-6,32,23,pale);disc(x-232,y+4,4,4,ink);}
        string need;
        if(!id)need="Alle drei Partner, höchstens zwei Archive";
        else if(id==7)need="Alle drei Partner, mindestens drei Archive";
        else for(int j=0;j<3;j++)if(id&(1<<j))need+=(need.empty()?"Nur ":" + ")+allies[j];
        label(shown?finalNames[id]:"Ende "+to_string(id+1),x+27,y-12,22,shown?gold:pale,0,0,418);
        if(shown){
            auto& text=finalLines[id];
            auto split=text.find(' ',text.size()/2-7);
            label(text.substr(0,split),x+27,y+9,16,milk,1,0,421);
            label(text.substr(split+1),x+27,y+27,16,milk,1,0,421);
        }else label(need,x+27,y+17,17,milk,1,0,425);
    }
    stripe(405,631,460,55,gold);label("ENTER   Zur Kapitelkarte",640,656,23,ink);
}
