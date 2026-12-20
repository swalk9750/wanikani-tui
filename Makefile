object_files  = file_ops.o parse_json.o struct_ops.o api_calls.o build_deck.o reviews.o tui.o wanikani.o 

CC		  = gcc
LD		  = ld	

CFLAGS    = -Wextra -Wall -pedantic
CFLAGS   += -ggdb -lm -I$(INCLUDE) --std=c99 -lcjson -lcurl -lncurses -lpanel -lmenu
#CFLAGS   += -pg
#CFLAGS	 += -fsanitize=address
#CFLAGS	 += -O3


BUILD	  := $(abspath build/)
INCLUDE	  := $(abspath include/)
SRC		  := $(abspath src/)
OBJ		  := $(foreach file,$(object_files), $(BUILD)/$(file) )
BIN		  := $(abspath wanikani)


.PHONY: all run


all: $(BUILD) $(OBJ)
	 $(CC) $(CFLAGS) $(filter-out $<,$^) -o $(BIN)


$(BUILD)/%.o: $(SRC)/%.c 
	$(CC) -c $(CFLAGS) $< -o $@


$(BUILD):
	mkdir -p $(BUILD)

run: all
	$(BIN)

gdb: all
	gdb $(BIN)

clean:
	rm $(BUILD)/*.o
	rm $(BIN)
