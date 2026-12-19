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
    {64,47,53,80,61,42,81,72,77,47}, {93,23,89,97,26,98,14,88,86,21}
};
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
        score+=min(130,m.wins*2+m.spam+m.fear+m.help+m.teams);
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
}
