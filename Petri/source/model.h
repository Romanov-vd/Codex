#pragma once
extern "C" {
int source(int p);
void petri_reset(int mode);
void mark(int p,int value);
int next_transition();
int petri_step();
int petri_run();
int tokens(int p);
int maximum(int p);
int fired(int t);
int event_at(int k);
int input_weight(int t,int p);
int output_weight(int t,int p);
}

// Баллы по столбцам таблицы, достигнутые позиции b43–b46 и итог.
struct Diagnosis {
    int scores[4]{};
    bool reached[4]{};
    int candidates=0;
    int best=-1;
    int winner=0; // 43..46, 0 при отсутствии единственного решения
    bool tie=false;
    bool awaitingMRI=false;
};
Diagnosis diagnose(const bool selected[59]);
