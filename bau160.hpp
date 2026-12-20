#pragma once
namespace build160 {
struct State { int level[12]{},wear[12]{}; };
inline State state;
// Transient view of the current shift. Manual mode uses the booked headcount.
int placed=-1;
string staffingNote;
string teams[12];
struct Plan {const char* title; int cap,price,fee,room; C color; const char* benefit;};
constexpr Plan lots[]={
    {"Produktion",10,65000,12,1,0xf26e50,"Mehr Briefe je Schicht"},
    {"Verwaltung",10,45000,7,5,0x77c5fd,"Rabatt auf Betriebskosten"},
    {"Logistik",10,58000,10,16,0xefaf48,"Expresszuschlag pro Sendung"},
    {"Kantine",8,26000,6,2,0x68d99e,"Kaffeenachschub zur vollen Stunde"},
    {"Pausenraum",5,16000,3,4,0x96edbb,"Entlastet erschöpfte Kollegen"},
    {"Forschung",10,99000,18,11,0xc598fa,"Lizenzen für laufende Forschung"},
    {"Wohnungen",8,82000,8,21,0xffac76,"Mieteinnahmen bei Belegung"},
    {"Sportzentrum",5,38000,6,15,0x57d8e5,"Teamtraining stärkt die Moral"},
    {"Krankenstation",5,42000,7,24,0xff8181,"Schnellere Genesung"},
    {"Parkplatz",10,18000,4,8,0x93a4c6,"Parkgebühren für die Schicht"},
    {"Rechenzentrum",10,87000,16,10,0x78a2ff,"Automatische Fehlerkorrektur"},
    {"Betriebsrat",5,23000,5,7,0xffdb68,"Schlichtung bei niedriger Moral"}
};
int count(int){return 12;}
int cost(int i){return lots[i].price*(1+state.level[i]);}
int repair(int i){return (lots[i].price/100)*state.level[i]*state.wear[i]/500;}
int staffNeed(){int n=0;for(int a:state.level)n+=a;return (n+1)/2;}
int active(int i){return state.wear[i]>=100?0:state.level[i];}
int expense(){
    int n=0;for(int i=0;i<12;i++)n+=lots[i].fee*active(i);
    return n-(n*active(1)*4/100);
}
string line(int,int i){
    return string(lots[i].title)+"   "+to_string(state.level[i])+"/"+to_string(lots[i].cap)+"   "+
        (state.level[i]==lots[i].cap?"Vollausbau":to_string(cost(i))+" €")+"   Verschleiß "+to_string(state.wear[i])+" %";
}
string detail(int,int i){
    return string(lots[i].benefit)+"  •  "+to_string(lots[i].fee)+" €/Stufe je 30 min  •  ← Wartung "+to_string(repair(i))+" €";
}
void act(int,int i,int delta){
    if(i<0||i>=12||!delta)return;
    const auto& p=lots[i];
    if(delta<0&&!state.wear[i]){note="Alles in Ordnung. Torsten darf nichts anfassen.";return;}
    if(delta>0&&state.level[i]>=p.cap){note="Höchste Stufe erreicht.";return;}
    if(delta>0&&state.wear[i]>=100){note="Vor dem Ausbau mit ← warten.";return;}
    if(delta>0&&i!=11&&data.morale<20&&!active(11)){
        note="Baustopp! Erst den Betriebsrat bauen oder Moral auf 20 % heben.";return;
    }
    int price=delta<0?repair(i):cost(i);
    if(price>data.budget){note="Für dieses Vorhaben fehlen "+to_string(price-data.budget)+" €.";return;}
    data.budget-=price;
    if(delta>0)++state.level[i];else state.wear[i]=0;
    note=string(p.title)+(delta>0?" ausgebaut":" gewartet")+" für "+to_string(price)+" €";
    report(note);
}
void tick(int goods,void (*service)()=nullptr){
    const int staff=staffNeed();
    if(!staff)return;
    if(data.minutes==0)for(int i=0;i<12;++i)if(active(i)){
        state.wear[i]=min(100,state.wear[i]+2+(data.weather==3));
        if(state.wear[i]==100)report(string(lots[i].title)+" geschlossen. Bitte warten!");
    }
    if(service)service();
    int fee=expense();
    if(data.staff<staff||(placed>=0&&placed<staff)||data.budget<fee)return;
    int extra=goods*active(0)/50;
    data.output=min(1000000000,data.output+extra);
    int income=extra*3+goods*active(2)/10+active(5)*data.science*6+
               min(data.staff,active(6)*4)*8+min(data.staff,active(9)*5)*3;
    data.budget=clamp(data.budget-fee+income,0,1000000000);
    if(data.minutes%60==0){
        data.stock=min(100,data.stock+active(3));
        if(data.minutes/60%3==0)data.morale=min(100,data.morale+active(7)+(data.morale<50?active(11):0));
        if(data.minutes/60%6==0)data.faults=max(0,data.faults-active(10));
    }
    for(int k=0;k<active(4)*3;++k){
        auto& e=employees[(data.minutes/30*15+k)%100];
        e.need=max(0,e.need-12);
    }
    for(int k=0;k<100&&active(8);++k)data.injury[k]=max(0,data.injury[k]-active(8));
}
constexpr int cx(int i){return 420+(i%4-i/4)*118;}
constexpr int cy(int i){return 240+(i%4+i/4)*58;}
int height(int i){return i==9?3:state.level[i]?22+state.level[i]*4:0;}
int hit(int x,int y){
    for(int i=11;i>=0;i--){
        int dx=abs(x-cx(i)),dy=y-cy(i);
        if(dx*58+abs(dy)*118<=118*58||(dx<=62&&dy<0&&dy>=-height(i)-30+dx/2))return i;
    }
    return -1;
}
void diamond(float x,float y,float a,C c){
    poly(c,{{x-a,y},{x,y-a*.49f},{x+a,y},{x,y+a*.49f}});
}
void block(float x,float y,float a,float h,C c){
    float b=a*.49f;
    poly(c,{{x-a,y},{x,y+b},{x,y+b-h},{x-a,y-h}});
    poly(c,{{x,y+b},{x+a,y},{x+a,y-h},{x,y+b-h}});
    poly(ink,{{x,y+b},{x+a,y},{x+a,y-h},{x,y+b-h}},95);
    diamond(x,y-h,a,c);diamond(x,y-h,a-3,0xe3e9ee);
}
void draw(int row){
    bool night=data.minutes<360||data.minutes>=1200;
    C sky=night?0x172b46:0x36688a;
    box(18,96,906,508,sky);
    oval(116,173,35,35,night?milk:gold);
    if(night)oval(129,166,32,32,sky);
    for(int i=0;i<34;i++){
        float x=19+i*26,h=35+i*67%108;
        box(x,330-h,26,h,0x25445f);
        for(int j=1;j*14<h;j++)box(x+7,330-j*14,9,5,night&&((i+j)%3)?0xf1c871:0x36607a);
    }
    box(18,330,906,274,night?0x123644:0x236566);
    for(int i=0;i<12;i++)diamond(cx(i),cy(i),119,0x283a4b);
    for(int i=0;i<12;i++){
        float x=cx(i),y=cy(i),h=height(i);
        const auto& p=lots[i];
        diamond(x,y,104,i==row?gold:0x859fa6);
        diamond(x,y,98,data.weather==2?0xd4e7ef:night?0x205252:0x439579);
        for(float dx:{-76.f,76.f}){
            box(x+dx-2,y-14,4,14,ink);
            oval(x+dx,y-17,9,13,night?0x33695e:0x286450);
            oval(x+dx-3,y-20,6,9,night?0x448870:0x75bb66);
        }
        if(state.level[i]){
            block(x,y,62,h,p.color);
            if(i==9){
                for(int n=0;n<4;++n)block(x-29+n*17,y+10-n*6,10,6,n%2?red:gold);
            }else{
                for(int dir:{-1,1})for(int j=0;j<4;j++)for(int k=0;k*13+11<h;k++){
                    float a=8+13*j,b=y+25-a*.49f-k*13;
                    ::line(x+dir*a,b,x+dir*(a+8),b-4,6,night&&active(i)&&(j+i+k)%3?gold:0x234463);
                }
                block(x-20,y-h,12,6,0x7893a9);
                if(i==8){box(x+7,y-h-11,6,20,red);box(x,y-h-4,20,6,red);}
                else if(i%3==0){
                    box(x+12,y-h-21,8,21,ink);
                    float v=std::fmod(t*12,18.f);
                    oval(x+16+v*.45f,y-h-22-v,5+v*.4f,5+v*.3f,milk,115-int(v*6));
                }else block(x+15,y-h,14,8,p.color);
            }
        }else{
            diamond(x,y,58,0x33716a);
            box(x-12,y-3,24,6,milk);box(x-3,y-12,6,24,milk);
        }
        int shown=0;
        for(int k=0;k<100&&shown<3;k++)if(employees[k].room==p.room){
            float dx=27+shown++*10+7*sin(t*2+k);
            actor(k,x+dx,y+45-dx*.49f,.18f,cos(t*2+k)>0?1:-1,sin(t*8+k),0,0);
        }
        float badgeY=y-(state.level[i]?h:26);
        box(x-17,badgeY-9,34,19,i==row?gold:ink);
        label(state.wear[i]>=100?"!":to_string(i+1),x,badgeY,15,i==row?ink:milk,1);
    }
    float route=std::fmod(t*.13f,2.f),s=route<=1?route:2-route;
    float vx=133+s*449,vy=368+s*221;
    block(vx,vy,14,11,gold);block(vx+(route<=1?12:-12),vy+(route<=1?6:-6),7,8,red);
    for(int dir:{-1,1})oval(vx+dir*8,vy+5,4,4,ink);
    if(data.weather)for(int i=0;i<100;i++){
        float x=32+std::fmod(301*i+7880.f-std::fmod(t*31,880.f),880.f);
        float y=99+std::fmod(i*193+t*(data.weather==2?42:225),490.f);
        if(data.weather==2)oval(x,y,2,2,milk);else ::line(x,y,x-5,y+11,1,0xa6cde2);
    }
    auto& p=lots[row];
    box(936,96,326,508,0x1d344c);box(936,96,326,6,p.color);
    auto text=[](string msg,int y,int size,C color){label(msg,1099,y,size,color,1,0,300);};
    text("BAUFELD  "+to_string(row+1)+"   /   12",134,16,pale);
    text(p.title,172,30,p.color);
    text("Stufe "+to_string(state.level[row])+" / "+to_string(p.cap),212,21,milk);
    text(p.benefit,244,17,milk);
    box(960,270,278,8,ink);box(960,270,2.78f*state.wear[row],8,red);
    text("Verschleiß   "+to_string(state.wear[row])+" %",298,17,pale);
    text(state.level[row]==p.cap?"Voll ausgebaut":"Ausbau   "+to_string(cost(row))+" €",343,23,gold);
    text("← Wartung   "+to_string(repair(row))+" €",379,19,milk);
    text("Je Stufe   "+to_string(p.fee)+" € / 30 min",411,17,pale);
    box(958,440,280,2,0x46677f);
    text(teams[row].empty()?"GESAMTER CAMPUS":teams[row],464,16,pale);
    text("Besetzt "+to_string(placed<0?min(data.staff,staffNeed()):min(placed,data.staff))+" / "+to_string(staffNeed())+"   •   Schicht "+to_string(data.staff),495,18,milk);
    text("Betrieb   "+to_string(expense())+" € / 30 min",527,19,milk);
    text(!staffingNote.empty()?staffingNote:data.staff<staffNeed()?"Stillstand • Personal fehlt":state.wear[row]>=100?"Geschlossen • Wartung nötig":data.budget<expense()?"Stillstand • Geld fehlt":"Kapital   "+to_string(data.budget)+" €",568,19,gold);
}
}

namespace build160 {
// Schematic network. Central Europe is enlarged for station selection.
constexpr int sx[]={498,561,526,450,594,464,369,207,843,403,732};
constexpr int sy[]={213,243,313,259,305,331,229,290,295,390,149};
int worldHit(int x,int y){
    if(x>=947&&x<1256&&y>=153&&y<538)return (y-153)/35;
    for(int i=0;i<11;++i)if(abs(x-sx[i])<=18&&abs(y-sy[i])<=18)return i;
    return -1;
}
void worldMap(int row){
    constexpr C ocean=0x143652,land=0x2a5a66,mint=0x5ef2c1;
    box(18,96,908,508,ocean);
    for(int i=0;i<18;i++)box(45+i*50,96,1,508,0x1e465f);
    for(int i=0;i<10;i++)box(18,120+i*50,908,1,0x1e465f);
    poly(land,{{20,170},{139,162},{219,219},{233,282},{145,359},{64,291}});
    poly(land,{{116,313},{145,326},{185,411},{119,366}});
    poly(land,{{163,389},{211,410},{265,472},{191,566},{166,510}});
    poly(land,{{232,154},{316,145},{275,218}});
    poly(land,{{344,180},{382,185},{393,237},{337,254}});
    poly(land,{{390,270},{460,192},{571,171},{677,197},{680,270},{572,348},{441,363}});
    poly(land,{{389,312},{436,316},{409,384},{349,386}});
    poly(land,{{534,315},{554,337},{534,394},{504,363}});
    poly(land,{{404,413},{538,403},{608,456},{476,570},{391,511},{351,455}});
    poly(land,{{619,219},{815,185},{902,224},{758,383},{663,393},{589,304}});
    poly(land,{{581,321},{667,315},{687,407},{635,415}});
    poly(land,{{730,363},{802,317},{814,415},{788,442}});
    poly(land,{{837,270},{861,250},{837,332},{824,332}});
    poly(land,{{764,496},{864,449},{893,526},{834,552},{750,530}});
    oval(732,149,44,44,0xb7c9d6);oval(745,131,12,10,0x96aab9);oval(709,157,9,10,0x96aab9);
    label("E-POST    /    STRECKENNETZ",204,123,20,milk,1);
    label("EUROPA VERGRÖSSERT",478,164,13,pale,1);
    auto activeSite=[](int i){return (economy::state.sites>>i)&1;};
    constexpr float hx=506,hy=268;
    for(int i=0;i<11;++i){
        if(!activeSite(i)&&row!=i)continue;
        float px=hx,py=hy;
        float progress=std::fmod(t*.23f+i*.17f,1.f);
        for(int j=1;j<=32;j++){
            float a=j/32.f,x=hx+(sx[i]-hx)*a,y=hy+(sy[i]-hy)*a-(i==7||i==8?70:16)*4*a*(1-a);
            if(activeSite(i)||j%2)::line(px,py,x,y,row==i?3:2,row==i?gold:mint);
            if(activeSite(i)&&int(progress*32)+1==j)diamond(x,y,7,milk);
            px=x;py=y;
        }
    }
    diamond(hx,hy,14,gold);
    box(944,96,316,508,0x1d344c);label("STANDORTE",1102,125,22,gold,1);
    for(int i=0;i<11;++i){
        C c=row==i?gold:activeSite(i)?mint:pale;
        if(row==i)oval(sx[i],sy[i],19+sin(t*4)*2,19+sin(t*4)*2,c,90);
        disc(sx[i],sy[i],13,13,c);
        label(to_string(i+1),sx[i],sy[i],15,ink,1);
        int y=170+i*35;
        box(947,y-16,309,32,row==i?gold:ink);
        label(to_string(i+1)+"   "+economy::places[i]+(activeSite(i)?"    • aktiv":""),1102,y,17,row==i?ink:c,1,0,292);
    }
    label(activeSite(row)?"In Betrieb":"Kosten   "+to_string(economy::siteCost(row))+" €",1102,571,21,milk,1);
    box(35,560,876,35,ink);
    label(string(economy::places[row])+"    /    "+(activeSite(row)?"Route aktiv":row==10?"Orbitales Paketzentrum erforderlich":row>=4?"Flughafen erforderlich":"Inland")+"    •    Leertaste zur Liste",473,577,17,milk,1,0,850);
}
}
