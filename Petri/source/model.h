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
