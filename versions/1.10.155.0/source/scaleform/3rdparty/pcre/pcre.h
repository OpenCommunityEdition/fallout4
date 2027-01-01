#pragma once

struct pcre_extra {
    unsigned long flags;  // 0x0
    void * study_data;  // 0x8
    unsigned long match_limit;  // 0x10
    void * callout_data;  // 0x18
    const unsigned char * tables;  // 0x20
    unsigned long match_limit_recursion;  // 0x28
    unsigned char ** mark;  // 0x30
    void * executable_jit;  // 0x38
};
