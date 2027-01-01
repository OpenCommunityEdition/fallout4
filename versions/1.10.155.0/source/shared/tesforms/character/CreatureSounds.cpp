#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405a1870
// CreatureSounds::LoadCreatureSoundV2   creaturesounds.cpp:32
namespace f4m_1405a1880 {
class TESFile;
class BGSSoundDescriptorForm;
class BGSKeyword;

extern int TESFile_GetTESChunk(TESFile* self);
extern bool TESFile_GetChunkData(TESFile* self, void* apData, unsigned int auiMaxSize);
extern bool TESFile_NextChunk(TESFile* self);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize, unsigned int auiNewAllocSize, unsigned int auiElemSize);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class TESFile {
public:
    int GetTESChunk() { return TESFile_GetTESChunk(this); }
    bool GetChunkData(void* apData, unsigned int auiMaxSize) { return TESFile_GetChunkData(this, apData, auiMaxSize); }
    bool NextChunk() { return TESFile_NextChunk(this); }
};

struct CREATURE_SOUND {
    CREATURE_SOUND() : pSound(0), pKeyword(0) {}
    BGSSoundDescriptorForm* pSound;
    BGSKeyword* pKeyword;
};

struct HeapFunctor {
    const void* const* table;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void SetAllocSize(unsigned auiNewAllocSize) {
        HeapFunctor functor = {DAT_142c4a948, this};
        BSTArrayBase_SetAllocSize(this, &functor, capacity, auiNewAllocSize, sizeof(T));
        functor.table = DAT_142c496c8;
    }
    void Add(const T& item) {
        HeapFunctor functor = {DAT_142c4a948, this};
        unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.table = DAT_142c496c8;
        if (index != 0xffffffff)
            new (static_cast<T*>(data) + index) T(item);
    }
};

class CreatureSounds {
public:
    bool LoadCreatureSoundV2(TESFile& arFile, bool& arbSkipChunkAdvance);

    BSTArray<CREATURE_SOUND> ConsciousLoopsA;
    bool StopLoopWhenUnconscious;
};

// src: PC_PDB_2019 0x1405a1880
bool CreatureSounds::LoadCreatureSoundV2(TESFile& arFile, bool& arbSkipChunkAdvance)
{
    bool bResult = true;
    bool bUnknownChunk = false;
    int chunk = arFile.GetTESChunk();
    ConsciousLoopsA.Clear();
    unsigned uiarraySize = 0;
    arFile.GetChunkData(&uiarraySize, 4);
    ConsciousLoopsA.SetAllocSize(uiarraySize);
    arFile.NextChunk();
    unsigned uisoundID = 0;
    unsigned uikeywordID = 0;
    CREATURE_SOUND localCreatureSound;
    bool bDone = false;
    do {
        chunk = arFile.GetTESChunk();
        if (chunk == 'E2SC')
            bDone = true;
        else
        switch (chunk) {
        case 'D2SC':
            arFile.GetChunkData(&uisoundID, 4);
            localCreatureSound.pSound = reinterpret_cast<BGSSoundDescriptorForm*>(static_cast<size_t>(uisoundID));
            ConsciousLoopsA.Add(localCreatureSound);
            localCreatureSound = CREATURE_SOUND();
            break;
        case 'K2SC':
            arFile.GetChunkData(&uikeywordID, 4);
            localCreatureSound.pKeyword = reinterpret_cast<BGSKeyword*>(static_cast<size_t>(uikeywordID));
            break;
        default:
            bUnknownChunk = true;
            bResult = false;
            bDone = true;
            break;
        }
    } while (!bDone && arFile.NextChunk());
    bool bFound = false;
    if (chunk == 'E2SC' && arFile.NextChunk() && arFile.GetTESChunk() == 'F2SC') {
        bool temp = false;
        arFile.GetChunkData(&temp, 1);
        StopLoopWhenUnconscious = temp != false;
        bFound = true;
    }
    arbSkipChunkAdvance = !bFound || bUnknownChunk;
    return bResult;
}
}   // namespace f4m_1405a1880

// @f4 0x1405a1a50
// CreatureSounds::InitCreatureSounds   creaturesounds.cpp:96
namespace f4m_1405a1a60 {
// Hands an array of form ids to the routine that resolves them, when there is a form to resolve
// them against.  With no form there is nothing to answer for - the id of a form is only meaningful
// inside the file that defines it - so this returns without doing anything at all, and it is the
// array's own owner that carries on.  Otherwise the form's slot is what goes to the resolver: it
// reads through that slot twice - the form it holds, then the form's own data - to find the file
// each id belongs to, and never replaces what the slot holds.
// src: no name is recoverable for this function.  Its only data cross-reference is the unwind entry
// that describes this very range - a pair of four-byte relative addresses, not a table of routines,
// so it belongs to no class's table and nothing points at it by name; it reads no string and holds
// no table of its own, and it has a single caller.  The class named below is not a guess - the
// routine it calls is TESForm::GetFile and TESForm::AddCompileIndex by their own names in the
// executable, and the value carried here is the form those calls run on.

struct FormIdArray;   // owns the array of form ids; this function never looks inside it
struct TESForm;       // the form whose file those ids are resolved against; not looked inside here

// Resolves every id in the array against the file of the form the given slot holds, and answers
// whether it managed to.  It is given the slot rather than the form because it reads the form
// through it, once per entry.
bool BSTArray_ForEach(FormIdArray* owner, TESForm** const& formSlot);

void CreatureSounds_InitCreatureSounds(FormIdArray* owner, TESForm* form)
{
    if (form)
    {
        BSTArray_ForEach(owner, &form);
    }
}
}   // namespace f4m_1405a1a60

// @f4 0x1405a1a80
// CreatureSounds::Copy   creaturesounds.cpp:136
namespace f4m_1405a1a90 {
extern "C" void BSTArray_CopyTo(void* self, void* other);

struct Target_1405a1a90 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    uint8_t unk18;
};

extern "C" void CreatureSounds_Copy(Target_1405a1a90* self, Target_1405a1a90* other)
{
    if (self->data != nullptr) {
        reinterpret_cast<BSTArrayHeapAllocator*>(self)->Deallocate();
        self->size = 0;
    }
    if (other != nullptr) {
        BSTArray_CopyTo(other, self);
        self->unk18 = other->unk18;
    }
}
}   // namespace f4m_1405a1a90

// @f4 0x1405a1ad0
// CreatureSounds::PickCreatureSound   creaturesounds.cpp:150
namespace f4m_1405a1ae0 {
class BGSKeyword;
class BGSSoundDescriptorForm;

namespace BSStringPool {
    struct Entry;
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

extern BSFixedString awakeTagC_f;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* pResult = 0;
        if (size) {
            pResult = static_cast<const T*>(data);
        }
        return pResult;
    }

    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
};

struct CREATURE_SOUND {
    const BGSSoundDescriptorForm* pSound;
    const BGSKeyword* pKeyword;
};

class CreatureSounds {
public:
    const BGSSoundDescriptorForm* PickCreatureSound(const BSFixedString& arTag, const BGSKeyword* apFilterKeyword) const;

    BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator> ConsciousLoopsA;
    bool StopLoopWhenUnconscious;
};

// src: PC_PDB_2019 0x1405a1ae0
const BGSSoundDescriptorForm* CreatureSounds::PickCreatureSound(const BSFixedString& arTag, const BGSKeyword* apFilterKeyword) const
{
    const BGSSoundDescriptorForm* pFilteredSound = 0;
    const BGSSoundDescriptorForm* pDefaultSound = 0;

    if (arTag == awakeTagC_f) {
        const CREATURE_SOUND* pIter = ConsciousLoopsA.begin();
        const CREATURE_SOUND* pEnd = ConsciousLoopsA.end();

        if (pIter != pEnd) {
            do {
            const BGSKeyword* pKeyword = pIter->pKeyword;
            if (pKeyword == apFilterKeyword) {
                pFilteredSound = pIter->pSound;
                break;
            }
            if (!pDefaultSound && !pKeyword) {
                pDefaultSound = pIter->pSound;
            }
            ++pIter;
        } while (pIter != pEnd);
        }
    }

    return pFilteredSound ? pFilteredSound : pDefaultSound;
}
}   // namespace f4m_1405a1ae0

// @f4 0x1405a1b30
// CreatureSounds::QAwakeTag   creaturesounds.cpp:178
namespace f4m_1405a1b40 {
extern void* awakeTagC_f;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459dabe0.
void* CreatureSounds_QAwakeTag()
{
    return &awakeTagC_f;
}
}   // namespace f4m_1405a1b40

// @f4 0x1405a1b40
// <lambda_4031924efe53d62d2ba4b44753a2c5ed>::<lambda_4031924efe53d62d2ba4b44753a2c5ed>   creaturesounds.cpp:110
namespace f4m_1405a1b50 {
void* lambda_4031924e_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1405a1b50

// @f4 0x1405a1b50
// <lambda_4031924efe53d62d2ba4b44753a2c5ed>::operator()   creaturesounds.cpp:101
namespace f4m_1405a1b60 {
class TESFile;

// src: RTTI
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

// src: RTTI
class BGSKeyword : public TESForm {
};

struct ActorValueInfo;
ActorValueInfo* BGSAudio_GetSoundDescriptor(uint32_t formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

struct KeywordValue {
    ActorValueInfo* value;
    BGSKeyword* keyword;
};

struct OwnerRef {
    TESForm* form;
};

struct KeywordResolver {
    uint32_t lambda_4031924e_op_call(KeywordValue* entry);

    OwnerRef* owner;
};

// Resolves the entry's plugin form ids against the owner's file.
uint32_t KeywordResolver::lambda_4031924e_op_call(KeywordValue* entry) {
    uint32_t id = 0;
    TESForm* form = owner->form;
    id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry->value));
    if (id && form) {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        entry->value = BGSAudio_GetSoundDescriptor(id);
    }
    form = owner->form;
    id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry->keyword));
    if (id && form) {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        entry->keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(id));
    }
    return 1;
}
}   // namespace f4m_1405a1b60

// @f4 0x1405a1c80
// <lambda_babdac7047683d3853792b740f849b73>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405a1c90 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_babdac70_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405a1c90

// @f4 0x1405a1d10
// <lambda_a92487669926658bef681dd9384455c4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405a1d20 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_a9248766_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405a1d20

// @f4 0x1405a1d30
// <lambda_a92487669926658bef681dd9384455c4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405a1d40 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_a9248766(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405a1d40

// @f4 0x1405a1d90
// BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>::CopyTo<CREATURE_SOUND,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1405a1da0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405a1da0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1405a1da0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown1405a1da0Iterator {
public:
    explicit Unknown1405a1da0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1405a1da0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1405a1da0Iterator& other) const { return item != other.item; }

    T* item;
};

// One 16-byte item of the array.
struct Unknown1405a1da0Item {
    uint64_t unk00;
    uint64_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown1405a1da0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown1405a1da0Item T;

    Unknown1405a1da0Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown1405a1da0Iterator<const T>(first);
    }
    Unknown1405a1da0Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown1405a1da0Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown1405a1da0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown1405a1da0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo(const Unknown1405a1da0Array* source, Unknown1405a1da0Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_SetSize(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_1405a1da0

// @f4 0x1405a1f30
// BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>::ForEach<<lambda_4031924efe53d62d2ba4b44753a2c5ed> >   bstarray.h:700
namespace f4m_1405a1f40 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

class BGSKeyword : public TESForm {
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void* BGSAudio_GetSoundDescriptor(uint32_t formID);

struct KeywordEntry {
    union {
        uint32_t formID;
        void* form;
    };
    union {
        uint32_t keywordID;
        BGSKeyword* keyword;
    };
};

struct LoadContext {
    TESForm* owner;
};

struct KeywordEntryArray {
    KeywordEntry* begin() { return size == 0 ? 0 : data; }
    KeywordEntry* end() { return size == 0 ? 0 : data + size; }

    uint32_t BSTArray_ForEach(LoadContext** context);

    KeywordEntry* data;
    uint64_t unk08;
    uint32_t size;
};

// Resolves the stored form IDs after load.
uint32_t KeywordEntryArray::BSTArray_ForEach(LoadContext** context) {
    for (KeywordEntry* it = begin(), *last = end(); it != last; ++it) {
        uint32_t id = 0;
        TESForm* owner = (*context)->owner;
        id = it->formID;
        if (id && owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            it->form = BGSAudio_GetSoundDescriptor(id);
        }
        owner = (*context)->owner;
        id = it->keywordID;
        if (id && owner) {
            TESForm::AddCompileIndex(id, owner->GetFile(-1));
            it->keyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(id));
        }
    }
    return 1;
}
}   // namespace f4m_1405a1f40

// @f4 0x1405a2160
// BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405a2170 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1405a2170

// @f4 0x1405a21d0
// BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405a21e0 {
struct CREATURE_SOUND;  // CREATURE_SOUND

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CREATURE_SOUNDArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CREATURE_SOUND) */);
}
}   // namespace f4m_1405a21e0

// @f4 0x1405a2210
// BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405a2220 {
struct CREATURE_SOUND;  // CREATURE_SOUND

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CREATURE_SOUNDArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405a2220

// @f4 0x1405a2290
// BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1405a22a0 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1405a22a0

// @f4 0x1405a22d0
// BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1405a22e0 {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct Quaternion_14025cae0
{
    Quaternion_14025cae0() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct PinnedArrayAllocator_14025cae0
{
    // Allocate
    bool BSTArrayHeapAllocator_Allocate(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool BSTArrayHeapAllocator_Reallocate(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct QuatArray_14025cae0 : public PinnedArrayAllocator_14025cae0
{
    unsigned int uiSize;

    // SetSize
    bool BSTArray_SetSize(unsigned int aiNewSize);
};

static inline void ConstructItems(Quaternion_14025cae0* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) Quaternion_14025cae0;
            ++apItems;
        } while (--uiLeft);
    }
}

bool QuatArray_14025cae0::BSTArray_SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = uiSize;
        if (aiNewSize == uiOldSize)
        {
            bResult = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bResult = BSTArrayHeapAllocator_Allocate(aiNewSize, sizeof(Quaternion_14025cae0));
                }
                else
                {
                    bResult = BSTArrayHeapAllocator_Reallocate(aiNewSize, uiOldSize, 0, 0, sizeof(Quaternion_14025cae0));
                }
                if (bResult)
                {
                    ConstructItems((Quaternion_14025cae0*)pData + uiSize, aiNewSize - uiSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((Quaternion_14025cae0*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bResult)
    {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1405a22e0

// @f4 0x1429d5720
// `anonymous namespace'::`dynamic initializer for 'awakeTagC''   creaturesounds.cpp:22
namespace f4m_1429d5730 {
class BSFixedString;

extern BSFixedString awakeTagC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_awakeTagC();
extern int atexit_f(void (*cleanup)());

void init_awakeTagC()
{
    BSFixedString_ctor(&awakeTagC_f, "enum_awake");
    atexit_f(destroy_awakeTagC);
}
}   // namespace f4m_1429d5730

// @f4 0x142b6e150
// `anonymous namespace'::`dynamic atexit destructor for 'awakeTagC''
namespace f4m_142b6e160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char awakeTagC_f;
void BSFixedString_dtor(void *object);

void destroy_awakeTagC() { BSFixedString_dtor(&awakeTagC_f); }
}   // namespace f4m_142b6e160
