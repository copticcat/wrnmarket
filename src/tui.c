#include "../include/main.h"
#include "../include/mkt.h"
#include "../wrntui/include/tui.h"
#include <stdlib.h>
#include <string.h>

// local func defs
static int newcmd(int, char**);
static int depcmd(int, char**);
static int witcmd(int, char**);
static int regcmd(int, char**);

static void mainwin();
static void mainwinupdate();

static void newsimwin();
static void newsimc();
static void newsimn();
static void newsimlistleft(int, int, void**);
static void newsimlistright(int, int, void**);

static void depwin();
static void depc();
static void depd();
static void depwinlistleft(int, int, void**);
static void depwinlistright(int, int, void**);

static void witwin();
static void witc();
static void witw();
static void witwinlistleft(int, int, void**);
static void witwinlistright(int, int, void**);

// local vars
static int depwonvol = 0;

static int witwonvol = 0;

static int newsimopenmktsthresh = 0;
static int newsimprobalgo = 0;
static int newsimprobthresh = 0;

// global funcs
void tuicreate() {
	cmdprefix = '/';
	cmdnew("new", newcmd);
	cmdnew("dep", depcmd);
	cmdnew("wit", witcmd);
	cmdnew("reg", regcmd);

	winnew("main", mainwin, mainwinupdate);
	winnew("newsim", newsimwin, 0);
	winnew("dep", depwin, 0);
	winnew("wit", witwin, 0);}

// local funcs
static void mainwin() {
	char* varclr = tuiforev[0];
	char* mktclr = tuiforev[1];
	char* graclr = tuiforev[2];

	int infw = 30;
	int igrac = 4, igraw = 60, igrah = (tuiheight - 2) / igrac;

	int varx = 1, 				vary = 1, 	varw = infw + 4, 		varh = tuiheight - 2;
	int grax = tuiwidth - igraw - 3, 	gray = 1, 	graw = igraw + 4, 		grah = tuiheight - 2;
	int mktx = varx + varw, 		mkty = 1, 	mktw = tuiwidth - graw - varw, 	mkth = tuiheight - 2;

	// boxes
	boxnew(vary, varx, varh, varw, varclr, "variables");
	boxnew(mkty, mktx, mkth, mktw, mktclr, "markets");
	boxnew(gray, grax, grah, graw, graclr, "graphs");

	// wallet vars
	int infy = vary - 1;
	msgnew(infy += 2, varx + 2, infw, "wallet");
	infonew(++infy, varx + 2, infw, FOREERRTTY, "volume", &walletvol, INFOFRAC);
	
	// non volatile
	msgnew(infy += 2, varx + 2, infw, "non volatile");

	// simulation vars
	msgnew(infy += 2, varx + 2, infw, "simulation");
	infonew(++infy, varx + 2, infw, FOREERRTTY, "volume", &simvol, INFOFRAC);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "liquid volume", &liquidvol, INFOFRAC);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "active volume", &activevol, INFOFRAC);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "liquidity", &liquidity, INFOFRAC);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "maximum open markets", &openmktsthresh, INFOINT);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "probability algorithm", &probalgo, INFOINT);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "probability threshold", &probthresh, INFOINT);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "won volume", &wonvol, INFOFRAC);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "lost volume", &lostvol, INFOFRAC);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "profit volume", &profitvol, INFOFRAC);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "wins", &wins, INFOINT);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "losses", &losses, INFOINT);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "win ratio", &winratio, INFOFRAC);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "registered markets", &reggedmkts, INFOINT);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "active markets", &activemkts, INFOINT);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "open markets", &openmkts, INFOINT);
	infonew(++infy, varx + 2, infw, FOREWHITTY, "closed markets", &closedmkts, INFOINT);
	
	// list
	listnew(mkty + 1, mktx + 2, mkth - 2, mktw - 4, 1);
	listaddfield(infw, mktclr, "id", INFOINT);

	// graphs
	graphnew(gray + 1, grax + 2, igrah - 1, igraw, graclr, &liquidvol, GRAPHFRAC);
	boxpart("graphs", gray + igrah, "liquid volume");
	graphnew(gray + 1 + igrah, grax + 2, igrah - 1, igraw, graclr, &activevol, GRAPHFRAC);
	boxpart("graphs", gray + igrah * 2, "active volume");
	graphnew(gray + 1 + igrah * 2, grax + 2, igrah - 1, igraw, graclr, &wonvol, GRAPHFRAC);
	boxpart("graphs", gray + igrah * 3, "won volume");
	graphnew(gray + 1 + igrah * 3, grax + 2, igrah - 1, igraw, graclr, &lostvol, GRAPHFRAC);
	boxpart("graphs", gray + igrah * 4, "lost volume");

	// update dynamic graphics
	mainwinupdate();}

static void mainwinupdate() {
	// del old mkts from list
	for (int i = 0; i < listrecordc; ++i) {
		// check mkt exists
		for (int ii = 0; ii < mktc; ++ii)
			if (mktv[ii].id == *(int*)listrecordv[i])
				return;

		listdelrecord(&mktv[i].id);}

	// add new mkts to list
	for (int i = 0; i < mktc; ++i) {
		// check record exists
		for (int ii = 0; ii < listrecordc; ++ii)
			if (*(int*)listrecordv[ii] == mktv[i].id)
				return;
		
		listaddrecord((void*[]){&mktv[i].id});}}

static void newsimwin() {
	newsimopenmktsthresh = DEFOPENMKTSTHRESH;
	newsimprobalgo = DEFPROBALGO;
	newsimprobthresh = DEFPROBTHRESH;

	int boxw = 50, boxh = 7, boxx = tuiwidth / 2 - boxw / 2, boxy = tuiheight / 2 - boxh / 2 + 1;

	boxnew(boxy, boxx, boxh, boxw, tuiforev[3], "new simulation");
	boxbindnew("new simulation", "new", newsimn);
	boxbindnew("new simulation", "cancel", newsimc);

	msgnew(boxy + 2, boxx + 2, 23, "max open markets: ");
	msgnew(boxy + 3, boxx + 2, 23, "probability algorithm: ");
	msgnew(boxy + 4, boxx + 2, 23, "probability threshold: ");

	listnew(boxy + 2, boxx + 2 + 23, boxh - 2, boxw - 4 - 23, 0);
	listaddfield(boxw - 4 - 23, tuiforev[3], "option", LISTINT);
	listaddrecord((void*[]){&newsimopenmktsthresh});
	listaddrecord((void*[]){&newsimprobalgo});
	listaddrecord((void*[]){&newsimprobthresh});
	listbindleft(newsimlistleft);
	listbindright(newsimlistright);}

static void depwin() {
	depwonvol = 10;

	int boxw = 50, boxh = 5, boxx = tuiwidth / 2 - boxw / 2, boxy = tuiheight / 2 - boxh / 2 + 1;

	boxnew(boxy, boxx, boxh, boxw, tuiforev[3], "deposit");
	boxbindnew("deposit", "deposit", depd);
	boxbindnew("deposit", "cancel", depc);
	
	msgnew(boxy + 2, boxx + 2, 20, "vol: ");
	
	listnew(boxy + 2, boxx + 2 + 20, boxh - 2, boxw - 4 - 20, 0);
	listaddfield(boxw - 4 - 20, tuiforev[3], "vol", LISTINT);
	listaddrecord((void*[]){&depwonvol});
	listbindleft(depwinlistleft);
	listbindright(depwinlistright);}

static void witwin() {
	witwonvol = 10;

	int boxw = 50, boxh = 5, boxx = tuiwidth / 2 - boxw / 2, boxy = tuiheight / 2 - boxh / 2 + 1;

	boxnew(boxy, boxx, boxh, boxw, tuiforev[3], "withdraw");
	boxbindnew("withdraw", "withdraw", witw);
	boxbindnew("withdraw", "cancel", witc);
	
	msgnew(boxy + 2, boxx + 2, 20, "vol: ");
	
	listnew(boxy + 2, boxx + 2 + 20, boxh - 2, boxw - 4 - 20, 0);
	listaddfield(boxw - 4 - 20, tuiforev[3], "vol", LISTINT);
	listaddrecord((void*[]){&witwonvol});
	listbindleft(witwinlistleft);
	listbindright(witwinlistright);}

static void newsimc() {
	winshow("main");}

static void newsimn() {
	openmktsthresh = newsimopenmktsthresh;
	probalgo = newsimprobalgo;
	probthresh = newsimprobthresh;
	winshow("main");}

static void depc() {
	winshow("main");}

static void depd() {
	frac_t add = fracnew(depwonvol, 1);
	fracadd(&liquidvol, &add);
	winshow("main");}

static void witc() {
	winshow("main");}

static void witw() {
	frac_t sub = fracnew(witwonvol, 1);
	frac_t set = liquidvol;
	fracsub(&set, &sub);
	set = fractod(&set) < 0 ? fracnew(0, 1) : set;
	liquidvol = set;
	winshow("main");}

static void depwinlistleft(int recordi, int recordc, void** recordv) {
	(void)recordi; 
	(void)recordc;
	(void)recordv;
	depwonvol -= 1;
	depwonvol = depwonvol < 0 ? 0 : depwonvol;}

static void depwinlistright(int recordi, int recordc, void** recordv) {
	(void)recordi; 
	(void)recordc;
	(void)recordv;
	depwonvol += 1;}

static void witwinlistleft(int recordi, int recordc, void** recordv) {
	(void)recordi; 
	(void)recordc;
	(void)recordv;
	witwonvol -= 1;
	witwonvol = witwonvol < 0 ? 0 : witwonvol;}

static void witwinlistright(int recordi, int recordc, void** recordv) {
	(void)recordi; 
	(void)recordc;
	(void)recordv;
	witwonvol += 1;}

static void newsimlistleft(int recordi, int recordc, void** recordv) {
	(void)recordc;
	(void)recordv;
	switch (recordi) {
	case 0:
		newsimopenmktsthresh -= 1;
		newsimopenmktsthresh = newsimopenmktsthresh < 0 ? 0 : newsimopenmktsthresh;
		break;
	case 1:
		newsimprobalgo -= 1;
		newsimprobalgo = newsimprobalgo < 0 ? 0 : newsimprobalgo;
		break;
	case 2:
		newsimprobthresh -= 1;
		newsimprobthresh = newsimprobthresh < 50 ? 50 : newsimprobthresh;
		break;}}

static void newsimlistright(int recordi, int recordc, void** recordv) {
	(void)recordc;
	(void)recordv;
	switch (recordi) {
	case 0:
		newsimopenmktsthresh += 1;
		newsimopenmktsthresh = newsimopenmktsthresh > 100 ? 100 : newsimopenmktsthresh;
		break;
	case 1:
		newsimprobalgo += 1;
		newsimprobalgo = newsimprobalgo > 1 ? 1 : newsimprobalgo;
		break;
	case 2:
		newsimprobthresh += 1;
		newsimprobthresh = newsimprobthresh > 100 ? 100 : newsimprobthresh;
		break;}}

static int regcmd(int argc, char** argv) {
	if (argc != 1 && argc != 2)
		return CMDINVALIDARGC;

	char* check;
	int amt = argc == 1 ? openmktsthresh - reggedmkts : strtol(argv[1], &check, 10);
	
	if (argc != 1 && *check != 0)
		return CMDINVALIDARGV;
	
	for (int i = 0; i < amt; ++i)
		mktreg();

	if (strcmp(tuiwin, "main") == 0)
		mainwinupdate();

	return CMDSUCCESS;}

static int newcmd(int argc, char** argv) {
	switch (argc) {
	case 1:
		winshow("newsim");
		
		char* check1; char* check2; char* check3;
		int arg1 = strtol(argv[1], &check1, 10);
		int arg2 = strtol(argv[2], &check2, 10);
		int arg3 = strtol(argv[3], &check3, 10);

		if (*check1 != 0 || *check2 != 0 || *check3 != 0)
			return CMDINVALIDARGV;

		openmktsthresh = arg1;
		probalgo = arg2;
		probthresh = arg3;

		return CMDSUCCESS;
	case 4:

		return CMDSUCCESS;
	default:
		return CMDINVALIDARGC;}}

static int depcmd(int argc, char** argv) {
	if (argc == 1) {
		winshow("dep");
		return CMDSUCCESS;}

	if (argc != 2) {
		return CMDINVALIDARGC;}
	
	char* check;
	frac_t amount = fracnew(strtol(argv[1], &check, 10), 1);
						
	if (*check == 0 && fractod(&amount) > 0) {
		fracadd(&liquidvol, &amount);
		fracadd(&simvol, &amount);
		winshow("main");
		return CMDSUCCESS;}
	else 
		return CMDINVALIDARGV;}

static int witcmd(int argc, char** argv) {
	if (argc == 1) {
		winshow("wit");
		return CMDSUCCESS;}

	if (argc != 2) 
		return CMDINVALIDARGC;
	
	if (strcmp(argv[1], "all") == 0) {
		fracsub(&simvol, &liquidvol);
		frac_t set = fracnew(0, 1);
		fracset(&liquidvol, &set);
		winshow("main");
		return CMDSUCCESS;}
			
	char* check;
	frac_t amount = fracnew(strtol(argv[1], &check, 10), 1);
	amount = fraccmp(&amount, &liquidvol) > 0 ? liquidvol : amount; 
				
	if (*check == 0 && fractod(&amount) > 0) {
		fracsub(&liquidvol, &amount);
		fracsub(&simvol, &amount);
		winshow("main");
		return CMDSUCCESS;}
	else
		return CMDINVALIDARGV;}
