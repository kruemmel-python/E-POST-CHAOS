#pragma once
// EPC8 drawing fields from the published 1.0.0 format. Local replay import only.
bool readEPC8Shift(Reader& in,Progress& a){
    auto& d=a.shift;
    for(int& q:d.team)q=in.byte(1);
    d.leader=in.byte(3);d.hidden=in.byte(4);d.wave=in.word();d.mission=in.byte(10);d.boss=in.byte(6);
    for(int& q:d.score)q=in.word();
    for(int& q:d.meter)q=in.byte(100);
    d.owner=in.byte(4)-1;d.lock=in.byte();d.windup=in.byte();d.charge=in.byte();d.fuse=in.byte();d.roundSize=in.byte(32);
    d.last=in.byte(4)-1;d.choice=in.byte(1);d.signatures=in.byte(10);d.effect=in.byte(4);
    d.x=in.point();d.y=in.point();
    auto& v=d.custom;
    v.scale=in.byte(2);v.tempo=in.byte(2);v.damage=in.byte(2);v.infinite=in.byte(1);v.finals=in.byte(1);
    return in.ok&&d.wave<=9999;
}
