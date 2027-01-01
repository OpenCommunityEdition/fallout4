#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x1417faca0
// hkContentPredicate::findPredicate   hkcontentpredicate.cpp:21
namespace f4m_1417facb0 {
extern uint64_t hkContentPredicate_m_head;

short * hkContentPredicate_findPredicate(short argument1)
{
  short *value1;

  value1 = (short *)hkContentPredicate_m_head;
  while( true ) {
    if (value1 == (short *)0x0) {
      return (short *)0x0;
    }
    if (*value1 == argument1) break;
    value1 = *(short **)(value1 + 0xc);
  }
  return value1;
}
}   // namespace f4m_1417facb0

// @f4 0x1417facd0
// hkContentPredicate::mergePredicateList   hkcontentpredicate.cpp:34
namespace f4m_1417face0 {
struct Object;

struct Object
{
    uint16_t m0; // +0x0
    char pad2[0x16];
    void* m18; // +0x18
};

extern void* volatile hkContentPredicate_m_head;
void* hkContentPredicate_findPredicate(uint64_t) throw();

void hkContentPredicate_mergePredicateList(void* apArg1)
{
    if (0 != apArg1)
    {
        void* head = hkContentPredicate_m_head;
        Object* cur = (Object*)apArg1;
        void* next;
        do
        {
            next = cur->m18;
            if (0 == hkContentPredicate_findPredicate((&cur->m0)[0]))
            {
                (&cur->m18)[0] = head;
                head = hkContentPredicate_m_head;
                hkContentPredicate_m_head = head;
            }
            cur = (Object*)next;
        } while (next);
    }
}
}   // namespace f4m_1417face0
