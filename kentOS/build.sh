#!/bin/bash
set -e

cd "$(dirname "$0")"

echo "=== Starting KentOS Build ==="

CFLAGS=(
    -m32
    -std=gnu99
    -ffreestanding
    -fno-pie
    -fno-pic
    -fno-stack-protector
    -O2
    -w
    -Wno-error=implicit-function-declaration
    -Wno-error=int-conversion
    -I.
    -I./kernel  # <-- Add this line here
)



echo "Cleaning old object files..."
rm -f boot.o kentos.bin KentOS.iso iso/boot/kentos.bin 2>/dev/null || true
find . -name "*.o" -type f -delete 2>/dev/null || true

echo "Assembling boot.asm..."
as --32 --noexecstack boot.asm -o boot.o

echo "Launching automated compilation cascade..."
C_FILES=$(find . -name "*.c")

for file in $C_FILES; do
    echo "--- Compiling: $file ---"
    gcc "${CFLAGS[@]}" -c "$file" -o "${file%.c}.o"
done

echo "Linking kernel..."
C_OBJECTS=$(find . -name "*.o" ! -name "boot.o")

ld -m elf_i386 -T linker.ld -o kentos.bin boot.o $C_OBJECTS
cp kentos.bin iso/boot/kentos.bin

echo "Generating GRUB ISO Image..."
grub-mkrescue -o KentOS.iso iso

echo "Launching KentOS in QEMU via CDROM..."
qemu-system-x86_64 -enable-kvm -machine pc -m 2048 -cdrom KentOS.iso -netdev user,id=net0 -device e1000,netdev=net0,bus=pci.0,addr=03.0

echo "=== KentOS Build Complete ==="
