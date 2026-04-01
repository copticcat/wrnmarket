#include <stdlib.h>

typedef struct {
	int id;} mkt; 

mkt* mktv = 0; int mktc = 0;

void mktreg() {
	mktv = realloc(mktv, sizeof(mkt) * ++mktc);

	if (!mktv)
		abort();
	
	mktv[mktc - 1] = (mkt){mktc};}

