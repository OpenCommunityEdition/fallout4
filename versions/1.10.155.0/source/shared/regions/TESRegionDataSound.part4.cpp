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
