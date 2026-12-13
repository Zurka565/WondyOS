// Указатель на видеопамять (текстовый режим VGA)
volatile char* video_memory = (volatile char*)0xB8000;

void kmain_c() {
    // Очищаем экран
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video_memory[i] = ' ';
        video_memory[i + 1] = 0x07;
    }
    
    // Выводим текст
    const char* msg = "yOS 1.0 (C) - Wondy Corporation";
    int i = 0;
    while (msg[i] != '\0') {
        video_memory[i * 2] = msg[i];
        video_memory[i * 2 + 1] = 0x0F;
        i++;
    }
    
    while(1) {}
}
