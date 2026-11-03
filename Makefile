CC       := gcc
CFLAGS   := -Wall -Werror -std=c17

.PHONY: all
all:

# Run make submit to turn in your project

.PHONY: submit
submit:
	git checkout master
	git add .
	git commit --allow-empty -a -m "Submission for homework $(HW)"
	git push origin master

.PHONY: verify
verify:
	~cs240/bin/sub-verify $(HW)
