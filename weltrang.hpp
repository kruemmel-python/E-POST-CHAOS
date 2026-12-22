#pragma once
// The authoritative ledger (including other regions) stays on the server.
// A client only keeps the last published top eight, never submits scores.
namespace world {
bool active=false;
string lastSeason,origin;
vector<Standing> rows;
void record(){
    lastSeason=season;rows=leaders;
    origin=expectedPin.substr(0,12);
}
void open(){active=true;}
bool key(SDL_Keycode k){
    if(!active)return false;
    if(k==SDLK_ESCAPE||k==SDLK_W||k==SDLK_BACKSPACE)active=false;
    return true;
}
void draw(){
    if(!active)return;
    box(42,40,1196,625,ink,248);
    label("Weltrangliste",640,95,40,gold,1);
    label(language::translate("Saison")+"  "+lastSeason+"    /    "+origin,640,150,22,pale,1,920,false);
    if(rows.empty())label("Noch keine gewerteten Partien",640,355,25,milk,1);
    else{
        label("Spieler",353,203,21,gold,1);label("Spiele",740,203,21,gold,1);
        label("Siege",912,203,21,gold,1);label("Punkte",1082,203,21,gold,1);
        int i=0;
        for(auto& row:rows){
            int y=247+i*43;
            box(105,y-19,1070,38,i%2?0x253755:0x314769);
            label(to_string(++i),147,y,19,milk,1);label(row.name,353,y,22,milk,1,355,false);
            label(to_string(row.games),740,y,21,pale,1);label(to_string(row.wins),912,y,21,pale,1);
            label(to_string(row.points),1082,y,23,gold,1);
        }
    }
    label("ESC   /   "+language::translate("Zurück"),640,623,22,gold,1);
}
}
