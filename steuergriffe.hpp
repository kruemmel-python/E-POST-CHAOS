#pragma once
namespace griffe {
// Keep a single rising edge for ordinary attacks. Only the two sustained
// combinations send repeated controls. Channel 4 is the guest's merged pad
// and keyboard, independent of the four seats in a local game.
struct Sustained {int grab=0,charge=0;};
Sustained held[5]{};
Keys read(int channel,Keys raw,const Keys& previous){
    auto& h=held[channel];
    Keys out=raw;
    out.hit&=!previous.hit;out.jump&=!previous.jump;out.special&=!previous.special;
    if(scene!=Round){h={};return out;}
#ifndef EPC_DEDICATED
    if(gross::active()){h={};return out;}
#endif
    if(out.special){
        // A modifier can already be down when the last key is pressed.
        out.hit=raw.hit;out.jump=raw.jump;
        h.charge=raw.heavy&&!raw.jump&&!raw.guard&&!raw.hit?50:0;
        h.grab=0;
    }
    if(!raw.heavy||!raw.special)h.charge=0;
    if(h.charge){--h.charge;out.special=true;}
    if(out.hit&&raw.guard&&raw.move&&!raw.jump&&!raw.special&&!raw.heavy)h.grab=15;
    if(!raw.hit||raw.special)h.grab=0;
    if(h.grab){--h.grab;out.hit=true;}
    return out;
}
}
