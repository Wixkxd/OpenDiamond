# OpenDiamond WUPS plugin

PROJECT_ROOT := $(CURDIR)
MCLIB_DIR := $(PROJECT_ROOT)/src/libs/mc

.PHONY: all clean verify-mclib wups/all
all: wups/all

verify-mclib:
	@test -d "$(MCLIB_DIR)" || { echo "OpenDiamond mclib was not found: $(MCLIB_DIR)"; exit 1; }

wups/all: verify-mclib
	$(MAKE) -C wups

clean:
	$(MAKE) -C wups clean
