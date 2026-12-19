#pragma once
// Shared, deterministic, physical-key sequence. No profile writes.
void recordTrace(const char* file){
    saveFile.clear();opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;cpuShow=false;chapter=0;
    for(int i=0;i<4;i++){mode[i]=i<2?i+1:0;slot[i]=i?2:10;}
    rng.seed(863);begin();frame=0;
    std::ofstream out(file);
    for(int n=0;n<900&&scene==Round;n++){
        Keys input[4]{};
        for(int i=0;i<2;i++){
            int u=n+13*i;
            input[i]={sign(p[1-i].x-p[i].x),u%107==0,u%39==23,u%93==28,u%87>=80,u%123<20};
        }
        tick(input);out<<n<<" "<<frame<<" "<<scene<<" "<<shots.size();
        for(int i=0;i<2;i++){
            auto& f=p[i];out<<" "<<std::hexfloat<<f.x<<" "<<f.y<<" "<<f.vx<<" "<<f.vy<<" "<<f.hp<<" "<<f.stress
                <<" "<<f.attack<<" "<<f.move<<" "<<f.super<<" "<<f.stun<<" "<<f.cd<<" "<<f.inv<<" "<<f.wait<<" "<<run.stats[i].hits;
        }
        out<<"\n";
    }
}
