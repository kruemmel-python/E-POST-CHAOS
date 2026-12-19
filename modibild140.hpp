#pragma once
void mondayBoss(int type,float x,float y,bool hurt){
    float z=viewOptions.calm()?0:t;
    if(type==44){
        oval(x,y,82,82,0x961638,100);disc(x,y,78,78,red,4);
        actor(devId,x,y+62,1.35f,x<640?1:-1,0,run.chief.cycle>=70,0,hurt);
        for(int dir:{-1,1}){
            float dx=x+81*dir,dy=y+46*sin(z*4+dir);
            line(x+dir*27,y+24,dx,dy,4,0xff395b);disc(dx,dy,13,19,ink);line(dx,dy-14,dx,dy-4,2,gold);
        }
        stripe(x-68,y-108,136,25,ink);label("DARK RALF",x,y-96,17,red);return;
    }
    const int base[]={7,20,10,21,4,15,12,16,13};
    int id=base[clamp(type-35,0,8)];
    if(type==36)for(int j=-3;j<=3;j++){
        float dx=x+j*37,dy=y-118+4*j*j+9*sin(z*4+j);
        line(x,y,dx,dy,6,red);disc(dx,dy,17,17,gold);label("HR",dx,dy,15,ink);
    }
    if(id>=15)rebelBoss(id,x,y,hurt);
    else if(id>=7)factoryUnit(id,x,y,hurt);
    else{
        box(x-51,y-58,102,114,ink);box(x-44,y-48,88,97,0x966142);
        for(int i:{-1,1}){disc(x+i*21,y-22,13,10,milk);disc(x+i*21,y-22,6,6,red);}
        disc(x+31,y+16,20,15,milk,4);box(x-24,y-6,50,53,milk);oval(x,y-7,25,7,0x713637);
    }
    if(type==42)for(int i=0;i<6;i++)for(int j=0;j<3;j++)
        box(x-69+i*23,y-80+j*14,22,12,((i+j)%3)?0x23a16d:milk);
    if(type==43)for(int j=0;j<9;j++)box(x-65+20*sin(z*4+j),y-74+16*j,81,4,0x75f5e6);
}
string mondayGoal(int n){
    auto& ep=mondayBook[n];
    if(ep.chief)return "Besiegt "+bosses[ep.chief]+"!";
    return to_string(ep.stops)+(ep.cargo?" Sendungen an wechselnde Tore bringen.":" leuchtende Schalter treffen.");
}
string officeStatus(int i){
    auto& d=run.shift;auto& s=d.room;
    int target=mondayScore[rule-MailAll];
    string score=to_string(run.stats[i].points);
    if(rule==MailAll)score+=" Briefe";
    else if(target)score+=" / "+to_string(target);
    if(rule==MadMonday)return score+"   "+(s.level[i]==1?"Spiegel":s.level[i]==2?"Sprung ↔ Schlag":"Normal");
    if(rule==Brew)return score+"   "+ingredients[nextDesk(i)]+"  "+to_string(s.level[i]+1)+"/3";
    if(rule==ShiftBoss)return score+"   "+deskJobs[nextDesk(i)];
    if(rule==ParcelStack)return score+"   Spur "+to_string((s.level[i]*7+2*i)%3+1);
    if(rule==MovingDay)return score+(s.tools[i]?furniture(i)<640?"    ← links":"    rechts →":"    zur Mitte");
    if(rule==RemoteHell)return score+(s.tail[i]?"    online":"    Router!");
    if(rule==PaperRoll)return score+(i%2?"    rechts →":"    ← links");
    if(rule==Theft||rule==FakeSick)return score+(s.tools[i]?"    ← Ausgang":"    abholen →");
    if(rule==Twins||rule==DeveloperWar)return to_string(p[i].hp)+" Leben";
    return score;
}
void deskSign(float x,const string& name,C c){
    box(x-47,522,94,12,c);
    // Keep instructions clear of player tags and the moving upper platforms.
    stripe(x-62,547,124,29,ink);label(name,x,561,17,c,1,0,114);
}
void officeScene(){
    auto& d=run.shift;auto& s=d.room;auto& w=d.field;
    if(rule==MailAll){
        deskSign(640,"INBOX",red);
        for(int i=0;i<4;i++)if(w.npc[i].hp)envelope(w.npc[i].x,w.npc[i].y,57);
    }
    if(rule==MovingDay){
        deskSign(640,"Lager",gold);
        for(int i=0;i<4;i++)if(active(i)&&s.tools[i]){
            float x=p[i].x,y=p[i].y-147;
            for(int j:{-1,1})box(x+j*24,y,7,28,ink);
            box(x-36,y-14,72,17,tags[i]);box(x-29,y-44,7,33,tags[i]);
        }
        for(int j:{-1,1})deskSign(640+j*356,"Tür",milk);
    }
    if(rule==Negotiate||rule==ShiftBoss||rule==Brew||rule==Interview||rule==ParcelStack){
        for(int j=0;j<3;j++){
            C c=rule==Negotiate&&s.sector[j]?tags[clamp(s.sector[j]-1,0,1)]:gold;
            string name=rule==Negotiate?"Tisch "+to_string(j+1):rule==Brew?ingredients[j]:rule==ShiftBoss?deskJobs[j]:to_string(j+1);
            deskSign(mondayDesk(j),name,c);
        }
    }
    if(rule==MadMonday&&!d.lock){
        float x=mondayDesk(s.index);deskSign(x,"Kaffee",gold);
        disc(x+19,475,14,10,milk,3);box(x-17,455,36,39,milk);oval(x,456,18,6,0x794c31);
    }
    if(rule==RemoteHell){
        deskSign(640,"ROUTER",gold);
        for(int i=0;i<4;i++)if(p[i].mode){
            float x=camera(i);
            box(x-63,423,126,112,tags[i],59);stripe(x-53,547,106,29,ink);
            label(s.tail[i]?"P"+to_string(i+1):"OFFLINE",x,561,18,tags[i]);
        }
    }
    if(rule==PaperRoll){
        for(int j=0;j<2;j++)deskSign(postGate(j),j?"WC P2 / P4":"WC P1 / P3",milk);
        if(!d.lock){float y=d.owner<0?d.y:p[d.owner].y-139;disc(d.x,y,27,27,milk);disc(d.x,y,10,10,ink);}
    }
    if(rule==ParcelStack)for(int i=0;i<4;i++)if(p[i].mode){
        float x=mondayDesk((s.level[i]*7+2*i)%3)+i*21-32,y=496-min(160,s.tail[i])*2.4f;
        parcel(x,y,17);disc(x,y,11,11,tags[i]);label(to_string(i+1),x,y,13,ink);
        for(int j=0;j<3;j++)if(s.sector[3*i+j])box(mondayDesk(j)-43+21*i,509,18,12,tags[i]);
    }
    if(rule==MopRun||rule==Theft||rule==FakeSick){
        float x=spotlight();box(x-79,428,158,105,red,72);
        if(rule==MopRun){
            actor(5,x,486,1.f,cos(frame*.024f)>0?1:-1,0,0,0);
            box(x-62,482,124,38,0x329e94);
            for(int j:{-1,1})disc(x+37*j,522,14,14,ink);
        }else{
            actor(rule==Theft?22:3,x,415,.86f,1,0,0,0);
            deskSign(982,rule==Theft?"Vorrat":"Attest",gold);
            deskSign(296,rule==Theft||frame%220>=94?"Ausgang":"Visite",rule==Theft||frame%220>=94?gold:red);
        }
    }
    if(rule==SecretParty){
        float x=mondayDesk(s.index);
        parcel(x,475,39);deskSign(x,abs(beat())<=12?"JETZT!":"Warte",abs(beat())<=12?gold:milk);
        box(x-51,577,102,5,ink);box(x-50,578,100-2.5f*abs(beat()),3,gold);
    }
}
void officeHud(string& center,string& hint){
    auto& d=run.shift;auto& s=d.room;
    if(rule==MailAll){center="Antworten   "+to_string(run.count)+" / 22    •    Postfach   "+to_string(d.field.value)+" / 10";hint="Greift eintreffende Umschläge vor der Mitte an.";}
    else if(rule==Negotiate){center="Rat   "+to_string(d.score[0])+"    /    Leitung   "+to_string(d.score[1]);hint="Mehrheit am Tisch bringt einen Punkt pro Sekunde. Ziel sind 50.";}
    else if(rule==Interview){center=interviewQuestions[s.index%8];hint="Schlag am richtigen Zahlenpult. Ein Versuch pro Frage.";}
    else if(rule==ShiftBoss||rule==Brew)hint="Euer Auftrag steht unten. Mit Schlag an der richtigen Station bestätigen.";
    else if(rule==Theft)hint="Im roten Kegel blocken, rollen oder hoch springen.";
    else if(rule==FakeSick)hint="Am Chef vorbeischleichen. Ausgang während der Visite gesperrt.";
    else if(rule==MopRun)hint="Unten bleiben. Springt über Rita, um eure Punkte zu behalten.";
    else if(rule==SecretParty)hint="Wartet mit dem Schlag, bis die Anzeige über dem Geschenk aufleuchtet.";
    else if(rule==MadMonday)hint="Steuerung unter der Figur beachten! Jede dritte Tasse hebt den Effekt auf.";
    else if(rule==MovingDay)hint="Möbel automatisch in der Mitte abholen, zur eigenen Tür tragen.";
    else if(rule==RemoteHell)hint="Am Router schlagen, dann zurück ins eigene Kamerafeld!";
    else if(rule==DeveloperWar)hint="Hotfix für Ralf alle fünf Sekunden. Die Gegenseite arbeitet im Team.";
    else if(rule==ParcelStack)hint="Lande unter deinem Paket. Jede volle Reihe startet eine Paketattacke.";
    if(hideGameHUD||rule==Negotiate)return;
    int n=0,j=0;for(auto& f:p)n+=f.mode!=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        float x=640+(j++-(n-1)*.5f)*315-56;
        stripe(x-96,581,193,31,ink);label(officeStatus(i),x,596,16,tags[i],1,0,182);
    }
}
