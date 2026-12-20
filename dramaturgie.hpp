#pragma once
void crowdSound(bool cheer);
namespace cinema {
int decided=-1;
bool called=false,extra=false;
int last404[4]={-1,-1,-1,-1};
int previousLoss[4]{};
int lastId=-1,previousTick=0,stingers=0,harm=0,lastFalls=0;
float finishUntil=0;
bool peak(){return scene==Round&&!viewOptions.calm()&&display::activeFX(display::Feedback)&&finishUntil>t;}
float speed(){return peak()&&!online::inRoom()&&!testBench&&course::step<0?.48f:1.f;}
void tickFX(){
    if(scene==Result&&decided!=desk::sheet.id){decided=desk::sheet.id;
        if(!muted&&!online::voiceActive()&&!online::playAnnouncement(3)){
            int preset=atelier::victoryTone();
            if(preset)tone(230,320+155*preset,.15f);
            else crowdSound(winner>=0);
        }
    }
    if(scene!=Round)return;
    if(lastId!=desk::sheet.id){
        lastId=desk::sheet.id;called=extra=false;
        if(!muted&&!online::voiceActive())online::playAnnouncement(0);
        std::fill_n(previousLoss,4,0);std::fill_n(last404,4,-1);previousTick=-999;stingers=harm=lastFalls=0;finishUntil=0;
        std::fill_n(firm::pulse,4,-100);std::fill_n(firm::vibrate,4,0);
    }
    if(frame==previousTick)return;
    if(frame>=0&&opt.modern&&opt.chaos&&rule==Classic&&!online::inRoom()&&!testBench&&!customSession&&course::step<0){
        int developers=0;for(auto& f:p)developers+=f.mode&&f.k==devId;
        if(developers>=2&&frame%600==300){
            for(int i=0;i<4;i++)if(active(i)&&p[i].k==devId){
                p[i].compiler=min(100,p[i].compiler+15);p[i].glitch=60;
                if(developers==4){p[i].super=100;p[i].vy=-398;p[i].ground=-1;}
            }
            burst(640,284,gold,developers==4?"KR MASTER × 4":"MERGE!",24);
        }
    }
    previousTick=frame;
    if(!extra&&timed()&&limit>opt.seconds*60&&frame>=opt.seconds*60-1){
        extra=true;if(!muted&&!online::voiceActive())online::playAnnouncement(2);
    }
    int falls=0;
    for(int i=0;i<4;i++){
        auto& f=p[i];if(!f.mode)continue;
        falls+=run.stats[i].falls;
        if(f.stress==404&&last404[i]<0)last404[i]=frame;
        if(f.stress!=404)last404[i]=-1;
        if(viewOptions.value[1]&&f.k==5&&lastBreaker>=0&&lastBreaker!=i&&shiftFX::damage>stingers)
            radio::add("Ich wische hier seit zwanzig Jahren und du machst schon wieder alles kaputt!",4,225);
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
    if(falls!=lastFalls){
        lastFalls=falls;
        if(!called&&!muted&&!online::voiceActive())online::playAnnouncement(1);
        called=true;crowdSound((falls%3)!=0);
        for(int j=0;j<4;j++){
            if(viewOptions.value[1]&&p[j].k==32&&run.stats[j].falls>previousLoss[j])
                radio::add("Laut meinen Berechnungen befinde ich mich weiterhin auf der Plattform.",4,249);
            previousLoss[j]=run.stats[j].falls;
        }
    }
}
void show(){
    if(scene!=Round||course::step>=0||testBench)return;
    if(frame<-42&&display::activeFX(display::Spotlight)&&!firm::modded){
        int count=0,id=0,ralf=0;
        for(auto& f:p)if(f.mode){count++;ralf+=f.k==devId;}
        bool boss=rule==Chief||rule==Rush;
        stripe(0,81,1280,52,ink);
        label(ralf==4?"DIE VIER ENTWICKLER":ralf>=2?"GIT MERGE CONFLICT":boss?"CHEFETAGE   /   ZUTRITT AUF EIGENE GEFAHR":stages[stage],640,106,28,gold);
        for(int i=0;i<4;i++)if(p[i].mode){
            float u=(++id-.5f)*1280/max(1,count),v=frame<-110?clamp(float(-110-frame)*2.f,0.f,80.f):0.f;
            stripe(u-142,158-v,282,92,ink);stripe(u-142,158-v,282,6,tags[i]);
            label(wardrobe::nameFor(p[i].k),u,190-v,29,tags[i],0,0,234);
            label(roles[p[i].k].special,u,226-v,18,milk,1,0,255);
        }
    }
    if(broadcast::returnTo==34&&selection==3&&active(0)){
        auto& f=p[0];box(f.x-43,f.y-88,86,71,ink);box(f.x-38,f.y-82,76,59,milk);
        box(f.x-23,f.y-103,46,24,milk);box(f.x-27,f.y-56,54,10,ink);box(f.x-20,f.y-54,40,28+9*sin(t*5),pale);disc(f.x+23,f.y-72,4,4,red);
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
