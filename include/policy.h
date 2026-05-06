#ifndef POLICY_H
#define POLICY_H

#include "scheduler.h"

void policy_fifo(Simulateur* sim);
void policy_sjf(Simulateur* sim);
void policy_rr(Simulateur* sim);
void policy_priority(Simulateur* sim);

#endif