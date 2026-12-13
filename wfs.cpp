// Wondy File System (WFS)
// Версия 1.0 (Memory-based)

#define MAX_FILES 32
#define MAX_FOLDERS 16
#define MAX_FILENAME 32

struct WFS_File {
    char name[MAX_FILENAME];
    char data[256]; // Данные файла (пока 256 байт)
    int size;
    bool active;
};

struct WFS_Folder {
    char name[MAX_FILENAME];
    bool active;
};

// Наша "файловая система" в памяти
WFS_File wfs_files[MAX_FILES];
WFS_Folder wfs_folders[MAX_FOLDERS];

// Инициализация файловой системы (при загрузке)
extern "C" void wfs_init() {
    for (int i = 0; i < MAX_FILES; i++) {
        wfs_files[i].active = false;
    }
    for (int i = 0; i < MAX_FOLDERS; i++) {
        wfs_folders[i].active = false;
    }
}

// Создание файла
extern "C" bool wfs_create_file(const char* name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!wfs_files[i].active) {
            int j = 0;
            while (name[j] != '\0' && j < MAX_FILENAME - 1) {
                wfs_files[i].name[j] = name[j];
                j++;
            }
            wfs_files[i].name[j] = '\0';
            wfs_files[i].size = 0;
            wfs_files[i].active = true;
            return true; // Успех
        }
    }
    return false; // Нет места
}

// Создание папки
extern "C" bool wfs_create_folder(const char* name) {
    for (int i = 0; i < MAX_FOLDERS; i++) {
        if (!wfs_folders[i].active) {
            int j = 0;
            while (name[j] != '\0' && j < MAX_FILENAME - 1) {
                wfs_folders[i].name[j] = name[j];
                j++;
            }
            wfs_folders[i].name[j] = '\0';
            wfs_folders[i].active = true;
            return true; // Успех
        }
    }
    return false; // Нет места
}

// Получить список файлов (для команды ls)
extern "C" int wfs_list_files(char* buffer) {
    int count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (wfs_files[i].active) {
            // Копируем имя в буфер (упрощенно)
            int j = 0;
            while (wfs_files[i].name[j] != '\0') {
                buffer[count++] = wfs_files[i].name[j];
                j++;
            }
            buffer[count++] = '\n';
        }
    }
    buffer[count] = '\0';
    return count;
}
