CC := gcc
CFLAGS := -Wall -Wextra -g -I../Include
LDFLAGS := `pkg-config --libs --cflags allegro-5 allegro_image-5 allegro_audio-5 allegro_acodec-5 allegro_font-5 allegro_ttf-5 allegro_primitives-5`
#
BUILD_DIR := ./Build
SRCS_DIR := ./Src
INCLUDE_DIR := ./Include 
#
SRCS := $(shell find $(SRCS_DIR) -name '*.c')
OBJS := $(patsubst $(SRCS_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
HEADER := $(shell find $(INCLUDE_DIR) -name '*.h')
EXEC := ./game
#
all: buildmsg build 
#
buildmsg:
	@echo "compiling..."
#
build: $(EXEC)
#
$(EXEC): $(OBJS)
	@$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)
#
$(BUILD_DIR)/%.o: $(SRCS_DIR)/%.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@
#	
.PHONY: all clean	
clean:
	rm -f ./Build/*.o
#
purge:
	rm -f ./Build/*.o game
