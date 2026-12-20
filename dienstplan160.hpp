#pragma once
namespace roster {
// Derived from the saved company and the current half-hour. No separate save format.
std::array<int,castSize> roomCode{},shift{};
int workplace(int k,int fallback){
    return roomCode[k]&&economy::state.strategy?roomCode[k]-1:fallback;
}
string barrier(int price){
    auto& s=economy::state;
    if(price>s.approval)return "Einzelgrenze";
    if(price+s.spent>s.limit)return "Tageslimit";
    return "Geldreserve";
}
void plan(bool recruit=false){
    auto& e=economy::state;
    auto& land=build160::state;
    auto& placed=build160::placed;
    auto& status=build160::staffingNote;
    int need=build160::staffNeed();
    status.clear();
    for(auto& team:build160::teams)team.clear();
    auto old=roomCode;roomCode.fill(0);
    for(int j=0;j<castSize;++j)shift[j]=(data.elapsedDays*13+j)%castSize;
    placed=-1;
    if(e.strategy&&need){
        placed=0;
        // A post covers two levels. Two odd remainders share one rotating post.
        const auto candidates=shift;
        int available=0;
        for(int k:candidates)if(!people::absent(k)&&!economy::poached(k)&&people::state.staff[k].dept<0)++available;
        int hires=0;
        constexpr int fee=managerCost[0];
        while(recruit&&data.staff<min(available,need)&&economy::approve(fee)){
            economy::post(2,-fee);e.spent+=fee;++data.staff;++hires;
        }
        if(hires)report("Campus stellt "+to_string(hires)+" Schichtkräfte ein. Der Kaffee wird knapp!");
        bool used[castSize]{};
        int members[12]{};
        auto link=[&](int i,int k){
            int n=++members[i];
            if(n==1)build160::teams[i]=roles[k].name;
        };
        auto book=[&](int a,int b){
            if(placed>=data.staff)return;
            int site=(data.minutes/30%2&&b>=0)?b:a;
            int best=-1,score=-1;
            for(int k:candidates){
                auto& p=people::state.staff[k];
                if(used[k]||people::absent(k)||economy::poached(k)||p.dept>=0)continue;
                int value=(job(k)==build160::lots[site].room?200:0)+p.skill+
                    (p.mentor>=0&&roomCode[p.mentor]==build160::lots[site].room+1?120:0);
                if(value>score){best=k;score=value;}
            }
            if(best<0)return;
            used[best]=true;roomCode[best]=build160::lots[site].room+1;
            shift[placed++]=best;
            link(a,best);if(b>=0)link(b,best);
        };
        int pending=-1;
        for(int i=0;i<12;i++)if(land.level[i]%2){
            if(pending<0)pending=i;
            else{book(pending,i);pending=-1;}
        }
        if(pending>=0)book(pending,-1);
        for(int level=2;level<=10;level+=2)for(int i=0;i<12;i++)if(land.level[i]>=level)book(i,-1);
        int next=placed;
        for(int j=0;j<castSize;j++){
            int k=(data.elapsedDays*13+j)%castSize;
            if(!used[k])shift[next++]=k;
        }
        for(int i=0;i<12;i++)if(land.level[i]){
            auto& line=build160::teams[i];
            if(!members[i])line="Stelle offen";
            else if(members[i]>1)line+=" + "+to_string(members[i]-1);
            line="Team   "+line;
        }
        if(placed<need)status=available<=placed?"Keine freien Kräfte":!economy::approve(fee)?"Einstellung • "+barrier(fee):"Einstellung im nächsten Takt";
    }
    for(int k=0;k<castSize;k++)if(old[k]!=roomCode[k]&&world.crew[k].task==DutyWork)world.crew[k].next=0;
}
void service(){
    auto& e=economy::state;
    if(!e.strategy||!e.autoFix)return;
    int repaired=0;
    for(int critical:{1,0})for(int i=0;i<12;i++){
        int wear=build160::state.wear[i];
        if(!build160::state.level[i]||wear<90||(wear==100)!=bool(critical))continue;
        int price=build160::repair(i);
        if(!economy::approve(price)){
            if(build160::staffingNote.empty())build160::staffingNote="Wartung • "+barrier(price);
            continue;
        }
        economy::post(4,-price);e.spent+=price;
        build160::state.wear[i]=0;++repaired;
    }
    if(repaired)report("Hausmeister meldet "+to_string(repaired)+" Gebäude einsatzbereit.");
}
}
