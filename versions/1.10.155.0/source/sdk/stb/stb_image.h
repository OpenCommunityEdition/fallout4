#pragma once

struct stbi__context;

struct stbi_io_callbacks {
    int (*read)(void *, char *, int);  // 0x0
    void (*skip)(void *, int);  // 0x8
    int (*eof)(void *);  // 0x10
};

struct stbi__context {
    unsigned int img_x;  // 0x0
    unsigned int img_y;  // 0x4
    int img_n;  // 0x8
    int img_out_n;  // 0xc
    stbi_io_callbacks io;  // 0x10
    void * io_user_data;  // 0x28
    int read_from_callbacks;  // 0x30
    int buflen;  // 0x34
    unsigned char buffer_start[128];  // 0x38
    unsigned char * img_buffer;  // 0xb8
    unsigned char * img_buffer_end;  // 0xc0
    unsigned char * img_buffer_original;  // 0xc8
};

struct stbi__zhuffman {
    unsigned short fast[512];  // 0x0
    unsigned short firstcode[16];  // 0x400
    int maxcode[17];  // 0x420
    unsigned short firstsymbol[16];  // 0x464
    unsigned char size[288];  // 0x484
    unsigned short value[288];  // 0x5a4
};

struct stbi__zbuf {
    unsigned char * zbuffer;  // 0x0
    unsigned char * zbuffer_end;  // 0x8
    int num_bits;  // 0x10
    unsigned int code_buffer;  // 0x14
    char * zout;  // 0x18
    char * zout_start;  // 0x20
    char * zout_end;  // 0x28
    int z_expandable;  // 0x30
    stbi__zhuffman z_length;  // 0x34
    stbi__zhuffman z_distance;  // 0x818
};

struct stbi__pngchunk {
    unsigned int length;  // 0x0
    unsigned int type;  // 0x4
};

struct stbi__png {
    stbi__context * s;  // 0x0
    unsigned char * idata;  // 0x8
    unsigned char * expanded;  // 0x10
    unsigned char * out;  // 0x18
};
