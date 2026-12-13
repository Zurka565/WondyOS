// Wondy String Checker (WCS)
// Проверяет наличие секретной строки в данных файла

// Полноценная функция сравнения строк
bool str_equals(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

// Функция для поиска секретной строки в массиве байтов
bool check_secret_string(const unsigned char* data, int size) {
    const char* secret = ";beginning wondy#6system secret string end;";
    int secret_len = 0;
    
    // Вычисляем длину секретной строки
    while (secret[secret_len] != '\0') {
        secret_len++;
    }
    
    // Ищем подстроку в данных
    for (int i = 0; i <= size - secret_len; i++) {
        int j = 0;
        while (j < secret_len && data[i + j] == secret[j]) {
            j++;
        }
        if (j == secret_len) {
            return true; // Нашли!
        }
    }
    
    return false; // Не нашли
}

// Главная функция проверки (вызывается из ядра)
extern "C" bool wcs_verify(const unsigned char* file_data, int file_size) {
    // Если файл пустой — сразу ошибка
    if (file_size == 0) return false;
    
    // Проверяем наличие секретной строки
    return check_secret_string(file_data, file_size);
}
