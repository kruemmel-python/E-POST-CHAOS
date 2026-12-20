#pragma once
template<class Check>void kursprobe(Check check){
    auto save=course::history;
    for(int i=0;i<24;i++)for(bool good:{false,true}){
        if(i<11&&good)continue; // the existing basic course integration test exercises these
        course::history={};
        course::enter(1,true,i);
        int step=course::step;
        Keys prev{},keys[4]{};
        for(int j=0;j<8000;++j){
            int f=frame+1;
            Keys k{};
            if(f>0&&good)switch(step){
                case 14:case 15:k.guard=f==51;k.hit=step==15&&f==53;break;
                case 16:k.guard=f==51;k.move=k.guard;break;
                case 17:k.guard=f==1;k.move=1;k.hit=f==8;break;
                case 18:k.hit=f==1;k.move=course::phase==0;k.jump=course::phase==1&&k.hit;k.guard=course::phase==2&&k.hit;break;
                case 19:k.hit=f==1||f==15;k.move=1;break;
                case 20:k.hit=k.jump=f==51;break;
                case 21:k.heavy=k.guard=f>=57;break;
                case 22:k.hit=k.guard=k.heavy=f==53;break;
                case 23:k.special=k.guard=k.heavy=f==2;break;
                case 24:k.special=f==2;break;
                case 7:k=bot(0);break;
                case 25:if(f>33)k=bot(0);break;
            }
            if(!good&&step==7)k.move=-1;
            if(!good&&step==14)k.guard=f>20;
            if(!good&&step==15){k.guard=f>=51;k.hit=f==53;}
            keys[0]=griffe::read(0,k,prev);prev=k;tick(keys);
            if(course::delay&&!course::phaseDone)break;
        }
        check(course::delay&&course::passed==good&&course::history.result[i]==(good?2:0),"Kurs "+to_string(i+1)+(good?" Erfolg":" Fehlversuch"));
        course::stop();
    }
    course::history=save;
}
