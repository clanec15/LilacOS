CROSS = mipsel-linux-gnu-
OBJCOPY = $(CROSS)objcopy
OBJDUMP = $(CROSS)objdump
BUILD = ./build
CFLAGS = -EL -march=mips32r2 -mabi=32 -msoft-float -mno-abicalls -fno-pic -mno-shared -G0 -ffreestanding -fno-builtin -nostdlib -fno-stack-protector -g -O2 -Wall -Wextra -MMD -MP -I.
LDFLAGS = -T $(LINKS) --no-warn-rwx-segments
SRCS   = test.S kernel/kmain.c drivers/uart.c lib/kprint.c cpu/exceptions.S kernel/exceptions.c kernel/shell.c lib/liblic.c
OBJS = $(patsubst %.S,$(BUILD)/%.o,$(patsubst %.c,$(BUILD)/%.o,$(SRCS)))
DEPS   = $(OBJS:.o=.d)
LINKS = ./link.ld
KERNEL = ./build/mkrnl.elf


QEMU_INT_LOG ?= 1
ifeq ($(QEMU_INT_LOG),1)
QEMU_LOG_FLAGS = -d int -D $(BUILD)/except.log
else
QEMU_LOG_FLAGS =
endif

.PHONY: all run debug test clean

all: $(KERNEL)

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: %.S
	@mkdir -p $(dir $@)
	$(CROSS)gcc $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CROSS)gcc $(CFLAGS) -c $< -o $@

$(KERNEL): $(OBJS) $(LINKS) | $(BUILD)
	$(CROSS)ld $(LDFLAGS) -o $@ $(OBJS)

run: $(KERNEL)
	qemu-system-mipsel -M malta -cpu 24KEc -nographic -m 8 -nic none $(QEMU_LOG_FLAGS) -kernel  $(KERNEL)

debug: $(KERNEL)
	qemu-system-mipsel -M malta -cpu 24KEc -nographic -m 8 -nic none $(QEMU_LOG_FLAGS) -S -s -kernel  $(KERNEL)

test: $(KERNEL)

clean:
	rm -rf $(BUILD)

-include $(DEPS)
