#pragma once
struct Act {const char *name,*en,*story,*english,*power,*skill;int id;};
const Act acts[]={
 {"Der Oberoptimierer","The Optimiser","100 Chefs. Kein einziger sortiert. Holt den Schichtplan zurück!","100 bosses. Nobody sorts. Recover the shift plan!","Extra Leben","Extra life",3},
 {"Die Excel-Inquisition","Spreadsheet Inquisition","Eine Formel hat das Gehalt aller auf null gerundet.","A formula rounded everyone's pay to zero.","Energieschub alle 5 s","Energy every 5 s",12},
 {"Der automatische Antwortassistent","Auto Reply","Jeder Widerspruch erzeugt zwei neue Tickets.","Every complaint creates two more tickets.","Antwortschild alle 7 s","Reply shield every 7 s",32},
 {"Der dreiköpfige Betriebsrat","Three-headed Council","Drei Köpfe, vier Meinungen. Findet die Beschlussvorlage.","Three heads, four opinions. Find the motion.","Drei Leben","Three lives",7},
 {"Die wandelnde Präsentation","Walking Slideshow","Folie 396 erklärt, warum dieses Meeting kurz ist.","Slide 396 explains why this meeting is short.","Bildsprung alle 6 s","Slide jump every 6 s",17},
 {"Finanzamt des Grauens","The Tax Office","Die Kasse ist leer. Die Steuer ist schon da.","No money left. The tax bill arrived anyway.","Energieabgabe alle 5 s","Energy tax every 5 s",21},
 {"Der ewige Ladebalken","Endless Progress Bar","99 Prozent. Seit Dienstag. Gebt dem Update den letzten Schubs.","99 percent since Tuesday. Give it a push.","Bei 99 % volles Finale","Full energy at 99%",4},
 {"Der Personalabbauroboter","Downsizing Bot","Der Roboter hat sich selbst gekündigt. Er arbeitet trotzdem.","The robot fired itself. It still works.","Reparatur alle 6 s","Repair every 6 s",38},
 {"Die Datenschutzkrake","Privacy Kraken","Die Lohnliste hängt am Fenster. Von außen.","The payroll is on the window. Outside.","Tintenstoß alle 4 s","Ink push every 4 s",79},
 {"Der unkündbare Praktikant","Permanent Intern","Nach 83 Probezeiten beantragt er erstmals Urlaub.","After 83 trials he wants a holiday.","Dritter Sprung","Third jump",2},
 {"Geschäftsführer der Geschäftsführer","Boss of All Bosses","Die einzige offene Stelle ist jetzt die für echte Arbeit.","The only vacancy left is for actual work.","Start mit Finale","Starts fully charged",11},
 {"Algorithmus für maximale Effizienz","Peak Efficiency Algorithm","Eine einzige Zelle soll 100 Kollegen ersetzen. Löscht die Formel!","One cell will replace 100 colleagues. Delete the formula!","Kopiert deine Energie","Copies your energy",99}
};
int enemyId(int n){return acts[n/5].id;}
int venueId(int n){return (n*37+5)%arenaCount;}
int missionRule(int n){
    constexpr int rules[]={Clocked,DeskGames,Collect,Classic,Classic};
    return rules[n%5];
}
string objective(int n){
    switch(n%5){
        case 0:return tx("Frist retten • Punkte in 30 Sekunden","Beat the deadline • points in 30 seconds");
        case 1:return modi::sportNames[n/5];
        case 2:return tx("Beweise sammeln • Briefe sichern","Collect evidence • secure the mail");
        case 3:return tx("Die Wache • Duell um den Schlüssel","The guard • duel for the key");
        default:return tx("Bosskampf • ","Boss fight • ")+tx(acts[n/5].power,acts[n/5].skill);
    }
}
bool charged=false;
void prepare(int n){
    charged=false;
    opt.difficulty=clamp(2+n/8,2,9);
    if(n%5!=4)return;
    auto& boss=p[1];
    boss.hp=2; p[0].hp=2;
    if(n/5==0||n/5==3)boss.hp=3;
    if(n/5==10)boss.super=100;
    if(choice)p[0].super=30;else p[0].inv+=40;
}
void bossTick(int n){
    if(n%5!=4||frame<1||!active(1)||!active(0))return;
    auto& b=p[1];auto& a=p[0];
    switch(n/5){
        case 1:if(frame%300==0)b.super=min(100,b.super+20);break;
        case 2:if(frame%420==0)b.inv=max(b.inv,40);break;
        case 4:if(frame%360==0&&b.ground>=0&&!b.held)b.vy=-570,b.ground=-1;break;
        case 5:if(frame%300==0){int amount=min(10,a.super);a.super-=amount;b.super=min(100,b.super+amount);}break;
        case 6:if(b.stress>=99&&!charged){b.super=100;charged=true;}break;
        case 7:if(frame%360==0)b.stress=max(0,b.stress-12);break;
        case 8:if(frame%240==0&&!a.inv&&!a.guarding&&abs(a.x-b.x)<280)a.vx+=(a.x>b.x?220:-220);break;
        case 9:if(b.ground>=0)b.jumps=3;break;
        case 11:if(frame%180==0)b.super=max(a.super,b.super);break;
    }
}
