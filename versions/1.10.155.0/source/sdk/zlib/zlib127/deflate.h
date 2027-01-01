#pragma once

struct ct_data_s;
struct static_tree_desc_s;

struct ct_data_s {
    union {
        unsigned short freq;
        unsigned short code;
    } fc;
    union {
        unsigned short dad;
        unsigned short len;
    } dl;
};

struct tree_desc_s {
    ct_data_s * dyn_tree;  // 0x0
    int max_code;  // 0x8
    static_tree_desc_s * stat_desc;  // 0x10
};
