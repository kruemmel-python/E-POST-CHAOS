#pragma once
// The room runs a separate co-operative shift. Only the host advances its
// ledger. A guest may change a single vote, never a resource or a timer.
struct Shift {
    int round=1,budget=18000,staff=20,morale=60,stock=40,machines=3,output=0,remaining=15,decision=0;
    bool valid()const{
        return round>=1&&round<=99999999&&budget>=0&&staff>=1&&staff<=100&&morale>=0&&morale<=100&&
            stock>=0&&stock<=100&&machines>=1&&machines<=100&&output>=0&&remaining>=0&&remaining<=15&&decision>=0&&decision<=3;
    }
    void apply(int action){
        decision=0;
        if(action==1&&budget>=500&&stock<100){budget-=500;stock=min(stock+45,100);decision=1;}
        if(action==2&&budget>=1500&&staff<100){budget-=1500;staff=min(staff+3,100);decision=2;}
        if(action==3&&budget>=2500&&machines<100){budget-=2500;++machines;decision=3;}
        int consumption=(staff+4)/5;
        morale=clamp(morale+(stock>=consumption?4:-6)-(staff>machines*9?3:0),0,100);
        stock=max(0,stock-consumption);
        int sorted=min(staff,machines*9)*(50+morale)/10;
        output=min(100000000,output+sorted);
        budget=clamp(budget+sorted*9-staff*31-machines*26,0,100000000);
        round=round==99999999?1:round+1;
        remaining=15;
    }
    void write(Writer& w)const{
        w.number(round);w.number(budget);w.byte(staff);w.byte(morale);w.byte(stock);
        w.byte(machines);w.number(output);w.byte(remaining);w.byte(decision);
    }
    void read(Reader& r){
        round=r.number();budget=r.number();staff=r.byte(100);morale=r.byte(100);stock=r.byte(100);
        machines=r.byte(100);output=r.number();remaining=r.byte(15);decision=r.byte(3);
    }
} shift;
int show=0,cycle=1,match=0,champion=-1;
Uint64 deadline=0;
void seedShift();
void drawShift(){
    box(0,0,1280,720,0x10172d);
    stripe(70,52,770,84,0x263957);
    label("Gemeinsame Firma",450,93,42,gold,1);
    label(language::translate("Runde")+"  "+to_string(shift.round),1030,94,29,pale,1);
    const char* names[]={"Budget","Personal","Moral","Kaffee","Maschinen","Sortiert"};
    int values[]={shift.budget,shift.staff,shift.morale,shift.stock,shift.machines,shift.output};
    for(int i=0;i<6;i++){
        int x=74+i%3*384,y=159+i/3*96;
        box(x,y,364,82,0x233653);
        label(names[i],x+182,y+21,19,pale,1,0,342);
        label(to_string(values[i])+(i==0?" €":i==2?" %":""),x+182,y+53,30,i==2&&values[i]<30?red:milk,1);
    }
    label(language::translate("Nächste Entscheidung")+"   /   "+to_string(shift.remaining)+" s",640,393,25,gold,1);
    const char* policy[]={"Kaffee","Personal","Maschinen"};
    const char* gain[]={"+45   /   500 €","+3   /   1500 €","+1   /   2500 €"};
    for(int i=0;i<3;i++){
        int x=74+i*384;
        box(x,437,364,126,localVote==i+1?0x176f6b:0x263957);
        label(to_string(i+7)+"   "+language::translate(policy[i]),x+182,465,23,gold,1,0,345);
        label(gain[i],x+182,504,20,pale,1);
        label(language::translate("Abstimmen")+"   "+to_string(stats.votes[i]),x+182,538,19,milk,1,0,340);
    }
    if(shift.round>1)label(shift.decision?language::translate(policy[shift.decision-1])+"   ✓":"—",640,600,26,pale,1);
    label("7 / 8 / 9   "+language::translate("Abstimmen")+"    •    C   "+language::translate("Tribüne")+"    •    ESC   "+language::translate("Zurück"),640,664,21,gold,1,0,1120);
}
