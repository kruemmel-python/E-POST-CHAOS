#pragma once
namespace games160 {
const char* titles[]={"Bewerbungsgespräch des Grauens","Finanzamt-Finale","Kaffee-Katastrophe","Serverraum-Inferno","Gabelstapler-Wahnsinn","Meeting-Survival","Inventur-Insanity","Tarif-Terror","Büro-Umbau","Vorstand gegen Belegschaft"};
const char* rules[]={"Wähle die stärkste Bewerbung für die gesuchte Eigenschaft.","Welche Rechnung passt zur Überweisung?","Kaffee holen und zum müden Kollegen bringen.","Klicke den überhitzten Server an, bevor er abschaltet!","Paket aufnehmen und zur Rampe fahren. Den Ölfleck meiden!","Bei Grün drücken, bevor der Chef dein Schnarchen hört.","Wie viele Pakete fehlen?","Finde ein Angebot zwischen den beiden Schmerzgrenzen.","Setze den Schreibtisch direkt neben die Steckdose.","Bei Grün zuschlagen. Bei Rot kontert der Betriebsrat!"};
bool running=false;
struct Round {
    int id=0,score=0,miss=0,pos=0,goal=0,from=0,blocked=0,carrying=0;
    int a=0,b=0,candidate[3]{},answers[3]{},right=0;
    float deadline=0,next=0,mark=0,window=0;
    bool cpu=false,done=false;
    unsigned seed=0;
    string msg;
} g;
int roll(int n){g.seed=g.seed*1664525u+1013904223u;return (g.seed>>8)%n;}
bool grid(){return g.id==2||g.id==3||g.id==4||g.id==8;}
bool timed(){return g.id==5||g.id==9;}
void task(){
    g.mark=t;g.window=.8f+.1f*roll(10);
    g.pos=grid()?7:1;g.carrying=0;
    do g.goal=roll(15);while(g.goal==g.pos);
    do g.from=roll(15);while(g.from==g.goal||g.from==g.pos);
    do g.blocked=roll(15);while(g.blocked==g.goal||g.blocked==g.from||g.blocked==g.pos);
    g.a=10+roll(30);g.b=2+roll(8);g.right=roll(3);
    int val=g.id==1?g.a*g.b:g.id==6?g.a-g.b:g.a+1;
    for(int i=0;i<3;i++){
        g.candidate[i]=(g.from*6+i*31+g.goal)%100;
        g.answers[i]=g.id==0?data.temperament[g.candidate[i]][g.a%12]:val+(i-g.right)*(g.id==7?4:1+roll(3));
        if(g.id==0&&(!i||g.answers[i]>g.answers[g.right]))g.right=i;
    }
}
void start(int i,bool bots){
    if(unsigned(i)>=10)return;
    g=Round{};running=true;g.cpu=bots;g.id=i;g.seed=scramble(101u*data.elapsedDays+data.minutes+177u*i+data.output);
    g.deadline=t+35;g.next=t+.45f;task();
}
void finish(){
    if(g.done)return;
    g.done=true;
    if(g.score<5){g.msg="Feierabend! Kein Bonus. Die Buchhaltung atmet auf.";return;}
    auto& p=people::state;
    switch(g.id){
        case 0:people::trust(p.staff[p.selected],10);g.msg="Vertrauen +10 bei "+roles[p.selected].name;break;
        case 2:data.stock=min(100,data.stock+35);g.msg="35 Portionen Kaffee bis zum Vorratslimit";break;
        case 3:data.faults=max(0,data.faults-3);g.msg="Bis zu drei Störungen behoben";break;
        case 5:case 8:data.morale=min(100,data.morale+8);g.msg="Moral +8 bis zum Maximum";break;
        case 7:case 9:p.pressure=max(0,p.pressure-15);g.msg="Streikdruck um bis zu 15 Punkte gesenkt";break;
        default:data.budget+=min(2500,1000000000-data.budget);g.msg="2.500 € bis zum Kontolimit";
    }
    dirty=true;report(g.msg);
}
void resolve(bool ok){
    if(ok)++g.score;else ++g.miss;
    if(g.score>=5||g.miss>=3)finish();else task();
}
int target(){return (g.id==2||g.id==4)&&!g.carrying?g.from:g.goal;}
bool green(){return t-g.mark>=g.window&&t-g.mark<g.window+(g.id==9?.48f:.72f);}
void submit(){
    if(g.done)return;
    if(t>=g.deadline){finish();return;}
    if(timed()){resolve(green());return;}
    if(!grid()){resolve(g.answers[g.pos]==g.answers[g.right]);return;}
    if(g.id==8){resolve(abs(g.pos/5-g.goal/5)+abs(g.pos%5-g.goal%5)==1);return;}
    if(g.pos!=target()){resolve(false);return;}
    if((g.id==2||g.id==4)&&!g.carrying){g.carrying=1;return;}
    resolve(true);
}
void moveTo(int z){
    if(g.id==4){
        if(abs(g.pos/5-z/5)+abs(g.pos%5-z%5)>1)return;
        if(z==g.blocked){resolve(false);return;}
    }
    g.pos=z;
}
void key(SDL_Keycode k,int h,int v){
    if(!running||g.done||g.cpu)return;
    if(k==SDLK_RETURN||k==SDLK_SPACE)submit();
    else if(grid())moveTo(clamp(g.pos/5+v,0,2)*5+clamp(g.pos%5+h,0,4));
    else if(!timed())g.pos=(g.pos+3+h)%3;
}
void click(float x,float y,int){
    if(!running||g.done||g.cpu)return;
    if(timed()){submit();return;}
    if(grid()){
        if(x<140||x>=1140||y<230||y>=500)return;
        int cell=int((x-140)/200)+5*int((y-230)/90);
        if(g.id==4&&cell!=g.pos){moveTo(cell);return;}
        g.pos=cell;
    }else{
        if(x<115||x>=1165||y<270||y>470)return;
        g.pos=int((x-115)/350);
    }
    submit();
}
void update(){
    if(!running||g.done)return;
    if(t>=g.deadline){finish();return;}
    if(timed()&&t-g.mark>=g.window+(g.id==9?.48f:.72f)){resolve(false);return;}
    if(g.id==3&&t-g.mark>3.5f){resolve(false);return;}
    if(!g.cpu||t<g.next)return;
    g.next=t+(grid()?.29f:.85f);
    if(timed()){g.next=t+.12f;if(green())submit();return;}
    if(!grid()){g.pos=roll(10)?g.right:roll(3);submit();return;}
    int z=target();
    if(g.id==8)z=z%5==4?z-1:z+1;
    if(g.pos==z){submit();return;}
    int dist[15];for(int& d:dist)d=99;dist[z]=0;
    auto adjacent=[](int i,int j){return abs(i/5-j/5)+abs(i%5-j%5)==1;};
    for(int r=0;r<15;r++)for(int i=0;i<15;i++)if(g.id!=4||i!=g.blocked)
        for(int j=0;j<15;j++)if(adjacent(i,j))dist[i]=min(dist[i],1+dist[j]);
    for(int i=0;i<15;i++)if(adjacent(g.pos,i)&&dist[i]<dist[g.pos]){moveTo(i);break;}
}
void draw(){
    box(10,95,1260,510,ink);
    label(titles[g.id],640,124,30,gold,1);
    label(rules[g.id],640,168,22,milk,1,0,1160);
    if(g.done){
        label(g.score>=5?"Geschafft!":"Schicht vorbei",640,300,42,g.score>=5?gold:red,1);
        label(g.msg,640,375,23,milk,1);label("ESC   Zurück",640,440,22,pale,1);
    }else if(timed()){
        bool hit=green();
        actor(0,325,420,1.3f,1,0,hit,0);actor(5,955,420,1.3f,-1,0,!hit,0);
        box(440,275,400,123,hit?0x187052:red);
        label(hit?"JETZT!":g.id==5?"GÄHN ...":"DECKUNG",640,336,39,milk,1);
        box(440,405,400*clamp((t-g.mark)/g.window,0.f,1.f),8,gold);
    }else if(grid()){
        for(int i=0;i<15;i++){
            int u=140+i%5*200,v=230+i/5*90;
            box(u,v,194,84,i==g.pos?gold:0x263855);
            box(u+4,v+4,186,76,i==g.goal?0x814048:0x1c2943);
            string s=i==g.goal?(g.id==2?"Müde":g.id==3?"120 °C":g.id==4?"Rampe":"Steckdose"):
                i==g.from&&!g.carrying&&(g.id==2||g.id==4)?(g.id==2?"Kaffee":"Paket"):i==g.blocked&&g.id==4?"Öl":g.id==3?"35 °C":"";
            if(i==g.pos&&g.carrying)s+=" +";
            label(s,u+97,v+42,21,milk,1);
        }
        label(g.id==4?"Nur Nachbarfelder. Auf die eigene Position klicken zum Laden oder Abladen.":"Feld wählen und bestätigen",640,205,18,pale,1);
    }else{
        string q=g.id==0?traits[g.a%12]:g.id==1?to_string(g.a)+" Artikel zu je "+to_string(g.b)+" €":
            g.id==6?to_string(g.a)+" bestellt, "+to_string(g.b)+" geliefert":"Mindestens "+to_string(g.a)+" €, höchstens "+to_string(g.a+2)+" €";
        label(q,640,226,24,gold,1);
        for(int i=0;i<3;i++){
            int u=115+i*350;
            box(u,270,340,200,i==g.pos?0x236952:0x263855);
            if(g.id==0){actor(g.candidate[i],u+170,376,.78f,1,0,0,0);label(roles[g.candidate[i]].name,u+170,398,19,pale,1,0,325);}
            label(to_string(g.answers[i]),u+170,g.id==0?438:370,31,milk,1);
        }
    }
    label(string(g.cpu?"CPU":"Pfeile + Enter oder Klick")+"   /   Treffer "+to_string(g.score)+" von 5   /   Fehler "+to_string(g.miss)+" von 3   /   "+to_string(max(0,int(g.deadline-t+.99f)))+" s",640,559,22,gold,1);
}
}
