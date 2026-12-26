CC = clang
CFlags = -l X11

OUT_DIR = out
OUT = out
SRC_DIR = src
EXAMPLES_DIR = examples
SRC = $(shell find $(SRC_DIR) -name '*.c')

EXAMPLES = $(shell find $(EXAMPLES_DIR) -name '*.c')

all: clean build

clean:
	rm -r $(OUT_DIR)/*

build:
	$(CC) -o $(OUT_DIR)/$(OUT) $(CFlags) $(SRC)

example:
	$(CC) -o $(OUT_DIR)/$(OUT) $(CFlags) $(SRC) $(EXAMPLES)
