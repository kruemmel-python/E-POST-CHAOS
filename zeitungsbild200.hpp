#pragma once
namespace zeitung {
string word(const string& s){return language::translate(s);}
void open(int n=6){show();if(visible)setTab(clamp(n,6,8));}
void focusPerson(){
    setTab(0);track=true;follow=false;scale=1.8f;panX=panY=0;place=employees[selection].room;
}
bool input(SDL_Keycode k,int h,int v){
    if(tab==6){
        if(v||h){chosen=h?(chosen==16?0:chosen<8?chosen+8:chosen-8):(chosen+v+17)%17;pending=-1;return true;}
        if(k==SDLK_RETURN||k==SDLK_X){
            bool sell=k==SDLK_X;
            int id=chosen+17*sell;
            if(id!=pending||t>confirmUntil){pending=id;confirmUntil=t+5;status=string(sell?"X   ":"Enter   ")+word("Bestätigen");return true;}
            pending=-1;
            if(trade(chosen,sell)){status="Erledigt";save();}else status="Keine Änderung";
            return true;
        }
    }
    if(tab==7&&(h||v)){edition=clamp(edition+h+v,0, min(13,max(0,book().issues-1)));return true;}
    if(tab==8&&k==SDLK_RETURN){focusPerson();return true;}
    return false;
}
void portrait(int i,float X,float Y){
    if(session(i))setting::exercise::render(employees[i].room,i,X,Y,1.12f,5.f,viewOptions.calm()?1.f:std::fmod(t,5.f));
    else actor(i,X,Y,1.1f,1,0,0,0,false,false,false,0,0,mood(i));
}
void investments(){
    txt(word(book().freeze?"Sanierung":"Budget")+"   "+economy::eur(data.budget)+"     /     "+word(economy::plans[economy::state.strategy]),318,152,20,mint,600);
    txt(word("Energie")+" "+to_string(economy::market(0))+" %   /   "+word("Kaffee")+" "+to_string(economy::market(1))+" %",950,152,19,pale,594);
    for(int i=0;i<16;++i){
        string name=i<10?items[i]:economy::rivals[i-10];
        string count=i<10?(owns(i)?"✓":"–"):to_string(book().shares[i-10])+"/10";
        int X=18+i/8*628,Y=179+(i%8)*47;
        box(X,Y,614,41,i==chosen?gold:blue);C color=i==chosen?ink:milk;
        txt(name,X+163,Y+21,18,color,306);txt(economy::eur(priceOf(i)),X+422,Y+21,18,color,190);txt(count,X+560,Y+21,18,color,78);
    }
    constexpr const char* effect[]={"Vorrat","Moral","Moral","Training","Tempo","Experimente","","TV","","Produktion"};
    constexpr const char* perks[]={" +20"," +2"," +2"," +1"," ×2"," +3","+5.000 €"," +15.000 €","+40.000 €"," +20 %"};
    button(18,554,614,41,word("Wohnungen")+"   "+economy::eur(priceOf(16))+"   "+to_string(book().homes)+"/10",chosen==16);
    txt(chosen==16?"10 × 10 €":chosen<10?word(effect[chosen])+perks[chosen]:word("Dividende"),950,576,21,mint,594);
    caption="↑ ↓    ← →      Enter   "+word("Kaufen")+"      X   "+word("Verkaufen");
}
void newspaper(){
    auto& z=book();edition=clamp(edition,0,min(13,max(0,z.issues-1)));
    box(42,143,1196,449,0xf5ebd2);txt("E-POST TIMES",640,185,42,ink,740);
    box(70,219,1140,4,ink);
    caption="← →    "+word("Archiv")+"   "+to_string(edition+1)+" / "+to_string(max(1,min(14,z.issues)));
    if(!z.issues){
        txt("E-POST LIVE",640,285,30,ink,950);
        txt(string(weatherNames[data.weather])+"   /   "+economy::eur(data.budget),640,356,24,ink,1060);
        txt("00:00   •   "+string(weekNames[(data.elapsedDays+1)%7]),640,429,22,ink,940);
        caption="00:00";return;
    }
    auto& e=z.paper[edition];
    txt("# "+to_string(z.issues-edition),170,185,23,ink,210);txt(weatherNames[e.weather],1100,185,23,ink,215);
    txt(jokes[e.news],640,266,31,0xb53722,1096);
    box(70,305,1140,2,ink);box(645,322,2,238,ink);
    txt("Wirtschaft",350,346,26,ink,520);txt(economy::eur(e.budget),350,396,28,0x156958,520);
    txt(word("Briefe")+"   "+to_string(e.output),350,445,21,ink,530);txt(word("Einnahmen")+"   "+economy::eur(e.bonus),350,506,21,ink,530);
    actor(e.star,749,486,1.15f,1,0,0,0);
    txt("Personal",985,345,23,ink,340);txt(roles[e.star].name,985,394,25,ink,364);
    txt(word("Training")+"   "+to_string(e.skill)+" / 100",985,444,20,ink,360);
    txt(e.champ&&e.other?"TV   "+roles[e.champ-1].name+"   >   "+roles[e.other-1].name:"TV   –",932,528,20,ink,536);
}
void coaching(){
    int k=selection;auto& p=book().staff[k];int j=sites[p.focus];
    box(28,147,469,430,navy);
    txt(roles[k].name,264,188,30,gold,428);txt(names[employees[k].room],264,239,21,milk,430);
    portrait(k,185,415);
    txt(tasks[j],261,477,22,mint,430);txt(word(talents[p.focus])+"    /    "+(session(k)?"LIVE":"18:00"),262,531,21,milk,433);
    string keys[]={"Siege","Niederlagen","Selbstvertrauen","Frustration","Training","Rivale","Freund","Karriere"};
    auto m=metrics(k);
    for(int i=0;i<8;i++){
        int X=514+i%2*375,Y=147+(i/2)*110;
        string value=i<5?to_string(m[i]):i==5?(p.rival?roles[p.rival-1].name:"–"):i==6?(p.friendId?roles[p.friendId-1].name:"–"):to_string(p.ambition)+" %";
        box(X,Y,362,99,blue);txt(keys[i],X+181,Y+26,19,pale,334);txt(value,X+181,Y+64,25,mint,333);
    }
    int best=opponent(book(),k,false),fear=opponent(book(),k,true);
    txt("▲  "+(best<0?string("–"):roles[best].name)+"     ▼  "+(fear<0?string("–"):roles[fear].name),261,554,16,pale,425);
    caption="← →   "+word("Person")+"     •     Enter   "+word("Folgen");
}
}
