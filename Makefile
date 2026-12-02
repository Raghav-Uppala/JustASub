CC        := gcc
CFLAGS    := -Wall -Werror -std=c17
CPPFLAGS  := -Iinclude 
TARGET    := JustASub
LIBS      := -lSDL2 -lSDL2_ttf -lm

HW        := 11
SRC_DIR 	:= src
BUILD_DIR := build
BIN       := $(BUILD_DIR)/$(TARGET)

SRC       := $(wildcard $(SRC_DIR)/*.c)
OBJ       := $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEP       := $(OBJ:.o=.d)

FONT_SRC  := assets/fonts/regular.ttf
FONT_HDR  := include/font_regular.h



.PHONY: all run clean save compile 
all: run

compile: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(FONT_HDR): $(FONT_SRC)
	xxd -i $< > $@

$(BUILD_DIR)/main.o: $(FONT_HDR)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJ) $(DEP) $(BIN)

save:
	git add .
	git commit
	git push origin master
	git push github master

# Run make submit to turn in your project

.PHONY: submit
submit:
	git checkout master
	git add .
	git commit --allow-empty -a -m "Submission for homework $(HW)"
	git push origin master
	git push github master

.PHONY: verify
verify:
	~cs240/bin/sub-verify $(HW)

-include $(DEP)
