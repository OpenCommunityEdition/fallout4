#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <new>


// 1.10.163: 0x142621200
namespace f4m_142621200 {
// One entry of the array walked by FUN_142621200: a reference-counted block whose
// first three pointers are cleared once its payload has been released.  src: reasoned name
struct Entry
{
    void* m_pPayload;       // +0x00
    void* m_pUnknown08;     // +0x08
    void* m_pUnknown10;     // +0x10
    uint8_t m_unknown18[0x160];
};

// Releases the payload of one entry.  src: reasoned name
extern "C" void (*DAT_1465a34c0)(void*);

// Releases the payloads of an array of entries.  src: reasoned name
void FUN_142621200(Entry* first, Entry* last)
{
    for (Entry* entry = first; entry != last; ++entry)
    {
        if (entry != NULL && entry->m_pPayload != NULL)
        {
            DAT_1465a34c0(entry->m_pPayload);
            entry->m_pPayload = NULL;
            entry->m_pUnknown08 = NULL;
            entry->m_pUnknown10 = NULL;
        }
    }
}
}   // namespace f4m_142621200

// 1.10.163: 0x142621260
namespace f4m_142621260 {
struct BufferOwner
{
    char* begin;
    char* end;
    char* capacityEnd;

    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }

    static void (*DAT_1465a34c0)(void*);
};

void FUN_142621260(char* first, char* last)
{
    const size_t recordSize = 0x178;
    for (; first != last; first += recordSize)
    {
        BufferOwner* buffer = reinterpret_cast<BufferOwner*>(first);
        if (buffer)
            buffer->Release();
    }
}
}   // namespace f4m_142621260

// 1.10.163: 0x1426212d0
namespace f4m_1426212d0 {
struct _Vec_1426212d0 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_1426212d0 {
    _Vec_1426212d0 a;
    uint8_t pad18[0x58];
    _Vec_1426212d0 b;
    uint8_t pad_tail[0x138];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_1426212d0(_Vec_1426212d0* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_1426212d0(_Elem_1426212d0* e) {
    if (e) {
        ClearVec_1426212d0(&e->b);
        ClearVec_1426212d0(&e->a);
    }
}

// Destroys vector pairs across [0x70] stride 0x1c0.
// src: reasoned name
void DestroyRange_1426212d0(_Elem_1426212d0* first, _Elem_1426212d0* last) {
    for (; first != last; ++first) {
        DestroyElem_1426212d0(first);
    }
}
}   // namespace f4m_1426212d0

// 1.10.163: 0x1426215d0
namespace f4m_1426215d0 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426215d0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[0x1a];
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
};

extern "C" void FUN_1426215d0(FUN_1426215d0_Struct* self, void* param_rdx, FUN_1426215d0_Struct* param_r8)
{
    if (param_r8 == nullptr)
        return;

    uint64_t ptr = param_r8->unkF0;
    if (ptr != 0)
    {
        DAT_1465a34c0(reinterpret_cast<void*>(ptr));
        param_r8->unkF0 = 0;
        param_r8->unkF8 = 0;
        param_r8->unk100 = 0;
    }

    uint64_t ptr2 = param_r8->unk08;
    if (ptr2 != 0)
    {
        DAT_1465a34c0(reinterpret_cast<void*>(ptr2));
        param_r8->unk08 = 0;
        param_r8->unk10 = 0;
        param_r8->unk18 = 0;
    }
}
}   // namespace f4m_1426215d0

// 1.10.163: 0x142621680
namespace f4m_142621680 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_142621680_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

extern "C" void FUN_142621680(FUN_142621680_Struct* self, void* param_rdx, FUN_142621680_Struct* param_r8)
{
    if (param_r8 == nullptr)
        return;

    void* p70 = reinterpret_cast<void*>(param_r8->unk70);
    if (p70 != nullptr)
    {
        DAT_1465a34c0(p70);
        param_r8->unk70 = 0;
        param_r8->unk78 = 0;
        param_r8->unk80 = 0;
    }

    void* p00 = reinterpret_cast<void*>(param_r8->unk00);
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        param_r8->unk00 = 0;
        param_r8->unk08 = 0;
        param_r8->unk10 = 0;
    }
}
}   // namespace f4m_142621680

// 1.10.163: 0x142621780
namespace f4m_142621780 {
extern "C" void* DAT_1465a34c0;

struct Cls_142621780 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrf0;
    void* ptrf8;
    void* ptr100;
};

extern "C" void FUN_142621780(Cls_142621780* self, Cls_142621780* obj)
{
    if (obj == nullptr) {
        return;
    }
    void* p = obj->ptrf0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        obj->ptrf0 = nullptr;
        obj->ptrf8 = nullptr;
        obj->ptr100 = nullptr;
    }
    void* q = obj->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        obj->ptr08 = nullptr;
        obj->ptr10 = nullptr;
        obj->ptr18 = nullptr;
    }
}
}   // namespace f4m_142621780

// 1.10.163: 0x1426217f0
namespace f4m_1426217f0 {
extern "C" void* DAT_1465a34c0;

struct Cls_142621780 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrf0;
    void* ptrf8;
    void* ptr100;
};

extern "C" void FUN_1426217f0(Cls_142621780* self, Cls_142621780* obj)
{
    if (obj == nullptr) {
        return;
    }
    void* p = obj->ptrf0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        obj->ptrf0 = nullptr;
        obj->ptrf8 = nullptr;
        obj->ptr100 = nullptr;
    }
    void* q = obj->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        obj->ptr08 = nullptr;
        obj->ptr10 = nullptr;
        obj->ptr18 = nullptr;
    }
}
}   // namespace f4m_1426217f0

// 1.10.163: 0x1426218e0
namespace f4m_1426218e0 {
// The heap release routine reached through this global slot.
extern unsigned __int64 DAT_1465a34c0;

// A heap block owned by the object: the allocation plus its bookkeeping.
struct OwnedBlock
{
    void* data;
    unsigned __int64 count;
    unsigned __int64 capacity;
};

struct OwnerObject
{
    OwnedBlock primary;                // 0x000
    char pad_18[0x58];                 // 0x018
    OwnedBlock secondary;              // 0x070
};

// Clears both owned blocks; a null object is ignored.
void FUN_1426218e0(void* a1, OwnerObject* self)
{
    if (self != nullptr)
    {
        if (self->secondary.data != nullptr)
        {
            ((void (*)(void*))DAT_1465a34c0)(self->secondary.data);
            self->secondary.data = nullptr;
            self->secondary.count = 0;
            self->secondary.capacity = 0;
        }
        if (self->primary.data != nullptr)
        {
            ((void (*)(void*))DAT_1465a34c0)(self->primary.data);
            self->primary.data = nullptr;
            self->primary.count = 0;
            self->primary.capacity = 0;
        }
    }
}
}   // namespace f4m_1426218e0

// 1.10.163: 0x142621940
namespace f4m_142621940 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_142621940 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_142621940 {
    _Vec_142621940 a;
    uint8_t pad18[0x58];
    _Vec_142621940 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_142621940(void* unused, _Pair_142621940* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_142621940
