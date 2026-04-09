ASM    = nasm
CXX    = g++
LD     = ld

CXXFLAGS = -m32 -ffreestanding -fno-builtin -fno-stack-protector \
           -fno-exceptions -fno-rtti -nostdlib -O2 -Wall \
           -std=c++11

ASMFLAGS = -f elf32
LDFLAGS  = -m elf_i386 -T linker.ld --nostdlib

CPP_SRCS = kernel/kernel.cpp \
           drivers/vga.cpp   \
           drivers/pic.cpp   \
           drivers/idt.cpp   \
           drivers/timer.cpp \
           mm/pmm.cpp        \
           mm/paging.cpp

BOOT_OBJ = build/boot/boot.o
INT_OBJ  = build/drivers/interrupts.o
CPP_OBJS = $(patsubst %.cpp, build/%.o, $(CPP_SRCS))
KERNEL   = build/kernel.bin
ISO      = minios.iso

.PHONY: all clean run

all: $(ISO)

build/boot/boot.o: boot/boot.asm
	@mkdir -p build/boot
	$(ASM) $(ASMFLAGS) $< -o $@

build/drivers/interrupts.o: drivers/interrupts.asm
	@mkdir -p build/drivers
	$(ASM) $(ASMFLAGS) $< -o $@

build/kernel/%.o: kernel/%.cpp
	@mkdir -p build/kernel
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/drivers/%.o: drivers/%.cpp
	@mkdir -p build/drivers
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/mm/%.o: mm/%.cpp
	@mkdir -p build/mm
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(KERNEL): $(BOOT_OBJ) $(INT_OBJ) $(CPP_OBJS)
	$(LD) $(LDFLAGS) $^ -o $@
	@echo "Kernel built: $(KERNEL)"

$(ISO): $(KERNEL)
	@mkdir -p iso/boot/grub
	cp $(KERNEL) iso/boot/kernel.bin
	grub-mkrescue -o $(ISO) iso/
	@echo "ISO built: $(ISO)"

run: $(KERNEL)
	qemu-system-i386 -kernel build/kernel.bin -m 128M

clean:
	rm -rf build/ $(ISO)
