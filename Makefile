CC        := gcc
CFLAGS    := -Wall -Werror -std=c17
CPPFLAGS  := -Iinclude 
TARGET    := JustASub
LIBS      := -lSDL2 -lm

HW        := 11
SRC_DIR 	:= src
BUILD_DIR := build
BIN       := $(BUILD_DIR)/$(TARGET)

SRC       := $(wildcard $(SRC_DIR)/*.c)
OBJ       := $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)


.PHONY: all run clean save
all: run

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJ) $(BIN)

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
