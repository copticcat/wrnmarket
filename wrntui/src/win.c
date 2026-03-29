#include "../include/win.h"
#include "../include/tui.h"
#include <stdlib.h>
#include <string.h>

// local type defs
typedef struct {
	char* name;
	void (*onshow)(void);
	void (*onupdate)(void);} win_t;

// local vars
static win_t* winv = 0; static int winc = 0;

// local func defs
static void newwin(char*, void (*)(void), void (*)(void));
static void delallwins();
static int showwin(char*); 

// global funcs
void winnew(char* name, void (*onshow)(void), void (*onupdate)(void)) {
	pthread_mutex_lock(&tuiwinmutex);
	newwin(name, onshow, onupdate);
	pthread_mutex_unlock(&tuiwinmutex);}

int winshow(char* name) {
	pthread_mutex_lock(&tuiwinmutex);
	int ret = showwin(name);
	pthread_mutex_unlock(&tuiwinmutex);
	return ret;}

void winfreeall() {
	pthread_mutex_lock(&tuiwinmutex);
	delallwins();
	pthread_mutex_unlock(&tuiwinmutex);}

// local funcs
static void newwin(char* name, void (*onshow)(void), void (*onupdate)(void)) {
	winv = realloc(winv, sizeof(win_t) * ++winc);
	
	if (!winv)
		abort();

	winv[winc - 1] = (win_t){name, onshow, onupdate};}

static void delallwins() {
	free(winv);}

static int showwin(char* name) {
	for (int i = 0; i < winc; ++i) 
		if (strcmp(winv[i].name, name) == 0) {		
			if (tuiwin && strcmp(name, tuiwin) == 0) {
				if (winv[i].onupdate)
					winv[i].onupdate();
				return 0;}

			boxfreeall();
			bindfreeall();
			infofreeall();
			listfree();
			msgfreealluser();

			tuiwin = realloc(tuiwin, strlen(winv[i].name) + 1);
			
			if (!tuiwin)
				abort();

			strcpy(tuiwin, winv[i].name);

			winv[i].onshow();

			return 0;}
	return 1;}
