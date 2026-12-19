#pragma once
// Separate the nearest overlapping pair along the shortest free axis.
// Fixed tie order keeps coincident labels attached to the same player.
std::array<Point,4> markers(){
    std::array<Point,4> a{Point(0,0),Point(0,0),Point(0,0),Point(0,0)};
    float top=evTime>205||rule==Chief?99.f:65.f;
    for(int i=0;i<4;i++)if(active(i)){
        float x=clamp(p[i].x,30.f,1250.f),y=clamp(p[i].y-126,top,568.f);
        float cost=1e8f;
        auto tryAt=[&](float u,float v){
            if(u<30||u>1250||v<top||v>568)return;
            float d=abs(v-y)+1.08f*abs(u-x)+(v>y?4:0);
            if(d>=cost)return;
            for(int j=0;j<i;j++)if(active(j)&&abs(u-a[j].x)<48&&abs(v-a[j].y)<36)return;
            a[i]={u,v};cost=d;
        };
        tryAt(x,y);
        if(cost==0)continue;
        for(int j=0;j<i;j++)if(active(j)){
            for(int dir:{-1,1}){
                tryAt(x,a[j].y+dir*36.1f);tryAt(a[j].x+dir*48.1f,y);
            }
        }
    }
    return a;
}
