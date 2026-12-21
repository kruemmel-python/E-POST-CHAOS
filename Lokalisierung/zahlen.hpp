#pragma once
#include <string>
#include <string_view>
#include <cstdint>

// Formatting is presentation only. The stored simulation balance stays in euros.
namespace language {
namespace amounts {
using std::string;
using std::string_view;
struct Style {string_view group, decimal, before, after;};
// Same order as localeCodes in sprache180.hpp. Nonbreaking spaces bind the unit.
inline constexpr Style styles[]={
    {".",",","","\u00a0€"},           // de-DE
    {",",".","€",""},                 // en-GB
    {",",".","€",""},                 // en-US
    {"\u202f",",","","\u00a0€"},      // fr-FR
    {".",",","","\u00a0€"},           // es-ES
    {".",",","","\u00a0€"},           // it-IT
    {"\u00a0",",","","\u00a0€"},      // pt-PT
    {".",",","€\u00a0",""},           // pt-BR
    {".",",","€\u00a0",""},           // nl-NL
    {"\u00a0",",","","\u00a0€"},      // pl-PL
    {"\u00a0",",","","\u00a0€"},      // cs-CZ
    {".",",","€",""},                 // tr-TR
    {"\u00a0",",","","\u00a0€"},      // uk-UA
    {"\u00a0",",","","\u00a0€"},      // ru-RU
    {"\u00a0",",","","\u00a0€"},      // sv-SE
    {".",",","","\u00a0€"},           // da-DK
    {",",".","€",""},                 // ja-JP
    {",",".","€",""},                 // zh-CN
    {",",".","€",""},                 // ko-KR
    {"٬","٫","","\u00a0€"}            // ar-SA
};
inline bool valid(int id){return id>=0&&id<20;}
inline bool digit(char c){return c>='0'&&c<='9';}
inline void appendDigit(string& out,char c,int id){
    if(id==19){out+='\xd9';out+=char(0xa0+c-'0');}
    else out+=c;
}
inline string display(string_view digits,string_view cents,int id,bool euro){
    const auto& style=styles[valid(id)?id:0];
    string out;
    if(euro)out+=style.before;
    for(size_t i=0;i<digits.size();++i){
        if(i&&(digits.size()-i)%3==0)out+=style.group;
        appendDigit(out,digits[i],id);
    }
    if(euro){
        out+=style.decimal;
        for(size_t i=0;i<2;++i)appendDigit(out,i<cents.size()?cents[i]:'0',id);
        out+=style.after;
    }
    return out;
}
inline string integer(std::int64_t n,int id,bool euro){
    auto s=std::to_string(n);
    return (n<0?"-":"")+display(string_view(s).substr(n<0),{},id,euro);
}
inline size_t gap(string_view s,size_t i){
    if(i==s.size())return 0;
    if(s[i]==' ')return 1;
    if(s.substr(i).starts_with("\u00a0"))return 2;
    if(s.substr(i).starts_with("\u202f"))return 3;
    return 0;
}
inline size_t skipGap(string_view s,size_t i){
    while(auto width=gap(s,i))i+=width;
    return i;
}
inline bool identifier(char c){
    return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='_'||digit(c);
}
// Accept ungrouped integers and German, English and space-grouped amounts.
// The scanner requires an adjacent euro sign; it never formats bare numbers.
inline bool read(string_view s,size_t start,size_t& end,string& output,int id){
    constexpr string_view sign="€";
    bool prefix=s.substr(start).starts_with(sign);
    if(start&&identifier(s[start-1]))return false;
    if(prefix&&start){
        size_t prev=start;
        while(prev>0){
            if(prev>=3&&gap(s,prev-3)==3)prev-=3;
            else if(prev>=2&&gap(s,prev-2)==2)prev-=2;
            else if(s[prev-1]==' ')--prev;
            else break;
        }
        // Arabic-Indic suffixes have no ASCII digits to consume on a second pass.
        if(prev>=2&&s[prev-2]=='\xd9'&&static_cast<unsigned char>(s[prev-1])>=0xa0&&
           static_cast<unsigned char>(s[prev-1])<=0xa9)return false;
    }
    size_t i=prefix?skipGap(s,start+sign.size()):start;
    if(i==s.size()||!digit(s[i]))return false;
    size_t first=i;
    while(i<s.size()&&digit(s[i]))++i;
    string digits(s.substr(first,i-first));
    string_view sep,cents;
    while(i<s.size()){
        size_t width=gap(s,i);
        bool punctuation=s[i]==','||s[i]=='.';
        if(!width&&!punctuation)break;
        size_t j=i+(width?width:1),k=j;
        while(k<s.size()&&digit(s[k]))++k;
        string_view sym=s.substr(i,j-i);
        if(k-j==3&&(sep.empty()?digits.size()<=3:sym==sep)){
            sep=sym;digits+=s.substr(j,3);i=k;continue;
        }
        if(punctuation&&k>j&&k-j<3&&sep!=sym){
            cents=s.substr(j,k-j);i=k;
        }
        break;
    }
    if(prefix){
        if(i<s.size()&&identifier(s[i]))return false;
        end=i;
    }else{
        i=skipGap(s,i);
        if(!s.substr(i).starts_with(sign))return false;
        end=i+sign.size();
    }
    output=display(digits,cents,id,true);
    return true;
}
} // namespace amounts

inline std::string numberText(std::int64_t n,int id){return amounts::integer(n,id,false);}
inline std::string euros(std::int64_t n,int id){return amounts::integer(n,id,true);}
inline std::string moneyText(const std::string& s,int localeIndex){
    if(!amounts::valid(localeIndex)||s.find("€")==std::string::npos)return s;
    std::string out,replacement;
    size_t cursor=0;
    for(size_t i=0;i<s.size();){
        auto c=s[i];
        if(!amounts::digit(c)&&c!="€"[0]){++i;continue;}
        size_t end=0;
        if(amounts::read(s,i,end,replacement,localeIndex)){
            out.append(s,cursor,i-cursor);
            out+=replacement;
            cursor=i=end;
        }else ++i;
    }
    if(!cursor)return s;
    out.append(s,cursor);
    return out;
}
} // namespace language
