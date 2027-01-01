#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include <string.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140046df0
// BGSAttachParentArray::~BGSAttachParentArray   bgsattachparentarray.cpp:71
namespace f4m_140046df0 {
extern "C" char DAT_142c4bf78[];
extern "C" char DAT_142c4bf38[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);
extern "C" void BGSAttachParentArray_ClearAllParentGroups(void* self);

struct S { void* vtbl; void* p8; uint32_t f10; };

void BGSAttachParentArray_dtor(S* self)
{
    self->vtbl = DAT_142c4bf78;
    BGSAttachParentArray_ClearAllParentGroups(self);
    void* p = self->p8;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    self->p8 = nullptr;
    self->f10 = 0;
    self->vtbl = DAT_142c4bf38;
}
}   // namespace f4m_140046df0

// @f4 0x140046e70
// BGSAttachParentArray::ClearDataComponent   bgsattachparentarray.cpp:77
namespace f4m_140046e70 {
struct AttachParent;
struct MemoryManager;

struct BGSAttachParentArray
{
    const void* vtable;
    AttachParent** parents;
    uint32_t count;

    void BGSAttachParentArray_ClearDataComponent();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BGSAttachParentArray_ClearAllParentGroups(BGSAttachParentArray* parents);

inline void FreeParents(AttachParent** parents)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, parents, false);
}

void BGSAttachParentArray::BGSAttachParentArray_ClearDataComponent()
{
    FreeParents(parents);
    parents = nullptr;
    count = 0;
    return BGSAttachParentArray_ClearAllParentGroups(this);
}
}   // namespace f4m_140046e70

// @f4 0x140047740
// BGSAttachParentArray::Load   bgsattachparentarray.cpp:252
namespace f4m_140047740 {
// src: PC_PDB_2019 0x140047740
// Shared/FormComponents/BGSAttachParentArray.cpp

class BGSKeyword;
class TESFile;

namespace BSStreamer
{
class ScrapStreamer
{
public:
    unsigned long long unk00;   // 0x00
    unsigned int uiSize;        // 0x08
    unsigned int uiUnk0C;       // 0x0c
    unsigned char* pCursor;     // 0x10
    unsigned short usVersion;   // 0x18
    unsigned short usUnk1A;     // 0x1a
    unsigned int uiUnk1C;       // 0x1c

    template <typename T>
    ScrapStreamer& operator>>(T& arValue)
    {
        unsigned char* pValue = reinterpret_cast<unsigned char*>(&arValue);
        for (unsigned int i = 0; i < sizeof(T); ++i)
            *pValue++ = *pCursor++;
        return *this;
    }
};
} // namespace BSStreamer

class TESForm
{
public:
    void* pVftable;                  // 0x00
    void* SourceFiles;               // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1a

    TESFile* GetFile(int auiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSTypedKeywordValue
{
public:
    unsigned short uiIndex; // 0x00
};

template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    void LoadData(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);

    BGSTypedKeywordValue* pArray; // 0x00
    unsigned int uiSize;          // 0x08
};

class BGSAttachParentArray
{
public:
    void* pVftable;                        // 0x00
    BGSTypedKeywordValueArray<2> Keywords; // 0x08

    void Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);
    void SetParentGroupNumber(BGSKeyword* apKeyword, unsigned int auiGroup);
};

void BGSAttachParentArray::Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner)
{
    Keywords.LoadData(arStream, apOwner);

    if (arStream.usVersion >= 0x39)
    {
        unsigned int uisize = 0;
        arStream >> uisize;

        for (unsigned int i = 1; i <= uisize; ++i)
        {
            unsigned int uiid;
            unsigned int uinum;

            arStream >> uiid;
            arStream >> uinum;

            if (uinum == 0)
                continue;

            TESFile* pFile = apOwner->GetFile(-1);
            TESForm::AddCompileIndex(uiid, pFile);

            TESForm* pForm = TESForm::GetFormByNumericID(uiid);
            if (!pForm || pForm->cFormType != 4)
                continue;

            SetParentGroupNumber((BGSKeyword*)pForm, uinum);
        }
    }
}
}   // namespace f4m_140047740

// @f4 0x140047a20
// <lambda_930cf47e2b7d5689840cc2e01d8aceff>::operator()   bgsattachparentarray.cpp:96
namespace f4m_140047a20 {
struct H_47a20 { void* f0; void* f8; };
extern "C" uint32_t BGSAttachParentArray_GetParentGroupNumber(void*, void*);
extern "C" void BGSAttachParentArray_SetParentGroupNumber(void*, void*, uint32_t);
int lambda_930cf47e_op_call(H_47a20* self, void* a2)
{
    void** p = (void**)self->f0;
    uint32_t r = BGSAttachParentArray_GetParentGroupNumber(*p, a2);
    if (r)
        BGSAttachParentArray_SetParentGroupNumber(self->f8, a2, r);
    return 1;
}
}   // namespace f4m_140047a20

// @f4 0x140047ef0
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_930cf47e2b7d5689840cc2e01d8aceff> >   bgskeyword.h:463
namespace f4m_140047ef0 {
struct Source_140047ef0
{
    void* first;
};

struct Context_140047ef0
{
    void** source;
    void* sink;
};

void* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint32_t value);
uint32_t BGSAttachParentArray_GetParentGroupNumber(void* source, void* item);
void BGSAttachParentArray_SetParentGroupNumber(void* sink, void* item, uint32_t count);

struct Array_140047ef0
{
    uint16_t* data;
    uint32_t size;

    void BGSTypedKeywordValueArray_ForEachKeyword(Context_140047ef0* ctx);
};

void Array_140047ef0::BGSTypedKeywordValueArray_ForEachKeyword(Context_140047ef0* ctx)
{
    for (uint32_t i = 0; i < size; ++i) {
        void* item = BGSKeyword_GetTypedKeywordByIndex(2, data[i]);
        uint32_t count = BGSAttachParentArray_GetParentGroupNumber(*ctx->source, item);
        if (count)
            BGSAttachParentArray_SetParentGroupNumber(ctx->sink, item, count);
    }
}
}   // namespace f4m_140047ef0

// @f4 0x1400487e0
// BSTArray<BSTTuple<BGSKeyword *,unsigned int>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1400487e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400487e0

// @f4 0x1429a27e0
// `anonymous namespace'::`dynamic initializer for 'AttachParentGroupArrayMap''   bgsattachparentarray.cpp:39
namespace f4m_1429a27f0 {
void destroy_AttachParentGroupArrayMap();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_AttachParentGroupArrayMap()
{
    return atexit_f(destroy_AttachParentGroupArrayMap);
}
}   // namespace f4m_1429a27f0

// @f4 0x142b527a0
// `anonymous namespace'::`dynamic atexit destructor for 'AttachParentGroupArrayMap''
namespace f4m_142b527b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436cdf18;
void BSTScatterTableBase_dtor(void *object);

void destroy_AttachParentGroupArrayMap_2() { BSTScatterTableBase_dtor(&DAT_1436cdf18); }
}   // namespace f4m_142b527b0
