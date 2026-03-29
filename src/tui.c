#include "../include/main.h"
#include "../wrntui/include/tui.h"
#include <stdlib.h>
#include <string.h>

// local func defs
static int depcmd(int, char**);
static int witcmd(int, char**);

static void mainwin();
static void mainwinupdate();
static void maind();
static void mainw();
static void mainn();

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
static int maindcreated = 0;
static int mainwcreated = 0;

static int depwonvol = 0;

static int witwonvol = 0;

static int newsimopenmktsthresh = 0;
static int newsimprobalgo = 0;
static int newsimprobthresh = 0;

// global funcs
void tuicreate() {
	cmdprefix = '/';
	cmdnew("dep", depcmd);
	cmdnew("wit", witcmd);
	winnew("main", mainwin, mainwinupdate);
	winnew("newsim", newsimwin, 0);
	winnew("dep", depwin, 0);
	winnew("wit", witwin, 0);}

// local funcs
static void mainwin() {
	int infowidth = 30;
	int walletw = infowidth + 2;
	int walleth = 8;
	int simulationy = 1 + walletw;
	int simulationw = infowidth * 3 + 2;
	int graphsw = tuiwidth - simulationw - walletw;
	int graphsx = 1 + tuiwidth - graphsw;
	int graphsy = 1;
	int graphc = 4;
	int graphh = (tuiheight - 3) / graphc;

	// boxes
	boxnew(1, 1, walleth, walletw, tuiforev[0], "wallet");
	boxnew(1, simulationy, walleth, simulationw, tuiforev[1], "simulation");
	boxnew(1 + walleth, 1, tuiheight - walleth - 2, tuiwidth - graphsw, tuiforev[2], "mkts");
	boxnew(graphsy, graphsx, tuiheight - 2, graphsw, tuiforev[3], "graphs");
	
	// binds
	maindcreated = 0;
	mainwcreated = 0;
	
	boxbindnew("simulation", "new", mainn);
	if ((maindcreated = fraccmp(&walletvol, &(frac_t){0, 1}) > 0))
		boxbindnew("wallet", "deposit", maind);
	if ((mainwcreated = fraccmp(&liquidvol, &(frac_t){0, 1}) > 0))
		boxbindnew("wallet", "withdraw", mainw);

	// wallet infos
	infonew(2, 3, infowidth, tuiforev[0], "vol", &walletvol, INFOFRAC);

	// simulation infos
	infonew(2, simulationy + 2, infowidth, tuiforev[1], "liquid vol", &liquidvol, INFOFRAC);
	infonew(3, simulationy + 2, infowidth, tuiforev[1], "active vol", &activevol, INFOFRAC);
	infonew(4, simulationy + 2, infowidth, tuiforev[1], "liquidity", &liquidity, INFOFRAC);
	infonew(5, simulationy + 2, infowidth, tuiforev[1], "max open markets", &openmktsthresh, INFOINT);
	infonew(6, simulationy + 2, infowidth, tuiforev[1], "probability algorithm", &probalgo, INFOINT);
	infonew(7, simulationy + 2, infowidth, tuiforev[1], "probability threshold", &probthresh, INFOINT);

	infonew(2, simulationy + 2 + infowidth, infowidth, tuiforev[1], "win vol", &wonvol, INFOFRAC);
	infonew(3, simulationy + 2 + infowidth, infowidth, tuiforev[1], "loss vol", &lostvol, INFOFRAC);
	infonew(4, simulationy + 2 + infowidth, infowidth, tuiforev[1], "profit vol", &profitvol, INFOFRAC);
	infonew(5, simulationy + 2 + infowidth, infowidth, tuiforev[1], "wins", &wins, INFOINT);
	infonew(6, simulationy + 2 + infowidth, infowidth, tuiforev[1], "losses", &losses, INFOINT);
	infonew(7, simulationy + 2 + infowidth, infowidth, tuiforev[1], "win ratio", &winratio, INFOFRAC);

	infonew(2, simulationy + 2 + infowidth * 2, infowidth, tuiforev[1], "registered markets", &reggedmkts, INFOINT);
	infonew(3, simulationy + 2 + infowidth * 2, infowidth, tuiforev[1], "active markets", &activemkts, INFOINT);
	infonew(4, simulationy + 2 + infowidth * 2, infowidth, tuiforev[1], "open markets", &openmkts, INFOINT);
	infonew(5, simulationy + 2 + infowidth * 2, infowidth, tuiforev[1], "closed markets", &closedmkts, INFOINT);
	
	// list
	listnew(walleth + 2, 3, tuiheight - walleth - 4, tuiwidth - graphsw - 4, 1);
	listaddfield(infowidth, tuiforev[2], "id", INFOINT);

	// graphs
	graphnew(graphsy + 1, graphsx + 1, graphh - 1, graphsw - 2, tuiforev[3], &liquidvol, GRAPHFRAC);
	boxpart("graphs", graphsy + graphh, "liquid vol");
	graphnew(graphsy + 1 + graphh, graphsx + 1, graphh - 1, graphsw - 2, tuiforev[3], &activevol, GRAPHFRAC);
	boxpart("graphs", graphsy + graphh * 2, "active vol");
	graphnew(graphsy + 1 + graphh * 2, graphsx + 1, graphh - 1, graphsw - 2, tuiforev[3], &wonvol, GRAPHFRAC);
	boxpart("graphs", graphsy + graphh * 3, "win vol");
	graphnew(graphsy + 1 + graphh * 3, graphsx + 1, graphh - 1, graphsw - 2, tuiforev[3], &lostvol, GRAPHFRAC);
	boxpart("graphs", graphsy + graphh * 4, "loss vol");}

static void mainwinupdate() {
	// update binds
	if (!maindcreated && (maindcreated = fraccmp(&walletvol, &(frac_t){0, 1}) > 0))
		boxbindnew("wallet", "deposit", maind);
	else if (maindcreated && !(maindcreated = fraccmp(&walletvol, &(frac_t){0, 1}) > 0))
		boxbindfree("wallet", "deposit", maind);
	if (!mainwcreated && (mainwcreated = fraccmp(&liquidvol, &(frac_t){0, 1}) > 0))
		boxbindnew("wallet", "withdraw", mainw);
	else if (mainwcreated && !(mainwcreated = fraccmp(&liquidvol, &(frac_t){0, 1}) > 0))
		boxbindfree("wallet", "withdraw", mainw);}

static void newsimwin() {
	newsimopenmktsthresh = DEFOPENMKTSTHRESH;
	newsimprobalgo = DEFPROBALGO;
	newsimprobthresh = DEFPROBTHRESH;

	int boxw = 50; int boxh = 7;
	int boxx = tuiwidth / 2 - boxw / 2; int boxy = tuiheight / 2 - boxh / 2 + 1;

	boxnew(boxy, boxx, boxh, boxw, tuiforev[4], "new simulation");
	boxbindnew("new simulation", "new", newsimn);
	boxbindnew("new simulation", "cancel", newsimc);

	msgnew(boxy + 2, boxx + 2, 23, "max open markets: ");
	msgnew(boxy + 3, boxx + 2, 23, "probability algorithm: ");
	msgnew(boxy + 4, boxx + 2, 23, "probability threshold: ");

	listnew(boxy + 2, boxx + 2 + 23, boxh - 2, boxw - 4 - 23, 0);
	listaddfield(boxw - 4 - 23, tuiforev[4], "option", LISTINT);
	listaddrecord((void*[]){&newsimopenmktsthresh});
	listaddrecord((void*[]){&newsimprobalgo});
	listaddrecord((void*[]){&newsimprobthresh});
	listbindleft(newsimlistleft);
	listbindright(newsimlistright);}

static void depwin() {
	depwonvol = 10;

	int boxw = 50; int boxh = 5;
	int boxx = tuiwidth / 2 - boxw / 2; int boxy = tuiheight / 2 - boxh / 2 + 1;

	boxnew(boxy, boxx, boxh, boxw, tuiforev[4], "deposit");
	boxbindnew("deposit", "deposit", depd);
	boxbindnew("deposit", "cancel", depc);
	
	msgnew(boxy + 2, boxx + 2, 20, "vol: ");
	
	listnew(boxy + 2, boxx + 2 + 20, boxh - 2, boxw - 4 - 20, 0);
	listaddfield(boxw - 4 - 20, tuiforev[4], "vol", LISTINT);
	listaddrecord((void*[]){&depwonvol});
	listbindleft(depwinlistleft);
	listbindright(depwinlistright);}

static void witwin() {
	witwonvol = 10;

	int boxw = 50; int boxh = 5;
	int boxx = tuiwidth / 2 - boxw / 2; int boxy = tuiheight / 2 - boxh / 2 + 1;

	boxnew(boxy, boxx, boxh, boxw, tuiforev[4], "withdraw");
	boxbindnew("withdraw", "withdraw", witw);
	boxbindnew("withdraw", "cancel", witc);
	
	msgnew(boxy + 2, boxx + 2, 20, "vol: ");
	
	listnew(boxy + 2, boxx + 2 + 20, boxh - 2, boxw - 4 - 20, 0);
	listaddfield(boxw - 4 - 20, tuiforev[4], "vol", LISTINT);
	listaddrecord((void*[]){&witwonvol});
	listbindleft(witwinlistleft);
	listbindright(witwinlistright);}

static void maind() {
	winshow("dep");}

static void mainw() {
	winshow("wit");}

static void mainn() {
	winshow("newsim");}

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
		frac_t set = fracnew(0, 0);
		fracset(&liquidvol, &set);
		winshow("main");
		return CMDSUCCESS;}
			
	char* check;
	frac_t amount = fracnew(strtol(argv[1], &check, 10), 1);
	amount = fraccmp(&amount, &liquidvol) > 0 ? liquidvol : amount; 
				
	if (*check == 0 && fractod(&amount) > 0) {
		fracsub(&liquidvol, &amount);
		winshow("main");
		return CMDSUCCESS;}
	else
		return CMDINVALIDARGV;}
