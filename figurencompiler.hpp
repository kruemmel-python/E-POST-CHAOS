#pragma once
void futureShot(const Missile& s){
    float x=s.x,y=s.y;
    float phase=viewOptions.calm()?0:t;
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
void compilerLight(int i,float phase){
    auto& f=p[i];float x=f.x,y=f.y-48;auto c=roles[f.k].color;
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
