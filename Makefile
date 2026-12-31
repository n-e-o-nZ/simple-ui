CC = clang

CFlags =
LinuxFlags = -l X11
WindowsFlags = -l user32 -l kernel32 -l gdi32 -Wl,/subsystem:windows,/entry:mainCRTStartup
OUT_DIR = out
OUT = out
WIN_OUT = out.exe
SRC_DIR = src
EXAMPLES_DIR = examples
SRC = $(SRC_DIR)/events/events.c $(SRC_DIR)/window/window.c

EXAMPLES = $(wildcard examples/*.c)

all: clean build

setup:
	mkdir $(OUT_DIR)
	
clean:
	rm -r $(OUT_DIR)/*

linux:
	$(CC) -o $(OUT_DIR)/$(OUT) $(CFlags) $(LinuxFlags) $(SRC)

win:
	$(CC) -o $(OUT_DIR)/$(OUT) $(CFlags) $(WindowsFlags) $(SRC)

	
linux-example:
	$(CC) -o $(OUT_DIR)/$(OUT) $(CFlags) $(LinuxFlags) $(SRC) $(EXAMPLES)

win-example:
	$(CC) -o $(OUT_DIR)/$(WIN_OUT) $(CFlags) $(WindowsFlags) $(SRC) $(EXAMPLES)