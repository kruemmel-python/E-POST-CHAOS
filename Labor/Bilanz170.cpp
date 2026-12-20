#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
#include <cassert>
int main(){
    using namespace hub::campus;
    const auto dir=std::filesystem::current_path();
    if(std::filesystem::exists(dir/"Konzern160.bin")||std::filesystem::exists(dir/"Bilanz170.csv"))return 3;
    saveFile=dir/"Stempelpass.txt";
    board::Snapshot legacy{};
    legacy.money.strategy=4;legacy.money.days=365;legacy.money.year[0]=555;
    auto length=offsetof(board::Snapshot,future);
    unsigned tag=0x16000001u,sum=board::checksum(legacy,length);
    auto path=board::location();
    std::ofstream out(path,std::ios::binary);
    out.write(reinterpret_cast<char*>(&tag),4).write(reinterpret_cast<char*>(&sum),4)
       .write(reinterpret_cast<char*>(&legacy),length);out.close();
    board::load();
    assert(!board::protectedFile&&economy::state.strategy==4&&funds::state.grant==1);
    board::action(23,5,1);
    std::ifstream in(dir/"Bilanz170.csv");
    std::string line,last;
    int rows=0;while(std::getline(in,line)){last=line;rows++;}
    assert(rows==366&&last=="365;555");
    funds::state.owned=127;
    assert(board::persist());
    assert(std::filesystem::file_size(dir/"Konzern160.bin.bak")==length+8);
    funds::state={};board::load();
    assert(!board::protectedFile&&funds::state.owned==127);
    std::ofstream(path,std::ios::app)<<"!";
    board::load();assert(board::protectedFile&&!board::persist());
    std::cout<<"1.6 migration, 365 CSV values, backup, reload, corruption OK\n";
}
