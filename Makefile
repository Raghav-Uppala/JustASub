CC       := gcc
CFLAGS   := -Wall -Werror -std=c17
TARGET   := JustASub
LIBS      := -lSDL2 -lm
HW        := 11

SRC      := $(wildcard *.c)
OBJ      := $(SRC:.c=.o)


.PHONY: all run clean
all: run

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)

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
