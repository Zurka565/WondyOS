struct ELFHeader {
    unsigned char e_ident[16];
    unsigned short e_type, e_machine;
    unsigned int e_version, e_entry, e_phoff, e_shoff, e_flags;
    unsigned short e_ehsize, e_phentsize, e_phnum, e_shentsize, e_shnum, e_shstrndx;
};

extern "C" unsigned int load_elf_header(unsigned char* data) {
    ELFHeader* header = (ELFHeader*)data;
    if (header->e_ident[0] != 0x7F || header->e_ident[1] != 'E') return 0;
    return header->e_entry;
}
