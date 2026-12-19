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
