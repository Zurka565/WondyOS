// Wondy OS 1
// Command Line Interface (CLI)
// Wondy Corporation

extern "C" bool wfs_create_file(const char* name);
extern "C" bool wfs_create_folder(const char* name);
extern "C" int wfs_list_files(char* buffer);
extern "C" void wfs_init();

const char scancode_to_ascii[] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', 0,
    0, 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', 0,
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' '
};

void print(const char* str) {
    volatile char* video = (volatile char*)0xB8000;
    static int pos = 0;
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '\n') {
            pos += 80 - (pos % 80);
        } else {
            video[pos * 2] = str[i];
            video[pos * 2 + 1] = 0x0F;
            pos++;
        }
        i++;
    }
}

bool str_equals(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

void process_command(char* cmd) {
    char word1[32] = {0};
    char word2[32] = {0};
    char word3[32] = {0};
    int word_index = 0;
    int char_index = 0;

    for (int i = 0; cmd[i] != '\0'; i++) {
        if (cmd[i] == ' ') {
            if (char_index > 0) {
                word_index++;
                char_index = 0;
            }
        } else {
            if (word_index == 0) word1[char_index] = cmd[i];
            else if (word_index == 1) word2[char_index] = cmd[i];
            else if (word_index == 2) word3[char_index] = cmd[i];
            char_index++;
        }
    }

    if (str_equals(word1, "help")) {
        print("Commands:\n");
        print("  create file <name>   - Create a file\n");
        print("  create folder <name> - Create a folder\n");
        print("  ls                   - List files\n");
        print("  clear                - Clear screen\n");
        print("  version              - Show version\n");
    } else if (str_equals(word1, "clear")) {
        volatile char* video = (volatile char*)0xB8000;
        for (int i = 0; i < 80 * 25 * 2; i += 2) {
            video[i] = ' ';
            video[i + 1] = 0x07;
        }
    } else if (str_equals(word1, "version")) {
        print("Wondy OS 1\n");
    } else if (str_equals(word1, "ls")) {
        char buffer[256];
        wfs_list_files(buffer);
        print(buffer);
    } else if (str_equals(word1, "create")) {
        if (str_equals(word2, "file")) {
            if (wfs_create_file(word3)) {
                print("File created: ");
                print(word3);
                print("\n");
            } else {
                print("Error: No free file slots!\n");
            }
        } else if (str_equals(word2, "folder")) {
            if (wfs_create_folder(word3)) {
                print("Folder created: ");
                print(word3);
                print("\n");
            } else {
                print("Error: No free folder slots!\n");
            }
        } else {
            print("Unknown create type: ");
            print(word2);
            print("\n");
        }
    } else {
        print("Unknown command: ");
        print(word1);
        print("\n");
    }
}

extern "C" void shell_main() {
    wfs_init();

    print("Welcome to Wondy OS 1\n");
    print("Type 'help' for commands.\n\n");

    char buffer[128];
    int buf_pos = 0;

    while (1) {
        print("C:\\> ");
        buf_pos = 0;
        
        while (1) {
            unsigned char scancode;
            asm volatile ("inb $0x60, %0" : "=a"(scancode));
            
            if (scancode == 0x1C) {
                buffer[buf_pos] = '\0';
                print("\n");
                break;
            }
            if (scancode == 0x0E) {
                if (buf_pos > 0) {
                    buf_pos--;
                }
            }
            if (scancode < 0x3A && scancode_to_ascii[scancode] != 0) {
                char c = scancode_to_ascii[scancode];
                if (buf_pos < 127) {
                    buffer[buf_pos] = c;
                    buf_pos++;
                    char str[2] = {c, '\0'};
                    print(str);
                }
            }
        }

        process_command(buffer);
    }
}
