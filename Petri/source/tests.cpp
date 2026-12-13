// Запуск отдельно от GUI: g++ -std=c++17 tests.cpp model.cpp -o check
#include "model.h"
#include <cassert>
#include <initializer_list>
void check(std::initializer_list<int> src,int n,int diagnosis,std::initializer_list<int> outputs){
    petri_reset(0);
    for(int p:src)mark(p,1);
    assert(petri_run()==n);
    assert(next_transition()==0);
    for(int p=43;p<=46;++p)assert(maximum(p)==int(p==diagnosis));
    for(int p=50;p<=58;++p){
        int value=0;
        for(int q:outputs)if(q==p)++value;
        assert(tokens(p)==value);
    }
}
int main(){
    check({},0,0,{});
    check({1,2,3,4,5,6,18,26,27,29,48},20,43,{50,53,54,55});
    assert(fired(22)==2 && maximum(36)==5 && event_at(19)==47);
    check({16,17,26,27,28,30,31,32,35,42,49},15,44,{51,53,54,55});
    check({1,3,4,5,16,18,26,28,32,34,48},17,45,{50,53,54,55});
    check({8,10,16,17,26,27,28,30,31,32,35,41},16,46,{55,56,57,58});
    check({16,17,26,27,28,30,31,32,35},11,0,{});
    assert(tokens(40)==1);
    return 0;
}
