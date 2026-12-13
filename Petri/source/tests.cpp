// Запуск отдельно от GUI: g++ -std=c++17 tests.cpp model.cpp -o check
#include "model.h"
#include "examples.h"
#include <cassert>
#include <initializer_list>
void check(int id,int n,int diagnosis,std::initializer_list<int> scores,std::initializer_list<int> outputs){
    bool selected[59]{};
    for(int p:examples[id]) if(p)selected[p]=true;
    auto d=diagnose(selected);
    assert(d.winner==diagnosis && !d.tie);
    int j=0;
    for(int s:scores){assert(d.scores[j]==s);++j;}
    assert(!next_transition() && event_at(n)==0 && (!n||event_at(n-1)));
    for(int p=43;p<=46;++p)assert(maximum(p)==int(p==diagnosis));
    for(int p=50;p<=58;++p){
        int value=0;
        for(int q:outputs)if(q==p)++value;
        assert(tokens(p)==value);
    }
}
Diagnosis trial(std::initializer_list<int> inputs){
    bool selected[59]{};
    for(int p:inputs)selected[p]=true;
    return diagnose(selected);
}
int main(){
    check(0,0,0,{0,0,0,0},{});
    check(1,20,43,{10,9,7,2},{50,53,54,55});
    assert(fired(22)==2 && maximum(36)==5 && event_at(19)==47);
    check(2,15,44,{4,8,5,5},{51,53,54,55});
    check(3,17,45,{6,8,10,2},{50,53,54,55});
    check(4,15,46,{4,7,5,8},{55,56,57,58});
    auto pending=trial({16,17,26,27,28,30,31,32,35});
    assert(!pending.winner && pending.awaitingMRI);
    auto tie=trial({1,2,3,4,5,8,16,18,26,27,29,31,33,34});
    assert(tie.tie && !tie.winner && tie.candidates==2 && tie.best==10);
    auto multi=trial({1,2,3,4,5,8,16,18,26,27,29,31,33,34,6});
    assert(!multi.tie && multi.winner==43 && multi.candidates==2 && multi.best==11);
    assert(!trial({3}).winner);
    return 0;
}
