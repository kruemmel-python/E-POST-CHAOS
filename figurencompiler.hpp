#pragma once
void futureShot(const Missile& s){
    float x=s.x,y=s.y;
    float phase=viewOptions.calm()?0:t;
    if(s.kind>=66&&s.kind<=117){
        int k=s.kind-18;auto c=roles[k].color;
        line(x,y,x-s.vx*.052f,y-s.vy*.052f,7,c);
        if(k==48||k==53||k==57||k==61){
            line(x,y,x-s.vx*.037f,y-s.vy*.037f,3,milk);
            star(x,y,11,c,k==48?4:6,phase*8);
        }else if(k==51){
            for(int j:{-1,0,1})disc(x+j*8,y-7-abs(j)*3,8,7,c,1);
            line(x-4,y,x+2,y+7,4,gold);line(x+2,y+7,x-2,y+15,3,gold);
        }else tool(k,x,y,phase*6);
        return;
    }
    if(s.kind<=54){
        int k=s.kind-7;
        C c=roles[k].color;
        line(x,y,x-s.vx*.052f,y-s.vy*.052f,7,c);
        if(k==34){
            box(x-11,y-13,22,26,ink);box(x-9,y-11,18,22,0x68ffbb);
            label(to_string((s.life/4)%10),x,y,16,ink,1);
        }else if(k==44){
            for(int j:{-1,0,1})disc(x-8*j,y+sin(phase*7+j)*5,10,8,0x84e7ff,1);
            oval(x+2,y-2,5,4,milk);
        }else if(k==42){
            for(int j=0;j<5;j++)box(x+(j%3-1)*9,y+(j/3-1)*10,9,9,j%2?c:pale);
        }else if(k==40||k==35){
            for(int j=-1;j<=1;j++)line(x-16,y,x+16,y+11*j,4,k==35?red:gold);
        }else tool(k,x,y,k==37?phase*5:s.vx>0?1.1f:-1.1f);
        return;
    }
    C c=s.owner>=0&&s.owner<4?roles[p[s.owner].k].color:gold;
    line(x,y,x-s.vx*.05f,y-s.vy*.05f,5,c);
    if(s.kind==62){
        box(x-22,y-14,44,28,milk);box(x-22,y-14,44,7,red);
        label("404",x,y+3,17,ink,2);return;
    }
    if(s.kind==65){pcMouse(x,y,0x73ffe5,false);return;}
    star(x,y,15,c,4+s.kind%5,phase*5);
    disc(x,y,6,6,milk,1);
}
void showLimits(float x,float y,float w,float h,C c){
    box(x-w,y-h,w*2,h*2,c,39);
    for(int d:{-1,1}){line(x-w,y+d*h,x+w,y+d*h,2,c);line(x+d*w,y-h,x+d*w,y+h,2,c);}
}
void rebuildLight(const Fighter& f,float phase){
    int step=240-f.rebuild;
    float x=f.x,y=f.y-48,left=x<640?733.f:19.f;
    float radius=clamp(step/69.f,0.f,1.f);
    if(f.move==technique::Rebuild){
        if(step<69){
            oval(x,y,372,126,0x38f8db,27);
            for(int d:{-1,1})line(x+d*372,y-116,x+d*372,y+90,4,gold);
            float xx=clamp(x,153.f,1127.f);
            box(xx-116,y-162,232,29,ink);
            label("ROLLEN ODER BLOCKEN",xx,y-149,16,gold,1);
            box(xx-116,y-134,232*radius,5,0x43fdb9);
        }
    }
    if(!viewOptions.calm()&&step>=55&&step<=161){
        float spread=clamp((step-55)/26.f,0.f,1.f)*clamp((161-step)/68.f,0.f,1.f);
        for(int platform=0;platform<4;platform++){
            auto d=decks[platform];
            for(int j=0;j<20;j++){
                float sx=d.x+(j+.5f)*d.w/20.f;
                float a=j*2.39f+platform;
                float px=sx+spread*113*cos(a),py=d.y+spread*(132*sin(a)-74);
                box(px-7,py-11,14,22,0x092b3c,190);
                line(px-5,py-5,px+5,py-5,3,0x6eedff);
                if(j%2)box(px-1,py-7,3,12,gold);
                else{box(px-4,py-6,9,13,0x75eecc);box(px-2,py-3,5,7,ink);}
            }
        }
        for(int n=0;n<21;n++){
            float a=phase+n*tau/21;
            float px=x+spread*364*cos(a),py=y+spread*123*sin(a);
            star(px,py,4+n%7,n%3?0x88ffe1:gold,4,a);
        }
    }
    box(left,61,528,287,0x081a27,224);box(left,61,528,32,0x225d6f);
    label("KR COMPILER IDE    /    REALITY REBUILD",left+264,77,21,milk,1);
    const char* log[]={"Analysiere Spielwelt ...","100 Mitarbeiter erkannt.","Überstunden gefunden.","Entferne Überstunden ...",
        "Warnung!","Geschäftsführung reagiert nicht.","Starte vollständige Neukompilierung ...","BUILD SUCCESSFUL!","FEIERABEND.EXE gestartet."};
    for(int j=0;j<9;j++)if(step>=(j<7?j*9:69+(j-7)*9))
        label(log[j],left+264,111+j*27,18,j==4||j==5?gold:j<7?pale:0x78ffd4,1,0,499);
}
void compilerLight(int i,float phase){
    auto& f=p[i];float x=f.x,y=f.y-48;auto c=roles[f.k].color;
    if(f.bluescreen){
        box(x-47,y-26,94,50,0x1862df,211);
        label(":(",x-24,y-9,24,milk,1);
        for(int j=0;j<3;j++)box(x-13,y-12+j*8,43-7*j,3,milk);
        box(x-41,y+14,82*(103-min(103,f.bluescreen))/103.f,4,pale);
    }
    if(f.captured||f.catchTime){
        disc(x+43*f.face,y-12,13,13,f.captured?gold:0x63efd2);
        label(f.captured?"↗":"?",x+43*f.face,y-12,18,ink,1);
    }
    if(f.branchTime){
        float at=f.branchX,h=f.branchY;
        oval(at,h,34,6,0x60ffe1,140);line(at,h,at,h-41,3,0x60ffe1);
        line(at,h-15,at+23,h-30,4,0x60ffe1);
        for(int d:{-1,1})disc(at+(d>0?23:0),h-(d>0?30:41),6,6,gold,1);
    }
    if(f.precharge){box(x-38,y-69,76,6,ink);box(x-37,y-68,74*f.precharge/50.f,4,gold);}
    if(f.move==technique::Pair&&f.tandem>0&&f.attack){
        const auto& team=duo::list[f.tandem-1];
        auto other=roles[f.k==team.left?team.right:team.left].color;
        for(int n=0;n<7;n++){
            float a=phase*6+tau*n/7.f,r=53+abs(24-f.attack)*1.3f;
            star(x+r*cos(a),y+r*.83f*sin(a),7,n%2?c:other,4,a);
        }
        if(f.k==team.left)label(team.title,clamp(x,205.f,1075.f),y-109,18,gold,1,0,365);
    }
    if(f.attack&&f.move==technique::Riposte){
        for(int j=0;j<6;j++){
            float a=(j-2.5f)*.49f+(f.k%7-3)*.06f;
            float l=58+(13-f.attack)*4+(j%3)*6;
            line(x+f.face*l*cos(a),y+l*sin(a),x+f.face*(l+21)*cos(a),y+(l+21)*sin(a),4,j%2?gold:c);
        }
        tool(f.k,x+f.face*84,y-21,phase*(4+f.k%5));
    }
    if(f.move==technique::RollCut)star(x+f.face*44,y+12,26,c,6,phase*13);
    if(f.wallRun)for(int j=0;j<5;j++)line(x+11*f.face+j*3,y+17,x+11*f.face+j*3,y+54+j*7,3,c);
    if(f.ledge){
        line(x+13*f.face,y+8,x+13*f.face,y-3,11,ink);
        disc(x+14*f.face,y+4,7,7,0xf7ba82,2);
        box(x-21,y+59,42,5,ink);box(x-21,y+59,f.ledge*.875f,4,gold);
    }
    if(f.pixelTime){
        for(int j=0;j<24;j++){
            float a=phase*4+j*2.39f,dist=39+(j*17)%94;
            box(x+dist*cos(a),y+dist*.63f*sin(a),6+j%8,5+j%6,j%3?c:milk,165);
        }
        if(f.k!=devId&&f.stun){
            box(x-47,y-20,94,40,milk);box(x-47,y-20,94,9,red);
            label("ERROR 404",x,y+5,15,ink,2);
        }
    }
    if(f.attack&&f.move>=64&&f.move<=78){
        for(int j=0;j<5;j++){
            float a=j*.49f+phase*6;
            line(x+39*f.face,y,x+f.face*84+27*cos(a),y+31*sin(a),4,c);
        }
    }
    if(f.move==technique::Ground||f.move==technique::Free||f.move==technique::Smash){
        float w=f.move==technique::Smash?146:f.move==technique::Free?104:119;
        oval(x,y+21,w,43,c,91);star(x,y+32,23,gold,7,phase);
    }
    if(f.attack&&(f.move==technique::Encore||f.move==technique::God)){
        if(f.attack>24){
            star(x,y-76,24,gold,9,phase*3);
            label(f.move==technique::God?"BUILD":talent::ultimate(f.k,1),clamp(x,148.f,1132.f),y-109,17,gold,1,0,270);
        }else oval(x,y,f.move==technique::God?394:198,109,c,62);
    }
    if(f.k!=devId)return;
    if(f.rebuild){rebuildLight(f,phase);if(f.move==technique::Rebuild)return;}
    if(f.debugBoxes){
        // Use the simulation's actual attack zones. A replay has no live zone vector.
        if(scene==Round&&f.mode!=8){
            for(auto& z:zones){
                const auto& b=p[z.id];
                bool front=b.move==1||b.move==14||b.move==technique::Drag||b.move==technique::Manager||
                    b.move==technique::Side||b.move==technique::AirFront||b.move==technique::Riposte||z.grab;
                float r=z.radius*(rule==Sandbox?.70f+.30f*run.shift.custom.scale:1);
                showLimits(b.x+(front?b.face*(r-18)*.5f:0),b.y-48,front?(r+18)*.5f:r,z.up?126:82,red);
            }
        }
        for(auto& s:shots){
            int grow=s.kind==33?(68-s.life)/2:(s.kind==8||s.kind==9)&&s.owner>=0&&p[s.owner].form==1?11:0;
            showLimits(s.x,s.y,42+grow,55+grow,gold);
        }
        for(int j=0;j<4;j++)if(active(j))showLimits(p[j].x,p[j].y-49,4,4,0x41ffd5);
    }
    if(f.copyTime)for(int d:{-1,1}){
        actor(devId,x+d*81,y+45,.69f,f.face,sin(phase*13),f.attack?1:0,0);
        line(x+d*63,y+47,x+d*100,y+47,4,0x6eedff);
    }
    if(rule==DeskGames&&run.shift.room.index!=11)return;
    float xx=clamp(x,117.f,1163.f),top=f.y<190?f.y+26:f.y-188;
    box(xx-98,top,196,32,ink,215);
    label(technique::tasks[f.cmd]+"   "+to_string(f.compiler)+"%",xx,top+12,15,
          f.compiler>=technique::cost[f.cmd]?gold:pale,1,0,188);
    box(xx-95,top+24,190,5,0x465170);box(xx-95,top+24,f.compiler*1.9f,5,c);
    if(!f.godTime)return;
    float left=f.x<640?710.f:34.f;
    box(left,83,507,241,0x0c1420,238);box(left,83,507,33,0x4e437f);
    label("KR COMPILER    /    GODMODE",left+253,100,21,gold,1);
    const string log[]={"Building universe...","Loading TATARUS   OK","Loading AURELIS   OK","Loading MYCELIA   OK",
        "Compiling Feierabend...","WARNING Management detected.","Removing overtime...","BUILD SUCCESSFUL!"};
    for(int n=0;n<8;n++)if(240-f.godTime>=n*7)label(log[n],left+253,130+25*n,18,n==5?gold:0x7affbb,1);
}
