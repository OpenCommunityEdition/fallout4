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

typedef malloc_chunk mchunk;
typedef malloc_chunk * mchunkptr;
typedef malloc_chunk * sbinptr;
typedef malloc_tree_chunk * tchunkptr;
typedef malloc_tree_chunk * tbinptr;
typedef malloc_segment * msegmentptr;
typedef malloc_state * mstate;
typedef unsigned int bindex_t;
typedef unsigned int binmap_t;
typedef unsigned int flag_t;

// The macros of Doug Lea's malloc 2.8.4, as it is configured here: only mspaces, no locks, no footers and no checks.
#define MAX_SIZE_T (~static_cast<size_t>(0))
#define MALLOC_ALIGNMENT static_cast<size_t>(8U)
#define DEFAULT_MMAP_THRESHOLD static_cast<size_t>(0x40000)
#define DEFAULT_TRIM_THRESHOLD static_cast<size_t>(0x200000)
#define MAX_RELEASE_CHECK_RATE 4095

#define SIZE_T_SIZE (sizeof(size_t))
#define SIZE_T_BITSIZE (sizeof(size_t) << 3)
#define SIZE_T_ONE static_cast<size_t>(1)
#define SIZE_T_TWO static_cast<size_t>(2)
#define TWO_SIZE_T_SIZES (SIZE_T_SIZE << 1)
#define FOUR_SIZE_T_SIZES (SIZE_T_SIZE << 2)
#define SIX_SIZE_T_SIZES (FOUR_SIZE_T_SIZES + TWO_SIZE_T_SIZES)
#define CHUNK_ALIGN_MASK (MALLOC_ALIGNMENT - SIZE_T_ONE)
#define align_offset(A) ((((size_t)(A) & CHUNK_ALIGN_MASK) == 0) ? 0 : ((MALLOC_ALIGNMENT - ((size_t)(A) & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK))

#define MFAIL ((void *)(MAX_SIZE_T))
#define CMFAIL ((char *)(MFAIL))

// Chunks. The head holds the size and whether the chunk and the one before it are in use.
#define MCHUNK_SIZE (sizeof(mchunk))
#define CHUNK_OVERHEAD (SIZE_T_SIZE)
#define MMAP_CHUNK_OVERHEAD (TWO_SIZE_T_SIZES)
#define MMAP_FOOT_PAD (FOUR_SIZE_T_SIZES)
#define MIN_CHUNK_SIZE ((MCHUNK_SIZE + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define chunk2mem(p) ((void *)((char *)(p) + TWO_SIZE_T_SIZES))
#define mem2chunk(mem) ((mchunkptr)((char *)(mem) - TWO_SIZE_T_SIZES))
#define align_as_chunk(A) (mchunkptr)((A) + align_offset(chunk2mem(A)))
#define MAX_REQUEST ((0 - MIN_CHUNK_SIZE) << 2)
#define MIN_REQUEST (MIN_CHUNK_SIZE - CHUNK_OVERHEAD - SIZE_T_ONE)
#define pad_request(req) (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define request2size(req) (((req) < MIN_REQUEST) ? MIN_CHUNK_SIZE : pad_request(req))
#define PINUSE_BIT (SIZE_T_ONE)
#define CINUSE_BIT (SIZE_T_TWO)
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)
#define FLAG_BITS static_cast<size_t>(7)
#define FENCEPOST_HEAD (INUSE_BITS | SIZE_T_SIZE)
#define cinuse(p) ((p)->head & CINUSE_BIT)
#define pinuse(p) ((p)->head & PINUSE_BIT)
#define is_inuse(p) (((p)->head & INUSE_BITS) != PINUSE_BIT)
#define is_mmapped(p) (((p)->head & INUSE_BITS) == 0)
#define chunksize(p) ((p)->head & ~(FLAG_BITS))
#define clear_pinuse(p) ((p)->head &= ~PINUSE_BIT)
#define chunk_plus_offset(p, s) ((mchunkptr)(((char *)(p)) + (s)))
#define chunk_minus_offset(p, s) ((mchunkptr)(((char *)(p)) - (s)))
#define next_chunk(p) ((mchunkptr)(((char *)(p)) + ((p)->head & ~FLAG_BITS)))
#define set_foot(p, s) (((mchunkptr)((char *)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) ((p)->head = (s | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))
#define overhead_for(p) (is_mmapped(p) ? MMAP_CHUNK_OVERHEAD : CHUNK_OVERHEAD)
#define leftmost_child(t) ((t)->child[0] != 0 ? (t)->child[0] : (t)->child[1])
#define set_inuse(p, s) ((p)->head = (((p)->head & PINUSE_BIT) | s | CINUSE_BIT), ((mchunkptr)(((char *)(p)) + (s)))->head |= PINUSE_BIT)
#define set_inuse_and_pinuse(p, s) ((p)->head = (s | PINUSE_BIT | CINUSE_BIT), ((mchunkptr)(((char *)(p)) + (s)))->head |= PINUSE_BIT)
#define set_size_and_pinuse_of_inuse_chunk(p, s) ((p)->head = (s | PINUSE_BIT | CINUSE_BIT))

// Segments, and the flags of a space
#define USE_MMAP_BIT 1U
#define USE_NONCONTIGUOUS_BIT 4U
#define EXTERN_BIT 8U
#define is_mmapped_segment(S) ((S)->sflags & USE_MMAP_BIT)
#define is_extern_segment(S) ((S)->sflags & EXTERN_BIT)
#define segment_holds(S, A) ((char *)(A) >= S->base && (char *)(A) < S->base + S->size)
#define is_initialized(M) ((M)->top != 0)
#define use_mmap(M) ((M)->mflags & USE_MMAP_BIT)
#define disable_contiguous(M) ((M)->mflags |= USE_NONCONTIGUOUS_BIT)
#define should_trim(M, s) ((s) > (M)->trim_check)
#define granularity_align(S) (((S) + (mparams.granularity - SIZE_T_ONE)) & ~(mparams.granularity - SIZE_T_ONE))
#define TOP_FOOT_SIZE (align_offset(chunk2mem(0)) + pad_request(sizeof(malloc_segment)) + MIN_CHUNK_SIZE)
#define SYS_ALLOC_PADDING (TOP_FOOT_SIZE + MALLOC_ALIGNMENT)
#define ensure_initialization() (void)(mparams.magic != 0 || init_mparams())

// Bins: small chunks by their exact size, large ones in trees.
#define NSMALLBINS (32U)
#define NTREEBINS (32U)
#define SMALLBIN_SHIFT (3U)
#define TREEBIN_SHIFT (8U)
#define MIN_LARGE_SIZE (SIZE_T_ONE << TREEBIN_SHIFT)
#define MAX_SMALL_SIZE (MIN_LARGE_SIZE - SIZE_T_ONE)
#define MAX_SMALL_REQUEST (MAX_SMALL_SIZE - CHUNK_ALIGN_MASK - CHUNK_OVERHEAD)
#define is_small(s) (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s) ((bindex_t)((s) >> SMALLBIN_SHIFT))
#define small_index2size(i) ((i) << SMALLBIN_SHIFT)
#define smallbin_at(M, i) ((sbinptr)((char *)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i) (&((M)->treebins[i]))
#define compute_tree_index(S, I) \
    { \
        size_t X = S >> TREEBIN_SHIFT; \
        if (X == 0) { \
            I = 0; \
        } else if (X > 0xffff) { \
            I = NTREEBINS - 1; \
        } else { \
            unsigned int K; \
            _BitScanReverse((unsigned long *)&K, (unsigned long)X); \
            I = (bindex_t)((K << 1) + ((S >> (K + (TREEBIN_SHIFT - 1)) & 1))); \
        } \
    }
#define leftshift_for_tree_index(i) ((i == NTREEBINS - 1) ? 0 : ((SIZE_T_BITSIZE - SIZE_T_ONE) - (((i) >> 1) + TREEBIN_SHIFT - 2)))
#define idx2bit(i) ((binmap_t)(1) << (i))
#define mark_smallmap(M, i) ((M)->smallmap |= idx2bit(i))
#define clear_smallmap(M, i) ((M)->smallmap &= ~idx2bit(i))
#define smallmap_is_marked(M, i) ((M)->smallmap & idx2bit(i))
#define mark_treemap(M, i) ((M)->treemap |= idx2bit(i))
#define clear_treemap(M, i) ((M)->treemap &= ~idx2bit(i))
#define treemap_is_marked(M, i) ((M)->treemap & idx2bit(i))
#define least_bit(x) ((x) & (0 - (x)))
#define left_bits(x) ((x << 1) | (0 - (x << 1)))
#define compute_bit2idx(X, I) \
    { \
        unsigned int J; \
        _BitScanForward((unsigned long *)&J, X); \
        I = (bindex_t)J; \
    }

#define insert_small_chunk(M, P, S) \
    { \
        bindex_t I = small_index(S); \
        mchunkptr B = smallbin_at(M, I); \
        mchunkptr F = B; \
        if (!smallmap_is_marked(M, I)) \
            mark_smallmap(M, I); \
        else \
            F = B->fd; \
        B->fd = P; \
        F->bk = P; \
        P->fd = F; \
        P->bk = B; \
    }

#define unlink_small_chunk(M, P, S) \
    { \
        mchunkptr F = P->fd; \
        mchunkptr B = P->bk; \
        bindex_t I = small_index(S); \
        if (F == B) { \
            clear_smallmap(M, I); \
        } else { \
            F->bk = B; \
            B->fd = F; \
        } \
    }

#define unlink_first_small_chunk(M, B, P, I) \
    { \
        mchunkptr F = P->fd; \
        if (B == F) { \
            clear_smallmap(M, I); \
        } else { \
            B->fd = F; \
            F->bk = B; \
        } \
    }

// The designated victim is the remainder that the last small request has left.
#define replace_dv(M, P, S) \
    { \
        size_t DVS = M->dvsize; \
        if (DVS != 0) { \
            mchunkptr DV = M->dv; \
            insert_small_chunk(M, DV, DVS); \
        } \
        M->dvsize = S; \
        M->dv = P; \
    }

#define insert_large_chunk(M, X, S) \
    { \
        tbinptr * H; \
        bindex_t I; \
        compute_tree_index(S, I); \
        H = treebin_at(M, I); \
        X->index = I; \
        X->child[0] = X->child[1] = 0; \
        if (!treemap_is_marked(M, I)) { \
            mark_treemap(M, I); \
            *H = X; \
            X->parent = (tchunkptr)H; \
            X->fd = X->bk = X; \
        } else { \
            tchunkptr T = *H; \
            size_t K = S << leftshift_for_tree_index(I); \
            for (;;) { \
                if (chunksize(T) != S) { \
                    tchunkptr * C = &(T->child[(K >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1]); \
                    K <<= 1; \
                    if (*C != 0) { \
                        T = *C; \
                    } else { \
                        *C = X; \
                        X->parent = T; \
                        X->fd = X->bk = X; \
                        break; \
                    } \
                } else { \
                    tchunkptr F = T->fd; \
                    T->fd = F->bk = X; \
                    X->fd = F; \
                    X->bk = T; \
                    X->parent = 0; \
                    break; \
                } \
            } \
        } \
    }

#define unlink_large_chunk(M, X) \
    { \
        tchunkptr XP = X->parent; \
        tchunkptr R; \
        if (X->bk != X) { \
            tchunkptr F = X->fd; \
            R = X->bk; \
            F->bk = R; \
            R->fd = F; \
        } else { \
            tchunkptr * RP; \
            if (((R = *(RP = &(X->child[1]))) != 0) || ((R = *(RP = &(X->child[0]))) != 0)) { \
                tchunkptr * CP; \
                while ((*(CP = &(R->child[1])) != 0) || (*(CP = &(R->child[0])) != 0)) \
                    R = *(RP = CP); \
                *RP = 0; \
            } \
        } \
        if (XP != 0) { \
            tbinptr * H = treebin_at(M, X->index); \
            if (X == *H) { \
                if ((*H = R) == 0) \
                    clear_treemap(M, X->index); \
            } else { \
                if (XP->child[0] == X) \
                    XP->child[0] = R; \
                else \
                    XP->child[1] = R; \
            } \
            if (R != 0) { \
                tchunkptr C0, C1; \
                R->parent = XP; \
                if ((C0 = X->child[0]) != 0) { \
                    R->child[0] = C0; \
                    C0->parent = R; \
                } \
                if ((C1 = X->child[1]) != 0) { \
                    R->child[1] = C1; \
                    C1->parent = R; \
                } \
            } \
        } \
    }

#define insert_chunk(M, P, S) \
    if (is_small(S)) { \
        insert_small_chunk(M, P, S) \
    } else { \
        tchunkptr TP = (tchunkptr)(P); \
        insert_large_chunk(M, TP, S); \
    }

#define unlink_chunk(M, P, S) \
    if (is_small(S)) { \
        unlink_small_chunk(M, P, S) \
    } else { \
        tchunkptr TP = (tchunkptr)(P); \
        unlink_large_chunk(M, TP); \
    }

void * hks_mmap(malloc_state *, unsigned __int64);
int hks_unmap(malloc_state *, void *, unsigned __int64);
void * hks_create_mspace_with_base(void *, unsigned __int64, int);
unsigned __int64 hks_destroy_mspace(void *);
void * hks_mspace_realloc(void *, void *, unsigned __int64);
static void * hks_mspace_malloc(void *, unsigned __int64);
static void hks_mspace_free(void *, void *);

}  // namespace dlmalloc

}  // namespace hks

}  // namespace hkbInternal
