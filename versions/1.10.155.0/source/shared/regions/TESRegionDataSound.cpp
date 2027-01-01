#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>

// @f4 0x14028f6a0
// TESRegionSound::TESRegionSound   tesregiondatasound.cpp:33
namespace f4m_14028f6b0 {
struct S {
    uint32_t a;
    uint32_t b;
    uint64_t c;
};

S* TESRegionSound_ctor(S* self)
{
    self->a = 0;
    self->b = 0;
    self->c = 0xf;
    return self;
}
}   // namespace f4m_14028f6b0

// @f4 0x14028f6c0
// TESRegionSound::TESRegionSound   tesregiondatasound.cpp:38
namespace f4m_14028f6d0 {
// A small engine object: a pointer to its backing storage followed by a
// fixed inline capacity of 15 elements.
struct FUN_14028f6d0_Obj {
    void* storage;
    uint64_t capacity;
};

FUN_14028f6d0_Obj* TESRegionSound_ctor_2(FUN_14028f6d0_Obj* self, void* storage) {
    self->storage = storage;
    self->capacity = 15;
    return self;
}
}   // namespace f4m_14028f6d0

// @f4 0x14028f6e0
// TESRegionSound::QWeatherFlags   tesregiondatasound.cpp:43
namespace f4m_14028f6f0 {
struct FlagRecord
{
    uintptr_t header;
    uint32_t flags;
};

uint32_t TESRegionSound_QWeatherFlags(const FlagRecord* record)
{
    return record->flags & 0xF;
}
}   // namespace f4m_14028f6f0

// @f4 0x14028f6f0
// TESRegionSound::LoadFrom   tesregiondatasound.cpp:430
namespace f4m_14028f700 {
struct ByteStream_14028f700 {
    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* cursor;
};

struct Quad_14028f700 {
    uint8_t b0, b1, b2, b3;
};

struct Record_14028f700 {
    uint64_t head;
    Quad_14028f700 mid;
    Quad_14028f700 last;
};

static inline void ReadQuad(Quad_14028f700* dst, ByteStream_14028f700* stream)
{
    dst->b0 = *stream->cursor++;
    dst->b1 = *stream->cursor++;
    dst->b2 = *stream->cursor++;
    dst->b3 = *stream->cursor++;
}

void TESRegionSound_LoadFrom(Record_14028f700* out, ByteStream_14028f700* stream)
{
    union {
        uint32_t value;
        Quad_14028f700 quad;
    } head;
    head.value = 0;
    ReadQuad(&head.quad, stream);
    ReadQuad(&out->mid, stream);
    ReadQuad(&out->last, stream);
    out->head = head.value;
}
}   // namespace f4m_14028f700

// @f4 0x14028f810
// TESRegionDataSound::TESRegionDataSound   tesregiondatasound.cpp:53
namespace f4m_14028f820 {
// addr: 0x14028f820
// src: RTTI class TESRegionDataSound

void TESRegionData_ctor(void* self, const void* src);   // TESRegionData::TESRegionData(const TESRegionData&)
void BSTArrayHeapAllocator_ctor(void* self);      // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* self);      // BSTArrayBase::BSTArrayBase
extern void* DAT_142c6a308[];        // TESRegionDataSound vftable

struct SoundArray_14028f820 {
    BSTArrayHeapAllocator alloc;   // +0x00
    BSTArrayBase base;             // +0x10
};

struct TESRegionDataSound_14028f820 {
    void* vtable;                  // +0x00
    uint64_t baseField08;          // +0x08
    void* pMusicType;              // +0x10
    SoundArray_14028f820 SoundsA;  // +0x18
};

TESRegionDataSound_14028f820* TESRegionDataSound_ctor(TESRegionDataSound_14028f820* self, const TESRegionDataSound_14028f820* src) {
    TESRegionData_ctor(self, src);
    self->vtable = DAT_142c6a308;
    SoundArray_14028f820* pSounds = &self->SoundsA;
    BSTArrayHeapAllocator_ctor(&pSounds->alloc);
    BSTArrayBase_ctor(&pSounds->base);
    if (src->pMusicType != self->pMusicType) {
        self->pMusicType = src->pMusicType;
    }
    return self;
}
}   // namespace f4m_14028f820

// @f4 0x14028f940
// TESRegionDataSound::LoadRegionDataSound   tesregiondatasound.cpp:140
namespace f4m_14028f950 {
// src: PC_PDB_2019 0x14028f950
// TESRegionDataSound::LoadRegionDataSound

enum CHUNK_ID
{
    kChunkRDSA = 0x41534452,  // "RDSA"
    kChunkRDMO = 0x4F4D4452   // "RDMO"
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t uiSize);
};

class TESRegionSoundArray
{
public:
    uint64_t unk00;
};

void LoadRegionSoundArray(TESRegionSoundArray* apArray, TESFile* apFile);

class TESRegionDataSound
{
public:
    bool LoadRegionDataSound(TESFile* apFile);

private:
    void* vtable;                      // 0x00
    uint64_t unk08;                    // 0x08
    uint64_t unk10;                    // 0x10
    TESRegionSoundArray regionSounds;  // 0x18
};

bool TESRegionDataSound::LoadRegionDataSound(TESFile* apFile)
{
    if (apFile)
    {
        switch (apFile->GetTESChunk())
        {
        case kChunkRDSA:
            LoadRegionSoundArray(&this->regionSounds, apFile);
            break;
        case kChunkRDMO:
            {
                uint32_t value = 0;
                apFile->GetChunkData(&value, 4);
                if (value != this->unk10)
                {
                    this->unk10 = value;
                    return true;
                }
            }
            break;
        }

        return true;
    }

    return false;
}
}   // namespace f4m_14028f950

// @f4 0x14028f9d0
// TESRegionDataSound::Initialize   tesregiondatasound.cpp:167
namespace f4m_14028f9e0 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

// src: RTTI
class BGSMusicType : public TESForm {
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // TESForm::GetFormByNumericID

// src: RTTI
class TESRegionData {
public:
    virtual ~TESRegionData();
    virtual void VirtualSlot01();
    virtual void InitItem(TESForm* region);

    uint8_t flags;     // 08
    uint8_t priority;  // 09
};

struct TESRegionDataSoundList {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

// Carries the owning region to each sound entry being resolved.
struct TESRegionDataSoundInitFunctor {
    TESRegionDataSoundInitFunctor(TESForm* region) : region(region) {}

    TESForm* region;
};

void BSTArray_ConditionalRemove(TESRegionDataSoundList* sounds, const TESRegionDataSoundInitFunctor& functor, bool flag);  // resolves the sound entries

// src: RTTI
class TESRegionDataSound : public TESRegionData {
public:
    void InitItem(TESForm* region);

    BGSMusicType* music;            // 10 (form ID until resolved)
    TESRegionDataSoundList sounds;  // 18
};

// Turns a form ID loaded into a pointer field into the form it names.
template <class T>
inline void ResolveFormID(T*& form, TESForm* owner)
{
    if (form) {
        uint32_t formID = (uint32_t)(uintptr_t)form;
        if (formID && owner) {
            TESForm::AddCompileIndex(formID, owner->GetFile(-1));
            form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
        }
    }
}

// src: reasoned name (vtable slot 2 of TESRegionData: resolves the form IDs loaded from the region's file)
void TESRegionDataSound::InitItem(TESForm* region)
{
    ResolveFormID(music, region);
    BSTArray_ConditionalRemove(&sounds, TESRegionDataSoundInitFunctor(region), false);
}
}   // namespace f4m_14028f9e0

// @f4 0x14028fa70
// TESRegionDataSound::ClearSoundList   tesregiondatasound.cpp:192
namespace f4m_14028fa80 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void** begin() { return size == 0 ? 0 : (void**)data; }
    void** end() { return size == 0 ? 0 : (void**)data + size; }
};

class PointerHolder_FUN_14028fa80 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PointerArray items;
    void TESRegionDataSound_ClearSoundList();
};

void PointerHolder_FUN_14028fa80::TESRegionDataSound_ClearSoundList()
{
    PointerArray* a = &items;
    void** it = a->begin();
    void** last = a->end();
    while (it != last) {
        HeapFree(*it);
        ++it;
    }
    if (a->data) {
        a->Deallocate();
        a->size = 0;
    }
}
}   // namespace f4m_14028fa80

// @f4 0x14028fb40
// TESRegionDataSound::GetID   tesregiondatasound.cpp:256
namespace f4m_14028fb50 {
class TESRegionDataSound;

unsigned int TESRegionDataSound_GetID(const TESRegionDataSound*)
{
    return 0x7u;
}
}   // namespace f4m_14028fb50

// @f4 0x14028fb50
// TESRegionDataSound::Copy   tesregiondatasound.cpp:278
namespace f4m_14028fb60 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-ins for the BSTArray constructors, which BSTArray.h does not declare yet (see its notes).
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_14028fb60 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
};

// Stand-in for TESRegionData (src: RTTI); its copy constructor is TESRegionData_ctor.
class TESRegionData_FUN_14028c4a0
{
public:
    TESRegionData_FUN_14028c4a0(const TESRegionData_FUN_14028c4a0& other) throw();
    virtual ~TESRegionData_FUN_14028c4a0();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x10 - 0x8];
};

// src: RTTI (class name)
class TESRegionDataSound : public TESRegionData_FUN_14028c4a0
{
public:
    TESRegionDataSound(const TESRegionDataSound& other) throw() : TESRegionData_FUN_14028c4a0(other)
    {
        SetMusic(other.music);
    }
    virtual ~TESRegionDataSound();

    void SetMusic(void* newMusic)
    {
        if (newMusic != music)
            music = newMusic;
    }

    TESRegionData_FUN_14028c4a0* TESRegionDataSound_Copy() const;

    void* music;                        // 0x10
    BSTArray_14028fb60<void*> sounds;   // 0x18
};

// Virtual slot 4: a copy of this region data (the sound list starts empty).
TESRegionData_FUN_14028c4a0* TESRegionDataSound::TESRegionDataSound_Copy() const
{
    return new TESRegionDataSound(*this);
}
}   // namespace f4m_14028fb60

// @f4 0x14028fc00
// TESRegionDataSound::Blend   tesregiondatasound.cpp:288
namespace f4m_14028fc10 {
struct FUN_14028c980_Object;

typedef FUN_14028c980_Object* (*FUN_14028c980_Vfunc20)(FUN_14028c980_Object*);
typedef void (*FUN_14028c980_Vfunc30)(FUN_14028c980_Object*, void*, uint32_t);

struct FUN_14028c980_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FUN_14028c980_Vfunc20 func20;
    uint64_t unk28;
    FUN_14028c980_Vfunc30 func30;
};

struct FUN_14028c980_Object {
    FUN_14028c980_Vtable* vtable;
};

extern "C" FUN_14028c980_Object* TESRegionDataSound_Blend(FUN_14028c980_Object* self, void* param)
{
    FUN_14028c980_Object* result = self->vtable->func20(self);
    FUN_14028c980_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace f4m_14028fc10

// @f4 0x14028fda0
// TESRegionDataSound::Validate   tesregiondatasound.cpp:350
namespace f4m_14028fdb0 {
class TESRegionDataSound;

bool TESRegionDataSound_Validate(const TESRegionDataSound*)
{
    return true;
}
}   // namespace f4m_14028fdb0

// @f4 0x14028ff30
// <lambda_17495aca4609dad044a1ab4b323c998c>::operator()   tesregiondatasound.cpp:177
namespace f4m_14028ff40 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
};

void* BGSAudio_GetSoundDescriptor(uint32_t formId);

union FormRef_14028ff40
{
    uint32_t id;
    void* form;
};

int lambda_17495aca_op_call(TESForm** owner, FormRef_14028ff40** slot, bool* failed)
{
    FormRef_14028ff40* ref = *slot;
    TESForm* form = *owner;
    uint32_t id = 0;
    bool* f = failed;
    id = ref->id;
    if (id && form)
    {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        ref->form = BGSAudio_GetSoundDescriptor(id);
        if (!ref->form)
            *f = true;
    }
    return 1;
}
}   // namespace f4m_14028ff40

// @f4 0x14028ffb0
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_17495aca4609dad044a1ab4b323c998c> >   bstarray.h:614
namespace f4m_14028ffc0 {
extern "C" void* __fastcall TESForm_GetFile(void* obj, int32_t idx);
extern "C" void __fastcall TESForm_AddCompileIndex(uint32_t* outId, void* res);
extern "C" void* __fastcall BGSAudio_GetSoundDescriptor(uint32_t id);

union Elem_14028ffc0 { uint32_t id; void* ptr; };
struct Ctx_14028ffc0 { void* obj; };

struct Array_14028ffc0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_14028ffc0** Data() const { return static_cast<Elem_14028ffc0**>(data); }

    Elem_14028ffc0** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem_14028ffc0*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem_14028ffc0** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_14028ffc0*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx_14028ffc0* ctx, bool fastRemove);
};

struct EndIter_14028ffc0 {
    Elem_14028ffc0** ptr;
    EndIter_14028ffc0(const Array_14028ffc0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_14028ffc0() {}
};

// Resolves stored handle pointers and removes entries that fail to resolve.
// src: reasoned name
void Array_14028ffc0::ForEachRemovable(Ctx_14028ffc0* ctx, bool fastRemove) {
    Elem_14028ffc0** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_14028ffc0(this).ptr && result == 1) {
        Elem_14028ffc0* entry = *it;
        void* obj = ctx->obj;
        uint32_t formId = 0;
        formId = entry->id;
        bool removeItem = false;
        if (formId != 0 && obj != 0) {
            void* tmp = TESForm_GetFile(obj, -1);
            TESForm_AddCompileIndex(&formId, tmp);
            void* resolved = BGSAudio_GetSoundDescriptor(formId);
            entry->ptr = resolved;
            if (!resolved) {
                removeItem = true;
            }
        }
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_14028ffc0

// @f4 0x1402902e0
// TESForm::InitItemTT<BGSMusicType,TESForm::DefaultFormIDResolver<BGSMusicType> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMusicType_DEFINED")
namespace f4m_1402902f0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMusicType_DEFINED
#define F4_FORM_REFERENCE_BGSMusicType_DEFINED
class BGSMusicType : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSMusicType>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSMusicType*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402902f0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMusicType_DEFINED")

// @f4 0x140290360
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::BSTArray<TESRegionSound *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140290370 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140290370

// @f4 0x1402903c0
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::~BSTArray<TESRegionSound *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402903d0 {
struct TESRegionSound;  // TESRegionSound
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESRegionSoundPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402903d0

// @f4 0x140290460
// TESForm::DefaultFormIDResolver<BGSMusicType>::operator()   tesform.h:1147
namespace f4m_140290470 {
// src: RTTI
class BGSMusicType : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMusicType.
BGSMusicType* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMusicType*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140290470

// @f4 0x140290490
// TESRegionDataSound::`scalar deleting destructor'
namespace f4m_1402904a0 {
// TESRegionDataSound_scalar_deleting_destructor: TESRegionDataSound, virtual function slot 0 (the deleting destructor). Clears
// the region sounds, destroys the sound array, runs the TESRegionData teardown, then returns the
// object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

class TESRegionDataSound;

void TESRegionData_dtor(TESRegionDataSound* a_data);

class TESRegionDataSound
{
public:
    virtual ~TESRegionDataSound() {}

    void TESRegionDataSound_ClearSoundList();
    TESRegionDataSound* TESRegionDataSound_scalar_deleting_destructor(unsigned int a_flags);

    unsigned char pad08[0x10];
    BSTArrayHeapAllocator soundsAllocator;
    BSTArrayBase soundsBase;
};

TESRegionDataSound* TESRegionDataSound::TESRegionDataSound_scalar_deleting_destructor(unsigned int a_flags)
{
    this->TESRegionDataSound::~TESRegionDataSound();
    TESRegionDataSound_ClearSoundList();
    if (soundsAllocator.data) {
        soundsAllocator.Deallocate();
        soundsBase.size = 0;
    }
    BSTArrayBase_dtor(&soundsBase);
    BSTArrayHeapAllocator_dtor(&soundsAllocator);
    TESRegionData_dtor(this);
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1402904a0

// @f4 0x140290530
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140290540 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(TESRegionSound* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t TESRegionSoundPtrArray::BSTArray_Add(TESRegionSound* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(TESRegionSound*));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESRegionSound**>(data)[index]) TESRegionSound*(item);
    }
    return index;
}
}   // namespace f4m_140290540

// @f4 0x140290590
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402905a0 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRegionSoundPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESRegionSound*));
}
}   // namespace f4m_1402905a0

// @f4 0x1402905d0
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402905e0 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRegionSoundPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402905e0

// @f4 0x140290630
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140290640 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESRegionSoundPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESRegionSound*));
}
}   // namespace f4m_140290640

// @f4 0x140290670
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140290680 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140290680

// @f4 0x1402906d0
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1402906e0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1402906e0

// @f4 0x140290770
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140290780 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140290780

// @f4 0x140290800
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140290810 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESRegionSoundPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(TESRegionSound*));
    size -= count;
}
}   // namespace f4m_140290810

// @f4 0x140290860
// BSTArray<TESRegionSound *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140290870 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140290870
