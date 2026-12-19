#pragma once
namespace director {
bool graph=false,drag=false,failed=false;
int part=0,kind=0,node=0;
void enter(){editor::fresh();part=kind=node=0;graph=drag=failed=false;}
void motion(float u,float v){
    if(!drag||graph||part>=int(editor::project.parts.size()))return;
    auto& z=editor::project.parts[part];
    z.x=clamp(int((u-48)/.78f)-z.w/2,115,1165-z.w);z.y=clamp(int((v-90)/.78f),161,533);
}
void connect(int destination,bool loss){
    auto& c=editor::project.chapters[node];
    int& edge=loss?c.no:c.yes;
    if(destination==node){edge=0;return;}
    if(destination<node){note="Nur spätere Kapitel verknüpfen";return;}
    edge=destination+1;
}
void input(SDL_Keycode k,int h,int v){
    auto& a=editor::project;
    if(k==SDLK_TAB){graph=!graph;drag=false;node=part=0;return;}
    if(k==SDLK_B){panel=32;selection=0;editor::tab=graph?3:0;editor::sceneId=node;return;}
    if(k==SDLK_X||k==SDLK_T||k==SDLK_I||k==SDLK_F6){editor::key(k);part=node=0;return;}
    if(graph){
        if(k==SDLK_N){editor::key(k);node=int(a.chapters.size())-1;return;}
        int n=int(a.chapters.size());node=(node+n*8+h+6*v)%n;
        if(k==SDLK_SPACE)failed=!failed;
        if(k==SDLK_DELETE)connect(node,failed);
        if(k==SDLK_RETURN&&node+1<n)connect(node+1,failed);
        return;
    }
    int n=int(a.parts.size());kind=(kind+12+v)%12;
    if(k==SDLK_N||k==SDLK_RETURN){
        if(n==97){note="Alle 97 Zusatzplätze belegt";return;}
        if(kind>=10)for(auto z:a.parts)if(z.type==kind){note="Startpunkt schon gesetzt";return;}
        a.parts.push_back({kind,141+(n%10)*99,175+n/10*38,86,0});part=n;
        if(kind==11)a.chapters[editor::sceneId].rule=4;
        return;
    }
    if(!n)return;
    part=(part+n+h)%n;
    if(k==SDLK_DELETE){a.parts.erase(a.parts.begin()+part);part=max(0,part-1);return;}
    auto& z=a.parts[part];if(k==SDLK_G)z.group=(z.group+1)%4;
    int up=(k==SDLK_S)-(k==SDLK_W),right=(k==SDLK_D)-(k==SDLK_A);
    z.y=clamp(z.y+up*10,161,533);z.x=clamp(z.x+right*10,115,1165-z.w);
    z.w=clamp(z.w+10*((k==SDLK_E)-(k==SDLK_Q)),42,min(326,1165-z.x));
}
void click(float u,float v,int b){
    auto& a=editor::project;
    if(v>574){input(u<389?SDLK_TAB:u<641?SDLK_B:u<915?SDLK_X:SDLK_T,0,0);return;}
    if(graph){
        int i=int(u-57)/194+6*(int(v-130)/109);
        if(u<57||u>=1221||v<130||v>=566||i<0||i>=int(a.chapters.size()))return;
        if(b==SDL_BUTTON_RIGHT||failed)connect(i,failed);
        else node=i;
    }else if(u>988&&v>=112&&v<555){
        kind=clamp(int(v-112)/37,0,11);input(SDLK_N,0,0);
    }else for(int j=int(a.parts.size())-1;j>=0;j--){
        auto z=a.parts[j];if(abs(v-90-z.y*.78f)<19&&u>48+.78f*z.x&&u<48+.78f*(z.x+z.w)){
            part=j;drag=true;return;
        }
    }
}
void draw(){
    auto& a=editor::project;
    if(graph){
        auto x=[](int j){return 144+194*(j%6);};auto y=[](int j){return 164+109*(j/6);};
        for(int i=0;i<int(a.chapters.size());i++)for(bool loss:{false,true}){
            int j=(loss?a.chapters[i].no:a.chapters[i].yes)-1;
            if(j<0||j>=int(a.chapters.size()))continue;
            int lane=y(i)+39+loss*8;
            C c=loss?red:0x50e28a;
            line(x(i),y(i),x(i),lane,3,c);line(x(i),lane,x(j),lane,3,c);line(x(j),lane,x(j),y(j),3,c);
        }
        for(int i=0;i<int(a.chapters.size());i++){
            auto& o=a.chapters[i];stripe(x(i)-84,y(i)-29,171,62,node==i?gold:0x344964);
            label(to_string(i+1)+"   "+roles[o.enemy].name,x(i),y(i)-10,17,node==i?ink:milk,1,0,150);
            label("✓ "+to_string(o.yes)+"    × "+to_string(o.no),x(i),y(i)+15,16,node==i?ink:pale,1);
        }
        label(failed?"Verlust   •   Mausklick zum Ziel":"Sieg   •   Rechtsklick zum Ziel",790,65,17,gold,1);
    }else{
        stripe(65,118,909,430,ink);box(78,128,882,406,skies[a.decor?a.decor+6:0]);
        for(auto d:a.layout)box(48+d.x*.78f,90+d.y*.78f,d.w*.78f,11,milk);
        for(int j=0;j<int(a.parts.size());j++){
            auto z=a.parts[j];float x=48+.78f*z.x,y=90+.78f*z.y;
            if(j==part)box(x-4,y-5,.78f*z.w+8,31,gold);
            stripe(x,y,.78f*z.w,21,mods::color(z.type));
            label(mods::objects[z.type]+" "+to_string(z.group+1),x+.39f*z.w,y+11,14,ink,1,0,.78f*z.w-3);
        }
        for(int j=0;j<12;j++){
            stripe(999,113+j*37,201,34,j==kind?gold:0x283951);
            label("+  "+mods::objects[j],1099,130+j*37,17,j==kind?ink:milk,1);
        }
        label(to_string(a.parts.size()+3)+" / 100    •    G   Gruppe    Q / E   Breite",794,60,17,pale,1);
    }
    label(graph?"N   Kapitel   /   Leertaste   Sieg oder Verlust   /   Entf   Verbindung löschen":"↑ ↓   Werkzeug   /   N   Einfügen   /   ← →   Teil   /   Ziehen oder WASD   /   Entf   Löschen",640,570,18,gold,1);
    label("Tab   Story / Bühne       B   Chaos Studio       X   Export       I   Import       T   Test       F6   KI",640,626,21,milk,1);
}
}
