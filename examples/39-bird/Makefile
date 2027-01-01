OUTPUT = build/39-bird
BIRD_ASM = sample.asm
VIEWS = approach singing together receding return
TEST_FRAMES = 1000
include ../../shared/log/log.mk
LANE_FLAGS += -DBANKED_PROPS -DPOSITIONAL_BIRD

.PHONY: twitter
all: twitter
twitter:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror pack_call.c -lm -o build/pack_call
	build/pack_call < ../11-dac-birdsong/reply.raw > build/twitter.bin

# Reuse the two screenshot walks. The CSV traces stay out of the gallery.
AUDIO_50 = --audio-log build/trace/50.csv
AUDIO_60 = --audio-log build/trace/60.csv
CHECK_AUDIO = build/check_call build/trace/50.csv build/trace/60.csv < build/twitter.bin

.PHONY: checker
test: checker
checker:
	mkdir -p build/trace
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror -I. tests/check_call.c -o build/check_call
