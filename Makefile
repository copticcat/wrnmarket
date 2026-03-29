CC      = gcc
CFLAGS  = -std=gnu99 -Wall -Wextra -Werror -Wpedantic -g -O2 -D_POSIX_C_SOURCE=200809L
LDFLAGS = -lpthread -lm

EXE     = wrnmarket
ROOT    = .
WRNTUI  = wrntui
WRNFRAC = wrnfrac

INCLUDES = -I$(ROOT)/include -I$(WRNTUI)/include -I$(WRNFRAC)/include

ROOT_SRCS   = $(wildcard $(ROOT)/src/*.c)
WRNTUI_SRCS = $(wildcard $(WRNTUI)/src/*.c)
WRNFRAC_SRCS= $(wildcard $(WRNFRAC)/src/*.c)

ROOT_OBJS   = $(patsubst $(ROOT)/src/%.c,   obj/wrnmarket_%.o, $(ROOT_SRCS))
WRNTUI_OBJS = $(patsubst $(WRNTUI)/src/%.c, obj/wrntui_%.o,   $(WRNTUI_SRCS))
WRNFRAC_OBJS= $(patsubst $(WRNFRAC)/src/%.c,obj/wrnfrac_%.o,  $(WRNFRAC_SRCS))

OBJS = $(ROOT_OBJS) $(WRNTUI_OBJS) $(WRNFRAC_OBJS)

.PHONY: all run clean

all: $(EXE)

run: all
	./$(EXE)

$(EXE): $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS)

obj/wrnmarket_%.o: $(ROOT)/src/%.c | obj
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

obj/wrntui_%.o: $(WRNTUI)/src/%.c | obj
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

obj/wrnfrac_%.o: $(WRNFRAC)/src/%.c | obj
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

obj:
	mkdir -p obj

clean:
	rm -rf obj $(EXE)
