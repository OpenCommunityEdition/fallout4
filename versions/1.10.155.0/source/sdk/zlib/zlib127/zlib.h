#pragma once

struct internal_state;

struct z_stream_s {
    unsigned char * next_in;  // 0x0
    unsigned int avail_in;  // 0x8
    unsigned long total_in;  // 0xc
    unsigned char * next_out;  // 0x10
    unsigned int avail_out;  // 0x18
    unsigned long total_out;  // 0x1c
    char * msg;  // 0x20
    internal_state * state;  // 0x28
    void * (*zalloc)(void *, unsigned int, unsigned int);  // 0x30
    void (*zfree)(void *, void *);  // 0x38
    void * opaque;  // 0x40
    int data_type;  // 0x48
    unsigned long adler;  // 0x4c
    unsigned long reserved;  // 0x50
};

struct gz_header_s {
    int text;  // 0x0
    unsigned long time;  // 0x4
    int xflags;  // 0x8
    int os;  // 0xc
    unsigned char * extra;  // 0x10
    unsigned int extra_len;  // 0x18
    unsigned int extra_max;  // 0x1c
    unsigned char * name;  // 0x20
    unsigned int name_max;  // 0x28
    unsigned char * comment;  // 0x30
    unsigned int comm_max;  // 0x38
    int hcrc;  // 0x3c
    int done;  // 0x40
};

struct internal_state {
    int dummy;  // 0x0
};
