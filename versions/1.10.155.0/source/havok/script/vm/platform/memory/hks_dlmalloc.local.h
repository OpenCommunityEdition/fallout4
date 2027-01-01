#pragma once

namespace hkbInternal { namespace hks { namespace dlmalloc { struct malloc_chunk; struct malloc_segment; struct malloc_tree_chunk; }}}

namespace hkbInternal {

namespace hks {

namespace dlmalloc {

struct malloc_chunk {
    unsigned __int64 prev_foot;  // 0x0
    unsigned __int64 head;  // 0x8
    hkbInternal::hks::dlmalloc::malloc_chunk * fd;  // 0x10
    hkbInternal::hks::dlmalloc::malloc_chunk * bk;  // 0x18
};

struct malloc_tree_chunk {
    unsigned __int64 prev_foot;  // 0x0
    unsigned __int64 head;  // 0x8
    hkbInternal::hks::dlmalloc::malloc_tree_chunk * fd;  // 0x10
    hkbInternal::hks::dlmalloc::malloc_tree_chunk * bk;  // 0x18
    hkbInternal::hks::dlmalloc::malloc_tree_chunk * child[2];  // 0x20
    hkbInternal::hks::dlmalloc::malloc_tree_chunk * parent;  // 0x30
    unsigned int index;  // 0x38
};

struct malloc_segment {
    char * base;  // 0x0
    unsigned __int64 size;  // 0x8
    hkbInternal::hks::dlmalloc::malloc_segment * next;  // 0x10
    unsigned int sflags;  // 0x18
};

struct malloc_state {
    unsigned int smallmap;  // 0x0
    unsigned int treemap;  // 0x4
    unsigned __int64 dvsize;  // 0x8
    unsigned __int64 topsize;  // 0x10
    char * least_addr;  // 0x18
    hkbInternal::hks::dlmalloc::malloc_chunk * dv;  // 0x20
    hkbInternal::hks::dlmalloc::malloc_chunk * top;  // 0x28
    unsigned __int64 trim_check;  // 0x30
    unsigned __int64 release_checks;  // 0x38
    unsigned __int64 magic;  // 0x40
    hkbInternal::hks::dlmalloc::malloc_chunk * smallbins[66];  // 0x48
    hkbInternal::hks::dlmalloc::malloc_tree_chunk * treebins[32];  // 0x258
    unsigned __int64 footprint;  // 0x358
    unsigned __int64 max_footprint;  // 0x360
    unsigned int mflags;  // 0x368
    hkbInternal::hks::dlmalloc::malloc_segment seg;  // 0x370
    void * (*hksAllocator)(void *, void *, unsigned __int64, unsigned __int64);  // 0x390
    void * hksAllocatorUserdata;  // 0x398
    void * hksBase;  // 0x3a0
    unsigned __int64 hksCurrentSize;  // 0x3a8
    unsigned __int64 hks_size;  // 0x3b0
    unsigned __int64 (*hksOutOfMemory)(void *, unsigned __int64);  // 0x3b8
    unsigned int hksLowMemoryWarningPercent;  // 0x3c0
    void (*hksLowMemoryWarn)(void *, unsigned __int64, unsigned __int64);  // 0x3c8
};

struct malloc_params {
    volatile unsigned __int64 magic;  // 0x0
    unsigned __int64 page_size;  // 0x8
    unsigned __int64 granularity;  // 0x10
    unsigned __int64 mmap_threshold;  // 0x18
    unsigned __int64 trim_threshold;  // 0x20
    unsigned int default_mflags;  // 0x28
};

}  // namespace dlmalloc

}  // namespace hks

}  // namespace hkbInternal
