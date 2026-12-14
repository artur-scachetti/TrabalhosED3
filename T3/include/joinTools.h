#ifndef JOIN_TOOLS_H
#define JOIN_TOOLS_H

#include "generalTools.h"
#include "t1Tools.h"
#include "t2Tools.h"

static int t1_read_next_valid(t1DataReg *reg, FILE *fEntrada);

static void print_t1_join_fields(const t1DataReg *reg);

static int t2_read_next_valid(t2DataReg *reg, FILE *fEntrada);

static void print_t2_join_fields(const t2DataReg *reg);

int cosequentialJoin(FILE *fPoPs, FILE *fPopsConecta);

#endif