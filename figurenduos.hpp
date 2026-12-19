#pragma once
namespace duo {
enum Pattern {Pulse,Sweep,Repeat,Scatter,Fan,Rain,Trap,Barrier,Rush,Rally};
struct Joint {int left,right;Pattern type;int reach,damage,power;const char* title;};
constexpr Joint list[]={
    {10,1,Pulse,315,28,142,"Systemüberlastung"},
    {5,0,Sweep,249,26,146,"Koffein-Wisch-Tsunami"},
    {3,7,Repeat,224,23,144,"Unendliche Überstunden"},
    {10,32,Scatter,286,26,149,"Künstliche Inkompetenz"},
    {4,1,Pulse,216,29,153,"Neustart mit Gewalt"},
    {5,8,Fan,252,25,139,"Hochdruck-Toner-Reinigung"},
    {0,14,Rain,278,24,141,"Frühstück der Vernichtung"},
    {10,47,Trap,269,29,148,"Unbehandelte Ausnahme"},
    {48,42,Fan,249,24,136,"Vektortapete"},
    {49,12,Barrier,225,28,142,"Datenschutzkuppel"},
    {50,37,Rush,262,27,144,"Dienstwagenrakete"},
    {51,30,Rain,314,22,132,"Gewitter im Rechenzentrum"},
    {52,15,Repeat,257,22,134,"Doppelte Ablage"},
    {53,24,Pulse,257,27,146,"DIN-Schock"},
    {54,38,Rain,235,25,143,"Hotline unter Papier"},
    {55,43,Trap,277,26,141,"Haushaltsloch"},
    {56,20,Scatter,254,26,142,"Kopierarmee"},
    {57,8,Sweep,271,27,143,"Laser-Toner-Fusion"},
    {58,30,Trap,236,28,137,"Verlorene Pakete"},
    {59,13,Barrier,267,24,134,"Pausenkorridor"},
    {60,12,Sweep,224,27,141,"Aktenstaub"},
    {61,23,Fan,305,24,135,"Phasenverschiebung"},
    {62,10,Repeat,309,25,137,"Rekursive Pause"},
    {63,13,Rally,237,27,139,"Tarifgewitter"},
    {2,6,Rain,288,24,144,"Völlig überfrankiert"},
    {9,15,Scatter,287,22,142,"Probezeit mal zwei"},
    {11,25,Sweep,239,26,137,"Wasser gegen Pulver"},
    {16,22,Barrier,306,25,137,"Doppelte Einlasskontrolle"},
    {17,34,Trap,210,29,153,"Verlustvortrag"},
    {18,29,Repeat,269,22,148,"Personalroulette"},
    {19,26,Rush,317,25,138,"Reifenexpress"},
    {21,27,Rain,266,25,139,"Besuchertermine"},
    {28,41,Barrier,244,28,138,"Sicherheitsparagraf"},
    {31,33,Rally,219,28,141,"Gesundheitskur"},
    {35,6,Rush,235,29,145,"Lager räumen"},
    {36,45,Fan,222,26,142,"Gute Laune auf Rezept"},
    {39,44,Pulse,285,27,139,"Wasserkurzschluss"},
    {40,11,Trap,276,25,132,"Nacht im Keller"},
    {46,3,Repeat,302,22,136,"Jour fixe für immer"},
    {47,32,Scatter,216,29,154,"Fehler mit Überzeugung"},
    {49,58,Barrier,288,26,143,"Router hinter Glas"},
    {50,61,Rush,297,28,148,"Elektroantrieb"},
    {51,56,Scatter,309,23,133,"Wolkenkopien"},
    {52,60,Repeat,251,24,136,"Archiv zum Mitnehmen"},
    {53,55,Trap,252,27,140,"Rundungsfehler"},
    {54,59,Rally,249,26,143,"Ticket auf Eis"},
    {57,48,Fan,277,25,148,"Vollfarbstrahl"},
    {62,0,Rain,243,24,146,"Java extra stark"},
    {63,59,Rally,288,25,138,"Gesetzliche Ruhezeit"},
    {5,44,Sweep,327,24,138,"Flur unter Wasser"}
};
static_assert(std::size(list)==50);
int index(int a,int b){
    for(int n=0;n<int(std::size(list));n++){
        auto& j=list[n];if((a==j.left&&b==j.right)||(a==j.right&&b==j.left))return n+1;
    }
    return 0;
}
string name(int id){return id>0&&id<=50?list[id-1].title:"DOPPELSCHICHT!";}
void perform(int i){
    auto& a=p[i];int age=24-a.attack;
    if(age<0)return;
    if(!a.tandem||a.tandem>50){
        if(!age){wave(i,246,28,144,true);burst(a.x,a.y-49,gold,"DOPPELSCHICHT!",22);}
        return;
    }
    auto& pair=list[a.tandem-1];
    bool first=pair.left==a.k;
    int side=(first?1:-1)*a.face;
    float height=a.y-48,reach=pair.reach;
    auto strike=[&](float radius,bool up){wave(i,radius,pair.damage,pair.power,up);};
    auto emit=[&](float x,float y,float vx,float vy){
        int kind=a.k>=48?a.k+18:a.k>=33?a.k+7:a.k>=11?a.k-1:a.k==0?1:a.k==5?51:a.k==8?7:61;
        shots.push_back({x,y,vx,vy,i,38,kind});
    };
    if(!age)burst(a.x,height,roles[a.k].color,first?pair.title:"",21);
    switch(pair.type){
        case Pulse:if(age==(first?0:4))strike(reach,first);
            break;
        case Sweep:
            if(age<12)strike(76+age*(reach-76)/11,false);
            if(!age)emit(a.x,height+side*25,side*reach*2.7f,0);
            break;
        case Repeat:if(age==(first?0:14))strike(reach,first);
            break;
        case Scatter:
            if(!age)for(int n:{-1,0,1})emit(a.x,height+side*n*31,side*reach*2.6f,n*122);
            if(age==7)strike(reach*.56f,false);
            break;
        case Fan:
            if(!age)for(int n:{-2,-1,0,1,2})emit(a.x,height,side*(reach+412),n*146);
            if(age==1)strike(reach*.41f,true);
            break;
        case Rain:
            if(!age)for(int n:{0,1,2,3})emit(a.x+side*reach*n/3,height-167,0,546);
            if(age==10)strike(reach*.62f,true);
            break;
        case Trap:
            // The converging projectiles and the finishing pulse remain
            // blockable even when the defender guards through the warning.
            if(!age)emit(a.x+side*reach,height,-side*795.f,0);
            if(age==12&&first)strike(reach*.82f,true);
            break;
        case Barrier:
            if(age<9)a.guarding=a.block<64;
            if(age==(first?2:11))strike(reach,true);
            break;
        case Rush:
            if(age<12){a.vx=a.face*min(691.f,abs((a.face>0?1090:190)-a.x)*7);strike(reach*.47f,false);}
            break;
        case Rally:
            if(!age){a.block=max(0,a.block-27);a.stress=max(0,a.stress-6);}
            if(age<11)strike(reach*(.52f+.048f*age),true);
            break;
    }
}
}
