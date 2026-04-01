#ifndef TUI_LIST_H
#define TUI_LIST_H
#define LISTINT 0
#define LISTFRAC 1
#define LISTSTR 2

extern void*** listrecordv; extern int listrecordc;

extern void listnew(int row, int column, int rows, int columns, int drawtitles);
extern void listaddfield(int cols, char* colour, char* name, int typeidentifier);
extern void listaddrecord(void** values);
extern void listdelrecord(void* firstvalue);
extern void listbindselect(void (*func)(int recordindex, int recordvaluec, void** recordvaluev));
extern void listbindleft(void (*func)(int recordindex, int recordvaluec, void** recordvaluev));
extern void listbindright(void (*func)(int recordindex, int recordvaluec, void** recordvaluev));
extern void listdraw();
extern void listprocessenter();
extern void listprocessup();
extern void listprocessdown();
extern void listprocessleft();
extern void listprocessright();
extern void listfree();

#endif

