#include "../include/graph.h"
#include "../include/tui.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// local type defs
typedef struct {
	int row;
	int col;
	int rows;
	int cols;
	int typeid;
	int drawn;
	char* win;
	void* highest;
	char* clr;
	void* value;
	void** valuehistory;} graph_t;

// local vars
static graph_t* graphv = 0; static int graphc = 0;
static struct timespec ots, ts = {0};

// local func defs
static void new(int, int, int, int, char*, void*, int);
static void delall();
static int update(graph_t*);
static void draw(graph_t*);

// global funcs
void graphnew(int row, int col, int rows, int cols, char* clr, void* value, int typeid) {
	for (int i = 0; i < graphc; ++i)
		if (graphv[i].row == row && graphv[i].col == col && graphv[i].rows == rows && graphv[i].cols == cols && strcmp(graphv[i].clr, clr) == 0 && graphv[i].value == value && graphv[i].typeid == typeid)
			return;

	pthread_mutex_lock(&tuiflushmutex);
	new(row, col, rows, cols, clr, value, typeid);
	pthread_mutex_unlock(&tuiflushmutex);}

void graphdrawall() {
	pthread_mutex_lock(&tuiflushmutex);
	for (int i = 0; i < graphc; ++i) 
		if ((!update(&graphv[i]) || !graphv[i].drawn) && (!graphv[i].win || strcmp(graphv[i].win, tuiwin) == 0))
			draw(&graphv[i]);
	pthread_mutex_unlock(&tuiflushmutex);}

void graphfreeall() {
	pthread_mutex_lock(&tuiflushmutex);
	delall();
	pthread_mutex_unlock(&tuiflushmutex);}

// local funcs
static void new(int row, int col, int rows, int cols, char* clr, void* value, int typeid) {
	graphv = realloc(graphv, ++graphc * sizeof(graph_t));
	char* win = tuiwin ? malloc(strlen(tuiwin) + 1) : 0;
	void** valuehistory = malloc(sizeof(void*) * cols * 2);
	void* highest = 0;

	if (!graphv || !valuehistory || (!win && tuiwin)) 
		abort();

	if (win)
		strcpy(win, tuiwin);
	
	switch (typeid) {
	case GRAPHINT: {
		highest = malloc(sizeof(int));
		*(int*)highest = *(int*)value;

		for (int i = 0; i < cols * 2; ++i) {
			valuehistory[i] = malloc(sizeof(int));
			
			if (!valuehistory[i] || !highest)
				abort();

			*(int*)valuehistory[i] = 0;}
		break;}
	case GRAPHFRAC: {
		highest = malloc(sizeof(frac_t));
		fracset(highest, (frac_t*)value);

		for (int i = 0; i < cols * 2; ++i) {
			valuehistory[i] = malloc(sizeof(frac_t));

			if (!valuehistory[i] || !highest)
				abort();

			frac_t new = fracnew(0, 1);
			*(frac_t*)valuehistory[i] = new;}
		break;}
	default:
		abort();}

	graphv[graphc - 1] = (graph_t){row, col, rows, cols, typeid, 0, win, highest, clr, value, valuehistory};}

static void delall() {
	for (int i = 0; i < graphc; ++i) {
		for (int ii = 0; ii < graphv[i].cols * 2; ++ii)
			free(graphv[i].valuehistory[ii]);
		free(graphv[i].win);
		free(graphv[i].valuehistory);
		free(graphv[i].highest);}
	free(graphv);
	graphv = 0;
	graphc = 0;}

static int update(graph_t* graph) {
	graph->drawn = !graph->win ? graph->drawn : strcmp(graph->win, tuiwin) == 0 && graph->drawn;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	double elapsed = (ts.tv_sec - ots.tv_sec) + (ts.tv_nsec - ots.tv_nsec) / 1e9;
	
	if (elapsed < 0.1)
		return 1;
	
	ots = ts;
	free(graph->valuehistory[0]);

	for (int i = 1; i < graph->cols * 2; ++i)
		graph->valuehistory[i - 1] = graph->valuehistory[i];
	
	switch (graph->typeid) {
	case GRAPHINT: {
		graph->valuehistory[graph->cols * 2 - 1] = malloc(sizeof(int));

		if (!graph->valuehistory[graph->cols * 2 - 1])
			abort();
	
		*(int*)graph->valuehistory[graph->cols * 2 - 1] = *(int*)graph->value;

		if (*(int*)graph->highest < *(int*)graph->value)
			*(int*)graph->highest = *(int*)graph->value;

		break;}
	case GRAPHFRAC: {
		graph->valuehistory[graph->cols * 2 - 1] = malloc(sizeof(frac_t));

		if (!graph->valuehistory[graph->cols * 2 - 1])
			abort();
	
		*(frac_t*)graph->valuehistory[graph->cols * 2 - 1] = *(frac_t*)graph->value;
		
		if (fraccmp((frac_t*)graph->highest, (frac_t*)graph->value) < 0)
			*(frac_t*)graph->highest = *(frac_t*)graph->value;

		break;}}
	
	return 0;}

static void draw(graph_t* graph) {
	static int leftbytes[] = {0x00, 0x40, 0x44, 0x46, 0x47};
	static int rightbytes[] = {0x00, 0x80, 0xA0, 0xB0, 0xB8};
	frac_t zero = fracnew(0, 1);

	for (int i = 0; i < graph->cols; ++i) {
		// calculate percent of dots to print for the next two ch columns
		double value1percent = 0;
		double value2percent = 0;
		switch (graph->typeid) {
		case GRAPHINT: {
			value1percent = *(int*)graph->highest != 0 ? (double)*(int*)graph->valuehistory[i * 2] / *(int*)graph->highest : 0;
			value2percent = *(int*)graph->highest != 0 ? (double)*(int*)graph->valuehistory[i * 2 + 1] / *(int*)graph->highest : 0;
			break;}
		case GRAPHFRAC: {
			frac_t div1 = *(frac_t*)graph->valuehistory[i * 2];
			frac_t div2 = *(frac_t*)graph->valuehistory[i * 2 + 1];
			fracdiv(&div1, (frac_t*)graph->highest);
			fracdiv(&div2, (frac_t*)graph->highest);
			value1percent = fraccmp((frac_t*)graph->highest, &zero) != 0 ? fractod(&div1) : 0;
			value2percent = fraccmp((frac_t*)graph->highest, &zero) != 0 ? fractod(&div2) : 0;
			break;}}

		// create 2 maps of dots for each column (0-4 for how many dots per column)
		int ndots1 = value1percent * 4 * (graph->rows);
		int ndots2 = value2percent * 4 * (graph->rows);
		int* ndotsmap1 = malloc(sizeof(int) * (graph->rows));
		int* ndotsmap2 = malloc(sizeof(int) * (graph->rows));
		if (!ndotsmap1 || !ndotsmap2)
			abort();
		for (int ii = graph->rows - 1; ii >= 0; --ii, ndots1 -= 4, ndots2 -= 4) {
			ndotsmap1[ii] = ndots1 > 4 ? 4 : (ndots1 < 0 ? 0 : ndots1);
			ndotsmap2[ii] = ndots2 > 4 ? 4 : (ndots2 < 0 ? 0 : ndots2);}
	
		// print dots
		for (int ii = 0; ii < graph->rows; ++ii) {
			char* ch = 0;
			switch (tuitty) {
			case 0: {
    				int byte1 = leftbytes[ndotsmap1[ii]];
    				int byte2 = rightbytes[ndotsmap2[ii]];
   				int word = 0x2800 + byte1 + byte2;
					
				ch = malloc(4);
	    			ch[0] = 0xE0 | ((word >> 12) & 0x0F);
	    			ch[1] = 0x80 | ((word >> 6) & 0x3F);
	    			ch[2] = 0x80 | (word & 0x3F);
				ch[3] = 0;
			        	break;}
			case 1: {
				int sum = ndotsmap1[ii] + ndotsmap2[ii]; 
				ch = sum == 8 ? "█" : 
				(sum >= 4 ? "▒" : 
				(sum != 0 ? "░" : " "));
			        	break;}}
	
			printf("%s%s%s", MOVECURS(graph->row + ii, graph->col + i), graph->clr, ch);}
	
			free(ndotsmap1);
			free(ndotsmap2);
		
		printf("%s", CLRATTRS);}

	graph->drawn = 1;}
