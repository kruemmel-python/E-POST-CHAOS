#pragma once
namespace cinema {
int lastId=-1,previousTick=0,stingers=0,harm=0,lastFalls=0;
float finishUntil=0;
bool peak(){return scene==Round&&!viewOptions.calm()&&display::activeFX(display::Feedback)&&finishUntil>t;}
float speed(){return peak()&&!online::inRoom()&&!testBench&&course::step<0?.48f:1.f;}
void tickFX(){
    if(scene!=Round)return;
    if(lastId!=desk::sheet.id){
        lastId=desk::sheet.id;previousTick=-999;stingers=harm=lastFalls=0;finishUntil=0;
        std::fill_n(firm::pulse,4,-100);std::fill_n(firm::vibrate,4,0);
    }
    if(frame==previousTick)return;
    previousTick=frame;
    int falls=0;
    for(int i=0;i<4;i++){
        auto& f=p[i];if(!f.mode)continue;
        falls+=run.stats[i].falls;
        if(firm::vibrate[i]){
            int amount=firm::vibrate[i];firm::vibrate[i]=0;
            if(tech::rumble&&f.mode>=4&&f.mode<=7&&pads[f.mode-4])
                SDL_RumbleGamepad(pads[f.mode-4],min(60000,amount*1800),min(60000,amount*2400),90);
            if(f.stress>=130&&f.hp==1&&abs(f.vx)>770&&frame>harm+48){
                finishUntil=t+.36f;harm=frame;
                tone(135,45,.26f,.12f);
            }
        }
        if(frame>0&&f.ground>=0&&abs(f.vx)>152&&(frame+5*i)%22==0)
            tone(stage%3==0?106:stage%3==1?186:257,65,.038f,.032f);
    }
    if(shiftFX::damage>stingers&&frame>0){stingers=shiftFX::damage;tone(stage%2?862:365,87,.16f,.12f);}
    if(falls!=lastFalls){lastFalls=falls;tone(273,488,.28f,.07f);}
}
void show(){
    if(scene!=Round||course::step>=0||testBench)return;
    if(frame<-42&&display::activeFX(display::Spotlight)&&!firm::modded){
        int count=0,id=0,ralf=0;
        for(auto& f:p)if(f.mode){count++;ralf+=f.k==devId;}
        bool boss=rule==Chief||rule==Rush;
        stripe(0,81,1280,52,ink);
        label(ralf>=2?"GIT MERGE CONFLICT":boss?"CHEFETAGE   /   ZUTRITT AUF EIGENE GEFAHR":stages[stage],640,106,28,gold);
        for(int i=0;i<4;i++)if(p[i].mode){
            float u=(++id-.5f)*1280/max(1,count),v=frame<-110?clamp(float(-110-frame)*2.f,0.f,80.f):0.f;
            stripe(u-142,158-v,282,92,ink);stripe(u-142,158-v,282,6,tags[i]);
            label(wardrobe::nameFor(p[i].k),u,190-v,29,tags[i],0,0,234);
            label(roles[p[i].k].special,u,226-v,18,milk,1,0,255);
        }
    }
    if(display::activeFX(display::Feedback)){
        for(int j=0;j<4;j++)if(p[j].mode&&frame>0&&!modi::invisible(j)){
            int age=frame-firm::pulse[j];
            if(age<0||age>10)continue;
            for(int i=0;i<6;i++){
                float a=i*tau/6+age*.06f,z=34+age*5;
                C c=firm::accents[firm::data.sparks];
                line(p[j].x+cos(a)*z,p[j].y-44+sin(a)*z,p[j].x+cos(a)*(z+12),p[j].y-44+sin(a)*(z+12),4,c);
            }
        }
        if(peak()){
            stripe(0,0,1280,17,ink);stripe(0,579,1280,15,ink);
            poster("ABFLUG!",640,141,52,gold,-6,3);
        }
    }
}
}
