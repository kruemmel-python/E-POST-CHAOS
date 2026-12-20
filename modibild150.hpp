#pragma once
void timeDial(float x,float y,float radius,C tint){
    disc(x,y,radius,radius,ink);disc(x,y,radius,radius,tint,3);
    float phase=viewOptions.calm()?0:t;
    for(int h=0;h<12;h++){
        float angle=h*.5235988f;
        disc(x+.81f*radius*sin(angle),y+.81f*radius*cos(angle),2,2,tint);
    }
    line(x,y,x+radius*.67f*sin(phase*3),y-radius*.67f*cos(phase*3),3,milk);
    line(x,y,x+radius*.48f*sin(phase),y-radius*.48f*cos(phase),4,tint);
}
void chronoBoss(int type,float x,float y,bool hurt){
    C tint=hurt?milk:type==56?gold:0x68ffe1;
    float phase=viewOptions.calm()?0:t;
    if(type==50||type==56){
        timeDial(x,y,82,tint);
        actor(devId,x,y+58,1.27f,x<640?1:-1,0,run.chief.cycle>=70,0,hurt);
        for(int dir:{-1,1}){
            float dx=x+81*dir,dy=y+46*sin(phase*4+dir);
            line(x+dir*27,y+24,dx,dy,4,tint);disc(dx,dy,13,19,ink);line(dx,dy-14,dx,dy-4,2,gold);
        }
    }else{
        constexpr int shapes[]={41,35,38,36,39,44,42,43,40,41,37,44};
        mondayBoss(shapes[clamp(type-45,0,11)],x,y,hurt);
        timeDial(x+47,y+35,23,tint);
        if(type==45||type==54){stripe(x-30,y-77,60,31,tint);label(type==45?"MO":"DI",x,y-61,18,ink);}
    }
    for(int j=0;j<3;j++){
        float angle=phase*1.6f+j*2.0944f;
        star(x+104*cos(angle),y+90*sin(angle),9,tint,4,angle);
    }
}
string tuesdayStatus(int i){
    auto& d=run.shift;auto& s=d.room;
    string points=to_string(run.stats[i].points);
    if(rule==DeskGames){
        int id=sportId();
        bool throwing=id==3||id==4||id==6;
        string result=to_string(s.cash[i])+(throwing?" m":" P");
        if(throwing)result=to_string(s.tail[i])+" %  •  "+result;
        return s.outcome?points+" MP  /  "+result:result;
    }
    if(rule==MassCup)return to_string(s.cash[i])+" übrig  •  "+points+" Siege";
    if(rule==MondayLoop)return points+"  •  zuvor "+to_string(s.cash[i]);
    if(rule==MissingMail)return "Nr. "+to_string(mailNumber(i))+"  •  "+points;
    if(rule==LivingArena||rule==RalfLab||rule==LunchFight)return to_string(run.stats[i].hits)+" Treffer";
    if(rule==Evacuate)return s.tools[i]?"Zum Ausgang!":points+" gerettet";
    if(rule==Promotion)return points+" Sekunden";
    if(rule==SocketWar)return points+" s am Netz";
    if(rule==SalaryTalk)return to_string(s.tools[i])+" / 2  •  "+to_string(run.stats[i].points*100)+" €";
    return points+"  /  "+to_string(tuesdayGoal());
}
void fleetOverlay(int kind){
    for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];float x=f.x,y=f.y;int dir=f.face;
        if(kind==1){
            box(x-36,y-58,13,39,tags[i]);box(x-37,y-22,72,8,ink);
            line(x,y-19,x,y-6,9,milk);box(x-31,y-7,62,4,ink);
        }else{
            box(x-64,y-32,128,24,ink);box(x-61,y-30,122,16,tags[i]);
            box(x-38,y-53,76,23,ink);box(x-31,y-50,62,19,0x497e95);
            box(x+dir*56-4,y-28,8,7,gold);
            if(kind==2){
                box(x+dir*52-3,y-78,7,67,gold);
                line(x+dir*55,y-10,x+dir*92,y-10,6,milk);
                if(run.shift.room.tools[i]%2)parcel(x+dir*75,y-30,35);
            }
        }
        for(int side:{-1,1}){
            float xx=x+side*(kind==1?29:41);
            disc(xx,y-7,kind==1?7:13,kind==1?7:13,ink);
            disc(xx,y-7,kind==1?3:6,kind==1?3:6,milk);
        }
    }
}
void tuesdayScene(){
    auto& d=run.shift;auto& w=d.field;auto& s=d.room;
    auto desk=[](float x,const string& name,C c){
        stripe(x-48,483,96,44,ink);box(x-42,530,84,6,c);label(name,x,505,17,c,1,0,85);
    };
    if(rule==TrafficRush)fleetOverlay(11);
    if(rule==DeskGames&&(sportId()==1||sportId()==2||sportId()==11))fleetOverlay(sportId());
    if(rule==CoffeeFloor){
        float y=coffeeHeight();
        box(0,y,1280,720-y,0x793312,171);
        for(int j=0;j<40;j++)oval(j*33,y,21,5+3*sin(j+frame*.1f),0xf3be79);
    }else if(rule==BossWatch){
        stripe(438,198,404,58,ink);label(inspection()?"BLOCK HALTEN!":"ARBEITEN",640,227,29,inspection()?red:gold);
    }else if(rule==Promotion){
        disc(d.x,d.y,31,31,ink);envelope(d.x,d.y,46);
    }else if(rule==Evacuate){
        desk(293,"ABHOLEN",gold);desk(982,"AUSGANG",0x59efcb);
        for(int i=0;i<4;i++)if(s.tools[i]&&active(i))actor((p[i].k+2)%castSize,p[i].x-36*p[i].face,p[i].y,.71f,p[i].face,0,false,0);
    }else if(rule==StackShift){
        for(int i=0;i<4;i++)if(p[i].mode){
            float x=camera(i);
            for(int j=0;j<run.stats[i].points;j++){
                float xx=x+s.sector[i]*.05f*j,y=502-j*18;
                box(xx-35,y,70,17,0xc17b35);box(xx-6,y,12,17,gold);
            }
            float y=473-run.stats[i].points*18;
            box(x+s.sector[i]-39,y+19,78,3,gold);box(x+stackCursor(i)-35,y,70,17,tags[i]);
        }
    }else if(rule==DeskGames){
        int id=sportId();
        if(hasBall(id)){
            for(float x:{228.f,1052.f}){
                if(id==9){box(x-38,329,76,7,gold);for(int j=0;j<5;j++)line(x-36+18*j,337,x-26+13*j,384,2,milk);}
                else box(x-6,401,12,129,gold);
            }
            disc(d.x,d.y,23,id==10?11:23,ink);disc(d.x,d.y,19,id==10?7:19,id==9?0xff8222:milk);disc(d.x,d.y,9,id==10?4:9,ink);
        }else if(id==7||id==5){
            stripe(479,231,322,25,ink);box(623,235,34,17,gold);
            disc(640+(id==7?aimError()*1.4f:beat()*3.5f),243,8,8,red);
        }else if(id==3||id==4||id==6){
            for(int i=0;i<4;i++){
                auto& u=w.npc[i];if(!u.hp)continue;
                if(id==4)envelope(u.x,u.y,33);
                else{box(u.x-17,u.y-17,34,id==3?31:53,0xaf622c);box(u.x-2,u.y-15,4,29,gold);}
            }
        }else{
            desk(315,id==2?"PALETTE":"A",gold);desk(965,id==2?"ABGABE":"B",gold);
            if(id==8)desk(640,"DRUCKER",red);
        }
    }else if(rule!=LivingArena&&rule!=RalfLab&&rule!=LunchFight){
        if(rule==TrafficRush)desk(spotlight(),"STOPP",red);
        if(rule==PunchOut)desk(215,"TOR",gold);
        for(int j=0;j<3;j++){
            float x=mondayDesk(j);
            desk(x,rule==SalaryTalk&&j==1?"CHEF":to_string(j+1),milk);
        }
        for(int i=0;i<4;i++)if(p[i].mode){
            float x=postTarget(i)+18*i-27;
            disc(x,461,10,10,tags[i]);label(to_string(i+1),x,461,14,ink);
            if(rule==MissingMail)label(to_string(mailNumber(i)),postTarget(i),357+i*22,17,tags[i]);
            if(rule==MondayLoop&&w.npc[i].hp){
                auto& u=w.npc[i];oval(u.x,u.y-42,23,41,tags[i],90);timeDial(u.x,u.y-60,18,tags[i]);
            }
        }
    }
}
void tuesdayHud(string& center,string& hint){
    auto& d=run.shift;auto& s=d.room;
    hint="Folgt eurer Farbmarke und bestätigt mit Angriff.";
    if(rule==DeskGames){
        center=sportNames[sportId()]+(s.outcome?"   •   "+to_string(min(10,sportCycle()+1))+" / 10":"");hint=sportGoal[sportId()];
    }else if(rule==MassCup){
        center=to_string(d.field.value)+" Rollen im Turnier   •   Runde "+to_string(min(7,frame/480+1))+" / 7";
        hint="Trainiert euer Team mit Angriff am markierten Pult vor den K.-o.-Duellen.";
    }else if(rule==MondayLoop){
        center=frame<=3600?"1. Montag   •   Setzt eure Bestmarke":"2. Montag   •   Schlagt euren Schatten";
        hint="Bleibt an der eigenen Farbmarke. Die größte Verbesserung gewinnt.";
    }else if(rule==SocketWar){
        center="Strom   "+to_string(d.score[0])+" / "+to_string(d.score[1]);
        hint="Haltet die markierte Steckdose 15 Sekunden ohne Gegner.";
    }else if(rule==SpyCouncil)center="Archiv   "+to_string(d.score[0])+" / 8   •   Vernichtet   "+to_string(d.score[1])+" / 4";
    else if(coop(rule)){
        center=to_string(run.count)+" / "+to_string(tuesdayGoal())+(rule==Evacuate?" gerettet":" erledigt   •   Reserve "+to_string(d.field.value));
        if(rule==Evacuate)hint="Links mit Angriff abholen. Rechts mit Angriff in Sicherheit bringen.";
    }else if(rule==CoffeeFloor)hint="Jede halbe Sekunde im Trockenen bringt einen Punkt.";
    else if(rule==BossWatch)hint="Pausiert die Arbeit und haltet Block bei roter Warnung!";
    else if(rule==StackShift)hint="Drückt Angriff, wenn die Kiste mittig über der goldenen Linie steht.";
    else if(rule==LunchFight)hint="Angriff wirft Essen. Nahkampftreffer zählen ebenfalls.";
    else if(rule==TrafficRush)hint="Fahrt zur eigenen Markierung. Überspringt den Gegenverkehr.";
    else if(rule==Promotion)hint="Die goldene Mappe einsammeln. Bei Treffern fällt sie herunter.";
    else if(rule==LivingArena)hint="Nutzt die Stärken eurer Figur und überlebt die Konkurrenz.";
    else if(rule==RalfLab){
        const string names[]={"Mondschwerkraft","Schwerlast","Magnetfeld","Energieschub","Paketregen"};
        hint=names[s.index%5]+"   •   Wechsel in "+to_string(15-max(0,frame)%900/60)+" s";
    }
    if(hideGameHUD||rule==LivingArena||rule==RalfLab)return;
    int n=0,j=0;for(auto& f:p)n+=f.mode!=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        float x=640+(j++-(n-1)*.5f)*315-56;
        stripe(x-96,581,193,31,ink);label(tuesdayStatus(i),x,596,16,tags[i],1,0,182);
    }
}
