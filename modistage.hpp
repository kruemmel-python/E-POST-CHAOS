#pragma once
// Draw the special playfields before foreground actors.
string timeStamp(int ticks){
    if(!ticks)return "–";
    int total=ticks*100/60;
    return to_string(total/100)+","+(total%100<10?"0":"")+to_string(total%100)+" s";
}
void caster(float x,float y,float s,C c){
    disc(x,y,s,s,ink,2);
    oval(x,y,s*.71f,s*.71f,c);oval(x,y,s*.24f,s*.24f,ink);
}
void chairSprite(int j){
    auto& w=run.shift.field;auto& u=w.npc[j];
    if(!u.hp)return;
    bool player=j<4&&p[j].mode;
    C tint=player?tags[j]:C(0x9eaaca);
    float x=seatX(u.x),y=seatY(u.y);
    oval(x,y+20,29,8,ink,92);
    for(int dir:{-1,1}){
        line(x,y+7,x+dir*16,y+14,4,ink);caster(x+dir*17,y+17,4,tint);
        if(u.lock>49)line(x+dir*16,y,x+dir*16-u.vx*8,y-u.vy*8,3,tint);
    }
    box(x-20,y-29,40,33,ink);box(x-17,y-26,34,25,tint);
    actor(u.id,x,y+2,player?.53f:.45f,u.vx<0?-1:1,0,0,0);
    stripe(x-23,y,42,7,tint,4);
    if(u.hp>1)star(x-24,y-36,10,gold,5,t);
    if(player&&!hideGameHUD){
        stripe(x-18,y-72,33,20,tint,3);
        label("P"+to_string(j+1),x,y-62,15,ink);
    }
}
void chairWorld(){
    box(-18,77,1314,542,ink,211);
    float radius=ringRadius();
    oval(640,354,462,218,0x243b53);
    for(int i=0;i<32;i++){
        float a=tau*i/32;
        line(640+448*cos(a),354+208*sin(a),640+462*cos(a),354+215*sin(a),5,i%2?gold:ink);
    }
    oval(640,354,2.1f*radius+3,radius+4,red);
    oval(640,354,2.1f*radius,radius,0x264f68);
    oval(640,354,2.1f*radius*.73f,radius*.73f,0x315e74);
    star(640,354,radius*.54f,0x457785,8,t*.1f);
    if(radius>95)label(rule==Contract?"1 VERTRAG":rule==Weekend?"SAMSTAG":"E-POST",640,354,37,0x92b7b2);
    if(rule==Weekend&&!run.shift.field.task&&frame>0){
        float x=seatX(run.shift.x),y=seatY(run.shift.y);
        star(x,y,30,gold,10,t);label("SA",x,y,18,ink);
    }
    for(int i=chairCount()-1;i>=0;i--)chairSprite(i);
}
void forkliftWorld(){
    auto& w=run.shift.field;
    box(-22,81,1324,530,0x22334b);
    box(62,107,1156,18,ink);box(62,545,1156,18,ink);
    for(int j=0;j<31;j++)for(int h:{109,547})stripe(65+37*j,h,18,13,gold,9);
    for(int i=0;i<4;i++){
        float y=trackY(i);
        box(66,y-46,1148,92,i%2?0x3e5368:0x33495f);
        for(int j=0;j<23;j++)box(73+49*j,y+43,29,4,pale,122);
        for(int j=0;j<8;j++){
            float x=110+j*141;
            line(x,y-18,x+20,y,6,0x647b89);line(x,y+18,x+20,y,6,0x647b89);
        }
        for(int n=0;n<8;n++)for(int q=0;q<2;q++)box(1112+q*10,y-40+n*10,10,10,(n+q)%2?milk:ink);
        for(int j=0;j<3;j++)if(i==(j*5+w.value%4)%4){
            float x=390+j*232;
            box(x-19,y-22,38,53,ink);
            for(int n=0;n<4;n++)box(x-15,y-19+n*12,30,9,n%2?milk:red);
        }
        if(i==(w.value%3+1)%4){
            stripe(441,y-22,145,44,0x57f7cf);
            label("SCHLAG  >>",518,y,20,ink);
        }
        parcel(745,y+1,19);label("?",745,y,23,ink);
    }
    for(int i=0;i<4;i++)if(p[i].mode){
        auto& u=w.npc[i];float x=u.x,y=u.y;
        oval(x,y+29,44,10,ink,75);
        if(w.timer[i])for(int j=0;j<3;j++)line(x-32,y+j*8,x-65-6*j,y+j*8,4,gold);
        actor(p[i].k,x-5,y+7,.63f,1,0,0,0);
        box(x-41,y-8,72,30,ink);box(x-38,y-4,64,22,tags[i]);
        if(rule==OfficeKart&&ride(i)!=2){
            if(ride(i)==0){box(x-42,y-45,12,57,tags[i]);caster(x,y+21,11,gold);}
            else{line(x-32,y+9,x-47,y-38,8,tags[i]);box(x+17,y+14,63,8,gold);}
        }else{box(x+25,y-48,9,74,ink);box(x+27,y-48,4,74,gold);}
        if(rule!=OfficeKart||ride(i)==2){box(x+33,y+18,33,5,milk);box(x-36,y-58,6,49,ink);box(x-36,y-64,71,7,gold);}
        for(int dir:{-1,1})caster(x+dir*22,y+21,10,0x8c9faf);
        label("P"+to_string(i+1),x-7,y+6,16,ink);
    }
}
void defenseWorld(){
    auto& w=run.shift.field;
    if(rule==Zombie)box(-12,80,1304,532,0x131638,81);
    box(602,452,76,83,ink);box(607,459,66,69,rule==Zombie?0x5ba9ae:0xc07b53);
    box(636,459,6,69,ink);box(643,482,6,14,gold);
    stripe(585,414,99,31,gold);label(rule==Zombie?"AUSGANG":"BUFFET",640,429,18,ink);
    for(int j=0;j<4;j++){
        float x=barricadeX(j);
        if(!w.marker[j]){
            box(x-29,524,58,8,0x6ffbdc);box(x-7,508,14,24,0x6ffbdc);
        }else{
            for(int dir:{-1,1})box(x+dir*30-4,509,9,27,ink);
            box(x-39,477,78,40,ink);box(x-35,481,70,30,0xc68049);
            box(x-16,486,32,5,ink);
            if(rule==Zombie){
                for(int sign:{-1,1})line(x-sign*33,504,x+sign*33,456,8,0xeed6aa);
            }else{
                box(x-20,443,40,35,ink);box(x-17,446,34,26,0x65e7c2);
                for(int q=0;q<w.power[j];q++)box(x-9+8*q,452,4,14,ink);
                int target=nextGuest(int(x),125+36*w.power[j]);
                if(target>=0&&w.timer[j]>53-w.power[j]*11)line(x,469,w.npc[target].x,476,4,0x6bffdf);
            }
            box(x-33,435,66,6,ink);box(x-32,436,64.f*w.marker[j]/85,4,gold);
        }
    }
    for(auto& u:w.npc)if(u.hp){
        float x=u.x,y=u.y+2*sin(t*8+x*.1f);
        actor(u.id,x,y,u.vy?1.18f:.75f,u.vx>0?1:-1,sin(t*11),u.lock>30,0);
        if(rule==Zombie){
            C tint=u.vy?red:0x8dff7e;
            oval(x,y-(u.vy?83:53),u.vy?19:13,7,tint,209);
            for(int j:{-1,1})oval(x+j*5,y-(u.vy?83:53),2,3,ink);
        }
        if(!hideGameHUD)poster(to_string(u.hp),x,y-(u.vy?145:89),17,u.vy?red:gold,0,2);
    }
    if(rule==Zombie)for(int j=0;j<4;j++)if(p[j].mode&&!p[j].hp){
        float x=clamp(p[j].x,239.f,1041.f);
        star(x,486,35,ink,8,t);box(x-6,467,12,38,tags[j]);box(x-19,480,38,12,tags[j]);
    }
}
void detectiveWorld(){
    for(int j=0;j<4;j++){
        float x=suspectX(j);
        box(x-69,207,138,178,ink);box(x-64,211,128,169,0x324764);
        actor((12+j*4)%castSize,x,309,.8f,j<2?1:-1,0,0,0);
        box(x-58,313,116,26,j<2?tags[0]:tags[1]);
        label(j<2?"Rot":"Blau",x,326,18,ink);
        label(j%2?"Mit Milch":"Schwarz",x,358,17,milk,1);
        line(x,385,x,534,2,j<2?tags[0]:tags[1]);
        box(x-66,529,132,5,j<2?tags[0]:tags[1]);
    }
}
