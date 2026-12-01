ifneq ($(shell command -v i686-elf-gcc 2>/dev/null),)
CC := i686-elf-gcc
LD := i686-elf-ld
else
CC := gcc -m32
LD := ld -m elf_i386
endif
NASM := nasm

BUILD  := build
KERNEL := $(BUILD)/radix.elf
CFLAGS := -std=gnu11 -O2 -Wall -Wextra -ffreestanding -fno-pic -fno-pie -fno-stack-protector -mno-sse -mno-mmx -nostdlib -I. -Iinclude

C_SRCS   := $(wildcard kernel/*.c) $(wildcard drivers/*/*.c) $(wildcard include/logic/*.c)
ASM_SRCS := $(wildcard kernel/*.asm) $(wildcard drivers/*/*.asm)
OBJS     := $(patsubst %.c,$(BUILD)/%.o,$(C_SRCS)) $(patsubst %.asm,$(BUILD)/%.o,$(ASM_SRCS))

.PHONY: all run iso clean

all: $(KERNEL)

$(KERNEL): $(OBJS) linker.ld
	$(LD) -z max-page-size=0x1000 -T linker.ld -o $@ $(OBJS)

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.asm
	@mkdir -p $(dir $@)
	$(NASM) -f elf32 $< -o $@

run: $(KERNEL)
	qemu-system-i386 -kernel $(KERNEL)

iso: $(KERNEL)
	mkdir -p $(BUILD)/iso/boot/grub
	cp $(KERNEL) $(BUILD)/iso/boot/radix.elf
	printf 'menuentry "Radix" {\n\tmultiboot /boot/radix.elf\n}\n' > $(BUILD)/iso/boot/grub/grub.cfg
	grub-mkrescue -o $(BUILD)/radix.iso $(BUILD)/iso

clean:
	rm -rf $(BUILD)
