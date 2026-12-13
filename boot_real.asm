[bits 16]
[org 0x7C00]

start:
    ; Очистка экрана
    mov ax, 0x0003
    int 0x10

    ; Вывод сообщения
    mov si, msg
    call print_string

    ; Загрузка ядра (20 секторов) с диска по адресу 0x1000:0000 (физический 0x10000)
    mov ax, 0x1000
    mov es, ax
    xor bx, bx
    mov ah, 0x02
    mov al, 20
    mov ch, 0
    mov cl, 2
    mov dh, 0
    mov dl, 0x80
    int 0x13
    jc disk_error

    ; Включаем линию A20 (для доступа к памяти > 1 МБ)
    in al, 0x92
    or al, 2
    out 0x92, al

    ; Загружаем GDT (Global Descriptor Table)
    lgdt [gdt_descriptor]

    ; Переключаемся в 32-битный защищенный режим
    mov eax, cr0
    or eax, 0x1
    mov cr0, eax

    ; Дальний переход для очистки конвейера
    jmp 0x08:protected_mode

[bits 32]
protected_mode:
    ; Настраиваем сегментные регистры
    mov ax, 0x10
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    
    ; Настраиваем стек
    mov esp, 0x90000

    ; Переходим к ядру (по адресу 0x10000)
    jmp 0x10000

disk_error:
    mov si, err_msg
    call print_string
    jmp $

[bits 16]
print_string:
    lodsb
    or al, al
    jz .done
    mov ah, 0x0E
    int 0x10
    jmp print_string
.done:
    ret

msg db 'Wondy OS 1 Real Edition (BIOS 32-bit)', 0
err_msg db 'Disk read error!', 0

; GDT (Global Descriptor Table)
gdt_start:
    dq 0x0000000000000000 ; Нулевой дескриптор
gdt_code:
    dw 0xFFFF, 0x0000
    db 0x00, 0x9A, 0xCF, 0x00 ; Код (32-бит, чтение/выполнение)
gdt_data:
    dw 0xFFFF, 0x0000
    db 0x00, 0x92, 0xCF, 0x00 ; Данные (32-бит, чтение/запись)
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

times 510-($-$$) db 0
dw 0xAA55
