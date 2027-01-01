#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdarg.h>
#include <stdio.h>
#include <new>
#include <stdint.h>
#include <utility>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140ce9b60
// BGSSaveLoadHistory::BGSSaveLoadHistory   bgssaveloadhistory.cpp:20
namespace f4m_140ce9b70 {
void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(char*);
void BSTArrayBase_SetAllocSize(char*, void*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c4a948[];
extern uint8_t DAT_143789ab0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BGSSaveLoadHistory_ctor(char* arg0)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    BSTArrayHeapAllocator_ctor();
    BSTArrayBase_ctor((arg0 + 0x10));
    uint8_t value3 = DAT_143789ab0;
    if (value3 != 0) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
        out1.f0 = DAT_142c4a948;
        out1.f8 = arg0;
        BSTArrayBase_SetAllocSize((arg0 + 0x10), &out1, value4, 0x40, 0x8);
    }
    return arg0;
}
}   // namespace f4m_140ce9b70

// @f4 0x140ce9bd0
// BGSSaveLoadHistory::~BGSSaveLoadHistory   bgssaveloadhistory.cpp:26
namespace f4m_140ce9be0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An array whose elements need their own teardown.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ClearArrayOfArrays_f(bool freeMemory);
    void BGSSaveLoadHistory_dtor();
};

// Destroys every element, frees the block and tears down both array bases.
void ElementArray::BGSSaveLoadHistory_dtor()
{
    ClearArrayOfArrays_f(true);
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ce9be0

// @f4 0x140ce9c30
// BGSSaveLoadHistory::AddNote   bgssaveloadhistory.cpp:38
namespace f4m_140ce9c40 {
void BGSSaveLoadHistory_AddNoteVarArgs(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BGSSaveLoadHistory_AddNoteVarArgs: it packs its arguments into a va_list and forwards them).
void BGSSaveLoadHistory_AddNote(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BGSSaveLoadHistory_AddNoteVarArgs(target, format, args);
    va_end(args);
}
}   // namespace f4m_140ce9c40

// @f4 0x140ce9e00
// BGSSaveLoadHistory::Load   bgssaveloadhistory.cpp:86
namespace f4m_140ce9e10 {
class BGSLoadGameBuffer;
class BGSSaveLoadFile;
class BGSSaveLoadHistory;
class BGSLoadGameBuffer {
public:
    void Load(BGSSaveLoadFile *);
    char * LoadStringA(char *);
    void LoadDataEndian(void *, unsigned int, unsigned int);
};
class BGSSaveLoadHistory {
public:
    void Load(BGSSaveLoadFile * apFile);
};

extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c4a948;
uint8_t BGSLoadGameBuffer_ctor(uint8_t *);
void BGSLoadGameBuffer_dtor(uint8_t *);

uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);
bool BSTArrayBase_SetAllocSize(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);

inline uint32_t acc_8_1(uint8_t *r) { return *(uint32_t *)(r + 8); }

// src: PC_PDB_2019 0x140ce9e10
void BGSSaveLoadHistory::Load(BGSSaveLoadFile * apFile)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apFile;
    uint64_t *v1;
    uint32_t v2;
    char *v3;
    uint32_t v4;
    uint32_t home_8;
    struct { uint8_t **f0; uint8_t *f1; } m_s58;
    uint8_t s48[48];

    BGSLoadGameBuffer_ctor(s48);
    ((BGSLoadGameBuffer *)(s48))->Load((BGSSaveLoadFile *)(a1));
    home_8 = 0;
    ((BGSLoadGameBuffer *)(s48))->LoadDataEndian((void *)((uint8_t *)(&home_8)), 4, 4);
    if (*(int *)(self + 0x10) + home_8 > *(uint32_t *)(self + 8)) {
        m_s58.f0 = (uint8_t **)(&DAT_142c4a948);
        m_s58.f1 = self;
        BSTArrayBase_SetAllocSize((uint8_t *)(self + 0x10),(uint8_t *)&m_s58.f0,*(uint32_t *)(self + 8), *(int *)(self + 0x10) + home_8,8);
    }
    for (v4 = 0; v4 < home_8; v4 = v4 + 1) {
        v3 = ((BGSLoadGameBuffer *)(s48))->LoadStringA((char *)0x0);
        m_s58.f0 = (uint8_t **)(&DAT_142c4a948);
        m_s58.f1 = self;
        v2 = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x10),(uint8_t *)&m_s58.f0, acc_8_1((uint8_t *)(self)),8);
        m_s58.f0 = (uint8_t **)(&DAT_142c496c8);
        if ((v2 != 0xffffffff) && (v1 = (uint64_t *)(*(int64_t *)self + (uint64_t)v2 * 8), v1 != (uint64_t *)0x0)) {
            *v1 = (uint64_t)(v3);
        }
    }
    BGSLoadGameBuffer_dtor(s48);
    return;
}
}   // namespace f4m_140ce9e10

// @f4 0x140cea020
// BGSSaveLoadHistory::AddHistory   bgssaveloadhistory.cpp:122
namespace f4m_140cea030 {
void BGSSaveLoadHistory_AddNote(uint64_t, uint64_t);

void BGSSaveLoadHistory_AddHistory(uint64_t argument1,int64_t *argument2)



{

  int64_t value1;

  uint64_t value2;

  

  if (*(uint32_t *)(argument2 + 2) != 0) {

    value2 = (uint64_t)*(uint32_t *)(argument2 + 2);

    value1 = 0;

    do {

      BGSSaveLoadHistory_AddNote((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(*argument2 + value1)));

      value1 = value1 + 8;

      value2 = value2 - 1;

    } while (value2 != 0);

  }

  return;

}
}   // namespace f4m_140cea030

// @f4 0x140cea090
// BGSSaveLoadHistory::Swap   bgssaveloadhistory.cpp:133
namespace f4m_140cea0a0 {
// The note array: a heap-allocated block plus its element count.
struct NoteArray {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Swap the backing store of two note arrays.  // src: PDB 1.10.155
void BGSSaveLoadHistory_Swap(NoteArray* self, NoteArray* arRhs)
{
    std::swap(arRhs->iSize, self->iSize);
    std::swap(arRhs->allocator.capacity, self->allocator.capacity);
    std::swap(arRhs->allocator.data, self->allocator.data);
}
}   // namespace f4m_140cea0a0
