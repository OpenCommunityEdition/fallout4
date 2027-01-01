#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a7d910
// hkAlgorithm::_sortList   hksort.cpp:12
namespace f4m_141a7d920 {
// src: PC_PDB_2019 0x141a7d920

struct ListNode_141a7d920 {
    ListNode_141a7d920* next;
};

ListNode_141a7d920* target_141a7d920(ListNode_141a7d920* list) {
    if (!list) {
        return nullptr;
    }
    int insize = 1;
    for (;;) {
        ListNode_141a7d920* p = list;
        int nmerges = 0;
        list = nullptr;
        ListNode_141a7d920** tail = &list;
        while (p) {
            ++nmerges;
            ListNode_141a7d920* q = p;
            int psize = 0;
            while (psize < insize && q) {
                q = q->next;
                ++psize;
            }
            int qsize = insize;
            while (psize > 0 && qsize > 0 && q) {
                ListNode_141a7d920* e;
                if (p <= q) {
                    e = p;
                    p = p->next;
                    --psize;
                } else {
                    e = q;
                    q = q->next;
                    --qsize;
                }
                *tail = e;
                tail = &e->next;
            }
            while (psize > 0) {
                *tail = p;
                tail = &p->next;
                p = p->next;
                --psize;
            }
            while (qsize > 0 && q) {
                *tail = q;
                tail = &q->next;
                q = q->next;
                --qsize;
            }
            p = q;
        }
        *tail = nullptr;
        if (nmerges <= 1) {
            return list;
        }
        insize *= 2;
    }
}
}   // namespace f4m_141a7d920
