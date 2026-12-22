#pragma once
#include <fstream>
#include <filesystem>
#include <algorithm>
namespace vermittlung {
namespace fs=std::filesystem;
inline bool gueltig(const string& s){
    if(s.size()>261||s.empty())return false;
    size_t i=s.rfind(':');
    if(i==string::npos||!i||i+1==s.size()||s.size()-i>6)return false;
    unsigned port=0;
    for(char c:s.substr(i+1)){
        if(c<'0'||c>'9')return false;
        port=port*10+unsigned(c-'0');
    }
    if(!port||port>65535)return false;
    auto host=s.substr(0,i);
    if(host[0]=='['&&host.back()==']'){
        in6_addr ip{};
        return host.find('\0')==string::npos&&InetPtonA(AF_INET6,host.substr(1,i-2).c_str(),&ip)==1&&!IN6_IS_ADDR_UNSPECIFIED(&ip)&&!IN6_IS_ADDR_MULTICAST(&ip);
    }
    if(host.size()>253||host.back()=='.')return false;
    if(host.find_first_not_of("0123456789.")==string::npos){
        in_addr ip{};
        return InetPtonA(AF_INET,host.c_str(),&ip)==1&&ip.S_un.S_un_b.s_b1>0&&ip.S_un.S_un_b.s_b1<224;
    }
    unsigned count=0;char prev=0;
    for(char c:host){
        if(c=='.'){if(!count||prev=='-')return false;count=0;}
        else{
            if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||(c=='-'&&count)))return false;
            if(++count>63)return false;
        }
        prev=c;
    }
    return prev!='-';
}
struct Verzeichnis {
    vector<string> hosts;
    fs::path file;
    void add(const string& host){
        if(hosts.size()<16&&gueltig(host)&&std::find(hosts.begin(),hosts.end(),host)==hosts.end())hosts.push_back(host);
    }
    void read(const fs::path& path){
        std::error_code ec;
        if(!fs::is_regular_file(path,ec)||fs::file_size(path,ec)>8192||ec)return;
        std::ifstream in(path);
        string line;
        while(getline(in,line)){
            if(line.starts_with("\xef\xbb\xbf"))line.erase(0,3);
            if(!line.empty()&&line.back()=='\r')line.pop_back();
            add(line);
        }
    }
    bool store(const vector<string>& values){
        if(file.empty())return false;
        auto temp=file;temp+=L".tmp."+std::to_wstring(GetCurrentProcessId());
        std::ofstream out(temp,std::ios::trunc);
        if(!out)return false;
        for(auto& h:values)out<<h<<'\n';
        out.close();
        if(!out||!MoveFileExW(temp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
            std::error_code ec;fs::remove(temp,ec);return false;
        }
        hosts=values;return true;
    }
    bool prefer(const string& host,bool remove=false){
        if(!gueltig(host))return false;
        auto next=hosts;std::erase(next,host);
        if(!remove)next.insert(next.begin(),host);
        if(next.size()>16)next.resize(16);
        return store(next);
    }
};
inline Verzeichnis& directory(){
    static Verzeichnis data=[](){
        Verzeichnis d;
        if(!saveFile.empty()){
            d.file=saveFile.parent_path()/"Vermittler210.txt";
            d.read(d.file);
        }
        if(auto base=SDL_GetBasePath())d.read(fs::path(reinterpret_cast<const char8_t*>(base))/"KRVN-Broker.txt");
        return d;
    }();
    return data;
}
inline const vector<string>& adressen(){return directory().hosts;}
inline string aktuell(){return adressen().empty()?string():adressen().front();}
inline bool waehle(int delta){
    auto& h=directory().hosts;
    if(h.size()<2)return false;
    int n=int(h.size());
    std::rotate(h.begin(),h.begin()+(delta%n+n)%n,h.end());
    return true;
}
inline bool merken(const string& host){return directory().prefer(host);}
inline bool sperren(const string& host){return directory().prefer(host,true);}
}
