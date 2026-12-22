#pragma once
namespace academy {
struct Nature {int courage,fear,aggression,glee,team,risk,patience,revenge,learning,help;};
// Fixed traits for each role. No randomness is consumed from the match stream.
constexpr Nature traits[]={
    {79,21,74,57,51,95,11,45,43,33}, {67,29,39,12,80,37,93,43,79,97},
    {72,34,56,48,85,56,66,21,55,78}, {70,15,74,53,99,47,83,60,78,82},
    {66,40,52,32,63,38,77,65,84,67}, {96,17,98,51,57,87,20,98,54,69},
    {78,21,72,41,61,73,55,59,39,79}, {57,54,43,61,80,47,83,51,71,63},
    {42,52,60,58,47,34,64,61,51,74}, {96,19,68,84,46,99, 9,55,84,65},
    {86,24,55,51,88,67,86,79,99,80}, {81,19,62,47,86,62,56,76,58,88},
    {40,67,42,38,79,31,86,85,91,69}, {54,45,56,45,99,42,78,78,81,94},
    {61,38,76,58,84,70,42,37,54,66}, {72,39,55,74,60,93,21,41,95,73},
    {96, 7,81,25,76,39,70,86,64,87}, {55,56,48,45,83,19,94,58,79,59},
    {46,60,52,58,83,38,81,67,71,67}, {86,13,72,72,43,91,15,78,57,52},
    {67,44,55,63,64,56,83,36,95,66}, {57,54,48,31,84,41,78,44,64,81},
    {88,23,54,39,85,37,87,82,59,94}, {85,33,78,66,57,86,39,47,74,51},
    {50,36,62,41,67,29,92,55,89,58}, {98,12,71,28,95,53,75,38,71,98},
    {73,27,83,50,59,84,23,66,61,63}, {57,48,38,66,89,36,81,57,72,84},
    {60,76,28,12,90, 8,93,44,81,94}, {61,47,52,60,83,46,64,79,67,81},
    {62,23,63,42,58,75,71,53,92,69}, {41,55,36,65,66,21,99,73,64,48},
    {71,48,60,96,55,96,10,57,91,38}, {78,23,38,18,98,36,94,27,78,99},
    {57,43,44,61,77,38,91,66,81,64}, {74,34,57,38,79,56,68,57,69,76},
    {87,23,72,81,73,86,35,42,76,71}, {78,31,84,54,64,89,35,79,59,62},
    {55,57,46,62,95,43,94,42,72,91}, {84,31,77,37,69,72,51,65,74,71},
    {90,19,51,31,82,35,98,78,66,89}, {78,24,56,64,61,37,93,93,86,58},
    {74,31,68,82,63,83,38,60,84,66}, {44,71,44,57,77,21,94,67,88,61},
    {99,14,83,45,93,75,55,59,78,97}, {79,28,58,25,99,61,69,40,83,99},
    {64,47,53,80,61,42,81,72,77,47}, {93,23,89,97,26,98,14,88,86,21},
    {80,13,55,22,57,36,32,12,52,35},
    {70,20,62,35,62,43,43,25,59,43},
    {60,27,69,48,67,50,54,38,66,51},
    {50,34,76,61,72,57,65,51,73,59},
    {80,41,83,74,77,64,76,64,80,98},
    {70,48,90,87,82,71,87,77,87,75},
    {60,55,56,30,87,78,42,90,94,98},
    {50,13,63,43,92,85,53,18,56,91},
    {80,20,70,56,97,92,64,31,63,35},
    {70,27,77,69,61,39,75,44,70,43},
    {60,34,84,82,66,46,86,57,77,51},
    {50,41,91,25,71,53,41,70,84,98},
    {80,48,57,38,76,60,52,83,91,67},
    {70,55,64,51,81,67,63,96,53,75},
    {60,13,71,64,86,74,74,24,60,83},
    {50,20,78,77,91,81,85,37,67,98},
    {95,15,88,67,78,81,31,66,21,69}, {56,44,55,33,64,27,83,43,91,81}, {76,24,55,84,55,93,26,32,89,61}, {95,21,49,22,99,42,76,45,91,99}, {65,26,53,62,69,32,80,54,71,79}, {63,42,72,48,60,55,70,23,86,59}, {53,38,47,25,82,19,84,76,77,81}, {77,21,72,12,58,33,81,94,69,50}, {71,54,62,99,53,95,11,45,53,70}, {82,13,70,21,93,58,83,62,60,81}, {67,11,51,55,80,41,95,34,72,96}, {56,40,47,34,72,28,95,57,99,79}, {61,38,71,43,78,43,61,68,84,92}, {74,29,59,84,49,77,50,59,96,44}, {97,13,48,55,99,75,93,46,87,99}, {92,19,86,90,25,96,10,87,89,24},
    {33,52,71,90,43,62,81,34,53,72},
    {62,92,56,86,50,80,44,74,38,68},
    {91,66,41,82,57,98,73,48,89,64},
    {54,40,92,78,64,50,36,88,74,60},
    {83,80,77,74,71,68,65,62,59,56},
    {46,54,62,70,78,86,94,36,44,52},
    {75,94,47,66,85,38,57,76,95,48},
    {38,68,98,62,92,56,86,50,80,44},
    {67,42,83,58,33,74,49,90,65,40},
    {96,82,68,54,40,92,78,64,50,36},
    {59,56,53,50,47,44,41,38,35,98},
    {88,96,38,46,54,62,70,78,86,94},
    {51,70,89,42,61,80,33,52,71,90},
    {80,44,74,38,68,98,62,92,56,86},
    {43,84,59,34,75,50,91,66,41,82},
    {72,58,44,96,82,68,54,40,92,78},
    {35,98,95,92,89,86,83,80,77,74},
    {64,72,80,88,96,38,46,54,62,70},
    {93,46,65,84,37,56,75,94,47,66},
    {56,86,50,80,44,74,38,68,98,62}};
static_assert(std::size(traits)==castSize);
float preference(int i,int j){
    if(!opt.modern||opt.difficulty<10)return 0;
    const auto& f=p[i];const auto& a=traits[f.k];const auto& target=p[j];
    float score=0;
    if(f.lastThreat==j&&f.revengeTime)score+=a.revenge;
    if(i!=j&&f.k==5&&lastBreaker==j)score+=470;
    if(target.stress>105)score+=a.glee*.56f;
    if(f.stress>102&&target.stress<40)score-=a.fear*.45f;
    if(rule==Teams)for(int t=0;t<4;t++)if(i!=t&&active(t)&&!enemy(i,t)){
        if(p[t].lastThreat==j&&p[t].revengeTime)score+=a.team;
        if(p[t].k==3&&p[t].credit&&p[t].last==j)score+=133;
    }
    if(adaptive()&&human(j)){
        auto& m=data.memory[target.k];
        score+=min(130,m.wins*2+m.spam+m.fear+m.help+m.teams+m.aid+m.rescue+m.counters);
        if(f.k==0&&m.coffee)score+=225;
    }
    return score;
}
void character(int i,int target,float dx,float dy,bool ledge,unsigned pick){
    auto& f=p[i];int k=f.k;const auto& a=traits[k];
    if(!opt.modern||opt.difficulty<10||f.attack||f.roll||f.charge||f.cd||f.stun)return;
    auto& enemyRole=p[target];float gap=abs(dx);
    auto& key=f.ai;int level=opt.difficulty;
    if(rule==Teams&&a.help>45&&!f.assistTime){
        for(int j=0;j<4;j++)if(j!=i&&active(j)&&!enemy(i,j)&&p[j].ground<0&&
            abs(p[j].x-f.x)<305&&abs(p[j].y-f.y)<195&&(p[j].y>571||p[j].x<161||p[j].x>1119)&&pick%100<unsigned(a.help)){
            key={};key.hit=key.guard=key.heavy=key.special=true;return;
        }
    }
    if(f.super==100||abs(dy)>113)return;
    if(k==1&&std::any_of(run.props.begin(),run.props.end(),[](int j){return j>0;})&&gap>153){
        key={};key.heavy=key.guard=key.special=true;return;
    }
    if(adaptive()&&human(target)&&pick%100<unsigned(a.learning)){
        const auto& h=data.memory[enemyRole.k];
        if(h.spam>=2&&enemyRole.attack&&gap<130&&f.ground>=0&&f.block<58){key={};key.guard=true;return;}
        if(h.fear>=2&&gap>127&&gap<201&&!ledge){key={};key.move=sign(dx);return;}
    }
    if(k==32&&!ledge&&gap>175&&pick%40==0){
        key={};key.jump=true;key.move=-sign(dx);return;
    }
    if(k==devId&&((f.compiler>=100&&gap<347)||(f.compiler>=35&&gap>212&&pick%9==0))){
        int cmd=f.compiler>=100?10:f.stress>90&&f.lastLoss&&frame-f.lastLossTick<=210?2:
                f.compiler>=35?5:3;
        f.cmd=cmd;key={};key.guard=key.heavy=key.special=true;return;
    }
    if(level>=11&&!ledge&&gap<119&&enemyRole.attack&&f.ground>=0&&f.block<45&&
        pick%100<unsigned(a.patience)/3){
        key={};key.guard=true;
        if(level>=13&&pick%4==0)key.move=-sign(dx);
        return;
    }
    if(f.parry&&gap<109&&a.courage>37){key={};key.hit=true;key.move=sign(dx);return;}
    if(level>=12&&enemyRole.stress>=140&&f.super>=50&&gap<120&&f.ground>=0&&pick%4==0){
        key={};key.hit=key.heavy=true;return;
    }
    if(!ledge&&a.risk>74&&gap>131&&gap<187&&pick%37==0){
        key={};key.move=sign(dx);key.special=true;return;
    }
    if(level>=14&&f.ground<0&&gap<88&&dy>41&&pick%2){key={};key.hit=key.guard=true;return;}
    if(!key.hit&&!key.special&&!key.guard&&gap<86&&pick%100<unsigned(a.aggression)/4)key.hit=true;
}
// Decisions have the same prerequisites and use the same controls as human players.
void archetype(int i,int target,float dx,float dy,bool ledge,unsigned pick){
    auto& f=p[i];auto& v=p[target];auto& key=f.ai;
    if(!opt.modern||f.stun||f.attack||f.charge||f.roll||f.cd||f.super==100||f.held)return;
    const int style=talent::temper(f.k),dir=sign(dx);
    const float gap=abs(dx);
    if(rule==Teams&&(style==5||style==7))for(int j=0;j<4;j++)if(j!=i&&active(j)&&!enemy(i,j)){
        auto& mate=p[j];
        if(!f.assistTime&&mate.ground<0&&abs(mate.x-f.x)<300&&abs(mate.y-f.y)<201&&
           (mate.x<decks[0].x||mate.x>decks[0].x+decks[0].w||mate.y>decks[0].y+30)){
            key={};key.hit=key.guard=key.heavy=key.special=true;return;
        }
        if(style==5&&!ledge&&mate.stun&&abs(mate.x-f.x)>133&&gap>160)key.move=sign(mate.x-f.x);
    }
    if(abs(dy)>84||key.heavy||key.guard||key.jump)return;
    switch(style){
        case 0:
            if(!ledge&&gap>113&&gap<165&&pick%5==1){key={};key.special=true;key.move=dir;}
            break;
        case 1:
            if(v.attack&&gap<141&&f.block<58&&f.ground>=0&&pick%3==0){key={};key.guard=true;}
            break;
        case 2:
            if(f.parry&&gap<109){key={};key.hit=true;key.move=dir;}
            else if(v.attack&&gap<124&&f.ground>=0&&f.block<48&&pick%4==0){key={};key.guard=true;}
            break;
        case 3:
            if(!ledge&&gap>151&&gap<231&&v.vx*dx<0&&pick%4==0){key={};key.heavy=true;key.move=dir;}
            break;
        case 4:
            if(drop.id>=0&&gap>128&&abs(drop.x-f.x)<227&&!ledge){key={};key.move=sign(drop.x-f.x);key.jump=drop.y<f.y-110;}
            break;
        case 5:if(v.stun&&gap<99){key={};key.hit=true;key.move=dir;}break;
        case 6:
            if(v.stress>=100&&gap<93&&f.ground>=0&&pick%4==1){key={};key.heavy=key.hit=true;}
            break;
        case 7:
            if(ledge&&v.attack&&f.ground>=0&&gap<127&&pick%3==1){key={};key.guard=true;key.move=sign(640-f.x);}
            break;
        case 8:
            if(!ledge&&gap>134&&gap<237&&pick%8==0){key={};key.jump=true;key.move=pick%16?dir:-dir;}
            break;
        case 9:
            if(v.charge>12&&gap<145&&f.ground>=0&&f.block<42){key={};key.guard=true;}
            else if(!ledge&&v.guarding&&gap<68){key={};key.hit=key.guard=true;key.move=dir;}
            break;
    }
}

// Only react to motion and attack windups which have reached the simulation.
// Retain every existing evade, rescue and objective input.
void readStyle(int i,int target,float dx,float dy,bool ledge,unsigned pick){
    auto& a=p[i];const auto& b=p[target];
    if(ledge||a.ground<0||a.stun||a.attack||a.charge||a.roll||a.ai.jump||a.super>=100||abs(dy)>64)return;
    const auto& pattern=patterns[i][target];
    float gap=abs(dx);
    if(pattern.repeats>=2&&frame-pattern.seen<100&&b.attack&&gap<113&&a.block<46&&!a.fatigue&&pick<77){
        a.ai={};a.ai.guard=true;
    }else if(!a.cd&&a.parry&&gap<107){
        a.ai={};a.ai.hit=true;a.ai.move=sign(dx);
    }else if(b.guarding&&gap<65&&!a.cd&&pick<70){
        a.ai={};a.ai.guard=a.ai.hit=true;a.ai.move=sign(dx);
    }else if(!b.attack&&b.cd>16&&gap<style[a.k].reach&&a.face*dx>0&&!a.cd&&pick<72){
        a.ai={};a.ai.hit=true;
    }
}
// New levels build only on visible motion, cooldowns and hit confirms.
// Neither upcoming inputs nor the opponent's next random choice are available.
void pressure(int i,int target,float dx,float dy,bool ledge,int level){
    auto& a=p[i];const auto& b=p[target];
    if(ledge||a.stun||a.attack||a.charge||a.roll||a.held||a.super>=100||a.ai.jump||abs(dy)>89)return;
    const float gap=abs(dx);
    if(a.ground>=0&&!a.fatigue&&a.block<44){
        for(const auto& m:shots)if(m.owner>=0&&enemy(i,m.owner)&&abs(m.vx)>80&&!(m.mask&(1<<i))){
            float eta=(a.x-m.x)/m.vx;
            if(eta>0&&eta<.085f&&eta<m.life*dt&&abs(m.y+eta*m.vy-a.y+46)<50){
                a.ai={};a.ai.guard=true;return;
            }
        }
    }
    if(level<17||a.ai.guard)return;
    if(a.airChain>0&&a.airChain<4&&a.airClock&&a.ground<0&&a.cd<=12&&gap<89){
        a.ai={};a.ai.hit=true;a.ai.move=sign(dx);return;
    }
    if(level<18||a.cd||a.ground<0)return;
    if(b.stun&&gap<112&&b.stress>=140&&a.super>=50){
        a.ai={};a.ai.hit=a.ai.heavy=true;a.ai.move=sign(dx);return;
    }
    if(level>=19&&a.block<45&&!a.fatigue&&b.attack>6&&b.face*dx<0&&gap<101){
        a.ai={};a.ai.guard=true;
        if(b.attack>=14&&a.x+sign(dx)*122>decks[0].x+73&&a.x+sign(dx)*122<decks[0].x+decks[0].w-73)
            a.ai.move=sign(dx);
    }
}
// The game installs the snapshot provider. No expensive simulation runs here.
// Online replacements use the host's frozen values, never a live read during rollback.
bool protectiveResponse(talent::Appraisal state,unsigned pick,float gap,bool incoming,int block,bool fatigue){
    return state.caution>state.initiative&&pick<state.caution*79&&gap<142&&incoming&&block<48&&!fatigue;
}
void respond(int i,int target,float dx,float dy,bool ledge,unsigned pick){
    if(competition||testBench||scene!=Round)return;
    auto& a=p[i];const auto& b=p[target];
    const auto& bot=talent::reserve[i];
    bool substitute=bot.role==a.k&&bot.round==desk::sheet.id&&a.mode==3;
    if(!substitute&&(!talent::organism||!local))return;
    if(ledge||a.ground<0||a.stun||a.attack||a.charge||a.roll||a.ai.jump||a.super>=100||abs(dy)>72)return;
    const auto state=substitute?bot.values:talent::organism(a.k);
    float gap=abs(dx);
    if(protectiveResponse(state,pick,gap,b.charge||b.attack,a.block,a.fatigue)){
        a.ai={};a.ai.guard=true;
    }else if(state.initiative>state.caution&&pick<state.initiative*68&&!b.attack&&!a.cd&&!a.ai.guard&&!a.ai.special&&!a.ai.heavy&&!a.ai.hit&&gap<194){
        a.ai.move=sign(dx);
        if(gap<style[a.k].reach&&a.face*dx>0)a.ai.hit=true;
    }
}
}
