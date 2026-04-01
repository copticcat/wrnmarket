#include "../include/main.h"
#include "../include/tui.h"
#include "../wrntui/include/tui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// global vars
int running = 1;
int simloaded = 0;

frac_t walletvol;

frac_t simvol;
frac_t liquidvol;
frac_t activevol;
frac_t liquidity;
int openmktsthresh = DEFOPENMKTSTHRESH;
int probalgo = DEFPROBALGO;
int probthresh = DEFPROBTHRESH;
frac_t wonvol;
frac_t lostvol;
frac_t profitvol;
int wins = 0;
int losses = 0;
frac_t winratio;
int reggedmkts = 0;
int activemkts = 0;
int openmkts = 0;
int closedmkts = 0;

// local func defs
static int parseargs(int, char**);

// main
int main(int argc, char** argv) {
	parseargs(argc, argv);
	
	// initialize frac_t type global vars
	walletvol = fracnew(0, 1);
	
	simvol = fracnew(0, 1);
	liquidvol = fracnew(0, 1);
	activevol = fracnew(0, 1);
	liquidity = fracnew(0, 1);
	wonvol = fracnew(0, 1);
	lostvol = fracnew(0, 1);
	profitvol = fracnew(0, 1);
	winratio = fracnew(0, 1);

	// tui thread
	pthread_t tuithread;
	pthread_create(&tuithread, 0, tuiinit(&running), 0);
	tuicreate();
	pthread_join(tuithread, 0);

	return 0;}

// local funcs
static int parseargs(int argc, char** argv) {
	// parse args
//	for (int i = 1; i < argc; ++i)
//		if (strcmp(argv[i], "--notui") == 0) {
//			disableout = 1;
//			argv[i] = NULL;}

	for (int i = 1; i < argc; ++i) // if invalid args, error and exit
		if (argv[i] != NULL) {
			char* generalmsg = "invalid arguments: ";
			char* err;
			int errlen = strlen(generalmsg);
			
			for (int i = 1; i < argc; ++i)
				if (argv[i] != NULL)
					errlen += strlen(argv[i]) + 1;

			err = malloc(errlen + 1);
			memset(err, ' ', errlen);
			err[errlen] = '\0';
			strcpy(err, generalmsg);
			
			int concati = strlen(generalmsg);
			
			for (int i = 1; i < argc; ++i)
				if (argv[i] != NULL) {
					memcpy(err + concati, argv[i], strlen(argv[i]));
					concati += strlen(argv[i]) + 1;}

			fprintf(stderr, "%s: %s\n", argv[0], err);
			free(err);
			return 1;}

	return 0;}
