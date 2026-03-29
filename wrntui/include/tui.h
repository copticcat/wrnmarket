#ifndef TUI_TUI_H
#define TUI_TUI_H
#include "bind.h"
#include "box.h"
#include "cmd.h"
#include "graph.h"
#include "info.h"
#include "msg.h"
#include "list.h"
#include "win.h"
#include <pthread.h>
#define CMDSUCCESS 0
#define CMDINVALID -1
#define CMDINVALIDARGV -2
#define CMDINVALIDARGC -3
#define TUIFOREC 5
#define TUIBACKC TUIFOREC

// cursor
#define HIDECURS "\033[?25l"
#define SHOWCURS "\033[?25h"
#define SAVECURS "\033[s"
#define LOADCURS "\033[u"
extern char* MOVECURS(int, int);
// buffer
#define ALTBUF "\033[?1049h"
#define REGBUF "\033[?1049l"
#define CLRBUF "\033[2J"
#define CLRTOEOL "\033[K"
// attributes
#define CLRATTRS "\033[0m"
#define BOLD "\033[1m"

#define FORE124BIT "\033[38;2;72;120;140m"
#define FORE224BIT "\033[38;2;130;105;155m"
#define FORE324BIT "\033[38;2;180;140;80m"
#define FORE424BIT "\033[38;2;90;150;120m"
#define FORE524BIT "\033[38;2;160;100;110m" 
#define FOREWHI24BIT "\033[38;2;255;255;255m"
#define FOREBLA24BIT "\033[38;2;0;0;0m"
#define FOREERR24BIT "\033[38;2;163;74;74m"
#define FORESUC24BIT "\033[38;2;92;158;100m"

#define BACK124BIT "\033[48;2;72;120;140m"
#define BACK224BIT "\033[48;2;130;105;155m"
#define BACK324BIT "\033[48;2;180;140;80m"
#define BACK424BIT "\033[48;2;90;150;120m"
#define BACK524BIT "\033[48;2;160;100;110m" 
#define BACKWHI24BIT "\033[48;2;255;255;255m"
#define BACKBLA24BIT "\033[48;2;0;0;0m"
#define BACKERR24BIT "\033[48;2;163;74;74m"
#define BACKSUC24BIT "\033[48;2;92;158;100m"

#define FORE1TTY "\033[32m"
#define FORE2TTY "\033[33m"
#define FORE3TTY "\033[34m"
#define FORE4TTY "\033[35m"
#define FORE5TTY "\033[31m" 
#define FOREWHITTY "\033[37m"
#define FOREBLATTY "\033[30m"
#define FOREERRTTY "\033[31m"
#define FORESUCTTY "\033[32m" 

#define BACKWHITTY "\033[47m"
#define BACKBLATTY "\033[40m"
#define BACKERRTTY "\033[41m"
#define BACKSUCTTY "\033[42m" 
// variable attributes influenced by terminal context
extern char* tuiforev[TUIFOREC];
extern char* tuibackv[TUIBACKC];
extern char* tuiforewhi;
extern char* tuiforebla;
extern char* tuiforeerr;
extern char* tuiforesuc;
extern char* tuibackwhi;
extern char* tuibackbla;
extern char* tuibackerr;
extern char* tuibacksuc;

// global vars
extern pthread_mutex_t tuiflushmutex;
extern pthread_mutex_t tuiwinmutex;
extern int* tuirunning;
extern int tuiwidth, tuiheight;
extern int tuiframerate;
extern char* tuiwin;
extern int tuitty;

// global funcs
extern void* (*tuiinit(int*))(void*);
extern void tuisetframerate(int);
extern void* tui(void*);

#endif
