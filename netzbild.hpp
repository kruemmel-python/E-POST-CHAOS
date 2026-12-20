#pragma once
// Protocol 14: length-prefixed messages, bounded integers, positions in quarter pixels.
// Only fields used for drawing are received. The host owns the entire simulation.
namespace online {
constexpr int remote=8, version=14, endpointCount=32;
int seat=-1, replayPercent=0;
struct Writer {
    string data;
    void byte(int x){data.push_back(char(x));}
    void word(int x){byte(x&255);byte((x>>8)&255);}
    void number(int x){word(x);word(x>>16);}
    void point(float v){word(32768+clamp(int(std::round(v*4)),-32768,32767));}
    void text(const string& s){if(s.size()>95)byte(0);else {byte(int(s.size()));data+=s;}}
};
#ifndef EPC_DEDICATED
struct Reader {
    const string& data;
    size_t off=0;
    bool ok=true;
    int byte(int high=255,int low=0){
        if(off>=data.size()){ok=false;return low;}
        int n=(unsigned char)data[off++];
        if(n<low||n>high){ok=false;return low;}
        return n;
    }
    int word(){int a=byte();return a+256*byte();}
    int number(){
        unsigned n=word();n|=unsigned(word())<<16;
        int v=int(n);if(v < -100000000||v>100000000){ok=false;return 0;}return v;
    }
    float point(){return (word()-32768)*.25f;}
    string text(){
        int n=byte(95);
        if(n==0)return {};
        if(off+n>data.size()||!MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,data.data()+off,n,nullptr,0)){ok=false;return {};}
        auto s=data.substr(off,n);off+=n;return s;
    }
    bool done()const{return ok&&off==data.size();}
};
#endif
string makeView(int recipient=-1,bool extension=false){
    Writer w;w.byte('S');w.byte(version);w.byte(scene);w.byte(opt.rule);w.byte(opt.stage);w.byte(opt.hazards);w.byte(opt.expanded);w.byte(opt.modern);
    for(int i=0;i<4;i++){w.byte(slot[i]);w.byte(mode[i]);}
    if(scene==Lobby)return w.data;
    w.number(desk::sheet.id);w.byte(desk::sheet.peak);w.byte(desk::sheet.decisive+1);
    auto& panel=council::panel;
    w.byte(panel.who+1);w.byte(panel.kind);w.number(panel.end);
    for(int v:panel.votes)w.byte(v);
    for(auto& line:desk::sheet.line){
        w.byte(line.signal);w.number(line.when);
        if(scene==Result)for(int n:line.awards)w.number(n);
    }
    w.byte(rule);w.byte(stage);w.byte(chapter);w.byte(winner+1);
    w.number(limit);w.number(frame);w.word(ev+1);w.word(evTime);w.byte(shake);
    w.byte(run.dummy);w.byte(run.passed);w.number(run.count);modi::write(w,run,recipient);
    for(int q:run.props)w.word(q);
    for(int q:run.custom)w.byte(q);
    w.point(run.tx);w.point(run.ty);w.word(autoNext);
    w.byte(scene==Replay&&!film.empty()?int(playback*100/(film.size()*3)):0);
    for(auto d:decks){w.point(d.x);w.point(d.w);w.point(d.y);}
    for(auto& f:p){
        w.byte(f.k);w.byte(f.mode);w.byte(f.hp);w.word(f.stress);w.byte(f.face>0);w.byte(f.ground+1);
        w.point(f.x);w.point(f.y);w.point(f.vx);
        w.byte(f.stun);w.byte(f.inv);w.byte(f.wait);w.byte(f.cd);w.byte(f.attack);w.byte(f.move);w.byte(f.form);w.word(f.formTime);
        w.byte(f.shieldTime);w.byte(f.debugTime);w.point(f.fieldX);w.point(f.fieldY);w.byte(f.stance+1);w.byte(f.ideTime);
        w.byte(f.compiler);w.byte(f.cmd);w.byte(f.skillMode);w.byte(f.finishMode);w.byte(f.wallRun);
        w.byte(f.ledge);w.byte(f.copyTime);w.byte(f.pixelTime);w.byte(f.debugBoxes);w.byte(f.godTime);
        w.number(f.mask);w.word(f.btime);w.byte(f.last+1);w.word(f.credit);w.word(f.strength);
        w.word(f.combo);w.word(f.chain);w.byte(f.grapple+1);w.byte(f.grip);w.byte(f.held);w.byte(f.parry);w.byte(f.dodge);
        w.byte(f.copy+1);w.byte(f.respawnGuard);
        for(int v:{f.tandem,f.rebuild,f.captured,f.precharge,f.bluescreen})w.byte(v);
        w.word(f.branchTime);w.word(f.branchX+32768);w.word(f.branchY+32768);
        w.byte(f.roll);w.byte(f.buff+1);w.byte(f.charge);w.byte(f.super);w.byte(f.glitch);w.byte(f.guarding);w.byte(f.rescue);w.byte(f.jumps);w.byte(f.block);w.point(f.vy);
    }
    for(auto a:run.stats){w.number(a.kos);w.number(a.falls);w.number(a.hits);w.number(a.points);w.number(a.goods);}
    auto b=run.chief;w.point(b.x);w.point(b.y);w.point(b.aim);
    w.word(b.health);w.word(b.maximum);w.byte(b.flash);w.byte(b.cycle);w.byte(b.action);w.byte(b.phase);
    w.point(drop.x);w.point(drop.y);w.byte(drop.id+1);w.word(max(0,drop.life));
    int n=min(48,int(run.coins.size()));w.byte(n);
    for(int i=0;i<n;i++){w.point(run.coins[i].x);w.point(run.coins[i].y);w.word(max(0,run.coins[i].life));}
    n=min(64,int(shots.size()));w.byte(n);
    for(int i=0;i<n;i++){auto s=shots[i];w.point(s.x);w.point(s.y);w.point(s.vx);w.point(s.vy);w.byte(s.kind);w.byte(s.owner+1);w.byte(s.life);w.number(s.mask);}
    n=min(90,int(fx.size()));w.byte(n);
    for(int i=int(fx.size())-n;i<int(fx.size());i++){
        auto& e=fx[i];w.point(e.x);w.point(e.y);w.number(e.color);w.text(e.msg);
    }
    if(extension){
        w.byte(0xec);w.byte(1);
        for(const auto& f:p)w.byte(f.fatigue);
    }
    return w.data;
}
#ifndef EPC_DEDICATED
#include "netzarchiv.hpp"
bool decodeView(const string& data,bool archive){
    Reader in{data};
    if(in.byte()!='S')return false;
    int rev=in.byte();
    if(rev!=version&&(!archive||(rev!=8&&rev!=9&&rev!=10&&rev!=11&&rev!=12&&rev!=13)))return false;
    bool legacy=rev==8,old=rev<10,prior=rev==10,previous=rev==11;
    int maxRole=legacy?20:old?32:prior?47:previous?63:rev==12?79:castSize-1,maxRule=legacy?18:old?28:prior?43:previous?63:rev==12?79:RuleCount-1,maxStage=legacy?18:old?28:prior?40:previous?55:rev==12?79:arenaCount-1;
    State next=State(in.byte(Replay));
    int pick=in.byte(maxRule),arena=in.byte(maxStage);
    bool hazards=in.byte(1),expanded=in.byte(1),modern=!old&&in.byte(1);
    int selected[4],devices[4];
    for(int i=0;i<4;i++){selected[i]=in.byte(maxRole);devices[i]=in.byte(remote);}
    if(next!=Lobby){
        desk::Sheet sheet{};
        sheet.id=in.number();sheet.peak=in.byte(1);sheet.decisive=in.byte(4)-1;
        council::Panel panel{};
        panel.who=in.byte(4)-1;panel.kind=in.byte(5);panel.end=in.number();
        if(sheet.id<0||panel.end<0||(panel.who>=0&&!panel.kind))return false;
        for(int& v:panel.votes)v=in.byte(6);
        for(auto& line:sheet.line){
            line.signal=in.byte(7);line.when=in.number();
            if(next==Result)for(int& n:line.awards){n=in.number();if(n<0)return false;}
        }
        sheet.frozen=next==Result;
        int kind=in.byte(maxRule),location=in.byte(maxStage),mission=in.byte(5),winId=in.byte(4)-1;
        Snapshot view{};
        int end=in.number();view.frame=in.number();view.ev=(rev<12?in.byte(legacy?30:old?75:prior?150:250):in.word())-1;
        if(view.ev>=(rev==12?400:int(std::size(events))))return false;
        view.evTime=in.word();view.shake=in.byte(20);
        auto& progress=view.progress;
        progress.dummy=in.byte(1);progress.passed=in.byte(1);progress.count=in.number();if(!(legacy?readEPC8Shift(in,progress):modi::read(in,progress,old,prior)))return false;
        for(int& q:progress.props){q=in.word();if(q>1800)return false;}
        progress.custom[0]=in.byte(rev<11?22:previous?49:rev==12?73:93);progress.custom[1]=in.byte(3);
        progress.custom[2]=in.byte(3);progress.custom[3]=in.byte(rev<11?24:previous?99:rev==12?119:149);
        progress.tx=in.point();progress.ty=in.point();int delay=in.word(),percent=in.byte(100);
        for(auto& d:view.ground){
            d.x=in.point();d.w=in.point();d.y=in.point();
            // Arena 42 retracts only the upper platform. Zero width is its hidden state.
            bool retracted=location==42&&(&d==&view.ground[3])&&d.w==0;
            if((d.w<=0&&!retracted)||d.w>1100||d.x<0||d.x+d.w>1280||d.y<100||d.y>600)return false;
        }
        for(auto& f:view.actors){
            f.k=in.byte(maxRole);f.mode=in.byte(remote);f.hp=in.byte(9);f.stress=in.word();if(f.stress>999)return false;
            f.face=in.byte(1)?1:-1;f.ground=in.byte(4)-1;f.x=in.point();f.y=in.point();f.vx=in.point();
            f.stun=in.byte();f.inv=in.byte();f.wait=in.byte();f.cd=in.byte();f.attack=in.byte(93);f.move=in.byte(legacy?31:old?79:prior?109:previous?126:rev==12?149:169);
            if(!legacy){
                f.form=in.byte(rev<13?5:8);f.formTime=in.word();if(f.formTime>1800)return false;
                f.shieldTime=in.byte(150);f.debugTime=in.byte(150);f.fieldX=int(in.point());f.fieldY=int(in.point());f.stance=in.byte(2)-1;f.ideTime=in.byte(240);
            }
            if(!old){
                f.compiler=in.byte(100);f.cmd=in.byte(prior?10:15);f.skillMode=in.byte(3);f.finishMode=in.byte(1);f.wallRun=in.byte(18);
                f.ledge=in.byte(48);f.copyTime=in.byte(180);f.pixelTime=in.byte(180);f.debugBoxes=in.byte(180);f.godTime=in.byte(240);
                f.mask=in.number();f.btime=in.word();f.last=in.byte(4)-1;f.credit=in.word();f.strength=in.word();
                f.combo=in.word();f.chain=in.word();f.grapple=in.byte(4)-1;f.grip=in.byte(15);f.held=in.byte(50);f.parry=in.byte();f.dodge=in.byte();
                f.copy=in.byte(maxRole+1)-1;f.respawnGuard=in.byte(1);
                if(f.strength>500||f.combo>10000||f.chain>10000)return false;
                if(!prior){
                    f.tandem=in.byte(previous?50:rev==12?100:200);f.rebuild=in.byte(240);f.captured=in.byte(previous?82:rev==12?98:118);
                    f.precharge=in.byte(60);f.bluescreen=in.byte(150);f.branchTime=in.word();
                    f.branchX=in.word()-32768;f.branchY=in.word()-32768;
                    if(f.branchTime>360)return false;
                }
            }
            f.roll=in.byte();f.buff=in.byte(10)-1;f.charge=in.byte(50);f.super=in.byte(100);
            f.glitch=in.byte();f.guarding=in.byte(1);f.rescue=in.byte(1);f.jumps=in.byte(6);f.block=in.byte();f.vy=in.point();
        }
        for(auto& a:progress.stats){a.kos=in.number();a.falls=in.number();a.hits=in.number();a.points=in.number();a.goods=in.number();if(min({a.kos,a.falls,a.hits,a.goods})<0)return false;}
        auto& b=progress.chief;b.x=in.point();b.y=in.point();b.aim=in.point();b.health=in.word();b.maximum=in.word();
        b.flash=in.byte();b.cycle=in.byte();b.action=in.byte(2);b.phase=in.byte(1);
        view.item.x=in.point();view.item.y=in.point();view.item.id=in.byte(10)-1;if(!old)view.item.life=in.word();
        progress.coins.resize(in.byte(48));
        for(auto& c:progress.coins){c.x=in.point();c.y=in.point();if(!old)c.life=in.word();}
        view.projectiles.resize(in.byte(64));
        for(auto& s:view.projectiles){s.x=in.point();s.y=in.point();s.vx=in.point();s.vy=in.point();s.kind=in.byte(legacy?19:old?39:prior?65:previous?81:rev==12?97:117);s.owner=in.byte(4)-1;s.life=in.byte(150);if(!old)s.mask=in.number();if(s.kind>=8&&s.owner<0)return false;}
        view.effects.resize(in.byte(90));
        for(auto& e:view.effects){e.x=in.point();e.y=in.point();e.color=in.number();e.msg=in.text();}
        if(rev==version&&in.ok&&in.off<data.size()){
            if(in.byte()!=0xec||in.byte()!=1)return false;
            for(auto& actor:view.actors)actor.fatigue=in.byte(47);
        }
        if(!in.done()||view.evTime>450||view.frame< -150||end<0||end>10800||(view.ev<0&&view.evTime)||
           (kind==Chief&&(!b.maximum||b.health>b.maximum)))return false;
        if(next==Result){
            for(const auto& l:sheet.line)if(l.awards[0]>1||(winId<0&&l.awards[0]))return false;
        }
        if(next==Round&&view.shake>shake)tone(165,38,.10f);
        if(next==Round&&view.frame>=0&&frame<0)tone(780,950,.14f);
        if(next==Result&&scene!=Result)tone(350,940,.49f);
        rule=kind;stage=location;chapter=mission;winner=winId;limit=end;autoNext=delay;
        council::panel=panel;desk::sheet=sheet;
        replayPercent=percent;project(view);
    }
    if(!in.done())return false;
    opt.rule=pick;opt.stage=arena;opt.hazards=hazards;opt.expanded=expanded;opt.modern=modern;
    std::copy_n(selected,4,slot);std::copy_n(devices,4,mode);scene=next;
    return true;
}
bool receiveView(const string& data){return decodeView(data,false);}
bool loadReplayView(string& data){
    if(data.size()<3||data.size()>16384||data[2]!=Round)return false;
    bool legacy=data[1]!=version;
    if(!decodeView(data,true))return false;
    if(legacy)data=makeView();
    return true;
}
#endif
bool pairedMice(int owner){
    int left=0,right=0,total=0;
    for(const auto& m:shots)if(m.owner==owner){
        ++total;left+=m.kind==8;right+=m.kind==9;
    }
    return total==2&&left==1&&right==1;
}
unsigned pack(Keys k){
    return unsigned(k.move+1)|(k.jump<<2)|(k.hit<<3)|(k.special<<4)|(k.guard<<5)|(k.heavy<<6);
}
Keys unpack(unsigned b){
    return {int(b&3)-1,bool(b&4),bool(b&8),bool(b&16),bool(b&32),bool(b&64)};
}
// Keep only an existing grab or charge across a brief gap in K packets.
// A new release replaces last immediately. Never synthesize a fresh button press.
Keys bridgeHold(Keys keys,unsigned last,bool charging,bool gripping){
    if(charging&&keys.heavy&&(last&16))keys.special=true;
    if(gripping&&keys.guard&&(last&8))keys.hit=true;
    return keys;
}
}
