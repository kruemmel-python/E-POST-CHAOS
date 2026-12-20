#pragma once
namespace combatDisplay {
void contour(const Fighter& f){
    if(f.inv<=0||f.inv>12)return;
    if(f.combatStyle&&f.stun&&frame-f.lastLossTick==12-f.inv&&!viewOptions.calm()){
        // Draw along actual launch direction without consuming gameplay randomness.
        float speed=std::hypot(f.vx,f.vy);
        if(speed>1){
            float dx=f.vx/speed,dy=f.vy/speed;
            for(int j=-1;j<=1;j++){
                float x=f.x-44*dx+21*j*dy,y=f.y-48-44*dy-21*j*dx;
                float length=min(68.f,f.lastImpact*.04f)*f.inv/12;
                line(x,y,x-length*dx,y-length*dy,3,j?milk:gold);
            }
        }
    }
    for(int j=0;j<20;j++){
        float a=tau*j/20,b=a+tau/20;
        line(f.x+51*cos(a),f.y-52+59*sin(a),f.x+51*cos(b),f.y-52+59*sin(b),3,ink);
        line(f.x+51*cos(a),f.y-52+59*sin(a),f.x+51*cos(b),f.y-52+59*sin(b),1,milk);
    }
}
string feedback(const Fighter& f,int m){
    bool en=language::english;
    string action;
    if(f.inputAction==edge::Throw)action=actionName(m,6)+" + ";
    action+=actionName(m,f.inputAction==edge::Jump?2:f.inputAction==edge::Special?4:f.inputAction==edge::Charge?5:3);
    const char* de[]={"bereit","gepuffert","Erholung zu lang","unterbrochen","Lage geändert","kein Sprung","noch gesperrt","kein Ziel"};
    const char* eng[]={"ready","queued","recovery too long","interrupted","state changed","no jump","recovering","no target"};
    return action+"  /  "+(en?eng:de)[clamp(f.inputNote,0,7)];
}
void bar(int i,float x,C color){
    auto& f=p[i];
    if(!combatHints||!active(i)||frame<1||!edge::applicable()||modi::invisible(i))return;
    const bool en=language::english;
    bool local=online::client()?(!online::viewer&&online::playerIndex()==i):edge::human(f)&&f.mode!=online::remote;
    int m=online::client()?1:f.mode;
    bool lock=f.fatigue||f.block>=90;
    int shield=clamp(90-f.block,0,90);
    box(x,560,282,27,ink,236);
    for(int j=0;j<9;j++){
        float u=x+6+9*j;
        box(u,569,7,10,0x49506e);
        int h=clamp(shield-j*10,0,10);
        if(h)box(u,579-h,7,h,lock?pale:color);
    }
    bool ready=!f.cd&&!f.attack&&!f.stun&&!f.roll&&!f.charge&&!f.held;
    string state=lock?(en?"BREAK ":"BRUCH ")+to_string(max(f.fatigue,f.stun)):
        f.stun?(en?"STUN":"BENOMMEN"):f.roll?(en?"ROLL":"ROLLE"):
        f.guarding?"BLOCK":shield<22?"! "+to_string(shield):
        f.block?(en?"Regen +":"Erholt +"):ready?(en?"Ready":"Bereit"):"…";
    label(state,x+134,573,15,lock||shield<22?gold:milk,1,0,86);
    label((en?"Jump ":"Sprung ")+to_string(f.jumps)+(f.rescue?"  +":"  –"),x+231,573,15,milk,1,0,95);
    if(!local||scene==Replay||course::step>=0)return;
    string help;
    if(f.parry>1&&f.cd<=1&&f.attack<=1&&f.stun<=1&&f.roll<=1&&!f.held&&!f.charge){
        help=to_string(f.parry-1)+"  "+actionName(m,6)+(en?" up, ":" lösen, ")+actionName(m,3)+(en?" counter":" Konter");
    }else if(f.guarding&&ready&&f.ground>=0&&edge::target(i,f.face)){
        help=actionName(m,6)+" + "+actionName(m,3)+(en?"  Throw":"  Wurf");
    }else if(technique::outside(f)&&!f.stun&&!f.attack&&!f.roll){
        help=actionName(m,4)+(en?"  Recover":"  Rettung");
    }else if(rule==Practice&&bindings::practiceInfo&&!online::inRoom()&&frame-f.inputFrame<120&&f.inputAction)
        help=feedback(f,m);
    if(!help.empty()){
        box(x,533,282,26,ink);
        label(help,x+141,546,16,gold,1,0,272);
    }
}
}
