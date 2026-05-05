DIRS := $(sort $(patsubst %/,%,$(dir $(wildcard ./*/Makefile))))
EXEC_DIRS := $(filter-out ./10, $(DIRS))

.PHONY: all build clean clean-all $(DIRS)

all: $(EXEC_DIRS)
	@+$(MAKE) -C ./10 all

build: $(DIRS)

clean: $(DIRS)

clean-all: $(DIRS)

$(DIRS):
	@+$(MAKE) -C $@ $(MAKECMDGOALS)
