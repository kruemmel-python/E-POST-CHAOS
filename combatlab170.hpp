#pragma once
namespace combatlab {
namespace fs=std::filesystem;
bool menu=false,training=false,paused=false,stepOnce=false,showZones=true,focus=false;
int styles[4]{},row=0,enemyMode=0,rate=10,phase=0,scope=0,seeds=1;
string tr(string de,string en){return language::english?en:de;}
string styleName(int v){return v==1?tr("Offensiv","Offensive"):v==2?tr("Taktisch","Tactical"):tr("Klassisch","Classic");}
void applyStyles(){
    if(online::inRoom()||customSession||course::step>=0||(!training&&testBench)||
       !(opt.rule==Classic||opt.rule==Clocked||opt.rule==Teams||opt.rule==Practice))return;
    for(int i=0;i<4;i++){p[i].combatStyle=styles[i];p[i].koFocus=focus&&!viewOptions.calm();}
}
struct Plan{int a=0,b=1,arena=0,n=1,scope=0,left=0,right=0;};
int audit(){
    // Isolated, CPU-only child. Never open a profile or publish scores.
    Plan job;
    std::ifstream in("Plan.txt");
    if(!(in>>job.a>>job.b>>job.arena>>job.n>>job.scope>>job.left>>job.right)||
        min(job.a,job.b)<0||max(job.a,job.b)>=castSize||job.arena<0||job.arena>=arenaCount||
        job.n<1||job.n>10||job.scope<0||job.scope>2||min(job.left,job.right)<0||max(job.left,job.right)>2)return 2;
    std::ofstream csv("Duelle.csv"),json("Duelle.json"),html("Matrix.html");
    if(!csv||!json||!html)return 3;
    csv<<"a,b,arena,seed,side,style_a,style_b,winner,ticks\n";
    json<<"[\n";
    testBench=true;cpuShow=true;academy::local=false;
    mode[0]=mode[1]=3;mode[2]=mode[3]=0;opt={};opt.stage=job.arena;
    opt.frequency=0;opt.lives=1;opt.chaos=opt.hazards=false;opt.difficulty=2;opt.expanded=true;
    int total=0,unfinished=0;
    for(int a=0;a<castSize;a++)for(int b=0;b<castSize;b++){
        if(job.scope==0?(a!=job.a||b!=job.b):job.scope==1?(a!=job.a||a==b):a>=b)continue;
        for(int seed=1;seed<=job.n;seed++)for(int side=0;side<2;side++){
            slot[side]=a;slot[1-side]=b;rng.seed(seed);begin();
            p[side].combatStyle=job.left;p[1-side].combatStyle=job.right;
            Keys idle[4]{};
            for(int j=0;j<18000&&scene==Round;j++)tick(idle);
            int w=scene!=Result?-2:winner<0?-1:(winner==side?0:1);
            unfinished+=w==-2;
            csv<<a+1<<','<<b+1<<','<<job.arena+1<<','<<seed<<','<<side<<','<<job.left<<','<<job.right<<','<<w<<','<<frame<<'\n';
            if(total++)json<<",\n";
            json<<"{\"a\":"<<a+1<<",\"b\":"<<b+1<<",\"arena\":"<<job.arena+1<<",\"seed\":"<<seed<<",\"side\":"<<side
                <<",\"style_a\":"<<job.left<<",\"style_b\":"<<job.right<<",\"winner\":"<<w<<",\"ticks\":"<<frame<<"}";
        }
    }
    json<<"\n]\n";csv.close();json.close();
    if(!csv||!json)return 4;
    html<<R"HTML(<!doctype html><meta charset=utf-8><title>KR Combat Laboratory</title><style>
body{background:#12182b;color:#eff4ff;font:16px system-ui}header{position:sticky;left:0;top:0;background:#12182b;padding:12px;width:95vw}
table{font:12px monospace}td,th{padding:5px;text-align:right}td{background:#27304b}th{position:sticky;background:#13172b;left:0;color:#ffdc23}
</style><header><b>KR Combat Laboratory</b> · <span id=stats></span> · Compare JSON <input type=file id=prior accept=".json"><div id=tip>Row vs column · points % · draws count half · unfinished excluded</div></header>
<table id=grid></table><script>
const data=)HTML";
    html<<std::ifstream("Duelle.json").rdbuf()<<R"HTML(;
function evaluateSet(rows){
 const map=new Map;
 for(const {a,b,winner:w} of rows)if(w!==-2){
  for(const [x,y,t] of [[a,b,w===0],[b,a,w===1]]){
   const key=x*101+y, pair=map.get(key)||[0,0];pair[0]+=w===-1?.5:+t;pair[1]++;map.set(key,pair);
   if(x===y)break;
  }
 }
 return map;
}
const names=['')HTML";
    for(int i=0;i<castSize;i++){
        html<<",'";
        for(char c:string(roles[i].name)){if(c=='\''||c=='\\')html<<'\\';html<<c;}
        html<<"'";
    }
    html<<R"HTML(];
const current=evaluateSet(data),stats=document.getElementById('stats'),tip=document.getElementById('tip');
function draw(old){
 stats.textContent=data.length+' matches · '+data.filter(x=>x.winner===-2).length+' unfinished · stage '+data[0].arena+(old?' · Δ pp':'');
 const table=document.getElementById('grid');table.replaceChildren();
 for(let i=0;i<names.length;i++){
  const row=table.insertRow();
  for(let j=0;j<names.length;j++){
   const cell=document.createElement(!i||!j?'th':'td');row.appendChild(cell);
   if(!i||!j){cell.textContent=!j?names[i]:j;cell.title=names[i||j];continue;}
   const key=i*101+j,v=current.get(key),o=old?.get(key);if(!v)continue;
   const value=100*v[0]/v[1]-(o?100*o[0]/o[1]:0);
   cell.textContent=value.toFixed(1);cell.style.background=value>=(o?0:50)?'#11665d':'#93374e';
   cell.onmouseenter=()=>tip.textContent=names[i]+' / '+names[j]+' · '+v[1]+' matches · '+cell.textContent+(o?' pp':' %');
  }
 }
}
draw(null);
document.getElementById('prior').onchange=async e=>{
 try{
  const other=JSON.parse(await e.target.files[0].text());
  if(other.length!==data.length||other.some((v,i)=>['a','b','arena','seed','side','style_a','style_b'].some(k=>v[k]!==data[i][k]))||other.some(v=>v.winner===-2)||data.some(v=>v.winner===-2))throw Error();
  draw(evaluateSet(other));
 }catch{draw(null);tip.textContent='Incompatible or unfinished run';}
};
</script>)HTML";
    html.close();return !html?5:unfinished?6:0;
}
HANDLE worker=nullptr;
fs::path report;
int result=-1;
void checkWorker(){
    if(!worker||WaitForSingleObject(worker,0)!=WAIT_OBJECT_0)return;
    DWORD code=1;GetExitCodeProcess(worker,&code);CloseHandle(worker);worker=nullptr;result=int(code);
}
void launch(){
    checkWorker();if(worker||saveFile.empty())return;
    report=saveFile.parent_path()/"CombatLab"/std::to_string(GetTickCount64());
    std::error_code ec;result=1;
    if(!fs::create_directories(report,ec))return;
    std::ofstream plan(report/"Plan.txt");
    plan<<slot[0]<<" "<<slot[1]<<" "<<opt.stage<<" "<<seeds<<" "<<scope<<" "<<styles[0]<<" "<<styles[1];
    plan.close();if(!plan)return;
    wchar_t exe[32768]{};if(!GetModuleFileNameW(nullptr,exe,32768))return;
    STARTUPINFOW si{};si.cb=sizeof(si);PROCESS_INFORMATION pi{};
    if(!SetEnvironmentVariableW(L"EPOST_COMBAT_AUDIT",L"1"))return;
    BOOL ok=CreateProcessW(exe,nullptr,nullptr,nullptr,FALSE,CREATE_NO_WINDOW|BELOW_NORMAL_PRIORITY_CLASS,nullptr,report.c_str(),&si,&pi);
    SetEnvironmentVariableW(L"EPOST_COMBAT_AUDIT",nullptr);
    if(ok){CloseHandle(pi.hThread);worker=pi.hProcess;result=-1;}
}

struct Bookmark {
    online::rollback::State state{};
    int delay=0,clock=0;
    vector<Zone> boxes;
    void take(){state.save();delay=slow;clock=limit;boxes=zones;}
    void restore(){state.restore();slow=delay;limit=clock;zones=boxes;contacts.clear();}
} point,prior;
Options saved{};
int modesBefore[4]{},beforeRule=0,beforeStage=0;
bool wasCpu=false,wasPortal=false;
unsigned savedSeed=0;
std::deque<Snapshot> previousFilm;
Keys pending;
std::deque<string> logbook;
void open(){
    if(scene!=Lobby||online::inRoom()||testBench||training||menu)return;
    wasPortal=portal::visible;portal::visible=false;menu=true;row=0;
}
void beginLesson(){
    if(training)return;
    saved=opt;beforeRule=rule;beforeStage=stage;wasCpu=cpuShow;savedSeed=roundKey;
    prior.take();film.swap(previousFilm);std::copy_n(mode,4,modesBefore);
    training=true;menu=false;testBench=true;cpuShow=false;phase=0;paused=stepOnce=false;
    if(mode[0]<1||mode[0]==3||mode[0]>7||(mode[0]>=4&&!pads[mode[0]-4]))mode[0]=1;
    opt.rule=Practice;opt.modern=true;opt.frequency=0;opt.hazards=opt.chaos=false;
    begin();applyStyles();frame=0;
    run.dummy=enemyMode!=3;
    for(int i=0;i<2;i++){
        auto& f=p[i];f.x=decks[0].x+decks[0].w*.5f+(i?48:-48);
        f.ground=0;f.y=decks[0].y;f.face=i?-1:1;f.inv=0;f.vx=f.vy=0;
    }
    if(enemyMode==1||enemyMode==2)p[1].mode=2;
    zones.clear();contacts.clear();logbook.clear();pending={};point.take();
}
void leaveLesson(){
    training=false;menu=true;testBench=false;scene=Lobby;opt=saved;cpuShow=wasCpu;rule=beforeRule;stage=beforeStage;
    std::copy_n(modesBefore,4,mode);prior.restore();roundKey=savedSeed;film.clear();film.swap(previousFilm);
}
void adjust(int delta){
    if(row<4){styles[row]=(styles[row]+3+delta)%3;return;}
    if(row<6){int& hero=slot[row-4];hero=(hero+castSize+delta)%castSize;return;}
    switch(row){
        case 6:opt.stage=(opt.stage+arenaCount+delta)%arenaCount;break;
        case 7:enemyMode=(enemyMode+4+delta)%4;break;
        case 8:focus=!focus;break;
        case 9:beginLesson();break;
        case 10:scope=(scope+3+delta)%3;break;
        case 11:seeds=1+(9+seeds+delta)%10;break;
        case 12:launch();break;
        case 13:if(result==0||result==6)ShellExecuteW(nullptr,L"open",report.c_str(),nullptr,nullptr,SW_SHOW);break;
    }
}
bool key(SDL_Keycode k){
    if(training){
        if(k==SDLK_ESCAPE)leaveLesson();
        else if(k==SDLK_F1)showZones=!showZones;
        else if(k==SDLK_F2){paused=!paused;pending={};}
        else if(k==SDLK_F3){paused=true;stepOnce=true;}
        else if(k==SDLK_F4)rate=rate%10+1;
        else if(k==SDLK_F5)point.take();
        else if(k==SDLK_F6){point.restore();logbook.clear();pending={};phase=0;stepOnce=false;}
        return true;
    }
    if(!menu){
        if(k==SDLK_J&&scene==Lobby&&!portal::visible&&!page&&!hub::panel&&!online::panel&&!online::inRoom()&&
           !finder::shown&&!bindings::visible&&!settings::visible&&!modi::visible&&!help&&!biography&&!restartAsk&&!testBench&&!customSession){open();return true;}
        return false;
    }
    if(k==SDLK_ESCAPE){menu=false;portal::visible=wasPortal;}
    if(k==SDLK_UP||k==SDLK_DOWN)row=(row+(k==SDLK_DOWN?1:13))%14;
    if(k==SDLK_Q||k==SDLK_E)row=(row+7)%14;
    if(k==SDLK_LEFT||k==SDLK_RIGHT||k==SDLK_RETURN||k==SDLK_SPACE){
        if((row==9||row>=12)&&(k==SDLK_LEFT||k==SDLK_RIGHT))return true;
        adjust(k==SDLK_LEFT?-1:1);
    }
    return true;
}
bool click(float x,float y,int button){
    if(!menu&&!training)return false;
    if(y<70&&x>1120){key(SDLK_ESCAPE);return true;}
    if(training){
        if(y<54&&x>=0&&x<1110)key(SDLK_F1+int(x/185));
        return true;
    }
    if(y>=99&&y<99+7*65&&x>=40&&x<1240){
        row=int((y-99)/65)+(x>=640?7:0);
        adjust(button==SDL_BUTTON_RIGHT||int(x-40)%600<85?-1:1);
    }
    return true;
}
bool advance(Keys* keys){
    if(menu)return true;
    if(!training)return false;
    if(scene!=Round){leaveLesson();return true;}
    Keys raw=keys[0];
    if(paused&&!stepOnce){pending={};return true;}
    pending.move=raw.move;pending.guard=raw.guard;pending.heavy=raw.heavy;
    pending.hit|=raw.hit;pending.special|=raw.special;pending.jump|=raw.jump;
    if(!stepOnce&&(phase+=rate)<10)return true;
    phase=stepOnce?0:phase-10;
    bool single=stepOnce;
    stepOnce=false;
    Keys input[4]{};input[0]=pending;pending={};
    if(enemyMode==1)input[1].guard=true;
    if(enemyMode==2)input[1].hit=frame%50==0;
    Keys k=input[0];
    if(k.hit||k.special||k.jump||k.heavy||k.move||k.guard){
        string s=to_string(frame+1)+"  "+(k.move<0?"<":k.move>0?">":"")+(k.jump?" J":"")+(k.hit?" H":"")+(k.special?" S":"")+(k.guard?" B":"")+(k.heavy?" +":"");
        if(logbook.empty()||logbook.front().substr(logbook.front().find(' '))!=s.substr(s.find(' ')))logbook.push_front(s);
        while(logbook.size()>6)logbook.pop_back();
    }
    int before=frame;tick(input);
    if(single&&frame==before&&scene==Round){Keys idle[4]{};tick(idle);}
    return true;
}
void rect(float x,float y,float w,float h,C c){
    box(x,y,w,h,c,32);box(x,y,w,2,c);box(x,y+h-2,w,2,c);box(x,y,2,h,c);box(x+w-2,y,2,h,c);
}
void drawTraining(){
    if(showZones){
        for(int i=0;i<2;i++){
            auto& f=p[i];float radius=style[f.k].reach;
            line(f.x,f.y-14,f.x+f.face*radius,f.y-14,4,gold);
            rect(f.x-6,f.y-6,12,12,milk);
        }
        for(const auto& z:zones){
            const auto& f=p[z.id];float h=z.up?126:82;
            float a=frontArc(f.move,z.grab)?18:z.radius;
            rect(f.x-(f.face>0?a:z.radius),f.y-h,a+z.radius,h*2,red);
        }
        for(const auto& s:shots){
            int extra=s.kind==33?(68-s.life)/2:(s.kind==8||s.kind==9)&&s.owner>=0&&p[s.owner].form==1?11:0;
            rect(s.x-42-extra,s.y-5-extra,84+extra*2,110+extra*2,gold);
        }
    }
    box(0,0,1280,83,ink);
    string buttons[]={tr("Zonen","Zones"),paused?tr("Weiter","Play"):tr("Pause","Pause"),tr("Schritt","Step"),to_string(rate*10)+" %",tr("Merken","Store"),tr("Laden","Recall")};
    for(int j=0;j<6;j++)label("F"+to_string(j+1)+"  "+buttons[j],92+185*j,27,19,gold,1,0,167);
    label("ESC",1200,27,20,milk);
    label("Tick "+to_string(frame)+"    J Jump    H Hit    S Special    B Block    + Heavy",640,63,16,milk);
    for(int i=0;i<2;i++){
        auto& f=p[i];int x=i?1060:20;box(x,95,200,138,ink,229);
        label("P"+to_string(i+1)+"  "+styleName(f.combatStyle),x+100,115,17,gold,1,0,185);
        label(tr("Reichweite ","Reach ")+to_string(int(style[f.k].reach)),x+100,141,16,milk);
        label(tr("Treffer ","Hit ")+to_string(f.lastLoss)+"   v "+to_string(f.lastImpact),x+100,167,16,milk);
        label("CD "+to_string(f.cd)+"   INV "+to_string(f.inv)+"   STUN "+to_string(f.stun),x+100,194,16,milk);
        label("Combo "+to_string(f.chain)+"   "+to_string(f.stress)+" %",x+100,218,16,gold);
    }
    int y=252;for(auto& s:logbook){box(20,y-12,170,24,ink);label(s,105,y,15,milk);y+=24;}
}
void draw(){
    if(training){drawTraining();flush();return;}
    if(!menu)return;
    checkWorker();
    box(0,0,1280,720,ink);
    label("KR COMBAT LABORATORY",450,44,37,gold,1);
    label("ESC",1196,44,23,milk);
    string enemy[]={tr("Still","Still"),tr("Block","Guard"),tr("Schlag","Strike"),"CPU"};
    string groups[]={tr("Paar","Pair"),tr("P1 gegen alle","P1 vs all"),tr("Alle Paare","All pairs")};
    string cells[14];
    for(int i=0;i<4;i++)cells[i]="P"+to_string(i+1)+"     "+styleName(styles[i]);
    for(int i=0;i<2;i++)cells[4+i]=tr("Figur ","Fighter ")+to_string(i+1)+"    "+roles[slot[i]].name;
    cells[6]=tr("Arena   ","Stage   ")+stages[opt.stage];
    cells[7]=tr("Gegner    ","Opponent    ")+enemy[enemyMode];
    cells[8]=tr("Zeitlupe bei starkem Treffer    ","Slow motion on heavy impact   ")+(focus?"ON":"OFF");
    cells[9]=tr("Training starten","Start practice");cells[10]=tr("Vergleich    ","Compare    ")+groups[scope];
    cells[11]=tr("Startwerte    ","Seeds    ")+to_string(seeds);
    cells[12]=worker?tr("Messung läuft …","Running …"):tr("Messen    ","Run    ")+to_string(2*seeds*(scope==0?1:scope==1?castSize-1:castSize*(castSize-1)/2))+tr(" Duelle"," duels");
    cells[13]=result==0?tr("Bericht öffnen","Open report"):result==6?tr("Unvollständig • Bericht öffnen","Incomplete • Open report"):result>0?tr("Messfehler","Error"):tr("Ausgabe   CSV / JSON / HTML","Output   CSV / JSON / HTML");
    for(int i=0;i<14;i++){
        int x=i<7?40:640,y=99+(i%7)*65;
        box(x,y,590,59,i==row?gold:0x26374d);
        label((i==9||i>=12?"":"‹    ")+cells[i]+(i==9||i>=12?"":"    ›"),x+295,y+29,20,i==row?ink:milk,1,0,550);
    }
    label(tr("Klassisch bleibt unverändert. Offensiv schlägt früher zu, belastet aber den Schild stärker.","Classic is unchanged. Offensive punches start sooner with more shield strain."),640,583,18,milk,0,0,1210);
    label(tr("Taktisch verbessert Rolle und Kantenhalt. Die Schläge erholen sich langsamer.","Tactical improves rolls and ledge grabs. Punches recover more slowly."),640,617,18,milk,0,0,1210);
    label(tr("Lokale Duelle • ↑↓ Auswahl    ←→ Ändern    Enter Aktion    J im Schichtplan","Local duels • ↑↓ Select    ←→ Change    Enter Confirm    J in lobby"),640,674,21,gold,1,0,1200);
    flush();
}
}
