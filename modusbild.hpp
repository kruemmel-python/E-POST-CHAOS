#pragma once
#include "modusablage.hpp"
namespace modi {
string roundName(int n){
    if(n==2)return "Finale";
    if(n==4)return "Halbfinale";
    if(n==8)return "Viertelfinale";
    if(n==16)return "Achtelfinale";
    if(n==32)return "Sechzehntelfinale";
    return "Erste Runde";
}
string storyGoal(int id){
    if(encounters[id])return "Besiegt "+bosses[encounters[id]]+"!";
    if(id==4)return "Das Paket abwechselnd nach links und rechts bringen.";
    return to_string(goalCount[id])+" leuchtende Schalter mit Angriffen aktivieren.";
}
void trophy(float x,float y){
    for(int dir:{-1,1}){
        disc(x+dir*27,y-11,19,17,gold,5);
        star(x+dir*56,y-36,10,milk,4,t);
    }
    box(x-6,y,12,39,gold);
    poly(gold,{{x-29,y-33},{x+29,y-33},{x+19,y+6},{x,y+18},{x-19,y+6}});
    box(x-31,y-35,62,7,milk);star(x,y-11,14,ink,5);
    box(x-26,y+30,52,10,ink);box(x-22,y+29,44,5,gold);
}
#include "modimaschinen.hpp"
#include "modinachtbild.hpp"
#include "modibild140.hpp"
#include "modibild150.hpp"
void machineSprite(int type,float x,float y,bool hurt=false){
    if(type>=45){chronoBoss(type,x,y,hurt);return;}
    if(type>=35&&type<=44){mondayBoss(type,x,y,hurt);return;}
    if(type>=23&&type<=34){digitalBoss(type,x,y,hurt);return;}
    if(type>=15&&type<=22){rebelBoss(type,x,y,hurt);return;}
    if(type>=7&&type<=14){factoryUnit(type,x,y,hurt);return;}
    if(type==6){actor(devId,x,y+55,1.22f,x<640?1:-1,0,0,0,hurt);return;}
    C color=hurt?milk:type==5?0x57ffdf:type==2?0xd89ffe:type==3?0xff9760:gold;
    oval(x,y+55,47,9,ink,93);
    for(int dir:{-1,1}){
        float a=x+dir*58;
        line(x,y,a,y-1,14,ink);line(x,y,a,y-1,7,color);
        disc(a,y,13,16,red,4);
        line(x+dir*18,y,x+dir*29,y+45,12,ink);disc(x+dir*30,y+43,13,8,color);
    }
    if(type==1){
        box(x-35,y-65,70,53,ink);box(x-31,y-61,62,49,milk);
        for(int i=0;i<4;i++)box(x-22,y-55+i*6,39-i*4,2,ink);
    }
    if(type==2||type==4){
        box(x-43,y-61,86,86,ink);box(x-36,y-58,72,80,color);
        if(type==4)trophy(x,y-68);
    }
    if(type==3){
        disc(x+43,y,26,22,milk,8);
        for(int i=-1;i<=1;i++)line(x+i*18,y-39,x+i*18+sin(t*3+i)*8,y-62,5,milk);
    }
    if(type==5){
        for(int j=0;j<7;j++){
            float a=t*1.6f+j*tau/7;
            float xx=x+76*cos(a),yy=y+59*sin(a);
            disc(xx,yy,7,7,color,2);
            box(xx-4,yy-2,8,2,ink);
        }
    }
    box(x-47,y-35,94,71,ink);box(x-43,y-31,86,63,color);
    box(x-38,y-23,76,29,ink);
    for(int dir:{-1,1})line(x+dir*8,y-5,x+dir*21,y-14,6,hurt?milk:red);
    if(type==1){
        box(x-35,y+14,70,10,ink);box(x-23,y+19,46,22,milk);
        label("404",x,y+29,14,red);
    }else if(type==2||type==4){
        poly(red,{{x-10,y+9},{x+10,y+9},{x+4,y+17},{x+9,y+34},{x,y+39},{x-9,y+34},{x-4,y+17}});
        if(type==2)envelope(x+49,y-3,35);
    }else label(type==3?"XXL":type==5?"P.O.S.T.":"BOT",x,y+19,17,ink);
}
string moveName(){
    constexpr const char* hints[][3]={
        {"Papierregen","Stoßwelle","Bodenstempel"},
        {"Papiereinzug","Papierregen","Doppeldruck"},
        {"Zwangsurlaub","Doppelschicht","Aktensturz"},
        {"Milchschaumwelle","Espressohagel","Dampfdüse"},
        {"Kündigungsstempel","Eilzustellung","Sitzungsmarathon"},
        {"Spiegelkopie","Plattform-Hack","Kopierte Angriffe"},
        {"Doppelklick","Maus-Stempel","Systemneustart"},
        {"Tonerwolke","Dauerauftrag","Papierwand"},
        {"Zustellregen","Paketwurf","Expresslandung"},
        {"Abmahnung","Bürowelle","Doppelte Fehlzeit"},
        {"Dreifachstempel","Gehaltsregen","Stresszulage"},
        {"Kernwelle","Funkenflug","Überhitzung"},
        {"Codeverschiebung","Kompilierfehler","Update-Pakete"},
        {"Leistungsdruck","Systemwechsel","Digitale Kopie"},
        {"Antrag abgelehnt","Aktensturz","Bürowelle"},
        {"Spiegelwelle","Spiegelpost","Spiegelhagel"},
        {"Eintüten","Großbrief","Maxibrief"},
        {"Rückblick","Fehlerliste","Registersturz"},
        {"Doppelschwärzung","Lesesperre","Datennebel"},
        {"Pfändung","Kassenprüfung","Beschlagnahme"},
        {"Frühschicht","Spätschicht","Doppelschicht"},
        {"Installation","Neustart","Update"},
        {"Doppelklick","Mausfeuer","Korrupte Daten"}
    };
    auto& d=run.shift;
    if(!d.boss)return d.wave%4==1?"Papierregen":d.wave%4==3?"Bodenstempel":"Stoßwelle";
    if(d.boss>=45)return loopThreat[clamp(d.boss-45,0,11)];
    if(d.boss>=35)return mondayThreat[clamp(d.boss-35,0,9)];
    if(d.boss>=23)return nightWarning();
    return hints[d.boss][clamp(run.chief.action,0,2)];
}
string teamName(int teamId){return teamId?"TEAM B":"TEAM A";}
#include "modistage.hpp"
#include "modibild110.hpp"
string returnGoal(int id){
    auto& ep=returns[id];
    if(ep.boss)return "Besiegt "+bosses[ep.boss]+"!";
    return to_string(ep.targets)+(ep.parcel?" Lieferungen abwechselnd an beide Tore.":" leuchtende Schalter treffen.");
}
#include "modibild120.hpp"
#include "modibild130.hpp"
void backdrop(){
    if(rule<Cup)return;
    auto& d=run.shift;
    if(secretRoom()){archive();return;}
    objectiveArt();
    if(monday()&&!d.field.task&&frame<1500){
        float x=centerOf(sideDeck()),y=decks[sideDeck()].y-45;
        disc(x,y,28,28,gold);envelope(x,y,37);
    }
    if(tuesday()&&!d.field.task&&frame<1500)timeDial(centerOf(sideDeck()),decks[sideDeck()].y-45,27,gold);
    if(rule>=PunchOut)tuesdayScene();else if(rule>=MailAll)officeScene();else if(rule>=Outing)arcArt();else if(thirdShift())shiftArt();
    if(d.day)dayArt();
    if(battle()){
        auto& b=run.chief;
        if(b.cycle>=70){
            box(b.aim-77,490,154,42,red,90);
            for(int j=-1;j<=1;j++)poster("!",b.aim+56*j,510,25,gold,0,2);
        }
        if(d.windup&&d.boss==3)star(b.aim,523,46,red,11,t);
        machineSprite(d.boss,b.x,b.y,b.flash>4);
    }
    if(rule==Heist||rule==Football||escort()){
        C teamColor[]={tags[0],tags[1]};
        for(int j=0;j<2;j++){
            float x=rule==Football?(j?1090:190):gate(j);
            C c=escort()?((run.count%2)==j?gold:ink):teamColor[j];
            box(x-9,340,18,195,ink);box(x-6,344,12,191,c);
            box(x-27,333,54,30,ink);label(escort()?"ZIEL":j?"B":"A",x,347,19,c==ink?pale:c);
        }
    }
}
void hud(){
    if(rule<Cup)return;
    auto& d=run.shift;
    C teamColor[]={tags[0],tags[1]};
    string left=rules[rule],right=durationText(limit-frame);
    string center=goals[rule],hint;
    if(rule==Story){
        if(d.day){
            left="Arbeitstag    •    "+workClock();
            center=d.room.index==12?"ENDBOSS FREIGESCHALTET!":"Der ganz normale Arbeitstag";
        }else if(tuesday()){
            left=string(d.field.found?"Kopie":"Original")+"   "+to_string(d.mission+1)+" / 60";
            center=tuesdayBook[d.mission].title;hint=loopGoal(d.mission)+(d.field.task?"   •   Minute gerettet":"");
            if(!d.boss)right=to_string(run.count)+" / "+to_string(storyTargets())+"   "+right;
        }else if(monday()){
            left="Montag   "+to_string(d.mission+1)+" / 40";
            center=mondayBook[d.mission].title;hint=mondayGoal(d.mission)+(d.field.task?"   •   Post gesichert":"");
            if(!d.boss)right=to_string(run.count)+" / "+to_string(storyTargets())+"   "+right;
        }else if(nightProject()){
            left="Nachtschicht   "+to_string(d.mission+1)+" / 30";
            center=nightBook[d.mission].title;hint=nightTask(d.mission);
            if(!d.boss)right=to_string(run.count)+" / "+to_string(storyTargets())+"     "+right;
        }else if(rebellion()){
            left="Retouren   "+to_string(d.mission+1)+" / 25";
            center=returns[d.mission].name;hint=returnGoal(d.mission);
            if(!d.boss)right=to_string(run.count)+" / "+to_string(storyTargets())+"     "+right;
        }else if(blackout()){
            left="Betriebsstillstand   "+to_string(d.mission+1)+" / 15";
            center=seasonTwo[d.mission].name;hint=eventGoal(d.mission);
            if(!d.boss)right=to_string(run.count)+" / "+to_string(storyTargets())+"     "+right;
        }else{
        left=d.mission==10?"Zugabe":"Kapitel "+to_string(d.mission+1)+" / 10";
        center=chapters[d.mission];hint=storyGoal(d.mission);
        if(!d.boss)right=to_string(run.count)+" / "+to_string(goalCount[d.mission])+"     "+right;
        }
    }
    if(rule==Night)left+="   /   Welle "+to_string(d.wave);
    if(battle()){
        auto& b=run.chief;
        center=bosses[d.boss]+"   "+to_string(b.health)+" / "+to_string(b.maximum);
        hint=b.cycle>=70?"Achtung!   "+moveName():b.phase?"Phase 2   /   Kürzere Angriffsintervalle":monday()?"Boss direkt angreifen!":"Den Automaten direkt angreifen!";

    }
    if(rule==Cup)center=roundName(d.roundSize);
    if(rule==Chair){
        center="Chef   P"+to_string(d.leader+1);
        auto& f=p[d.leader];
        if(active(d.leader)){
            float x=f.x,y=f.y-155;
            poly(gold,{{x-25,y-11},{x-10,y},{x,y-15},{x+10,y},{x+25,y-11},{x+19,y+11},{x-19,y+11}});
        }
    }
    if(rule==Roulette)center=modifiers[d.effect]+"    /    Wechsel in "+to_string(30-(max(0,frame)/60)%30)+" s";
    if(rule==Heist||rule==Football||escort()){
        if(rule==Football){if(!d.lock){disc(d.x,d.y,26,26,milk);star(d.x,d.y,13,ink,5,d.x/40);}}
        else if(d.owner>=0||!d.lock)parcel(d.x,d.y,19);
        if(!escort())center="A    "+to_string(d.score[0])+"    :    "+to_string(d.score[1])+"    B     /     bis 5";
    }
    if((secretRoom()||(terminals()&&!d.lock))&&frame>0){
        star(run.tx,run.ty,40,gold,11,t);disc(run.tx,run.ty,26,26,ink);
        disc(run.tx,run.ty,22,22,red);envelope(run.tx,run.ty,27);
    }
    if(rule==Mole){
        center="Schalter   "+to_string(run.count)+" / 8     •     Sabotage   "+to_string(d.charge)+" / 4";
        hint="Verdächtige in der Nähe mit Block + Ladeschlag melden.";
        if(online::client()&&online::seat>0&&online::seat<4)left=online::seat==d.hidden?"Du sabotierst!":"Du gehörst zum Team";
    }
    if(rule==Combo){
        center="A    "+to_string(d.meter[0])+" %     /     "+to_string(d.meter[1])+" %    B";
        hint="Bei 100 % mit Block + Ladeschlag gemeinsam angreifen.";
    }
    if(rule==Sandbox)center=d.custom.infinite?"Unbegrenzte Leben   /   K. o. minus Stürze":"Bis zum letzten Leben";
    if(d.day||d.fourth)nightHUD(center,right,hint);
    else if(rule>=PunchOut){
        tuesdayHud(center,hint);
        if(rule==SpyCouncil&&online::client()&&online::seat>0&&online::seat<4)
            left=online::seat==d.hidden?"Du bist der Maulwurf!":"Du schützt das Archiv";
    }
    else if(rule>=MailAll)officeHud(center,hint);
    else if(rule>=Outing)shiftHUD130(center,right,hint);
    else if(thirdShift())dutyHUD(center,right,hint);
    else if(rebellion())returnHUD(center,right,hint);
    else if(rule>=Zombie||blackout())extendedHUD(left,center,right,hint);
    if(hideGameHUD)return;
    if(sides(rule)||rule==Chair||rule==Roulette){
        int n=0,j=0;for(auto& f:p)n+=f.mode!=0;
        for(int i=0;i<4;i++)if(p[i].mode){
            int id=side(i);
            float x=640+(j++-(n-1)*.5f)*315-89;
            stripe(x-38,582,70,30,ink);
            label(sides(rule)?teamName(id):to_string(run.stats[i].points)+(rule==Chair?" s":" Pkt."),x,597,17,sides(rule)?teamColor[id]:tags[i]);
        }
    }
    box(0,0,1280,41,ink);
    label(left,189,20,23,gold,1,0,355);label(right,1095,20,25,milk);
    if(d.day&&evTime>205&&!hint.empty()){
        stripe(320,149,630,37,ink,12);
        label(hint,640,167,19,gold,1,0,594);
    }
    if(evTime<=205){
        label(center,640,20,23,milk,0,0,506);
        if(battle()){
            box(397,36,486,5,0x434d67);box(397,36,486.f*run.chief.health/max(1,run.chief.maximum),5,red);
        }
        if(!hint.empty()){
            box(340,42,600,29,ink,222);label(hint,640,56,17,gold,1,0,575);
        }
    }
}
string ending(int signatures){
    if(signatures>=8)return "Die Belegschaft übernimmt! P.O.S.T. organisiert den Grillabend.";
    if(signatures>=4)return "Waffenstillstand! P.O.S.T. stempelt jetzt selbst um 16 Uhr aus.";
    return "System gelöscht! Morgen wird wieder alles von Hand sortiert.";
}
#include "modipodest.hpp"
bool result(){
    if(rule<Cup)return false;
    auto& d=run.shift;
    string title=winner<0?"GLEICHSTAND!":"P"+to_string(winner+1)+"   "+wardrobe::nameFor(p[winner].k)+" gewinnt!";
    string sub=winner>=0?wardrobe::lineFor(p[winner].k):"Morgen ist auch noch eine Schicht.";
    string next="Noch eine Runde";
    if(sides(rule)&&winner>=0)title=teamName(side(winner))+" GEWINNT!";
    if(rule==Football||rule==Heist)sub="Team A    "+to_string(d.score[0])+"    :    "+to_string(d.score[1])+"    Team B";
    if(rule==Cup){
        if(d.charge&&winner>=0){title=wardrobe::nameFor(p[winner].k)+" holt den Pokal!";next="Zum Turnierbaum";}
        else if(winner>=0){sub=roundName(d.roundSize)+" geschafft!";next="Zum Turnierbaum";}
        else sub="Leben, Stress und Treffer gleich. Das Duell wird wiederholt.";
    }
    if(rule==Story&&!stories()&&!d.day&&!d.fifth&&!d.sixth){
        title=run.passed?(d.mission==9?"FEIERABEND!":"Einsatz geschafft!"):"Frist verpasst!";
        sub=chapters[d.mission]+"    /    "+to_string(d.signatures)+" Unterschriften";
        if(run.passed&&d.mission==9)sub=ending(d.signatures);
        if(run.passed&&d.mission==10)sub="Ralf gibt auf und spendiert eine Runde neue Mäuse!";
        next=run.passed?(d.mission==9?"Zur Kapitelübersicht":"Nächstes Kapitel"):"Neuer Versuch";
    }
    if(rule==Night){
        title="Welle "+to_string(d.wave)+(run.passed?" geschafft!":" gescheitert!");
        sub=run.passed?"Wählt eine Verstärkung für die nächste Welle.":"Eure Verstärkungen bleiben erhalten.";
        next=run.passed?"Nächste Welle":"Erneut versuchen";
    }
    if(rule==Mole){
        title=winner==d.hidden?"Sabotage geglückt!":"Das Team gewinnt!";
        sub=d.hidden<4?"Der Saboteur war P"+to_string(d.hidden+1)+"   "+wardrobe::nameFor(p[d.hidden].k):"Die Rolle bleibt geheim.";
    }
    if(d.sixth){
        title=run.passed?(d.mission==59?"ENDLICH DIENSTAG!":"Einsatz geschafft!"):"Frist verpasst!";
        sub=tuesdayBook[d.mission].title;
        if(d.mission==59&&run.passed)sub=loopEndings[loopEnding(d.field.signs,d.field.jobs,d.choice)];
        next=run.passed?(d.mission==59?"Zur Kapitelübersicht":"Nächstes Kapitel"):"Neuer Versuch";
    }else if(d.fifth){
        title=run.passed?(d.mission==39?"MONTAG GESCHAFFT!":"Einsatz geschafft!"):"Frist verpasst!";
        sub=mondayBook[d.mission].title;
        if(d.mission==39&&run.passed)sub=mondayEndings[mondayEnding(d.field.signs,d.field.jobs)];
        next=run.passed?(d.mission==39?"Zur Kapitelübersicht":"Nächstes Kapitel"):"Neuer Versuch";
    }else if(rule>=PunchOut){
        if(coop(rule))title=run.passed?"SCHICHT GESCHAFFT!":"SCHICHT GESCHEITERT!";
        if(rule==MassCup)sub="Turniersieg für "+roles[d.field.token%castSize].name+" aus Team P"+to_string(d.leader+1);
        if(rule==SpyCouncil)sub="Der Maulwurf war P"+to_string(d.hidden+1);
    }else if(rule>=MailAll){
        if(rule==MailAll)title=run.passed?"POSTEINGANG LEER!":"POSTFACH VOLL!";
        if(rule==DeveloperWar&&winner>=0)title=winner==d.leader?"RALF GEWINNT!":"DAS BÜRO GEWINNT!";
    }else if(d.day||d.fourth||rule>=Outing)report130(title,sub,next);
    else if(rebellion()||thirdShift())dutyReport(title,sub,next);else modeReport(title,sub,next);
    podium();costPanel();
    stripe(165,252,938,69,ink);label(title,640,286,47,milk,0,-1,873);
    stripe(92,326,1086,43,ink);label(sub,640,347,22,gold,1,0,1040);
    int n=0,j=0;for(auto& f:p)n+=f.mode!=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        float x=640+(j++-(n-1)*.5f)*298;
        auto& a=run.stats[i];stripe(x-141,391,272,128,ink);box(x-127,391,264,5,tags[i]);
        label("P"+to_string(i+1)+"   "+wardrobe::nameFor(p[i].k),x,420,22,tags[i],1,0,251);
        label(to_string(a.kos)+" K. o.   /   "+to_string(a.falls)+" Stürze",x,455,17,milk,1);
        string data=rule==Chair?to_string(a.points)+" s Amtszeit":rule==Roulette?to_string(a.points)+" Punkte":
            rule==Heist||rule==Football||terminals()||escort()?to_string(a.points)+" Aktionen":to_string(a.hits)+" Treffer";
        if(rule==Precision||rule==Canteen||rule==Forklift||rule==Dice)
            data=rule==Precision?to_string(a.points)+" / 10 Ziele":rule==Canteen?timeStamp(a.points):rule==Forklift?to_string(a.points)+" / 3 Runden":to_string(a.points)+" Punkte";
        if(rule==Detective)data=to_string(d.field.marker[i])+" / 2 Hinweise";
        if(rule==Royale)data=p[i].hp?"Im Kreis":"Ausgeschieden";
        if(rule>=PunchOut)data=tuesdayStatus(i);else if(rule>=MailAll)data=officeStatus(i);else if(rule>=Outing)data=status130(i);else if(thirdShift())data=performance(i);
        label(data,x,491,21,gold,1,0,246);
    }
    if(!preview&&!online::client()&&(loadError||writeError))label("Schichtfolge nicht gespeichert",640,533,18,red,1);
    stripe(385,548,500,59,red);
    label(online::client()?"Der Host entscheidet":"ENTER    "+next,640,577,25,milk,1,0,469);
    label("TAB / X     Schichtabrechnung",640,630,18,gold,1);
    label(online::client()?"F5   Online-Raum":"R   Zeitlupe der letzten Sekunden       /       ESC   Schichtplan",640,658,21,milk,1);
    return true;
}
}
