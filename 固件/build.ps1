$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -std=gnu11 -Os -Wall -Wextra -Werror -ffreestanding -fno-builtin -nostdlib '-Wl,--gc-sections' -T memory.ld clock.c -lc -lgcc -o clock.elf
    if ($LASTEXITCODE) {throw 'Compiler or linker error'}
    arm-none-eabi-size clock.elf
    arm-none-eabi-objcopy -O ihex clock.elf clock.hex
    if ($LASTEXITCODE) {throw 'HEX conversion failed'}
    arm-none-eabi-objcopy -O binary clock.elf clock.bin
    if ($LASTEXITCODE) {throw 'BIN conversion failed'}
} finally { Pop-Location }

