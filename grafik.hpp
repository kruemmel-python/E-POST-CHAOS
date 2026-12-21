#pragma once
#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <unordered_map>
#include <cmath>
#include <random>
#include <fstream>
using std::string;
using std::to_string;
using std::vector;
using std::abs;
using std::sin;
using std::cos;
using std::min;
using std::max;
using std::clamp;
using C = unsigned;
constexpr C ink=0x14162b, milk=0xfffaeb, gold=0xffd322, red=0xff413b, pale=0xc4d8df;
constexpr float tau=6.2831853f;
SDL_Renderer* r;
float t=0;
struct Point {float x,y; Point(float a,float b):x(a),y(b){}};
struct Transform {float x=0,y=0,s=1,d=1;};
Transform tr;
vector<SDL_Vertex> mesh;
void flush(){
    if(!mesh.empty()) SDL_RenderGeometry(r,nullptr,mesh.data(),int(mesh.size()),nullptr,0);
    mesh.clear();
}
SDL_Vertex vert(Point p,C c,int a=255){
    return {{tr.x+tr.d*tr.s*p.x,tr.y+tr.s*p.y},
        {float(c>>16&255)/255,float(c>>8&255)/255,float(c&255)/255,a/255.f},{0,0}};
}
void poly(C c,std::initializer_list<Point> ps,int a=255){
    auto it=ps.begin();
    auto first=vert(*it++,c,a),prev=vert(*it++,c,a);
    while(it!=ps.end()){
        auto next=vert(*it++,c,a);
        mesh.push_back(first); mesh.push_back(prev); mesh.push_back(next); prev=next;
    }
}
void box(float x,float y,float w,float h,C c,int a=255){
    poly(c,{{x,y},{x+w,y},{x+w,y+h},{x,y+h}},a);
}
void stripe(float x,float y,float w,float h,C c,float skew=10){
    poly(c,{{x+skew,y},{x+w+skew,y},{x+w,y+h},{x,y+h}});
}
void oval(float x,float y,float w,float h,C c,int alpha=255){
    int n=clamp(int((w+h)*tr.s*0.52f),10,44);
    auto center=vert({x,y},c,alpha),last=vert({x+w,y},c,alpha);
    float da=tau/n;
    for(int j=1;j<=n;j++){
        auto v=vert({x+w*cos(j*da),y+h*sin(j*da)},c,alpha);
        mesh.push_back(center); mesh.push_back(last); mesh.push_back(v); last=v;
    }
}
void disc(float x,float y,float w,float h,C c,float edge=2){
    oval(x,y,w+edge,h+edge,ink); oval(x,y,w,h,c);
}
void line(float x,float y,float X,float Y,float w,C c){
    float len=std::hypot(X-x,Y-y);
    if(len<0.01f) return;
    float a=(Y-y)*w/2/len,b=(x-X)*w/2/len;
    poly(c,{{x+a,y+b},{X+a,Y+b},{X-a,Y-b},{x-a,y-b}});
}
void star(float x,float y,float size,C c,int n=10,float angle=0){
    for(int i=0;i<n;i++){
        float a=tau*i/n+angle,b=a+tau/n,m=(a+b)*.5f;
        poly(c,{{x,y},{x+size*cos(a)*.5f,y+size*sin(a)*.5f},
            {x+size*cos(m),y+size*sin(m)},{x+size*cos(b)*.5f,y+size*sin(b)*.5f}});
    }
}
// Rasterize local Windows fonts once. Tint the resulting masks in SDL.
struct Glyph { SDL_Texture* tex; int w,h; };
std::unordered_map<string,Glyph> cache;
// One opaque background at a time. Renderer changes also invalidate the glyph cache.
SDL_Texture* skylineTexture=nullptr;
int skylineStage=-1;
void discardSkyline(){
    if(skylineTexture)SDL_DestroyTexture(skylineTexture);
    skylineTexture=nullptr;skylineStage=-1;
}
void clearText(){
    discardSkyline();
    for(auto& entry:cache) SDL_DestroyTexture(entry.second.tex);
    cache.clear();
}
#include "lexikon.hpp"
#include <sstream>
namespace language {
string legacyEnglish(const string& s){
    if(s.empty())return s;
    static const auto dict=[]{
        std::unordered_map<string,string> table;
        std::istringstream input(glossary);string line;
        while(std::getline(input,line)){
            auto at=line.find('\t');
            if(at!=string::npos)table.emplace(line.substr(0,at),line.substr(at+1));
        }
        return table;
    }();
    if(auto it=dict.find(s);it!=dict.end())return it->second;
    string result;
    for(size_t a=0;a<s.size();){
        if(s[a]==' '){result+=' ';++a;continue;}
        size_t end=s.find("  ",a);if(end==string::npos)end=s.size();
        size_t b=end;bool found=false;
        while(b>a){
            auto it=dict.find(s.substr(a,b-a));
            if(it!=dict.end()){result+=it->second;a=b;found=true;break;}
            b=s.rfind(' ',b-1);if(b==string::npos)break;
        }
        if(!found){auto cut=min(s.find(' ',a),end);result+=s.substr(a,cut-a);a=cut;}
    }
    return result;
}
}
#include "sprache180.hpp"
Glyph makeText(const string& s,int size,int face){
    int count=MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,nullptr,0);
    std::wstring ws(count,0);
    MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,ws.data(),count);
    HDC dc=CreateCompatibleDC(nullptr);
    auto font=CreateFontW(-size*2,0,0,0,face?900:400,face==2,0,0,DEFAULT_CHARSET,0,0,
        ANTIALIASED_QUALITY,0,language::fontFor(ws,face));
    auto oldF=SelectObject(dc,font);
    SIZE sz{};
    GetTextExtentPoint32W(dc,ws.c_str(),count-1,&sz);
    int w=sz.cx+size,h=sz.cy+4;
    BITMAPINFO bi{};
    bi.bmiHeader={sizeof(BITMAPINFOHEADER),w,-h,1,32,BI_RGB,0,0,0,0,0};
    void* bits=nullptr;
    auto bmp=CreateDIBSection(dc,&bi,DIB_RGB_COLORS,&bits,nullptr,0);
    auto oldB=SelectObject(dc,bmp);
    SetBkColor(dc,0); SetTextColor(dc,0xffffff);
    if(language::localeIndex()==19)SetTextAlign(dc,TA_RTLREADING);
    TextOutW(dc,size/2,2,ws.c_str(),count-1); GdiFlush();
    auto px=static_cast<unsigned*>(bits);
    for(int i=0;i<w*h;i++) px[i]=0x00ffffff|((px[i]&255)<<24);
    auto tex=SDL_CreateTexture(r,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STATIC,w,h);
    SDL_UpdateTexture(tex,nullptr,bits,w*4);
    SDL_SetTextureBlendMode(tex,SDL_BLENDMODE_BLEND);
    SelectObject(dc,oldB); SelectObject(dc,oldF);
    DeleteObject(bmp); DeleteObject(font); DeleteDC(dc);
    return {tex,w,h};
}
int typeScale=0;
void label(string s,float x,float y,int size,C color=milk,int face=0,float angle=0,float maxWidth=1280,bool translateText=true){
    if(s.empty()) return;
    string original;
    if(language::inspect)original=s;
    if(translateText)s=language::moneyText(language::translate(s),language::localeIndex());
    if(size<25)size+=typeScale;
    flush();
    auto key=to_string(language::localeIndex())+":"+to_string(size)+":"+to_string(face)+s;
    if(!cache.count(key)) cache[key]=makeText(s,size,face);
    auto g=cache.at(key);
    if(language::inspect&&translateText)language::inspect(original,s,x,y,(g.w-size)*.5f,maxWidth,size);
    float w=min(g.w*.5f,maxWidth+size*.5f),h=g.h*.5f;
    SDL_FRect dst{x-w*.5f,y-h*.5f,w,h};
    SDL_SetTextureColorMod(g.tex,color>>16,(color>>8)&255,color&255);
    SDL_RenderTextureRotated(r,g.tex,nullptr,&dst,angle,nullptr,SDL_FLIP_NONE);
}
void poster(string s,float x,float y,int h,C c,float rot=0,float border=4){
    label(s,x+2,y+border*1.6f,h,ink,0,rot);
    for(int i=0;i<8;i++) label(s,x+cos(tau*i/8)*border,y+sin(tau*i/8)*border,h,ink,0,rot);
    label(s,x,y,h,c,0,rot);
}
void envelope(float x,float y,float w,C c=milk){
    float h=.64f*w;
    box(x-w/2-2,y-h/2-2,w+4,h+4,ink);box(x-w/2,y-h/2,w,h,c);
    line(x-w/2,y-h/2,x,y+h*.09f,2,ink);line(x,y+h*.09f,x+w/2,y-h/2,2,ink);
    box(x+w*.23f,y-h*.4f,w*.2f,h*.3f,red);
}
