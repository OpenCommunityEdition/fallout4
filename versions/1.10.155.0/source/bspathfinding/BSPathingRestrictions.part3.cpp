#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x142562230
// BSPathingRestrictions::Write   bspathingrestrictions.cpp:24
namespace f4m_142562240 {
struct BSFixedString;

// src: PDB 1.10.155
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// src: PDB 1.10.155
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t m_uiRefCount;
};

// src: PDB 1.10.155
struct BSPathingStreamWrite {
    virtual bool DoWrite(const BSFixedString* value) = 0;
    virtual bool DoWrite_2(float value) = 0;
    virtual bool DoWrite_3(uint64_t value) = 0;
    virtual bool DoWrite_4(int64_t value) = 0;
    virtual bool DoWrite_5(uint32_t value) = 0;
};

struct BSPathingAvoidNode;

// src: PDB 1.10.155
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

extern void BSPathingAvoidNode_Write(BSPathingAvoidNode* node, BSPathingStreamWrite* arStream);
extern void BSPathingSearchAreaRestrictions_Write(BSPathingSearchAreaRestrictions* area, BSPathingStreamWrite* arStream);

// BSPathingRestrictions::Write  // src: PDB 1.10.155
void BSPathingRestrictions_Write(BSPathingRestrictions* restrictions, BSPathingStreamWrite* arStream)
{
    __int64 byteOffset = 0;
    uint32_t count;

    if (restrictions->spAvoidNodeArray != nullptr)
        count = restrictions->spAvoidNodeArray->size;
    else
        count = 0;

    arStream->DoWrite_5(count);

    if (count != 0) {
        size_t remaining = count;
        do {
            BSPathingAvoidNode* node = (BSPathingAvoidNode*)((char*)restrictions->spAvoidNodeArray->data + byteOffset);
            BSPathingAvoidNode_Write(node, arStream);
            byteOffset += 36;
            --remaining;
        } while (remaining != 0);
    }

    BSPathingSearchAreaRestrictions_Write(&restrictions->AreaRestrictions, arStream);
}
}   // namespace f4m_142562240

// @f4 0x1425623d0
// NiPointer<BSPathingAvoidNodeArray>::operator=   nismartpointer.h:155
namespace f4m_1425623e0 {
struct Counted_1425623e0 {
    char unused0[0x18];
    volatile long refCount;
};

void BSTArrayRefCounted_DecRefCount(Counted_1425623e0* object);  // drops one reference

// Assigns a reference-counted pointer to the holder: takes a reference on the new object and drops the old one;
// returns the holder.
Counted_1425623e0** NiPointer_op_assign(Counted_1425623e0** holder, Counted_1425623e0* object)
{
    Counted_1425623e0* old = *holder;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        *holder = object;
        if (old) {
            BSTArrayRefCounted_DecRefCount(old);
        }
    }
    return holder;
}
}   // namespace f4m_1425623e0
