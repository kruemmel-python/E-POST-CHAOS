#pragma once
// Render results from the frozen sheet, including victories by a guest chair.
void podium(){
    static float since=0;
    static int sequence=-1;
    if(sequence!=desk::sheet.id){sequence=desk::sheet.id;since=t;}
    bool moving=display::activeFX(display::Victory);
    float elapsed=moving?max(0.f,t-since):0.f;
    float rise=moving?1-std::pow(1-clamp(elapsed/.58f,0.f,1.f),3.f):1;
    box(0,0,1280,251,ink,117);
    int winners[4]{},losers[4]{},wins=0,losses=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        if(desk::won(i))winners[wins++]=i;else losers[losses++]=i;
    }
    bool extra=(rule==Royale||rule==Weekend||rule==Contract)&&winner<0&&run.shift.field.rival>=0&&run.shift.field.rival<chairCount();
    float width=178+max(0,wins-1)*127;
    float base=243-41*rise;
    for(int j:{-1,1}){
        float x=640+j*315;
        poly(gold,{{x-29,0},{x+29,0},{640.f+j*64+185,235},{640.f+j*64-185,235}},31);
    }
    if(wins||extra){
        for(int i=0;i<34;i++){
            float phase=float(i*97%302),x=322.f+i*19+21*sin(i*.36f+elapsed*2);
            float y=std::fmod(phase+elapsed*101,282.f)-34;
            if(y>4&&y<213)stripe(x,y,7,11,i%2?gold:tags[i%4],4*sin(phase+elapsed*2));
        }
        star(640,123,119+19*(1-rise),0x6a5329,16,elapsed*.22f);
        star(640,123,103,gold,13,-elapsed*.13f);
    }else{
        star(640,137,94,red,11,elapsed*.19f);
        envelope(640,137,95);
    }
    if(wins||extra){
        box(640-width/2-5,base-3,width+10,251-base,ink);
        box(640-width/2,base,width,249-base,0xdb8d2a);
        box(640-width/2,base,width,7,gold);
        if(rise>.5f&&wins<=1)label("1",640,base+25,23,ink);
        if(extra){
            int id=run.shift.field.npc[run.shift.field.rival].id;
            actor(id,640,base,1.3f,1,0,0,0,false,true);
        }
        for(int j=0;j<wins;j++){
            int i=winners[j];float x=640+125*(j-(wins-1)*.5f);
            float zoom=desk::sheet.decisive==i?.21f*(1-rise):0;
            float size=(wins>1?1.12f:1.32f)+zoom;
            if(moving)personnel::pose(p[i].k,x,base,size,outfit(i));
            else actor(p[i].k,x,base,size,1,0,0,0,false,true,false,outfit(i));
            if(wins>1&&rise>.5f)poster("P"+to_string(i+1),x,base+22,16,tags[i],0,2);
        }
        if(rule==Cup&&run.shift.charge)trophy(763,127);
    }
    for(int j=0;j<losses;j++){
        int i=losers[j],dir=j%2?-1:1;
        float x=640.f-dir*(324+(j/2)*164);
        float a=moving?sin(elapsed*3+i):0;
        float y=211+5*a;
        box(x-56,214,112,30,ink);box(x-56,214,112,3,tags[i]);
        label("P"+to_string(i+1),x,230,17,tags[i]);
        actor(p[i].k,x+3*a,y,.93f,dir,.15f*a,.38f*abs(a),0,true,false,false,outfit(i));
        for(int q=0;q<3;q++){
            float now=elapsed*3+q*tau/3;
            star(x+27*cos(now),y-109+5*sin(now),6,q==1?milk:gold,5,now);
        }
    }
}
string invoice(int amount){
    string value=to_string(max(0,amount));
    for(int j=int(value.size())-3;j>0;j-=3)value.insert(j,".");
    return value+" €";
}
void costPanel(){
    stripe(65,548,283,58,ink);
    label("Sachschaden geschätzt",212,563,16,pale,1);
    label(invoice(run.shift.invoice),212,587,22,gold);
    stripe(921,548,283,58,ink);
    label(stages[stage],1068,563,16,pale,1,0,259);
    label(timeStamp(max(0,frame)),1068,587,21,milk);
}
