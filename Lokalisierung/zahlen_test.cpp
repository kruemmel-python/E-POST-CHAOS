#include "zahlen.hpp"
#include <iostream>
#include <limits>
int main(){
    using language::moneyText;
    using language::numberText;
    using language::euros;
    int passed=0;
    auto check=[&](const std::string& got,const std::string& expected,int locale){
        if(got!=expected){std::cerr<<"locale "<<locale<<" ["<<got<<"] expected ["<<expected<<"]\n";return false;}
        ++passed;return true;
    };
    const char* values[]={
        "123.456,00\u00a0€","€123,456.00","€123,456.00","123\u202f456,00\u00a0€","123.456,00\u00a0€",
        "123.456,00\u00a0€","123\u00a0456,00\u00a0€","€\u00a0123.456,00","€\u00a0123.456,00","123\u00a0456,00\u00a0€",
        "123\u00a0456,00\u00a0€","€123.456,00","123\u00a0456,00\u00a0€","123\u00a0456,00\u00a0€","123\u00a0456,00\u00a0€",
        "123.456,00\u00a0€","€123,456.00","€123,456.00","€123,456.00","١٢٣٬٤٥٦٫٠٠\u00a0€"
    };
    for(int id=0;id<20;++id){
        const std::string want=values[id];
        std::string row="Budget  "+want+" / 30 min";
        if(!check(moneyText("Budget  123456 € / 30 min",id),row,id)||
           !check(moneyText(row,id),row,id)||
           !check(euros(123456,id),want,id)||
           !check(moneyText("€123456",id),want,id)||
           !check(moneyText("123.456,00 €",id),want,id)||
           !check(moneyText("€123,456.00",id),want,id)||
           !check(moneyText("123\u202f456 €",id),want,id)||
           !check(moneyText("Ralf42 • 42 % / 30 min | -123456€ +123456 €",id),"Ralf42 • 42 % / 30 min | -"+want+" +"+want,id)||
           !check(moneyText("P2 • Bob123 € / 100 • 10:34",id),"P2 • Bob123 € / 100 • 10:34",id)||
           !check(moneyText("€ / min",id),"€ / min",id)||
           !check(moneyText("x: "+want+"  300",id),"x: "+want+"  300",id)||
           !check(moneyText("v1.8.0 • 20 / 100 • 9876543",id),"v1.8.0 • 20 / 100 • 9876543",id))return 1;
    }
    if(!check(numberText(std::numeric_limits<std::int64_t>::min(),2),"-9,223,372,036,854,775,808",2)||
       !check(numberText(90000000,3),"90\u202f000\u202f000",3)||
       !check(moneyText("1,2 €",2),"€1.20",2)||
       !check(moneyText("1000 €",-1),"1000 €",-1)||
       !check(moneyText("1000 €",20),"1000 €",20)||
       !check(moneyText("12.34 EUR",2),"12.34 EUR",2))return 1;
    std::cout<<passed<<" checks across 20 locales OK\n";
}
