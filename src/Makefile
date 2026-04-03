# Lantern Depths - Makefile

ifndef GBDK_HOME
	GBDK_HOME = ../
endif

LCC = $(GBDK_HOME)/bin/lcc
ROMUSAGE = $(GBDK_HOME)/bin/romusage

# GBDK_DEBUG = ON
ifdef GBDK_DEBUG
	LCCFLAGS += -debug -v
endif

PROJECTNAME = LanternDepths
BINS = $(PROJECTNAME).gb
CSOURCES := $(shell find . -name '*.c' | sort)
ROM_BANKS ?= 16
SRAM_BANKS ?= 4
ASSET_SCRIPT := ../tools/build_assets.sh
SMOKE_SCRIPT := ../tools/test_smoke.sh
SCREEN_SCRIPT := ../tools/test_screens.sh
RUN_SCREENSHOT := ../artifacts/run/latest.png

LCCFLAGS += -autobank -Wm-yo$(ROM_BANKS) -Wm-ya$(SRAM_BANKS) -Wm-yt0x1B -Wl-j -Wm-yS

all: $(BINS)

$(BINS): $(CSOURCES)
	$(LCC) $(LCCFLAGS) -o $@ $(CSOURCES)

assets:
	sh $(ASSET_SCRIPT)

run: $(BINS)
	mkdir -p ../artifacts/run
	. ../.venv/bin/activate && python3 ../.agents/skills/pyboy-run/pyboy_run.py $(BINS) --ticks 180 --screenshot $(RUN_SCREENSHOT)

test-smoke: $(BINS)
	sh $(SMOKE_SCRIPT)

test-screens: $(BINS)
	sh $(SCREEN_SCRIPT)

romusage: $(BINS)
	$(ROMUSAGE) $(PROJECTNAME).noi -g

clean:
	find . -name '*.o' -o -name '*.lst' -o -name '*.map' -o -name '*.gb' -o -name '*.ihx' -o -name '*.sym' -o -name '*.cdb' -o -name '*.adb' -o -name '*.asm' -o -name '*.noi' -o -name '*.rst' | xargs rm -f

.PHONY: all assets run test-smoke test-screens romusage clean
