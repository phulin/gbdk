# Lantern Depths - Makefile

ifndef GBDK_HOME
	GBDK_HOME = ../
endif

LCC = $(GBDK_HOME)/bin/lcc

# GBDK_DEBUG = ON
ifdef GBDK_DEBUG
	LCCFLAGS += -debug -v
endif

PROJECTNAME = LanternDepths
BINS = $(PROJECTNAME).gb
CSOURCES := $(wildcard *.c)

all: $(BINS)

$(BINS): $(CSOURCES)
	$(LCC) $(LCCFLAGS) -o $@ $(CSOURCES)

clean:
	rm -f *.o *.lst *.map *.gb *.ihx *.sym *.cdb *.adb *.asm *.noi *.rst

.PHONY: all clean
