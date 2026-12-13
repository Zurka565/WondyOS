#!/bin/bash

echo "=== СБОРКА WONDY OS 1 ==="

# 1. СБОРКА ДЛЯ QEMU (ELF)
echo "[1/4] Сборка загрузчика (Multiboot) для QEMU..."
nasm -f elf32 boot/boot.asm -o boot_qemu.o

echo "[2/4] Сборка ядра (C++)..."
clang++ --target=i386 -m32 -c kernel/kernel.cpp -o kernel.o -ffreestanding -fno-exceptions -fno-rtti -O2

echo "[2/4] Сборка оболочки (Shell)..."
clang++ --target=i386 -m32 -c shell/shell.cpp -o shell.o -ffreestanding -fno-exceptions -fno-rtti -O2

echo "[2/4] Сборка файловой системы (WFS)..."
clang++ --target=i386 -m32 -c fs/wfs.cpp -o wfs.o -ffreestanding -fno-exceptions -fno-rtti -O2

echo "[3/4] Линковка QEMU Edition (ELF)..."
ld -m elf_i386 -T boot/linker.ld boot_qemu.o kernel.o shell.o wfs.o -o yOS_QemuEdition.bin

# 2. СБОРКА ДЛЯ РЕАЛЬНОГО ЖЕЛЕЗА (BIOS)
echo "[4/4] Сборка реального загрузчика (BIOS)..."
nasm -f bin boot/boot_real.asm -o boot_real.bin

echo "[4/4] Конвертация ядра в плоский бинарник..."
objcopy -O binary yOS_QemuEdition.bin kernel_raw.bin

echo "[4/4] Создание образа диска (wondy.img)..."
cat boot_real.bin kernel_raw.bin > wondy.img
truncate -s 1440K wondy.img

echo "=== ГОТОВО! ==="
echo "QEMU Edition: yOS_QemuEdition.bin"
echo "Real Edition: wondy.img"
