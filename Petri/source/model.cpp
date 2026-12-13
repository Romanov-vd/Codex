// Сеть из петри.vsdx. Нулевая ячейка не используется.
// Одинаковое вычислительное ядро для Windows и WebAssembly.
#include "model.h"
namespace {
struct Input { int place, weight; };
struct Rule { Input in[2]; int out[4]; };
constexpr Rule rules[48] = {
    {},
#include "rules.inc"
};
int m[59], hits[48], peak[59], events[256], count, priority;
bool enabled(int t) {
    for (auto a : rules[t].in)
        if (a.place && m[a.place] < a.weight) return false;
    return true;
}
void fire(int t) {
    for (auto a : rules[t].in)
        if (a.place) m[a.place] -= a.weight;
    for (int p : rules[t].out) {
        if (!p) continue;
        ++m[p];
        if (m[p] > peak[p]) peak[p] = m[p];
    }
    ++hits[t];
    events[count++] = t;
}
int order(int i) {
    if ((priority & 1) && (i==37 || i==38)) return 75-i;
    if ((priority & 2) && (i==46 || i==47)) return 93-i;
    return i;
}
}
extern "C" {
int source(int p) {
    return (p>=1 && p<=11) || (p>=16 && p<=21) || (p>=26 && p<=35)
        || p==41 || p==42 || p==48 || p==49;
}
void petri_reset(int mode) {
    priority=mode & 3; count=0;
    for(int p=0;p<=58;++p) m[p]=peak[p]=0;
    for(int t=0;t<=47;++t) hits[t]=0;
}
void mark(int p,int value) {
    if (source(p) && count==0) m[p]=peak[p]=value?1:0;
}
int next_transition() {
    for(int i=1;i<=47;++i) {
        int t=order(i);
        if(enabled(t)) return t;
    }
    return 0;
}
int petri_step() {
    int t=next_transition();
    if(t) fire(t);
    return t;
}
int petri_run() {
    while(petri_step()) {}
    return count;
}
int tokens(int p) { return p>=1 && p<=58 ? m[p] : 0; }
int maximum(int p) { return p>=1 && p<=58 ? peak[p] : 0; }
int fired(int t) { return t>=1 && t<=47 ? hits[t] : 0; }
int event_at(int k) { return k>=0 && k<count ? events[k] : 0; }
int input_weight(int t,int p) {
    if (t>0 && t<=47 && p>0)
        for(auto a:rules[t].in) if(a.place==p) return a.weight;
    return 0;
}
int output_weight(int t,int p) {
    if (t>0 && t<=47 && p>0)
        for(int q:rules[t].out) if(q==p) return 1;
    return 0;
}
}
