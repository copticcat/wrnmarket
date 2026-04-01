#ifndef MAIN_H
#define MAIN_H
#include "../wrnfrac/include/frac.h"
#define POLYMARKETFIGURE 0
#define TOPHOLDERSPERFORMANCE 1

#define DEFOPENMKTSTHRESH 10
#define DEFPROBALGO POLYMARKETFIGURE
#define DEFPROBTHRESH 70

extern int running;
extern int simloaded;

extern frac_t walletvol;

extern frac_t simvol;
extern frac_t liquidvol;
extern frac_t activevol;
extern frac_t liquidity;
extern int openmktsthresh;
extern int probalgo;
extern int probthresh;
extern frac_t wonvol;
extern frac_t lostvol;
extern frac_t profitvol;
extern int wins;
extern int losses;
extern frac_t winratio;
extern int reggedmkts;
extern int activemkts;
extern int openmkts;
extern int closedmkts;

#endif
