SUBDIRS = $(shell /usr/bin/find -maxdepth 1 -type d -regex '^\.\/[0-9]+_.*')

.PHONY: all
all: $(SUBDIRS)

.PHONY: $(SUBDIRS)
$(SUBDIRS):
	$(MAKE) --directory=$@ $(MAKECMDGOALS)

.PHONY: clean
clean: $(SUBDIRS)
