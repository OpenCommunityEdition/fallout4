#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <string.h>

// @f4 0x14203e7a0
// Scaleform::HashSetBase<Scaleform::Thread *,Scaleform::ThreadList::ThreadHashOp,Scaleform::ThreadList::ThreadHashOp,Scaleform::AllocatorGH<Scaleform::Thread *,2>,Scaleform::HashsetCachedEntry<Scaleform   sf_hash.h:741
namespace f4m_14203e7b0 {
// src: PC_PDB_2019 0x14203e7b0

extern void Scaleform_HashSetBase_setRawCapacity(void* self, void* out, unsigned long long newCap);

struct Bucket_14203e7b0 {
    unsigned long long next;
    unsigned long long key;
    unsigned long long val;
};

struct Table_14203e7b0 {
    unsigned long long count;
    unsigned long long mask;
    Bucket_14203e7b0 buckets[1];
};

struct Hash_14203e7b0 {
    Table_14203e7b0* tab;
};

void fn_14203e7b0(Hash_14203e7b0* self, void* out, unsigned long long* val, unsigned long long hash) {
    Table_14203e7b0* t = self->tab;
    if (!t) {
        Scaleform_HashSetBase_setRawCapacity(self, out, 8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        Scaleform_HashSetBase_setRawCapacity(self, out, t->mask * 2 + 2);
    }
    t = self->tab;
    hash &= t->mask;
    self->tab->count++;
    t = self->tab;
    Bucket_14203e7b0* b = &t->buckets[hash];
    unsigned long long next = b->next;
    unsigned long long v;
    if (next == (unsigned long long)-2) {
        b->next = (unsigned long long)-1;
        v = *val;
    } else {
        unsigned long long mask = t->mask;
        unsigned long long idx = hash;
        do {
            idx = (idx + 1) & mask;
        } while (t->buckets[idx].next != (unsigned long long)-2);
        Bucket_14203e7b0* freeB = &t->buckets[idx];
        if (b->key == hash) {
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            v = *val;
            b->next = idx;
        } else {
            unsigned long long prev = b->key;
            Bucket_14203e7b0* p = &t->buckets[prev];
            while (p->next != hash) {
                prev = p->next;
                p = &t->buckets[prev];
            }
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            p->next = idx;
            v = *val;
            b->next = (unsigned long long)-1;
        }
    }
    b->key = hash;
    b->val = v;
}
}   // namespace f4m_14203e7b0
