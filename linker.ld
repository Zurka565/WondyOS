/* Скрипт линковки для Wondy OS 1 Real Edition (BIOS) */
/* Загружаемся по адресу 0x10000 (как указано в boot_real.asm) */

ENTRY(_start)

SECTIONS {
    . = 0x10000; /* Адрес загрузки ядра в памяти */
    
    .text : {
        *(.text)
    }
    
    .data : {
        *(.data)
    }
    
    .bss : {
        *(.bss)
    }
}
