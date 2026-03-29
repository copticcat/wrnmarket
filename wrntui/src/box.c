#include "../include/box.h"
#include "../include/tui.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// local typedefs
typedef struct {
	int row;
	char* title;} part_t;

typedef struct {
	int row;
	int col;
	int rows;
	int cols;
	int optc;
	int ooptc;
	int drawn;
	int partc;
	int opartc;
	part_t* partv;
	char* clr;
	char* title;
	char** optv;} box_t;

// local variables
static box_t* boxv = 0; static int boxc = 0;

// local func defs
static void newbox(int, int, int, int, char*, char*);
static void part(char*, int, char*);
static void newbind(char*, char*, void (*)(void));
static void delbind(char*, char*, void (*)(void));
static void delallboxes();
static int updatebox(box_t*);
static void drawbox(box_t*);

// global funcs
void boxnew(int row, int col, int rows, int cols, char* clr, char* title) {
	pthread_mutex_lock(&tuiflushmutex);
	newbox(row, col, rows, cols, clr, title);
	pthread_mutex_unlock(&tuiflushmutex);}

void boxpart(char* boxtitle, int row, char* title) {
	pthread_mutex_lock(&tuiflushmutex);
	part(boxtitle, row, title);
	pthread_mutex_unlock(&tuiflushmutex);}

void boxbindnew(char* title, char* name, void (*func)(void)) {
	pthread_mutex_lock(&tuiflushmutex);
	newbind(title, name, func);
	pthread_mutex_unlock(&tuiflushmutex);}

void boxbindfree(char* title, char* name, void (*func)(void)) {
	pthread_mutex_lock(&tuiflushmutex);
	delbind(title, name, func);
	pthread_mutex_unlock(&tuiflushmutex);}

void boxdrawall() {
	pthread_mutex_lock(&tuiflushmutex);
	for (int i = 0; i < boxc; ++i)
		if (!updatebox(&boxv[i]))
			drawbox(&boxv[i]);
	pthread_mutex_unlock(&tuiflushmutex);}

void boxfreeall() {
	pthread_mutex_lock(&tuiflushmutex);
	delallboxes();
	pthread_mutex_unlock(&tuiflushmutex);}

// local funcs
static void newbox(int row, int col, int rows, int cols, char* clr, char* title) {
	boxv = realloc(boxv, sizeof(box_t) * ++boxc);

	if (!boxv)
		abort();
    
	boxv[boxc - 1] = (box_t){row, col, rows, cols, 0, 0, 0, 0, 0, 0, clr, title, 0};}

static void part(char* boxtitle, int row, char* title) {
	box_t* box = 0;
	for (int i = 0; i < boxc; ++i)
		if (strcmp(boxv[i].title, boxtitle) == 0) {
			box = &boxv[i];
			break;}
	if (!box)
		abort();

	box->partv = realloc(box->partv, sizeof(part_t) * ++box->partc);
	
	if (!box->partv)
		abort();

	box->partv[box->partc - 1] = (part_t){row, title};}

static void newbind(char* title, char* name, void (*func)(void)) {
	for (int i = 0; i < boxc; ++i)
		if (strcmp(boxv[i].title, title) == 0) {
			bindnew(*name, func);
			
			boxv[i].optv = realloc(boxv[i].optv, ++boxv[i].optc * sizeof(char*));
			
			if (!boxv[i].optv)
				abort();

			boxv[i].optv[boxv[i].optc - 1] = malloc(strlen(name) + 1);
			
			if (!boxv[i].optv[boxv[i].optc - 1])
				abort();

			strcpy(boxv[i].optv[boxv[i].optc - 1], name);}}

static void delbind(char* title, char* name, void (*func)(void)){
	for (int i = 0; i < boxc; ++i)
		if (strcmp(boxv[i].title, title) == 0) {
			bindfree(*name, func);
			
			int opti = -1;
			for (int ii = 0; ii < boxv[i].optc; ++ii) {
				if (strcmp(boxv[i].optv[ii], name) == 0 && opti == -1) {
					free(boxv[i].optv[ii]);
					opti = ii;}
				if (i > opti && opti != -1)
					boxv[i].optv[i - 1] = boxv[i].optv[i];}

			if (opti == -1)
				abort();
			
			free(boxv[i].optv[opti]);

			for (int ii = opti + 1; ii < boxv[i].optc; ++ii)
				boxv[i].optv[ii - 1] = boxv[i].optv[ii];
			
			if (boxv[i].optc > 1) {
				boxv[i].optv = realloc(boxv[i].optv, --boxv[i].optc * sizeof(char*));

				if (!boxv[i].optv)
					abort();

				return;}
			free(boxv[i].optv);
			boxv[i].optv = 0;
			boxv[i].optc = 0;}}

static void delallboxes() {
	for (int i = 0; i < boxc; ++i) {
		for (int ii = 0; ii < boxv[i].optc; ++ii)
			free(boxv[i].optv[ii]);
		free(boxv[i].partv);
		free(boxv[i].optv);}

	free(boxv);
	
	boxv = 0; boxc = 0;}

static int updatebox(box_t* box) {
	int changed = box->drawn && box->optc == box->ooptc && box->partc == box->opartc;
	
	if (!changed) {
		box->ooptc = box->optc;
		box->opartc = box->partc;}

	return changed;}

static void drawbox(box_t* box) {
	if (!box->drawn) {
		box->drawn = 1;

	// clear area
	for (int i = 0; i < box->rows - 2; ++i)
		printf("%s%*s", MOVECURS(box->row + i + 1, box->col + 1), box->cols - 2, "");}
	
	// corners
	printf("%s%s┌", box->clr, MOVECURS(box->row, box->col));
	printf("%s┐", MOVECURS(box->row, box->col + box->cols - 1));
	printf("%s└", MOVECURS(box->row + box->rows - 1, box->col));
	printf("%s┘", MOVECURS(box->row + box->rows - 1, box->col + box->cols - 1));	
	

	// bars
	for (int i = 0; i < box->cols - 2; ++i) {
		printf("%s─", MOVECURS(box->row, box->col + 1 + i));
		printf("%s─", MOVECURS(box->row + box->rows - 1, box->col + 1 + i));};
	
	for (int i = 0; i < box->rows - 2; ++i) {
		printf("%s│", MOVECURS(box->row + i + 1, box->col));
		printf("%s│", MOVECURS(box->row + i + 1, box->col + box->cols - 1));}

	// title
	int elementsize = strlen(box->title) + 4;
	int offset = box->col + 1;
	if (offset + elementsize <= box->cols + box->col - 1) 
		printf("%s┤ %s%s%s ├", MOVECURS(box->row, offset), CLRATTRS, box->title, box->clr);
	offset += elementsize;
	
	// options
	for (int i = 0; i < box->optc; ++i) {
		elementsize = strlen(box->optv[i]) + 4;
		if (offset + elementsize <= box->cols + box->col - 1)
			printf("%s┤ %s%s%c%s%s%s%s%s ├", MOVECURS(box->row, offset), tuiforeerr, BOLD, *box->optv[i], CLRATTRS, BOLD, box->optv[i] + 1, CLRATTRS, box->clr);
		offset += elementsize;}
	
	// parts
	for (int i = 0; i < box->partc; ++i) {
		int corner = box->partv[i].row == box->row + box->rows - 1;
		printf("%s%s", MOVECURS(box->partv[i].row, box->col), corner ? "└" : "├");
		printf("%s%s", MOVECURS(box->partv[i].row, box->col + box->cols), corner ? "┘" : "┤");

		offset = box->col + 1;
		elementsize = strlen(box->partv[i].title) + 4;
		if (box->partv[i].title && elementsize + offset <= box->cols + box->col - 1) {
			printf("%s┤ %s%s%s ├", MOVECURS(box->partv[i].row, offset), CLRATTRS, box->partv[i].title, box->clr);
			offset += elementsize;}
		for (int ii = 0; ii < box->col + box->cols - offset - 1; ++ii)
			printf("%s─", MOVECURS(box->partv[i].row, offset + ii));}

	printf("%s", CLRATTRS);}
