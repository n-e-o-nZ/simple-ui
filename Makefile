CC = clang
CFlags = -l X11

OUT_DIR = out
OUT = out
SRC_DIR = src
SRC = $(shell find $(SRC_DIR) -name '*.c')

all: clean build

clean:
	rm -r $(OUT_DIR)/*

build:
	$(CC) -o $(OUT_DIR)/$(OUT) $(CFlags) $(SRC)