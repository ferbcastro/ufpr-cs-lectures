CC = gcc
CFLAGS = -Wall -g
#
SRCS = $(shell find ./ -name '*.c')
OBJS = $(patsubst %.c, %.o, $(SRCS))
HEADER = $(shell find ./ -name '*.h')
EXEC = ./dicionario
#
all: buildmsg build

buildmsg:
	@echo "compiling..."

build: $(EXEC)

$(EXEC): $(OBJS)
	@$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c $(HEADER)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o *~

purge:
	rm -f *.o *~ $(EXEC)