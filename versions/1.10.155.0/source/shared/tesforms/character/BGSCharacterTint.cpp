#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <float.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x1402a44b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402a44c0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402a44c0

// @f4 0x1402a4500
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402a4510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402a4510

// @f4 0x1402a4550
// BGSCharacterTint::GetEntryType   bgscharactertint.cpp:70
namespace f4m_1402a4560 {
int BGSCharacterTint_GetEntryType(int x)
{
    if (x < 7) return 0;
    return 1 + (x >= 0x15);
}
}   // namespace f4m_1402a4560

// @f4 0x1402a4570
// BGSCharacterTint::CheckTypes   bgscharactertint.cpp:84
namespace f4m_1402a4580 {
// Compares two 32-bit keys for equality.
bool BGSCharacterTint_CheckTypes(unsigned int left, unsigned int right)
{
    return left == right;
}
}   // namespace f4m_1402a4580

// @f4 0x1402a4580
// BGSCharacterTint::GetSlotName   bgscharactertint.cpp:62
namespace f4m_1402a4590 {
extern const char* const BGSCharacterTint_ppSlotNamesA[26];

// src: the tint category table includes Forehead mask, Lip color and Eyeliner.
const char* GetFaceTintCategoryName(int category)
{
    return category < 26 ? BGSCharacterTint_ppSlotNamesA[category] : 0;
}
}   // namespace f4m_1402a4590

// @f4 0x1402a45a0
// BGSCharacterTint::Entries::Add   bgscharactertint.cpp:305
namespace f4m_1402a45b0 {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

extern bool BSTArrayBase_InsertUninitialized(
    BSTArrayBase* apArray,
    const BSTArrayBase::IAllocatorFunctor& arAllocator,
    void* apItems,
    uint32_t auiCapacity,
    uint32_t auiIndex,
    uint32_t auiItemSize);

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* ptr;
        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }
    };

    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    void Insert(uint32_t auiIndex, const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        if (auiIndex >= size) {
            uint32_t uiAdded = AddUninitialized(functor, this->capacity, (uint32_t)sizeof(T));
            if (uiAdded != 0xffffffffu) {
                new (&static_cast<T*>(this->data)[uiAdded]) T(arItem);
            }
        } else {
            if (BSTArrayBase_InsertUninitialized(this, functor, this->data, this->capacity, auiIndex, (uint32_t)sizeof(T))) {
                new (&static_cast<T*>(this->data)[auiIndex]) T(arItem);
            }
        }
    }
};

namespace BGSCharacterTint {
    namespace Template {
        class Entry {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint32_t unk18;
            uint16_t usID;
        };

        class Group {
        public:
            uint64_t unk00;
            uint64_t unk08;
            BSTArray<Entry*> EntriesA;
        };

        class Groups {
        public:
            BSTArray<Group*> GroupsA;
        };
    }

    class Entry {
    public:
        virtual ~Entry();
        Template::Entry* pTemplate;
        const uint16_t usIDLink;
        uint8_t cTintingValue;
    };

    class Entries {
    public:
        BSTArray<Entry*> EntriesA;

        void Add(Entry* apEntry, Template::Groups const* apSortTemplate);
    };
}

// src: PC_PDB_2019 0x1402a45b0
void BGSCharacterTint::Entries::Add(
    BGSCharacterTint::Entry* apEntry,
    BGSCharacterTint::Template::Groups const* apSortTemplate)
{
    uint32_t uiCount = EntriesA.size;
    uint32_t uiEntryIdx = 0;
    uint32_t uiInsertIdx = uiCount;

    if (apSortTemplate != 0) {
        BSTArray<Template::Group*>::const_iterator itGroup = apSortTemplate->GroupsA.begin();
        BSTArray<Template::Group*>::const_iterator itGroupEnd = apSortTemplate->GroupsA.end();
        for (; itGroup != itGroupEnd; ++itGroup) {
            Template::Group* pGroup = *itGroup;
            ForEachResult eContinue = kContinue;
            BSTArray<Template::Entry*>::const_iterator itEntry = pGroup->EntriesA.begin();
            BSTArray<Template::Entry*>::const_iterator itEntryEnd = pGroup->EntriesA.end();
            for (; itEntry != itEntryEnd; ++itEntry) {
                uint16_t usTemplateID = (*itEntry)->usID;
                if (apEntry->usIDLink == usTemplateID) {
                    uiInsertIdx = uiEntryIdx;
                    eContinue = kAbort;
                } else if (uiEntryIdx < uiCount && EntriesA[uiEntryIdx]->usIDLink == usTemplateID) {
                    ++uiEntryIdx;
                }
            }
            if (eContinue != kContinue) {
                break;
            }
        }
    }

    EntriesA.Insert(uiInsertIdx, apEntry);
}
}   // namespace f4m_1402a45b0

// @f4 0x1402a4730
// BGSCharacterTint::Entries::CopyFrom   bgscharactertint.cpp:339
namespace f4m_1402a4740 {
template <class T> class BSTArray;

// A character's tint entries.  src: modding community (F4SE BGSCharacterTint)
namespace BGSCharacterTint {
struct Entry;
}

typedef BSTArray<BGSCharacterTint::Entry*> TintArray;

// Copies each tint entry into the destination list.  src: modding community (F4SE GameCustomization)
struct CopyTintFunctor {
    TintArray* destination;
};

void BGSCharacterTint_Entries_Clear(TintArray* tints);
void BSTArray_ForEach(TintArray* tints, CopyTintFunctor& functor);

// Replaces the destination's tints with copies of the source's.  src: modding community (F4SE 0.6.23)
void CopyCharacterTints(TintArray* destination, TintArray* source)
{
    BGSCharacterTint_Entries_Clear(destination);
    CopyTintFunctor functor = { destination };
    BSTArray_ForEach(source, functor);
}
}   // namespace f4m_1402a4740

// @f4 0x1402a4770
// BGSCharacterTint::Entries::GetEntryByID   bgscharactertint.cpp:353
namespace f4m_1402a4780 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        if (!size)
            return nullptr;
        return static_cast<const T*>(data);
    }

    const T* end() const
    {
        if (!size)
            return nullptr;
        return static_cast<const T*>(data) + size;
    }
};

namespace BGSCharacterTint {
namespace Template {
class Entry;
}

// src: modding community (CommonLibF4)
class Entry {
public:
    virtual ~Entry();

    Template::Entry* templateEntry;
    unsigned short idLink;
    unsigned char tintingValue;
};

class Entries {
public:
    Entry* GetEntryByID(unsigned short id) const;

    BSTArray<Entry*> entriesA;
};

// src: PC_PDB_2019 0x1402a4780
Entry* Entries::GetEntryByID(unsigned short id) const
{
    Entry* const* entry = entriesA.begin();
    Entry* const* end = entriesA.end();
    Entry* result = nullptr;
    for (; entry != end; ++entry) {
        Entry* tint = *entry;
        if (tint->idLink == id) {
            result = tint;
            break;
        }
    }
    return result;
}
}
}   // namespace f4m_1402a4780

// @f4 0x1402a47c0
// BGSCharacterTint::Entries::GetFirstEntryForSlot   bgscharactertint.cpp:370
namespace f4m_1402a47d0 {
// addr: 0x1402a47d0
// src: public symbol name, PC_PDB_2019 0x1402a47d0 (BGSCharacterTint::Entries::GetFirstEntryForSlot)
// Returns the first tint entry whose template entry is in the requested slot and whose value is above zero.

extern "C" {
void BSTArray_ForEach_2(void* apGroups, void* apFunctor);
}

enum EntrySlot_1402a47d0 {
    kEntrySlotFirst_1402a47d0 = 0
};

class TemplateEntry_1402a47d0 {
public:
    void* pVTable;                 // +0x00
    void* pUnk08;                  // +0x08
    uint32_t uiUnk10;              // +0x10
    uint32_t uiUnk14;              // +0x14
    EntrySlot_1402a47d0 eSlot;     // +0x18
};

class TemplateGroups_1402a47d0;

class Entry_1402a47d0 {
public:
    void* pVTable;                 // +0x00
    TemplateEntry_1402a47d0* pTemplate; // +0x08
    const unsigned short usIDLink; // +0x10
    unsigned char cTintingValue;   // +0x12
};

template <class T>
struct BSTArray_1402a47d0 : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? nullptr : (T*)data; }
    T* end() const { return empty() ? nullptr : (T*)data + size; }
};

struct FindContext_1402a47d0 {
    const unsigned short* pID;                      // +0x00
    TemplateEntry_1402a47d0** ppTemplateEntry;      // +0x08
};

struct FindWrapper_1402a47d0 {
    FindContext_1402a47d0* pContext; // +0x00
};

class Entries_1402a47d0 {
public:
    Entry_1402a47d0* BGSCharacterTint_Entries_GetFirstEntryForSlot(const TemplateGroups_1402a47d0* apTemplate, EntrySlot_1402a47d0 aeSlot) const;

    BSTArray_1402a47d0<Entry_1402a47d0*> EntriesA; // +0x00
};

Entry_1402a47d0* Entries_1402a47d0::BGSCharacterTint_Entries_GetFirstEntryForSlot(const TemplateGroups_1402a47d0* apTemplate, EntrySlot_1402a47d0 aeSlot) const
{
    Entry_1402a47d0* pResult = nullptr;
    Entry_1402a47d0** pCur = EntriesA.begin();
    Entry_1402a47d0** pEnd = EntriesA.end();
    if (pCur != pEnd)
    {
        FindContext_1402a47d0 context;
        FindWrapper_1402a47d0 wrapper;
        wrapper.pContext = &context;
        for (; pCur != pEnd; ++pCur)
        {
            Entry_1402a47d0* pEntry = *pCur;
            unsigned short usIDLink = pEntry->usIDLink;
            TemplateEntry_1402a47d0* pTemplateEntry = nullptr;
            context.pID = &usIDLink;
            context.ppTemplateEntry = &pTemplateEntry;
            BSTArray_ForEach_2(const_cast<TemplateGroups_1402a47d0*>(apTemplate), &wrapper);

            if (pTemplateEntry != nullptr && pTemplateEntry->eSlot == aeSlot)
            {
                if (static_cast<float>(pEntry->cTintingValue) * 0.01f > 0.0f)
                {
                    pResult = pEntry;
                    break;
                }
            }
        }
    }
    return pResult;
}
}   // namespace f4m_1402a47d0

// @f4 0x1402a48d0
// BGSCharacterTint::Entries::MakeContiguous   bgscharactertint.cpp:387
namespace f4m_1402a48e0 {
// Creates the entry collection for the owner.  src: traced callee
extern "C" void* BGSCharacterTint_Entries_GetFirstEntryForSlot(void* self, void* container, uint32_t mode);

// Walks the collection and invokes the visitor.  src: traced callee
extern "C" void BSTArray_ForEach_3(void* container, void* visitor);

// Applies the collection back to the owner.  src: traced callee
extern "C" void BGSCharacterTint_Entries_Sort(void* self, void* container);

// The visitor closure: the owner and the success flag.  src: reasoned name
struct Visitor {
    void* self;   // 0x00
    bool* flag;   // 0x08
};

// Rebuilds the owner's collection from the given one.
// src: reasoned name
void BGSCharacterTint_Entries_MakeContiguous(void* self, void* container)
{
    if (container == NULL)
        return;

    void* created = BGSCharacterTint_Entries_GetFirstEntryForSlot(self, container, 0x17);
    bool flag = created != NULL;

    Visitor visitor;
    visitor.self = self;
    visitor.flag = &flag;

    void* wrapper = &visitor;
    BSTArray_ForEach_3(container, &wrapper);
    BGSCharacterTint_Entries_Sort(self, container);
}
}   // namespace f4m_1402a48e0

// @f4 0x1402a4940
// BGSCharacterTint::Entries::MakeMinimal   bgscharactertint.cpp:414
namespace f4m_1402a4950 {
void BSTArray_ConditionalRemove(void*, void*, int);

void BGSCharacterTint_Entries_MakeMinimal(void* apArg1, void* apArg2)
{
    void* first = apArg1;
    apArg1 = (void*)&apArg2;
    BSTArray_ConditionalRemove(first, &apArg1, 0);
}
}   // namespace f4m_1402a4950

// @f4 0x1402a4d30
// BGSCharacterTint::Entries::LoadGame   bgscharactertint.cpp:465
namespace f4m_1402a4d40 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402a4d40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern const float DAT_142c4b7a8;

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

namespace BGSCharacterTint {
namespace Template {
class Entry;
class Groups;
}

struct FindContext {
    const uint16_t* id;
    Template::Entry** result;
};
struct FindFunctor {
    FindContext* context;
};
struct SlotContext {
    void* entries;
    bool* found;
};
struct SlotFunctor {
    SlotContext* context;
};

extern bool BSTArray_ForEach_2(const Template::Groups* self, FindFunctor* functor);
extern void BSTArray_ForEach_3(const Template::Groups* self, SlotFunctor* functor);

class Entry {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int GetType();
    char pad08[8];
    uint16_t uniqueID;
    uint8_t value;
    char pad13[5];
    uint32_t color;
};

namespace Template {
class Groups {
public:
    Entry* GetEntryByID(uint16_t ausID) const
    {
        const Groups* self = this;
        Entry* pret = 0;
        FindContext context = { &ausID, &pret };
        FindFunctor functor = { &context };
        BSTArray_ForEach_2(self, &functor);
        return pret;
    }
};
}
}

extern void BGSCharacterTint_Entries_Clear(void* self);
extern void* BGSCharacterTint_Entry_Create(void* arTemplate);
extern void* BGSCharacterTint_Entries_GetFirstEntryForSlot(void* self, const BGSCharacterTint::Template::Groups* apTemplate, int aeSlot);
extern void BGSCharacterTint_Entries_Sort(void* self, const BGSCharacterTint::Template::Groups* apTemplate);

namespace BGSCharacterTint {

__forceinline uint8_t LoadColorAndValue(BGSLoadFormBuffer* buf, uint32_t& color)
{
    float fvalue = 0.0f;
    buf->LoadDataEndian(&color, 4, 4);
    buf->LoadDataEndian(&fvalue, 4, 4);
    fvalue *= DAT_142c4b7a8;
    return (uint8_t)(int64_t)fvalue;
}

class EntryArray {
public:
    Entry** Data() const { return static_cast<Entry**>(allocator.data); }

    void Push(Entry* apEntry)
    {
        Unknown1402a4d40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Entry*(apEntry);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class Entries {
public:
    void LoadGame(const Template::Groups* apTemplate, BGSLoadFormBuffer* apLoadGameBuffer, unsigned int aNumEntriesToLoad);

    EntryArray EntriesA;
};

// src: PC_PDB_2019 0x1402a4d40
void Entries::LoadGame(const Template::Groups* apTemplate, BGSLoadFormBuffer* apLoadGameBuffer, unsigned int aNumEntriesToLoad)
{
    BGSCharacterTint_Entries_Clear(this);
    for (unsigned int i = 0; i < aNumEntriesToLoad; ++i) {
        uint16_t usidLink = 0;
        apLoadGameBuffer->LoadDataEndian(&usidLink, 2, 2);
        Template::Entry* pTemplateEntry = 0;
        if (apTemplate) {
            pTemplateEntry = reinterpret_cast<Template::Entry*>(apTemplate->GetEntryByID(usidLink));
        }
        if (pTemplateEntry) {
            Entry* pEntry = static_cast<Entry*>(BGSCharacterTint_Entry_Create(pTemplateEntry));
            uint32_t uicolor = 0;
            pEntry->value = LoadColorAndValue(apLoadGameBuffer, uicolor);
            if (pEntry->GetType() == 1) {
                pEntry->color = uicolor;
            }
            EntriesA.Push(pEntry);
        } else {
            uint32_t uiignore;
            float fignore;
            apLoadGameBuffer->LoadDataEndian(&uiignore, 4, 4);
            apLoadGameBuffer->LoadDataEndian(&fignore, 4, 4);
        }
    }
    if (aNumEntriesToLoad && apTemplate) {
        bool bFound = BGSCharacterTint_Entries_GetFirstEntryForSlot(this, apTemplate, 0x17) != 0;
        SlotContext context = { this, &bFound };
        SlotFunctor functor = { &context };
        BSTArray_ForEach_3(apTemplate, &functor);
        BGSCharacterTint_Entries_Sort(this, apTemplate);
    }
}
}
}   // namespace f4m_1402a4d40

// @f4 0x1402a4f60
// BGSCharacterTint::Entries::SaveGame   bgscharactertint.cpp:508
namespace f4m_1402a4f70 {
// src: PC_PDB_2019
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    // Q14: Preserve the word value across buffer growth.
    void SaveData(const uint32_t* first, const uint32_t* last)
    {
        const uint32_t count = static_cast<uint32_t>(last - first) * sizeof(*first);
        const uint32_t value = *first;
        const uint32_t end = position + count;
        if (end > capacity)
            ExpandBuffer(end);

        if (count == sizeof(value))
            *reinterpret_cast<uint32_t*>(buffer + position) = value;
        else
            memcpy(buffer + position, first, count);
        position = end;
    }

protected:
    void ExpandBuffer(uint32_t capacity);

    unsigned char* buffer; // src: reasoned name for the writable bytes
    uint32_t capacity;
    uint32_t position;
};

class BGSSaveFormBuffer;

// src: PC_PDB_2019
namespace BGSCharacterTint {
    class Entry;

    namespace Template {
        class Groups;
    }

    // src: reasoned name for the visitor result
    enum EntryTraversalResult {
        ContinueEntryTraversal = 1
    };

    struct SaveEntry;
    extern "C" EntryTraversalResult lambda_36ffe065_op_call(const SaveEntry* saveEntry, Entry* entry);

    // src: reasoned layout for the two captures used when saving an entry
    struct SaveEntry {
        SaveEntry(const Template::Groups& tintTemplate, BGSSaveFormBuffer*& saveBuffer)
            : tintTemplate(tintTemplate), saveBuffer(saveBuffer)
        {
        }

        EntryTraversalResult operator()(Entry* entry) const
        {
            return lambda_36ffe065_op_call(this, entry);
        }

        const Template::Groups& tintTemplate;
        BGSSaveFormBuffer*& saveBuffer;
    };

    class Entries {
    public:
        void SaveGame(const Template::Groups& arTemplate, BGSSaveFormBuffer* apSaveGameBuffer) const;

    private:
        struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
            class ConstIterator {
            public:
                ConstIterator() : current(nullptr) {}
                explicit ConstIterator(Entry* const* element) : current(element) {}

                Entry* operator*() const { return *current; }
                void operator++() { ++current; }
                bool operator!=(const ConstIterator& other) const { return current != other.current; }

            private:
                Entry* const* current;
            };

            struct ConstRange {
                ConstIterator last;
                ConstIterator first;
            };

            ConstIterator begin() const { return GetRange().first; }
            ConstIterator end() const { return GetRange().last; }

            void ForEach(const SaveEntry& saveEntry) const
            {
                auto entry = begin();
                const ConstIterator last = end();
                for (; entry != last; ++entry) {
                    if (saveEntry(*entry) != ContinueEntryTraversal)
                        return;
                }
            }

            ConstRange GetRange() const
            {
                ConstRange range;
                if (size) {
                    Entry* const* first = static_cast<Entry* const*>(data);
                    range.last = ConstIterator(first + size);
                    range.first = ConstIterator(first);
                }
                return range;
            }
        };

        EntryArray EntriesA;
    };
}

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: PC_PDB_2019 0x1402a4f70
void BGSCharacterTint::Entries::SaveGame(const Template::Groups& arTemplate, BGSSaveFormBuffer* apSaveGameBuffer) const
{
    const uint32_t size = EntriesA.size;
    apSaveGameBuffer->SaveData(&size, &size + 1);

    EntriesA.ForEach(SaveEntry(arTemplate, apSaveGameBuffer));
}
}   // namespace f4m_1402a4f70

// @f4 0x1402a5020
// BGSCharacterTint::Entries::SaveToBuffer   bgscharactertint.cpp:549
namespace f4m_1402a5030 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apElement) : pElement(apElement) {}
        const T& operator*() const { return *pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T* pElement;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace BSStreamer {
    class ScrapStreamer {
    public:
        template <typename T>
        void Write(const T& arValue)
        {
            const uint8_t* pBytes = reinterpret_cast<const uint8_t*>(&arValue);
            for (size_t i = 0; i < sizeof(T); ++i) {
                *pCursor = pBytes[i];
                ++pCursor;
            }
        }

        uint64_t unk00;
        uint64_t unk08;
        uint8_t* pCursor;
        uint64_t unk18;
    };
}

namespace BGSCharacterTint {
    class Entry;

    namespace Template {
        class Group;

        class Groups {
        public:
            BSTArray<Group*, BSTArrayHeapAllocator> GroupsA;
        };
    }

    struct SaveEntryFunctor {
        const Template::Groups& rTemplate;
        BSStreamer::ScrapStreamer& rStreamer;

        SaveEntryFunctor(const Template::Groups& arTemplate, BSStreamer::ScrapStreamer& arStreamer)
            : rTemplate(arTemplate), rStreamer(arStreamer) {}

        BSContainer::ForEachResult operator()(Entry* apEntry) const;
    };

    class Entries {
    public:
        BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;

        void SaveToBuffer(const Template::Groups& arTemplate, BSStreamer::ScrapStreamer& arStreamer) const;
    };
}

extern BSContainer::ForEachResult lambda_859ff83c_op_call(const BGSCharacterTint::SaveEntryFunctor* apFunctor, BGSCharacterTint::Entry* apEntry);

inline BSContainer::ForEachResult BGSCharacterTint::SaveEntryFunctor::operator()(BGSCharacterTint::Entry* apEntry) const
{
    return lambda_859ff83c_op_call(this, apEntry);
}

// src: PC_PDB_2019 0x1402a5030
void BGSCharacterTint::Entries::SaveToBuffer(const Template::Groups& arTemplate, BSStreamer::ScrapStreamer& arStreamer) const
{
    uint32_t uiCount = EntriesA.size;
    arStreamer.Write(uiCount);
    EntriesA.ForEach(SaveEntryFunctor(arTemplate, arStreamer));
}
}   // namespace f4m_1402a5030

// @f4 0x1402a50d0
// BGSCharacterTint::Entries::LoadFromBuffer   bgscharactertint.cpp:590
namespace f4m_1402a50e0 {
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

struct Unknown1402a50e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace BSStreamer {
class ScrapStreamer {
public:
    char pad00[0x10];
    mutable const uint8_t* cursor;
};
}

class BGSCharacterTint {
public:
    class Entry;
    class Entries;
    class Template {
    public:
        class Entry {
        public:
            uint16_t usidLink;
        };
        class Groups;
    };
    enum EntrySlot {
        kSlotLast = 0x17
    };
    class Entry {
    public:
        virtual void Slot00();
        virtual void Slot01();
        virtual void Slot02();
        virtual void Slot03();
        virtual void Slot04();
        virtual int GetType();
        static Entry* Create(const Template::Entry& arTemplate);

        char pad08[0x0a];
        uint8_t ucAlpha;
        char pad13[5];
        uint32_t uiColor;
    };
};

class BGSCharacterTint::Entries {
public:
    void Clear();
    Entry* GetFirstEntryForSlot(const Template::Groups* apTemplate, EntrySlot aeSlot) const;
    void Sort(const Template::Groups* apTemplate);
    void LoadFromBuffer(const Template::Groups* apTemplate, const BSStreamer::ScrapStreamer& arStreamer, uint32_t aNumEntries);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Unknown1402a50e0Visitor {
    void* lambda;
};
extern void BSTArray_ForEach_2(const void* self, Unknown1402a50e0Visitor* visitor);
extern void BSTArray_ForEach_3(const void* self, Unknown1402a50e0Visitor* visitor);
extern const float DAT_142c4b7a8;

struct Unknown1402a50e0FindLambda {
    const uint16_t* usidLink;
    BGSCharacterTint::Template::Entry** result;
};

struct Unknown1402a50e0SlotLambda {
    BGSCharacterTint::Entries* entries;
    bool* found;
};

template <class T>
__forceinline void Read(const BSStreamer::ScrapStreamer& arStreamer, T& aValue)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(&aValue);
    for (uint32_t i = 0; i < sizeof(T); ++i) {
        *dst++ = *arStreamer.cursor++;
    }
}

__forceinline BGSCharacterTint::Template::Entry* FindTemplateEntry(const BGSCharacterTint::Template::Groups* apTemplate, uint16_t id)
{
    BGSCharacterTint::Template::Entry* result = 0;
    Unknown1402a50e0FindLambda lambda = { &id, &result };
    Unknown1402a50e0Visitor visitor = { &lambda };
    BSTArray_ForEach_2(apTemplate, &visitor);
    return result;
}

// src: PC_PDB_2019 0x1402a50e0
void BGSCharacterTint::Entries::LoadFromBuffer(const Template::Groups* apTemplate, const BSStreamer::ScrapStreamer& arStreamer, uint32_t aNumEntries)
{
    Clear();
    for (uint32_t i = 0; i < aNumEntries; ++i) {
        uint16_t usidLink = 0;
        Read(arStreamer, usidLink);
        if (apTemplate) {
            Template::Entry* entry = FindTemplateEntry(apTemplate, usidLink);
            if (entry) {
                Entry* tint = Entry::Create(*entry);
                float fvalue = 0.0f;
                uint32_t uicolor = 0;
                Read(arStreamer, uicolor);
                Read(arStreamer, fvalue);
                fvalue *= DAT_142c4b7a8; tint->ucAlpha = (uint8_t)(int64_t)fvalue;
                if (tint->GetType() == 1) {
                    tint->uiColor = uicolor;
                }
                uint32_t capacity = allocator.capacity;
                BSTArrayBase* arr = &base;
                Unknown1402a50e0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &allocator;
                uint32_t index = arr->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
                functor.vtable = DAT_142c496c8;
                if (index != 0xffffffff) {
                    Entry** slot = &static_cast<Entry**>(allocator.data)[index];
                    if (slot) {
                        *slot = tint;
                    }
                }
                continue;
            }
        }
        arStreamer.cursor += 8;
    }
    if (aNumEntries && apTemplate) {
        bool found = GetFirstEntryForSlot(apTemplate, kSlotLast) != 0;
        Unknown1402a50e0SlotLambda lambda = { this, &found };
        Unknown1402a50e0Visitor visitor = { &lambda };
        BSTArray_ForEach_3(apTemplate, &visitor);
        Sort(apTemplate);
    }
}
}   // namespace f4m_1402a50e0

// @f4 0x1402a54b0
// BGSCharacterTint::Entry::Clone   bgscharactertint.cpp:144
namespace f4m_1402a54c0 {
// BGSCharacterTint::Entry::Clone  // src: PDB 1.10.155

extern const unsigned char DAT_142c6ac98[]; // MaskEntry vftable
extern const unsigned char DAT_142c6acd8[]; // PaletteEntry vftable
extern const unsigned char DAT_142c6ad18[]; // TextureSetEntry vftable
extern unsigned char DAT_1438cc980[];       // MemoryManager instance buffer
extern unsigned DAT_1438cce00;              // instance init fence

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);

// Layout and virtual order from BGSCharacterTint::Entry and its vtables. // src: PDB 1.10.155
namespace Tint {
enum class EntryType : int { Mask = 0, Palette = 1, TextureSet = 2 };

struct TemplateEntry;

struct Entry {
    virtual void dtr_Entry() = 0;
    virtual bool GetIsIdentical(const Entry* other) = 0;
    virtual void CopyData(const Entry* other) = 0;
    virtual void SetFromTemplateDefault(const TemplateEntry* source) = 0;
    virtual bool GetMatchesTemplateDefault(const TemplateEntry* source) = 0;
    virtual EntryType GetType() = 0;
    virtual void LoadFromImpl(const void* stream) = 0;

    TemplateEntry* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

struct MaskEntry : Entry {};

struct PaletteEntry : MaskEntry {
    unsigned int uiTintingColor;
    unsigned short usSwatchID;
};

struct TextureSetEntry : Entry {};
} // namespace Tint

struct VTableHeader {
    const void* vftable;
};

Tint::Entry* CloneCharacterTintEntry(Tint::Entry* arEntryToClone)
{
    Tint::Entry* cloned = nullptr;

    switch (arEntryToClone->GetType()) {
    case Tint::EntryType::TextureSet: {
        if (DAT_1438cce00 != 2u)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        Tint::TextureSetEntry* entry = static_cast<Tint::TextureSetEntry*>(
            MemoryManager_Allocate(DAT_1438cc980, sizeof(Tint::TextureSetEntry), 0u, false));
        if (entry != nullptr) {
            entry->usIDLink = arEntryToClone->usIDLink;
            reinterpret_cast<VTableHeader*>(entry)->vftable = DAT_142c6ad18;
            entry->pTemplate = nullptr;
            entry->cTintingValue = 0;
            cloned = entry;
        }
        break;
    }
    case Tint::EntryType::Palette: {
        if (DAT_1438cce00 != 2u)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        Tint::PaletteEntry* entry = static_cast<Tint::PaletteEntry*>(
            MemoryManager_Allocate(DAT_1438cc980, sizeof(Tint::PaletteEntry), 0u, false));
        if (entry != nullptr) {
            unsigned short idLink = arEntryToClone->usIDLink;
            entry->pTemplate = nullptr;
            entry->cTintingValue = 0;
            entry->usIDLink = idLink;
            entry->uiTintingColor = 0xffffffffu;
            reinterpret_cast<VTableHeader*>(entry)->vftable = DAT_142c6acd8;
            entry->usSwatchID = 0xffffu;
            cloned = entry;
        }
        break;
    }
    case Tint::EntryType::Mask: {
        if (DAT_1438cce00 != 2u)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        Tint::MaskEntry* entry = static_cast<Tint::MaskEntry*>(
            MemoryManager_Allocate(DAT_1438cc980, sizeof(Tint::MaskEntry), 0u, false));
        if (entry != nullptr) {
            entry->usIDLink = arEntryToClone->usIDLink;
            reinterpret_cast<VTableHeader*>(entry)->vftable = DAT_142c6ac98;
            entry->pTemplate = nullptr;
            entry->cTintingValue = 0;
            cloned = entry;
        }
        break;
    }
    }

    cloned->CopyData(arEntryToClone);
    return cloned;
}
}   // namespace f4m_1402a54c0

// @f4 0x1402a5610
// BGSCharacterTint::Entry::GetIsIdentical   bgscharactertint.cpp:168
namespace f4m_1402a5620 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint32_t unknown028();
};

struct Fields
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint8_t unknown012;
};

bool BGSCharacterTint_Entry_GetIsIdentical(Object* left, Object* right)
{
    uint32_t rightType = right->unknown028();
    uint32_t leftType = left->unknown028();
    bool matched = (leftType == rightType);
    if (matched)
    {
        Fields* leftFields = (Fields*)left;
        Fields* rightFields = (Fields*)right;
        matched = (leftFields->unknown012 == rightFields->unknown012 &&
                   leftFields->unknown010 == rightFields->unknown010);
    }
    return matched;
}
}   // namespace f4m_1402a5620

// @f4 0x1402a5680
// BGSCharacterTint::Entry::CopyData   bgscharactertint.cpp:179
namespace f4m_1402a5690 {
class Arg1;
class Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	char pad08[0xa];
	unsigned char u12;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	char pad08[0xa];
	unsigned char u12;
};



void BGSCharacterTint_Entry_CopyData(Object* apThis, Arg1* apArg1)
{
	apArg1->V5();
	apThis->V5();
	unsigned char v0 = apArg1->u12;
	apThis->u12 = (unsigned char)v0;
}
}   // namespace f4m_1402a5690

// @f4 0x1402a56c0
// BGSCharacterTint::Entry::SetFromTemplateDefault   bgscharactertint.cpp:187
namespace f4m_1402a56d0 {
extern float DAT_142c4b7a8;

struct FUN_1402a56d0_Object
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct FUN_1402a56d0_Source
{
    virtual void unknown000();
    virtual float unknown008();
};

void BGSCharacterTint_Entry_SetFromTemplateDefault(FUN_1402a56d0_Object* object, FUN_1402a56d0_Source* source)
{
    object->unknown012 = static_cast<uint8_t>(static_cast<int64_t>(source->unknown008() * DAT_142c4b7a8));
}
}   // namespace f4m_1402a56d0

// @f4 0x1402a5740
// BGSCharacterTint::Entry::CreateFromHeader   bgscharactertint.cpp:118
namespace f4m_1402a5750 {
struct TintEntryBase_1402a5750
{
    void** vtable;              
    uint64_t unk08;             
    uint16_t index;             
    uint8_t unk12;              
    uint8_t unk13[5];           
};

struct PaletteEntry_1402a5750
{
    void** vtable;              
    uint64_t unk08;             
    uint16_t index;             
    uint8_t unk12;              
    uint8_t unk13[5];           
    uint32_t unk18;             
    uint16_t unk1c;             
    uint8_t unk1e[2];           
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142c6ac98[];
extern void* DAT_142c6acd8[];
extern void* DAT_142c6ad18[];

void MemoryManager_UpdateInitState(void*, int*);

static inline void ensureAllocator_1402a5750()
{
    if ((*reinterpret_cast<uint32_t*>(&DAT_1438cce00)) != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<MemoryManager*>(&DAT_1438cc980), reinterpret_cast<int*>(reinterpret_cast<uint32_t*>(&DAT_1438cce00)));
}

void* BGSCharacterTint_Entry_CreateFromHeader(uint32_t value)
{
    uint32_t packed = value;
    uint16_t type = (uint16_t)value;
    uint16_t index = (uint16_t)(packed >> 16);
    TintEntryBase_1402a5750* entry;

    switch (type)
    {
    case 0:
        ensureAllocator_1402a5750();
        entry = (TintEntryBase_1402a5750*)(*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(0x18, 0, false);
        if (entry)
            entry->vtable = DAT_142c6ac98;
        else
            return 0;
        break;
    case 1:
    {
        ensureAllocator_1402a5750();
        PaletteEntry_1402a5750* palette = (PaletteEntry_1402a5750*)(*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(0x20, 0, false);
        if (palette)
        {
            palette->unk18 = 0xffffffff;
            palette->vtable = DAT_142c6acd8;
            palette->unk1c = 0xffff;
            entry = (TintEntryBase_1402a5750*)(palette);
        }
        else
            return 0;
        break;
    }
    case 2:
        ensureAllocator_1402a5750();
        entry = (TintEntryBase_1402a5750*)(*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(0x18, 0, false);
        if (entry)
            entry->vtable = DAT_142c6ad18;
        else
            return 0;
        break;
    default:
        return 0;
    }

    entry->unk12 = 0;
    entry->index = index;
    entry->unk08 = 0;
    return entry;
}
}   // namespace f4m_1402a5750

// @f4 0x1402a5870
// BGSCharacterTint::Entry::LoadFrom   bgscharactertint.cpp:210
namespace f4m_1402a5880 {
struct Self_1402a5880 { char pad0[0x12]; uint8_t b; };
struct Stream_1402a5880 { char pad0[0x10]; char* p; };
void BGSCharacterTint_Entry_LoadFrom(Self_1402a5880* self, Stream_1402a5880* st)
{
    unsigned char c = (unsigned char)*st->p;
    self->b = c;
    ++st->p;
    ((void (**)(Self_1402a5880*))(*(void***)self))[6](self);
}
}   // namespace f4m_1402a5880

// @f4 0x1402a5890
// BGSCharacterTint::Entry::LoadFromImpl   bgscharactertint.cpp:202
namespace f4m_1402a58a0 {
// Does nothing (an empty override or callback).
void BGSCharacterTint_Entry_LoadFromImpl()
{
}
}   // namespace f4m_1402a58a0

// @f4 0x1402a58a0
// BGSCharacterTint::MaskEntry::GetType   bgscharactertint.cpp:218
namespace f4m_1402a58b0 {
// src: RTTI - BGSCharacterTint::MaskEntry, virtual function slot 5.
int BGSCharacterTint_MaskEntry_GetType()
{
	return 0;
}
}   // namespace f4m_1402a58b0

// @f4 0x1402a58b0
// BGSCharacterTint::PaletteEntry::GetIsIdentical   bgscharactertint.cpp:233
namespace f4m_1402a58c0 {
namespace BGSCharacterTint
{
    namespace Template { class Entry; }

    class Entry
    {
    public:
        virtual ~Entry();
        virtual void Load();
        virtual void Save() const;
        virtual Entry* Clone() const;
        virtual bool GetIsIdentical(const Entry& arCompare) const;
        virtual unsigned int GetType() const;

    protected:
        Template::Entry* pTemplate;
        const uint16_t usIDLink;
        uint8_t cTintingValue;

        bool HasSameType(const Entry& arCompare) const
        {
            const unsigned int compareType = arCompare.GetType();
            return GetType() == compareType ? true : false;
        }

        bool HasSameTint(const Entry& arCompare) const
        {
            return cTintingValue == arCompare.cTintingValue && usIDLink == arCompare.usIDLink;
        }
    };

    class MaskEntry : public Entry
    {
    protected:
        bool HasSameMask(const Entry& arCompare) const
        {
            bool identical = HasSameType(arCompare);
            if (identical)
                identical = HasSameTint(arCompare);
            return identical;
        }
    };

    class PaletteEntry : public MaskEntry
    {
    public:
        bool BGSCharacterTint_PaletteEntry_GetIsIdentical(const Entry& arCompare) const;

    private:
        uint32_t uiTintingColor;
        uint16_t usSwatchID;
    };
}

bool BGSCharacterTint::PaletteEntry::BGSCharacterTint_PaletteEntry_GetIsIdentical(const Entry& arCompare) const
{
    bool identical = HasSameMask(arCompare);
    if (identical)
    {
        const PaletteEntry& palette = static_cast<const PaletteEntry&>(arCompare);
        identical = uiTintingColor == palette.uiTintingColor && usSwatchID == palette.usSwatchID;
    }
    return identical;
}
}   // namespace f4m_1402a58c0

// @f4 0x1402a5940
// BGSCharacterTint::PaletteEntry::CopyData   bgscharactertint.cpp:247
namespace f4m_1402a5950 {
struct Cls_1402a5950 {
    void* vtable;
    uint8_t unk08[0xa];
    uint8_t unk12;
    uint8_t unk13[5];
    uint32_t unk18;
    uint16_t unk1c;
};

extern "C" void BGSCharacterTint_PaletteEntry_CopyData(Cls_1402a5950* self, Cls_1402a5950* other)
{
    void** vtbl = *reinterpret_cast<void***>(other);
    reinterpret_cast<void(*)(Cls_1402a5950*)>(vtbl[5])(other);
    void** vtbl2 = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls_1402a5950*)>(vtbl2[5])(self);
    self->unk12 = other->unk12;
    void** vtbl3 = *reinterpret_cast<void***>(other);
    uint32_t ebx = reinterpret_cast<uint32_t(*)(Cls_1402a5950*)>(vtbl3[5])(other);
    void** vtbl4 = *reinterpret_cast<void***>(self);
    uint32_t eax = reinterpret_cast<uint32_t(*)(Cls_1402a5950*)>(vtbl4[5])(self);
    if (eax == ebx) {
        self->unk18 = other->unk18;
        self->unk1c = other->unk1c;
    }
}
}   // namespace f4m_1402a5950

// @f4 0x1402a59b0
// BGSCharacterTint::PaletteEntry::GetType   bgscharactertint.cpp:225
namespace f4m_1402a59c0 {
namespace BGSCharacterTint {
class PaletteEntry;
enum class EntryType : uint32_t { kMask, kPalette, kTexture, kUnknown };

// src: RTTI and the modding community virtual interface.
EntryType GetType(PaletteEntry*)
{
    return EntryType::kPalette;
}
}
}   // namespace f4m_1402a59c0

// @f4 0x1402a59c0
// BGSCharacterTint::PaletteEntry::SetFromTemplateDefault   bgscharactertint.cpp:260
namespace f4m_1402a59d0 {
// addr: 0x1402a59d0
// src: PC_PDB_2019 0x1402a59d0
// src: public symbol name, PC_PDB_2019 0x1402a59d0

struct TintSwatch_1402a59d0
{
    uint8_t pad00[0x30];
    uint32_t color;
    uint8_t pad34[0xC];
    uint32_t flags;
};

struct TintSlot_1402a59d0
{
    TintSwatch_1402a59d0* swatch;
    uint8_t pad08[8];
    uint16_t id;
    uint8_t pad12[6];
};

// BGSCharacterTint::Template::Entry
struct TemplateEntry_1402a59d0
{
    virtual void V0();
    virtual float V1();
    uint8_t pad08[0x10];
    int type;
    uint8_t pad1C[0xC];
    uint32_t index;
    TintSlot_1402a59d0* slots;
    uint8_t pad38[8];
    uint32_t count;
};

// BGSCharacterTint::PaletteEntry
struct PaletteEntry_1402a59d0
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual int V5();
    uint8_t pad08[0x12 - 0x8];
    uint8_t alpha;
    uint8_t pad13[5];
    uint32_t uiTintingColor;
    uint16_t usSwatchID;
};

extern float DAT_142c4b7a8;

// BGSCharacterTint::PaletteEntry::SetFromTemplateDefault
void BGSCharacterTint_PaletteEntry_SetFromTemplateDefault(PaletteEntry_1402a59d0* self, TemplateEntry_1402a59d0& t)
{
    int kind = 0;
    if (t.type >= 7) {
        kind = (t.type >= 0x15) + 1;
    }
    if (self->V5() != kind) return;

    self->alpha = (uint8_t)(uint32_t)(t.V1() * DAT_142c4b7a8);

    uint32_t color = 0xffffff;
    if (t.index < t.count) {
        TintSwatch_1402a59d0* s = t.slots[t.index].swatch;
        if (s) {
            if (s->flags & 2) color = 0;
            else color = s->color;
        }
    }
    self->uiTintingColor = color;

    uint16_t id = 0xffff;
    if (t.index < t.count) id = t.slots[t.index].id;
    self->usSwatchID = id;
}
}   // namespace f4m_1402a59d0

// @f4 0x1402a5b50
// BGSCharacterTint::PaletteEntry::LoadFromImpl   bgscharactertint.cpp:290
namespace f4m_1402a5b60 {
// addr: 0x1402a5b60
// src: reasoned

struct Cursor_1402a5b60
{
    uint8_t pad[0x10];
    uint8_t* position;
};

struct SubPayload_1402a5b60
{
    uint8_t first;
    uint8_t second;
};

struct Payload_1402a5b60
{
    uint8_t pad[0x18];
    uint8_t fields[4];
    SubPayload_1402a5b60 tail;
};

void BGSCharacterTint_PaletteEntry_LoadFromImpl(Payload_1402a5b60* payload, Cursor_1402a5b60* cursor)
{
    for (int i = 0; i < 4; ++i)
        payload->fields[i] = *cursor->position++;

    SubPayload_1402a5b60* tail = &payload->tail;
    tail->first = *cursor->position++;
    tail->second = *cursor->position++;
}
}   // namespace f4m_1402a5b60

// @f4 0x1402a5bc0
// BGSCharacterTint::TextureSetEntry::GetType   bgscharactertint.cpp:297
namespace f4m_1402a5bd0 {
namespace BGSCharacterTint {
class TextureSetEntry;
enum class EntryType : uint32_t { kMask, kPalette, kTexture, kUnknown };

// src: RTTI and the modding community virtual interface.
EntryType GetType(TextureSetEntry*)
{
    return EntryType::kTexture;
}
}
}   // namespace f4m_1402a5bd0

// @f4 0x1402a5bd0
// BGSCharacterTint::Template::Groups::~Groups   bgscharactertint.cpp:1220
namespace f4m_1402a5be0 {
// Tears down an array: every element is visited by BSTArray_ForEach_4 with an empty functor, the heap block is freed
// (the clear is inlined twice, once from the owner and once from the array), then the count and the allocator are
// destroyed through their placeholder destructors.
struct ElementDestroyer
{
	ElementDestroyer() {}
};

struct ArrayOwner_1402a5be0
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase m_base;                // 10

	void Clear()
	{
		if (m_allocator.data)
		{
			m_allocator.Deallocate();
			BSTArrayBase& base = m_base;
			base.size = 0;
		}
	}

	void Template_Groups_dtor();
};

void BSTArray_ForEach_4(ArrayOwner_1402a5be0* a_array, const ElementDestroyer& a_functor);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

void ArrayOwner_1402a5be0::Template_Groups_dtor()
{
	BSTArray_ForEach_4(this, ElementDestroyer());
	Clear();
	Clear();
	BSTArrayBase_dtor(&m_base);
	BSTArrayHeapAllocator_dtor(&m_allocator);
}
}   // namespace f4m_1402a5be0

// @f4 0x1402a5d20
// BGSCharacterTint::Template::Groups::GetEntryByID   bgscharactertint.cpp:1240
namespace f4m_1402a5d30 {
// addr: 0x1402a5d30
// src: reasoned

extern "C" bool BSTArray_ForEach_2(void* groups, void* pred);

struct Elem_1402a5d30
{
    uint8_t  unk00[0x1c];
    uint16_t id;
};

Elem_1402a5d30* Template_Groups_GetEntryByID(void* groups, uint16_t id)
{
    void* target = groups;
    Elem_1402a5d30* result = NULL;
    auto lambda = [&id, &result](Elem_1402a5d30* elem) -> bool
    {
        if (elem->id == id)
        {
            result = elem;
            return true;
        }
        return false;
    };
    auto pred = &lambda;
    BSTArray_ForEach_2(target, &pred);
    return result;
}
}   // namespace f4m_1402a5d30

// @f4 0x1402a5d70
// BGSCharacterTint::Template::Groups::GetFirstEntryForSlot   bgscharactertint.cpp:1254
namespace f4m_1402a5d80 {
// addr: 0x1402a5d80
// src: reasoned from callee traversal and stack layout

struct Arguments_1402a5d80
{
    int32_t* key;
    void**   result;
};

struct Object_1402a5d80;
void BSTArray_ForEach_5(Object_1402a5d80* object, Arguments_1402a5d80* const& arguments);

struct Object_1402a5d80
{
    void* Template_Groups_GetFirstEntryForSlot(int32_t key);
};

void* Object_1402a5d80::Template_Groups_GetFirstEntryForSlot(int32_t key)
{
    Object_1402a5d80* self = this;
    void* result = NULL;
    Arguments_1402a5d80 arguments = { &key, &result };
    BSTArray_ForEach_5(self, &arguments);
    return result;
}
}   // namespace f4m_1402a5d80

// @f4 0x1402a5dc0
// BGSCharacterTint::Template::Entry::Create   bgscharactertint.cpp:767
namespace f4m_1402a5dd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* Template_Mask_ctor(void*, int, unsigned short);
void* Template_Palette_ctor(void*, int, unsigned short);
void* Template_TextureSet_ctor(void*, int, unsigned short);

void* Template_Entry_Create(int aeSlot, unsigned short ausID)
{
    int type = 0;
    if (aeSlot >= 7)
    {
        type = (aeSlot >= 0x15 ? 1 : 0) + 1;
    }
    switch (type)
    {
    case 0:
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        {
            void* result = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x30, 0, 0);
            if (result != 0)
            {
                return Template_Mask_ctor(result, aeSlot, ausID);
            }
        }
        break;
    case 1:
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        {
            void* result = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x48, 0, 0);
            if (result != 0)
            {
                return Template_Palette_ctor(result, aeSlot, ausID);
            }
        }
        break;
    case 2:
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        {
            void* result = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x40, 0, 0);
            if (result != 0)
            {
                return Template_TextureSet_ctor(result, aeSlot, ausID);
            }
        }
        break;
    }
    return 0;
}
}   // namespace f4m_1402a5dd0

// @f4 0x1402a5f40
// BGSCharacterTint::Template::Entry::GetDefaultValue   bgscharactertint.cpp:807
namespace f4m_1402a5f50 {
// Returns zero as a float.
float Template_Entry_GetDefaultValue() { return 0.0f; }
}   // namespace f4m_1402a5f50

// @f4 0x1402a5f50
// BGSCharacterTint::Template::Entry::InitItem   bgscharactertint.cpp:813
namespace f4m_1402a5f60 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void TESCondition_InitItem(void*);

void Template_Entry_InitItem(Object* apArg1)
{
    TESCondition_InitItem(&apArg1->m10);
}
}   // namespace f4m_1402a5f60

// @f4 0x1402a5f60
// BGSCharacterTint::Template::Entry::Clone   bgscharactertint.cpp:743
namespace f4m_1402a5f70 {
extern "C" void* Template_Entry_Create(uint32_t a, uint16_t b, void* c);

struct Obj_1402a5f70 {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint16_t unk1c;
};

extern "C" void* Template_Entry_Clone(Obj_1402a5f70* self, void* arg)
{
    void* result = Template_Entry_Create(self->unk18, self->unk1c, arg);
    void** vtable = *reinterpret_cast<void***>(result);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[3]);
    fn(result, self);
    return result;
}
}   // namespace f4m_1402a5f70

// @f4 0x1402a5fa0
// BGSCharacterTint::Template::Entry::CopyData   bgscharactertint.cpp:752
namespace f4m_1402a5fb0 {
// Forward declarations for types not in shared headers
struct TESCondition;

// Callee declarations
extern "C" void __fastcall BSFixedStringCS_op_assign(BSFixedString *dst, const BSFixedString *src);
extern "C" void __fastcall TESCondition_Copy(TESCondition **dst, TESCondition **src, void *unk);

// EntrySlot enum values from PDB
enum EntrySlot {
    Slot_Palettes_Start = 7,
    Slot_Textures_Start = 0x15
};

// BGSCharacterTint::Template::Entry layout from F4SE (offsets match disassembly)
struct Entry {
    void *vtable;              // 0x00
    BSFixedString name;        // 0x08
    TESCondition *conditions;  // 0x10
    uint32_t slot;             // 0x18
    uint16_t templateIndex;    // 0x1C
    uint8_t flags;             // 0x1E
    uint8_t pad1F;             // 0x1F
};

// BGSCharacterTint::Template::Entry::CopyData  // src: PDB 1.10.155
void __fastcall Template_Entry_CopyData(Entry *pThis, Entry *arCopy)
{
    int v2 = 0;
    EntrySlot eSlot = (EntrySlot)arCopy->slot;
    int v6 = 0;
    if (eSlot >= Slot_Palettes_Start) {
        v6 = (eSlot >= Slot_Textures_Start) + 1;
    }
    EntrySlot v7 = (EntrySlot)pThis->slot;
    if (v7 >= Slot_Palettes_Start) {
        v2 = (v7 >= Slot_Textures_Start) + 1;
    }
    if (v2 == v6) {
        BSFixedStringCS_op_assign(&pThis->name, &arCopy->name);
        uint8_t cFlags = arCopy->flags;
        pThis->flags = cFlags;
        TESCondition_Copy(&pThis->conditions, &arCopy->conditions, nullptr);
    }
}
}   // namespace f4m_1402a5fb0

// @f4 0x1402a6020
// BGSCharacterTint::Template::Entry::Load   bgscharactertint.cpp:820
namespace f4m_1402a6030 {
// Stand-ins for the engine types whose layouts the shared headers do not carry yet.
enum CHUNK_ID
{
    CHUNK_TTGP = 0x50475454,
    CHUNK_TTEB = 0x42455454,
    CHUNK_TTEF = 0x46455454,
    CHUNK_CTDA = 0x41445443
};

class TESFile;

struct BGSLocalizedString
{
    void LoadChunk(TESFile& apFile);

    void* data;
};

struct TESCondition
{
    void Load(TESFile* apFile);

    void* head;
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
};

class BGSCharacterTint
{
public:
    class Template
    {
    public:
        class Entry
        {
        public:
            virtual ~Entry();
            virtual void Unk_01();
            virtual void Unk_02();
            virtual void Unk_03();
            virtual void Unk_04(TESFile* apFile);

            void Load(TESFile* apFile);

            BGSLocalizedString localizedString;
            TESCondition condition;
            uint8_t unk18[6];
            uint8_t unk1E;
        };
    };
};

// src: PC_PDB_2019 0x1402a6030
void BGSCharacterTint::Template::Entry::Load(TESFile* apFile)
{
    if (apFile->GetTESChunk() != CHUNK_TTGP)
        return;

    localizedString.LoadChunk(*apFile);
    if (!apFile->NextChunk())
        return;

    if (apFile->GetTESChunk() == CHUNK_TTEB)
    {
        if (!apFile->NextChunk())
            return;
    }

    if (apFile->GetTESChunk() == CHUNK_TTEF)
    {
        uint16_t ussaveFlags = 0;
        apFile->GetChunkData(&ussaveFlags, 2);
        unk1E = static_cast<uint8_t>(ussaveFlags);
        if (!apFile->NextChunk())
            return;
    }

    while (apFile->GetTESChunk() == CHUNK_CTDA)
    {
        condition.Load(apFile);
        if (!apFile->NextChunk())
            return;
    }

    Unk_04(apFile);
}
}   // namespace f4m_1402a6030

// @f4 0x1402a6120
// BGSCharacterTint::Template::Mask::CopyData   bgscharactertint.cpp:854
namespace f4m_1402a6130 {
extern "C" void BSFixedStringCS_op_assign(void* a, void* b);
extern "C" void TESCondition_Copy(void* a, void* b, uint32_t c);
extern "C" void BSFixedString_op_assign(void* a, void* b);

struct Cls_1402a6130 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    int32_t unk18;
    uint8_t unk1c[2];
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[8];
    uint32_t unk28;
};

static inline int Helper_1402a6130(int32_t v)
{
    int r = 0;
    if (v >= 7) {
        r = (v >= 0x15) ? 1 : 0;
        ++r;
    }
    return r;
}

extern "C" void Template_Mask_CopyData(Cls_1402a6130* self, Cls_1402a6130* other)
{
    int a = Helper_1402a6130(other->unk18);
    int b = Helper_1402a6130(self->unk18);
    if (b == a) {
        BSFixedStringCS_op_assign(self->unk08, other->unk08);
        uint8_t v = other->unk1e;
        self->unk1e = v;
        TESCondition_Copy(self->unk10, other->unk10, 0);
    }
    int c = Helper_1402a6130(other->unk18);
    if (c == 0 || Helper_1402a6130(other->unk18) == 1) {
        BSFixedString_op_assign(self->unk20, other->unk20);
        self->unk28 = other->unk28;
    }
}
}   // namespace f4m_1402a6130

// @f4 0x1402a61e0
// BGSCharacterTint::Template::Mask::LoadImpl   bgscharactertint.cpp:868
namespace f4m_1402a61f0 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

struct TESFile;
uint32_t TESFile_GetTESChunk(TESFile* file);
bool TESFile_NextChunk(TESFile* file);
bool TESFile_GetChunkData(TESFile* file, void* data, uint32_t size);
bool TESFile_GetChunkData_2(TESFile* file, char* buffer);

struct TerminalEntry {
    void Template_Mask_LoadImpl(TESFile* file);

    uint8_t unk00[0x20];
    BSFixedString text;
    uint32_t type;
};

// Loads the entry text (TETT) and its type (TETB).
void TerminalEntry::Template_Mask_LoadImpl(TESFile* file) {
    if (TESFile_GetTESChunk(file) == 0x54455454) {
        char buffer[0x104];
        TESFile_GetChunkData_2(file, buffer);
        text = buffer;
        if (TESFile_NextChunk(file) && TESFile_GetTESChunk(file) == 0x42455454) {
            uint32_t value = 0;
            TESFile_GetChunkData(file, &value, 4);
            type = value >= 5 ? 0 : value;
            TESFile_NextChunk(file);
        }
    }
}
}   // namespace f4m_1402a61f0

// @f4 0x1402a62a0
// BGSCharacterTint::Template::Palette::ColorValue::LoadFrom   bgscharactertint.cpp:904
namespace f4m_1402a62b0 {
namespace BSStreamer
{
    // src: PC_PDB_2019 (class name from LoadFrom's signature)
    class ScrapStreamer
    {
    public:
        // src: reasoned name
        template <class T> void Read(T& value) const
        {
            uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
            for (uint32_t i = 0; i < sizeof(T); ++i)
            {
                bytes[i] = *current++;
            }
        }

        void* unk00;
        void* unk08;
        mutable const uint8_t* current; // src: reasoned name
        uint16_t version;               // src: reasoned name
    };
}

namespace BGSCharacterTint
{
    namespace Template
    {
        // src: PC_PDB_2019 (class name)
        class Palette
        {
        public:
            // src: PC_PDB_2019 (class name)
            class ColorValue
            {
            public:
                // src: PC_PDB_2019 0x1402a62b0
                void LoadFrom(const BSStreamer::ScrapStreamer& stream);

                uint64_t color;      // src: reasoned name
                float alpha;         // src: reasoned name
                uint32_t blendOp;    // src: reasoned name
                uint16_t index;      // src: reasoned name
            };
        };
    }
}

// src: PC_PDB_2019 0x1402a62b0
void BGSCharacterTint::Template::Palette::ColorValue::LoadFrom(const BSStreamer::ScrapStreamer& stream)
{
    uint32_t colorID = 0;
    stream.Read(colorID);
    stream.Read(alpha);
    stream.Read(index);
    if (stream.version >= 0x6e)
    {
        stream.Read(blendOp);
    }
    color = colorID;
}
}   // namespace f4m_1402a62b0

// @f4 0x1402a63a0
// BGSCharacterTint::Template::Palette::GetDefaultValue   bgscharactertint.cpp:976
namespace f4m_1402a63b0 {
struct S_1402a63b0 { char pad0[0x28]; uint32_t idx; char pad2c[4]; char* base; char pad38[8]; uint32_t count; };
float Template_Palette_GetDefaultValue(S_1402a63b0* self)
{
    uint32_t i = self->idx;
    float r = 0.0f;
    if (i < self->count) {
        uint64_t k = (uint64_t)i + (uint64_t)i * 2;
        r = *(float*)(self->base + k * 8 + 8);
    }
    return r;
}
}   // namespace f4m_1402a63b0

// @f4 0x1402a63d0
// BGSCharacterTint::Template::Palette::GetDefaultColor   bgscharactertint.cpp:950
namespace f4m_1402a63e0 {
struct Obj_1402a63e0 { char pad0[0x30]; uint32_t id; char pad34[0xc]; uint8_t flags; };
struct S_1402a63e0 { char pad0[0x28]; uint32_t idx; char pad2c[4]; Obj_1402a63e0** base; char pad38[8]; uint32_t count; };
uint32_t Template_Palette_GetDefaultColor(S_1402a63e0* self)
{
    uint32_t i = self->idx;
    uint32_t r = 0xffffff;
    if (i < self->count) {
        uint64_t k = (uint64_t)i + (uint64_t)i * 2;
        Obj_1402a63e0* o = self->base[k];
        if (o) r = (o->flags & 2) ? 0 : o->id;
    }
    return r;
}
}   // namespace f4m_1402a63e0

// @f4 0x1402a6410
// BGSCharacterTint::Template::Palette::GetDefaultSwatchID   bgscharactertint.cpp:964
namespace f4m_1402a6420 {
struct StateEntry
{
    void* data;
    void* transition;
    uint16_t id;
};

struct StateTable
{
    uint32_t currentIndex;
    StateEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct StateController
{
    const StateTable& States() const
    {
        const size_t stateTableOffset = 0x28;
        return *reinterpret_cast<const StateTable*>(
            reinterpret_cast<const char*>(this) + stateTableOffset);
    }
};

uint16_t Template_Palette_GetDefaultSwatchID(const StateController* controller)
{
    const StateTable& states = controller->States();
    uint16_t id = 0xffff;
    if (states.currentIndex < states.count)
        id = states.entries[states.currentIndex].id;
    return id;
}
}   // namespace f4m_1402a6420

// @f4 0x1402a6520
// BGSCharacterTint::Template::Palette::GetTintingSwatchIndex   bgscharactertint.cpp:1033
namespace f4m_1402a6530 {
struct Elem
{
    uint8_t  m_auGap00[0x10];
    uint16_t m_uField10;
    uint8_t  m_auGap12[6];
};

struct Self
{
    uint8_t  m_auGap00[0x30];
    Elem*    m_pField30;
    uint8_t  m_auGap38[8];
    uint32_t m_uField40;
};

int Template_Palette_GetTintingSwatchIndex(Self* self, uint16_t key)
{
    uint32_t count = self->m_uField40;
    int result = -1;
    uint32_t i = 0;
    Elem*& arr = self->m_pField30;
    do
    {
        if (i >= count)
            break;
        if (key == arr[i].m_uField10)
            result = (int)i;
        i++;
    } while (result == -1);
    return result;
}
}   // namespace f4m_1402a6530

// @f4 0x1402a66a0
// BGSCharacterTint::Template::Palette::InitItem   bgscharactertint.cpp:923
namespace f4m_1402a66b0 {
struct Object;
struct Localm28;
struct Local8;

struct Member10_Object
{
	char data[0x18];
};

struct Member30_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned int u28;
	char pad2c[0x4];
	Member30_Object k30;
	unsigned int u40;
};

struct Localm28
{
	void* p0;
	void* p8;
	Object* p10;
};

struct Local8
{
	unsigned int u0;
};

void TESCondition_InitItem(void*);
unsigned __int64 BSTArray_ConditionalRemove_2(void*, void*, unsigned int);

unsigned __int64 Template_Palette_InitItem(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	Local8 kLocal8;
	TESCondition_InitItem(&apThis->k10);
	kLocalm28.p0 = &auiArg1;
	kLocal8.u0 = 0;
	kLocalm28.p10 = apThis;
	kLocalm28.p8 = &kLocal8;
	unsigned __int64 r1 = BSTArray_ConditionalRemove_2(&apThis->k30, &kLocalm28, 0);
	if (!apThis->u40)
	{
	apThis->u28 = 0xffffffff;
	}
	return r1;
}
}   // namespace f4m_1402a66b0

// @f4 0x1402a6710
// BGSCharacterTint::Template::Palette::CopyData   bgscharactertint.cpp:887
namespace f4m_1402a6720 {
extern "C" void BSFixedStringCS_op_assign(void* dst, void* src);
extern "C" void TESCondition_Copy(void* dst, void* src, uint32_t a);
extern "C" void BSFixedString_op_assign(void* dst, void* src);
extern "C" void BSTArray_CopyTo(void* dst, void* src);

struct Cls_1402a6720 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    int32_t unk18;
    uint8_t unk1c[2];
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[8];
    uint32_t unk28;
    uint8_t unk2c[4];
    uint8_t unk30[8];
};

static inline int Classify_1402a6720(int32_t v)
{
    int r = 0;
    if (v >= 7) {
        r = (v >= 0x15) ? 1 : 0;
        r += 1;
    }
    return r;
}

extern "C" void Template_Palette_CopyData(Cls_1402a6720* self, Cls_1402a6720* other)
{
    int32_t edx = other->unk18;

    int a = Classify_1402a6720(edx);
    int32_t r8d = self->unk18;
    int c = Classify_1402a6720(r8d);
    if (c != a) {
        return;
    }

    int c2 = Classify_1402a6720(edx);
    int a2 = Classify_1402a6720(r8d);
    if (a2 == c2) {
        BSFixedStringCS_op_assign(&self->unk08, &other->unk08);
        uint8_t b = other->unk1e;
        self->unk1e = b;
        TESCondition_Copy(&self->unk10, &other->unk10, 0);
    }

    if (Classify_1402a6720(other->unk18) == 1) {
        BSFixedString_op_assign(&self->unk20, &other->unk20);
        self->unk28 = other->unk28;
        BSTArray_CopyTo(&other->unk30, &self->unk30);
    }
}
}   // namespace f4m_1402a6720

// @f4 0x1402a67f0
// BGSCharacterTint::Template::Palette::LoadImpl   bgscharactertint.cpp:1047
namespace f4m_1402a6800 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString::operator=)
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

// A plugin file being read chunk by chunk.
class Unknown1402a6800File;

uint32_t TESFile_GetTESChunk(Unknown1402a6800File* file);
void TESFile_GetChunkData_2(Unknown1402a6800File* file, char* text);
void TESFile_NextChunk(Unknown1402a6800File* file);
void TESFile_GetChunkData(Unknown1402a6800File* file, void* data, uint32_t size);

class Unknown1402a6800File {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint16_t unk2b0;
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t unk2b8;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402a6800Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the chunk.
struct Unknown1402a6800Item {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

static const uint32_t kUnknown1402a6800ItemSize = sizeof(Unknown1402a6800Item);

// A temporary buffer that frees itself.
struct Unknown1402a6800Buffer {
    void* data;
};

void MemoryManager_AutoScrapBuffer_ctor(Unknown1402a6800Buffer* buffer, size_t size, uint32_t alignment) throw();
void MemoryManager_AutoScrapBuffer_dtor(Unknown1402a6800Buffer* buffer) throw();

void TESFile_GetChunkDataStructArrayStream(Unknown1402a6800File* file, Unknown1402a6800Item* items, uint32_t count);

// A BSTArray of 24-byte entries.
struct Unknown1402a6800Array {
    void Add(const Unknown1402a6800Item& item)
    {
        Unknown1402a6800Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown1402a6800ItemSize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1402a6800Item*>(allocator.data) + index) Unknown1402a6800Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The chunk types this object reads.
static const uint32_t kUnknown1402a6800ChunkTETT = 0x54455454;
static const uint32_t kUnknown1402a6800ChunkTECT = 0x43455454;
static const uint32_t kUnknown1402a6800ChunkTEDT = 0x44455454;

class Unknown1402a6800 {
public:
    void Template_Palette_LoadImpl(Unknown1402a6800File* file);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSFixedString unk20;
    uint32_t unk28;
    Unknown1402a6800Array unk30;
};

// Reads the text, the entries and the value chunks of the object.
void Unknown1402a6800::Template_Palette_LoadImpl(Unknown1402a6800File* file)
{
    if (TESFile_GetTESChunk(file) == kUnknown1402a6800ChunkTETT) {
        char text[260];
        TESFile_GetChunkData_2(file, text);
        unk20 = text;
        TESFile_NextChunk(file);
    }
    if (TESFile_GetTESChunk(file) == kUnknown1402a6800ChunkTECT) {
        uint32_t entrySize = file->unk2b0 < 0x6e ? 10 : 14;
        uint32_t count = file->unk2b8 / entrySize;
        Unknown1402a6800Buffer buffer;
        MemoryManager_AutoScrapBuffer_ctor(&buffer, count * sizeof(Unknown1402a6800Item), 8);
        Unknown1402a6800Item* items = static_cast<Unknown1402a6800Item*>(buffer.data);
        TESFile_GetChunkDataStructArrayStream(file, items, count);
        for (uint32_t i = 0; i < count; ++i) {
            if (items[i].unk0c > 4) {
                items[i].unk0c = 0;
            }
            unk30.Add(items[i]);
        }
        TESFile_NextChunk(file);
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }
    if (TESFile_GetTESChunk(file) == kUnknown1402a6800ChunkTEDT) {
        TESFile_GetChunkData(file, &unk28, 4);
        TESFile_NextChunk(file);
    }
}
}   // namespace f4m_1402a6800

// @f4 0x1402a69e0
// BGSCharacterTint::Template::TextureSet::GetDefaultValue   bgscharactertint.cpp:1093
namespace f4m_1402a69f0 {
// Owner of a float at 0x3c; the class is not identified yet.
class Unknown1402a69f0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int unk38;
    float unk3c;

    float Template_TextureSet_GetDefaultValue() const;
};

// Returns the float stored at 0x3c.
float Unknown1402a69f0::Template_TextureSet_GetDefaultValue() const
{
    return unk3c;
}
}   // namespace f4m_1402a69f0

// @f4 0x1402a69f0
// BGSCharacterTint::Template::TextureSet::CopyData   bgscharactertint.cpp:1102
namespace f4m_1402a6a00 {
void BSFixedStringCS_op_assign(void* dest, const void* source);              // assigns the name string

void BSFixedString_op_assign(void* dest, const void* source);              // copies a texture path string
void TESCondition_Copy(void* dest, const void* source, int flags);   // copies the condition list

// src: RTTI
class BGSCharacterTint
{
public:
    // src: RTTI
    class Template
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        // Copies another template of the same slot group.
        virtual void CopyFrom(const Template& other) // slot 3
        {
            int32_t group = other.GetGroup();
            if (GetGroup() == group)
            {
                BSFixedStringCS_op_assign(name, other.name);
                flag1E = other.flag1E;
                TESCondition_Copy(conditions, other.conditions, 0);
            }
        }

        // The slot group of the template: 0 for slots below 7, 1 below 21, 2 above.
        int32_t GetGroup() const
        {
            if (slot < 7)
                return 0;
            return slot >= 0x15 ? 2 : 1;
        }

        uint8_t       name[8]; // 0x08
        uint8_t       conditions[8]; // 0x10
        int32_t       slot;       // 0x18
        uint16_t      unk1C;
        uint8_t       flag1E;     // 0x1E
    };

    // src: RTTI
    class TextureSet : public Template
    {
    public:
        virtual void CopyFrom(const Template& other);

        uint8_t  diffuse[8]; // 0x20
        uint8_t  normal[8];  // 0x28
        uint8_t  specular[8]; // 0x30
        uint32_t unk38;      // 0x38
        uint32_t unk3C;      // 0x3C
    };
};

// Copies another tint template of the same slot group, including its texture paths.
void BGSCharacterTint::TextureSet::CopyFrom(const Template& base)
{
    Template::CopyFrom(base);
    const TextureSet& other = static_cast<const TextureSet&>(base);
    if (GetGroup() == other.GetGroup())
    {
        slot = other.slot;
        BSFixedString_op_assign(diffuse, other.diffuse);
        BSFixedString_op_assign(normal, other.normal);
        BSFixedString_op_assign(specular, other.specular);
        unk3C = other.unk3C;
        unk38 = other.unk38;
    }
}
}   // namespace f4m_1402a6a00

// @f4 0x1402a6ad0
// BGSCharacterTint::Template::TextureSet::LoadImpl   bgscharactertint.cpp:1119
namespace f4m_1402a6ae0 {
struct PluginReader;
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

struct TextureSetData
{
    FixedString primaryTexture;
    FixedString secondaryTexture;
    FixedString tertiaryTexture;
    uint32_t blendSettings;
    uint32_t detailSettings;
};

struct TintTextureSet
{
    TextureSetData& Data()
    {
        const size_t textureDataOffset = 0x20;
        return *reinterpret_cast<TextureSetData*>(reinterpret_cast<char*>(this) + textureDataOffset);
    }

    void Template_TextureSet_LoadImpl(PluginReader* reader);
};

FixedString* BSFixedString_op_shift_left(FixedString* destination, const char* source);
void TESFile_GetChunkData_2(PluginReader* reader, char* destination);
uint32_t TESFile_GetTESChunk(PluginReader* reader);
bool TESFile_NextChunk(PluginReader* reader);
void TESFile_GetChunkData(PluginReader* reader, void* destination, uint32_t size);

inline void ReadTexturePath(PluginReader* reader, char* path, FixedString& destination)
{
    TESFile_GetChunkData_2(reader, path);
    BSFixedString_op_shift_left(&destination, path);
    TESFile_NextChunk(reader);
}

void TintTextureSet::Template_TextureSet_LoadImpl(PluginReader* reader)
{
    char texturePath[260];
    ReadTexturePath(reader, texturePath, Data().primaryTexture);
    ReadTexturePath(reader, texturePath, Data().secondaryTexture);
    ReadTexturePath(reader, texturePath, Data().tertiaryTexture);

    const uint32_t blendChunk = 0x42455454;
    const uint32_t detailChunk = 0x44455454;
    if (TESFile_GetTESChunk(reader) == blendChunk)
    {
        uint32_t settings = 0;
        TESFile_GetChunkData(reader, &settings, sizeof(settings));
        Data().blendSettings = settings;
        if (!TESFile_NextChunk(reader))
            return;
    }
    if (TESFile_GetTESChunk(reader) == detailChunk)
    {
        TESFile_GetChunkData(reader, &Data().detailSettings, sizeof(Data().detailSettings));
        TESFile_NextChunk(reader);
    }
}
}   // namespace f4m_1402a6ae0

// @f4 0x1402a6df0
// <lambda_1f408fee44eb9cbbc8b072094539564b>::operator()   bgscharactertint.cpp:312
namespace f4m_1402a6e00 {
struct Item_1402a6e00
{
    char pad00[0x10];
    uint16_t id;
};

struct Elem_1402a6e00
{
    char pad00[0x1c];
    uint16_t id;
};

struct List_1402a6e00
{
    char pad00[0x10];
    Elem_1402a6e00** data;
    char pad18[8];
    uint32_t size;

    Elem_1402a6e00** begin() { return size == 0 ? 0 : data; }
    Elem_1402a6e00** end() { return size == 0 ? 0 : data + size; }
};

struct Ctx_1402a6e00
{
    Item_1402a6e00** head;
    uint32_t* out;
    uint32_t* cursor;
    uint32_t* count;
    Item_1402a6e00*** items;
};

// src: PC_PDB_2019 0x1402a6e00
int lambda_1f408fee_op_call(Ctx_1402a6e00* ctx, List_1402a6e00* list)
{
    int result = 1;
    Elem_1402a6e00** it = list->begin();
    Elem_1402a6e00** last = list->end();
    for (; it != last; ++it)
    {
        Elem_1402a6e00* e = *it;
        uint16_t id = e->id;
        Item_1402a6e00** headPtr = ctx->head;
        if (headPtr[0]->id == id)
        {
            result = 0;
            *ctx->out = *ctx->cursor;
        }
        else
        {
            uint32_t idx = *ctx->cursor;
            if (idx < *ctx->count && (*ctx->items)[idx]->id == id)
                (*ctx->cursor)++;
        }
    }
    return result;
}
}   // namespace f4m_1402a6e00

// @f4 0x1402a6eb0
// <lambda_55a838d7757c9104bb4bcb5c1a0439ae>::operator()   bgscharactertint.cpp:343
namespace f4m_1402a6ec0 {
// Produces the value that is appended to the collection.  src: reasoned name
extern "C" void* BGSCharacterTint_Entry_Clone(void* description);

// A heap-backed BSTArray: the heap allocator's data and capacity followed by the element count.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator heap;  // 0x00
    BSTArrayBase base;           // 0x10
};

// Appends one uninitialized slot through the shared BSTArrayBase entry point.  src: reasoned name
__forceinline uint32_t AddUninitializedSlot(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator,
                                            uint32_t capacity, uint32_t itemSize)
{
    return base->AddUninitialized(const_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), capacity, itemSize);
}

// Appends the value produced from the description to the array held by the context.  src: reasoned name
int CollectHeapPointer(void* context, void* description)
{
    void* value = BGSCharacterTint_Entry_Clone(description);
    HeapArray* array = *(HeapArray**)context;

    uint32_t index = AddUninitializedSlot(&array->base,
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->heap), array->heap.capacity, 8);

    int result = 1;
    void** slot = &((void**)array->heap.data)[index];
    if (slot)
        *slot = value;

    return result;
}
}   // namespace f4m_1402a6ec0

// @f4 0x1402a6f40
// <lambda_9143ac06a0bbe42cf4357290b2f14a89>::operator()   bgscharactertint.cpp:393
namespace f4m_1402a6f50 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// The tint layers a character can wear.
class BGSCharacterTint
{
public:
    class Template
    {
    public:
        // A tint layer of a race's template list.
        class Entry
        {
        public:
            unsigned char ucData[0x18];  // 0x00
            unsigned int eType;          // 0x18
            unsigned short usID;         // 0x1C
        };
    };

    // A tint layer applied to a character.
    class Entry
    {
    public:
        static Entry* Create(const Template::Entry& arTemplate);

        void* pVtable;               // 0x00
        const Template::Entry* pTemplate;   // 0x08
        unsigned short usID;         // 0x10
    };
};

template <class T, class A> T* begin(BSTArray<T, A>& arArray) { return arArray.size == 0 ? 0 : (T*)arArray.data; }
template <class T, class A> T* end(BSTArray<T, A>& arArray) { return arArray.size == 0 ? 0 : (T*)arArray.data + arArray.size; }

template <>
class BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(BGSCharacterTint::Entry* const& arValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        const unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(BGSCharacterTint::Entry*));
        if (uiIndex != (unsigned int)-1)
            new (&((BGSCharacterTint::Entry**)data)[uiIndex]) BGSCharacterTint::Entry*(arValue);
    }
};

// The lambda that adds an entry for each template the character does not have yet.
struct AddMissingEntries
{
    BSContainer::ForEachResult lambda_9143ac06_op_call(const BGSCharacterTint::Template::Entry* apTemplate) const;

    BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>* pEntries;  // 0x00
    const bool* pbSkipType23;                                           // 0x08
};

// src: PC_PDB_2019 0x1402a6f50
BSContainer::ForEachResult AddMissingEntries::lambda_9143ac06_op_call(const BGSCharacterTint::Template::Entry* apTemplate) const
{
    const unsigned short usID = apTemplate->usID;
    BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>& rEntries = *pEntries;
    BGSCharacterTint::Entry* pEntry = 0;
    for (BGSCharacterTint::Entry** pIter = begin(rEntries), **pEnd = end(rEntries); pIter != pEnd; ++pIter)
    {
        if ((*pIter)->usID == usID)
        {
            pEntry = *pIter;
            break;
        }
    }
    if (pEntry)
    {
        pEntry->pTemplate = apTemplate;
    }
    else if (!(*pbSkipType23 && apTemplate->eType == 23))
    {
        BGSCharacterTint::Entry* pNew = BGSCharacterTint::Entry::Create(*apTemplate);
        pNew->pTemplate = apTemplate;
        pEntries->push_back(pNew);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_1402a6f50

// @f4 0x1402a7060
// <lambda_405795701d86322eee8b1269d7edbd09>::operator()   bgscharactertint.cpp:415
namespace f4m_1402a7070 {
// A tint entry of a character; slot 4 asks whether the entry no longer fits a tint template.
// src: reasoned (the code reads the template index at +0x10 and calls slot 4 with the found template)
struct TintEntry
{
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual bool VFunc4(void* apTemplate);

    uint64_t unk08;
    uint16_t usIndex;
};

// The lambda that looks for a template by index: it captures the index and the result by reference.
// src: reasoned (layout from the code)
struct FindTemplateFunctor
{
    uint16_t* pIndex;
    void** ppFound;
};

// The lambda handed to ForEach: it captures the search lambda by reference.
// src: PC_PDB_2019 (BSTArray<BGSCharacterTint::Template::Group*>::ForEach<lambda> is the callee)
struct GroupVisitor
{
    FindTemplateFunctor* pFind;
    GroupVisitor(FindTemplateFunctor* apFind) : pFind(apFind) {}
};

// BSTArray<BGSCharacterTint::Template::Group*>  src: PC_PDB_2019 (callee name)
class GroupArray
{
public:
    void BSTArray_ForEach_2(const GroupVisitor& arVisitor);   // ForEach<lambda>
};

struct GroupHolder
{
    GroupArray* pGroups;
};

// Stands in for the lambda in BGSCharacterTint.cpp: it captures the template groups by reference.
// src: PC_PDB_2019 0x1402a7070 (<lambda_405795701d86322eee8b1269d7edbd09>::operator())
struct TintCleanupFunctor
{
    GroupHolder* pHolder;

    int lambda_40579570_op_call(TintEntry* apEntry, bool& arbRemove) const;
};

// Finds the tint template with the given index in the groups, or 0.
static inline void* FindTemplate(GroupArray* apGroups, uint16_t ausIndex)
{
    void* pFound = 0;
    FindTemplateFunctor kFind = { &ausIndex, &pFound };
    apGroups->BSTArray_ForEach_2(GroupVisitor(&kFind));
    return pFound;
}

// Marks a tint entry for removal when its template is gone or rejects it; always continues.
// src: PC_PDB_2019 0x1402a7070
int TintCleanupFunctor::lambda_40579570_op_call(TintEntry* apEntry, bool& arbRemove) const
{
    void* pFound = FindTemplate(pHolder->pGroups, apEntry->usIndex);
    arbRemove = !pFound || apEntry->VFunc4(pFound);
    return 1;
}
}   // namespace f4m_1402a7070

// @f4 0x1402a7110
// <lambda_36ffe065fbdda386759b07a5b5f614ab>::operator()   bgscharactertint.cpp:513
namespace f4m_1402a7120 {
class BGSSaveLoadBuffer {
public:
  char *pBuffer;
};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned auiFlags);
  template <class T> __forceinline void Write(T aValue) {
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      ExpandBuffer(end);
    *reinterpret_cast<T *>(Buffer.pBuffer + iBufferPosition) = aValue;
    iBufferPosition = end;
  }
  template <class T> __forceinline void SaveData(const T *apData, unsigned auiSize = sizeof(T), unsigned auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned int auiMinSize);

public:
  BGSSaveLoadBuffer Buffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

namespace BGSCharacterTint {
class Entry {
public:
  virtual ~Entry();
  virtual bool GetIsIdentical(const Entry &arCompare) const;
  virtual void CopyData(const Entry &arCopy);
  virtual void SetFromTemplateDefault(const void *apTemplate);
  virtual bool GetMatchesTemplateDefault(const void *apTemplate) const;
  virtual int GetType() const;
  void *pTemplate;
  const unsigned short usIDLink;
  unsigned char cTintingValue;
};
class PaletteEntry : public Entry {
public:
  unsigned int uiTintingColor;
};
class Entries;
}

struct FindEntryFunctor {
  const unsigned short &arusID;
  BGSCharacterTint::Entry *&arpEntry;
  FindEntryFunctor(const unsigned short &ausID, BGSCharacterTint::Entry *&apEntry)
      : arusID(ausID), arpEntry(apEntry) {}
};

extern void BSTArray_ForEach_2(const BGSCharacterTint::Entries *apEntries, const FindEntryFunctor *const *apFunctor);

static __forceinline BGSCharacterTint::Entry *FindEntry(const BGSCharacterTint::Entries *apEntries,
                                                        unsigned short ausID) {
  BGSCharacterTint::Entry *pfound = 0;
  FindEntryFunctor functor(ausID, pfound);
  const FindEntryFunctor *pfunctor = &functor;
  BSTArray_ForEach_2(apEntries, &pfunctor);
  return pfound;
}

struct Closure {
  const BGSCharacterTint::Entries *pEntries;
  BGSSaveGameBuffer *&apBuffer;
};

// src: PC_PDB_2019 0x1402a7120
int lambda_36ffe065_op_call(Closure *self, BGSCharacterTint::Entry *apEntry) {
  if (FindEntry(self->pEntries, apEntry->usIDLink)) {
    unsigned short uiid = apEntry->usIDLink;
    self->apBuffer->SaveData(&uiid);
    unsigned int uicolor;
    if (apEntry->GetType() == 1) {
      uicolor = static_cast<BGSCharacterTint::PaletteEntry *>(apEntry)->uiTintingColor;
      self->apBuffer->SaveData(&uicolor);
    } else {
      uicolor = 0xffffffff;
      self->apBuffer->SaveData(&uicolor);
    }
    float fvalue = apEntry->cTintingValue * 0.01f;
    self->apBuffer->SaveData(&fvalue);
  } else {
    unsigned short uiignore16 = 0xffff;
    unsigned int uiignore32 = 0xffffffff;
    float fignore = FLT_MAX;
    self->apBuffer->SaveData(&uiignore16);
    self->apBuffer->SaveData(&uiignore32);
    self->apBuffer->SaveData(&fignore);
  }
  return 1;
}
}   // namespace f4m_1402a7120

// @f4 0x1402a7310
// <lambda_859ff83ce246fbbabbc08848e3d24d88>::operator()   bgscharactertint.cpp:554
namespace f4m_1402a7320 {
// src: PDB 1.10.155
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

// src: PDB 1.10.155
enum BGSCharacterTint_EntryType {
    Type_Palette = 1,
    Type_Texture = 2,
    Type_Unknown = 3,
};

struct TemplateEntry;
struct TemplateGroup;
struct TemplateGroups;
struct GetEntryByIDFunctor;
struct ForEachEntryFunctor;
struct ScrapStreamer;
struct TintEntry;
struct PaletteEntry;

void BSTArray_ForEach_2(const TemplateGroups* groups, const ForEachEntryFunctor* functor);

// BSStreamer::ScrapStreamer  // src: PDB 1.10.155
// ScrapAllocator { BufferA, uiSize } then BaseT { pLoc, usVersion }.
struct ScrapStreamer {
    void* BufferA;          // +0x00
    uint32_t uiSize;        // +0x08
    uint32_t pad0C;         // +0x0C
    uint8_t* pLoc;          // +0x10
    uint16_t usVersion;     // +0x18

    template <typename T>
    void Write(T value)
    {
        const uint8_t* pBytes = (const uint8_t*)&value;
        for (uint32_t i = 0; i < sizeof(T); ++i)
            *pLoc++ = pBytes[i];
    }
};

// BGSCharacterTint::Template::Groups::GetEntryByID::<lambda>  // src: PDB 1.10.155
struct GetEntryByIDFunctor {
    unsigned short* ausID;          // +0x00
    TemplateEntry** pret;           // +0x08
};

// BGSCharacterTint::Template::Groups::ForEachEntry::<lambda>  // src: PDB 1.10.155
struct ForEachEntryFunctor {
    const GetEntryByIDFunctor* t;   // +0x00
};

// BGSCharacterTint::Template::Groups  // src: PDB 1.10.155
// GroupsA (BSTArray<TemplateGroup*,BSTArrayHeapAllocator>) sits at offset 0.
struct TemplateGroups {
    char GroupsA[0x18];

    TemplateEntry* GetEntryByID(uint16_t ausID) const
    {
        TemplateEntry* pret = nullptr;
        GetEntryByIDFunctor findEntry = { &ausID, &pret };
        ForEachEntryFunctor forEachEntry = { &findEntry };
        BSTArray_ForEach_2(this, &forEachEntry);
        return pret;
    }
};

// BGSCharacterTint::Entry  // src: PDB 1.10.155
struct TintEntry {
    virtual void dtr_Entry();                                       // vtable slot 0
    virtual bool GetIsIdentical(const TintEntry* apEntry);          // slot 1
    virtual void CopyData(const TintEntry* apEntry);                // slot 2
    virtual void SetFromTemplateDefault(const TemplateEntry* apEntry);  // slot 3
    virtual bool GetMatchesTemplateDefault(const TemplateEntry* apEntry); // slot 4
    virtual BGSCharacterTint_EntryType GetType();                   // slot 5
    virtual void LoadFromImpl(const ScrapStreamer* apStreamer);     // slot 6

    void* pTemplate;            // +0x08
    uint16_t usIDLink;          // +0x10
    uint8_t cTintingValue;      // +0x12
};

// BGSCharacterTint::PaletteEntry  // src: PDB 1.10.155
struct PaletteEntry : TintEntry {
    uint32_t uiTintingColor;    // +0x18
    uint16_t usSwatchID;        // +0x1C
};

// BGSCharacterTint::Entries::SaveToBuffer::<lambda_859ff83ce246fbbabbc08848e3d24d88>  // src: PC_PDB_2019 0x1402a7320
struct SaveToBufferFunctor {
    const TemplateGroups* arTemplate;   // +0x00
    ScrapStreamer* arStreamer;          // +0x08

    BSContainer::ForEachResult operator()(TintEntry* apEntry);
};

BSContainer::ForEachResult SaveToBufferFunctor::operator()(TintEntry* apEntry)
{
    const TemplateEntry* pTemplateEntry = arTemplate->GetEntryByID(apEntry->usIDLink);
    if (pTemplateEntry != nullptr)
    {
        arStreamer->Write(apEntry->usIDLink);
        if (apEntry->GetType() == Type_Palette)
            arStreamer->Write(static_cast<PaletteEntry*>(apEntry)->uiTintingColor);
        else
            arStreamer->Write((uint32_t)0xFFFFFFFF);
        arStreamer->Write((float)apEntry->cTintingValue * 0.01f);
    }
    else
    {
        arStreamer->Write((uint16_t)0xFFFF);
        arStreamer->Write((uint32_t)0xFFFFFFFF);
        arStreamer->Write(3.402823466e38f);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1402a7320

// @f4 0x1402a74e0
// <lambda_0fa6185551cee19df72b5378b2e67197>::operator()   bgscharactertint.cpp:707
namespace f4m_1402a74f0 {
// BGSCharacterTint::Entry, stand-in with the fields this code touches
struct TintEntry
{
    uint8_t pad00[0x10];
    uint16_t formId;      // +0x10, the wanted entry's key
    uint8_t pad12[0x0A];
    uint16_t tintIndex;   // +0x1c, this entry's key
};

// BSTArray<BGSCharacterTint::Entry*> as this code sees it
struct TintEntryArray
{
    TintEntry** begin() const { return count == 0 ? 0 : entries; }
    TintEntry** end() const { return count == 0 ? 0 : entries + count; }

    uint8_t pad00[0x10];
    TintEntry** entries;   // +0x10
    uint8_t pad18[0x08];
    uint32_t count;        // +0x20
};

// the lambda's captured state
struct TintMatchContext
{
    TintEntry** wanted;    // +0x00, address of the wanted entry slot
    uint8_t* table;        // +0x08, scatter table (SetAtImpl's this is table + 8)
    uint32_t* counter;     // +0x10, the index passed to SetAtImpl and raised per entry
};

extern "C" bool BSTScatterTableBase_SetAtImpl(void* table, void* wantedSlot, uint32_t* index);

// src: PC_PDB_2019 0x1402a74f0
uint32_t lambda_0fa61855_op_call(TintMatchContext* context, const TintEntryArray* apGroup)
{
    uint32_t result = 1;
    TintEntry** current = apGroup->begin();
    TintEntry** end = apGroup->end();
    for (; current != end; ++current)
    {
        TintEntry* entry = *current;
        TintEntry* wanted = *context->wanted;
        if (wanted->formId == entry->tintIndex)
        {
            BSTScatterTableBase_SetAtImpl(context->table + 8, context->wanted, context->counter);
            result = 0;
        }
        ++*context->counter;
    }
    return result;
}
}   // namespace f4m_1402a74f0

// @f4 0x1402a7580
// <lambda_4ca0cd413df6d902f019a1f39ee409a0>::operator()   bgscharactertint.cpp:723
namespace f4m_1402a7590 {
namespace BSCRC32 {
    void __cdecl GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// src: PC_PDB_2019 0x1402a7590
struct TintEntry {
    const void* key;        // 0x00
    unsigned int value;     // 0x08
    unsigned int pad;       // 0x0c
    TintEntry* next;        // 0x10
};

struct TintTable {
    char pad0[0xc];
    unsigned int count;         // 0x0c
    char pad1[0x8];
    TintEntry* terminator;      // 0x18
    char pad2[0x8];
    TintEntry* entries;         // 0x28
};

union TintPtrBits {
    TintEntry* ptr;
    unsigned __int64 bits;
};

struct TintCompare {
    TintTable* table;           // 0x00
    // src: PC_PDB_2019 0x1402a7590 - character-tint entry sort comparator
    int operator()(const void* key1, const void* key2) const;
};

static TintEntry* FindEntry(TintTable* t, const void* key, unsigned int crc)
{
    TintEntry* found = nullptr;
    if (t->entries != nullptr)
    {
        TintEntry* entry = &t->entries[crc & (t->count - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != nullptr && entry != t->terminator);
        }
    }
    return found;
}

int TintCompare::operator()(const void* key1, const void* key2) const
{
    TintTable* t = this->table;
    int result = 0;
    unsigned int value1 = 0;

    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key1, 0);
    TintPtrBits bits1;
    bits1.ptr = FindEntry(t, key1, crc);
    if (bits1.ptr != nullptr)
        value1 = bits1.ptr->value;

    unsigned int value2 = 0;
    t = this->table;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key2, 0);
    TintPtrBits bits2;
    bits2.ptr = FindEntry(t, key2, crc);
    if (bits2.ptr != nullptr)
    {
        value2 = bits2.ptr->value;
        if (value1 < value2)
            return -1;
    }
    if (value1 > value2)
        result = 1;
    return result;
}
}   // namespace f4m_1402a7590

// @f4 0x1402a7710
// <lambda_7848109bf802a7009696e3b40ab455ed>::operator()   bgscharactertint.cpp:927
namespace f4m_1402a7720 {
// addr: 0x1402a7720
// src: reasoned, PC_PDB_2019 0x1402a7720

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436dfe28[];

void* TESForm_GetFile(void* form, int index);
void TESForm_AddCompileIndex(uint32_t* formId, void* file);
void* TESForm_GetFormByNumericID(uint32_t formId);

struct TintOwner_1402a7720 {
    uint8_t unk00[0x28];
    uint32_t count;
};

union TintSlot_1402a7720 {
    uint32_t formId;
    void* object;
};

struct Lambda_1402a7720 {
    void** form;
    uint32_t* index;
    TintOwner_1402a7720* owner;
};

int lambda_7848109b_op_call(Lambda_1402a7720* self, TintSlot_1402a7720* arValue, bool* arRemove)
{
    uint32_t uiid = arValue->formId;
    if (uiid != 0) {
        void* form = *self->form;
        uiid = arValue->formId;
        if (form == 0)
            goto done;
        TESForm_AddCompileIndex(&uiid, TESForm_GetFile(form, -1));
        arValue->object = __RTDynamicCast(TESForm_GetFormByNumericID(uiid), 0, DAT_1436cb140, DAT_1436dfe28, 0);
        if (arValue->object != 0)
            goto done;
    }
    {
        TintOwner_1402a7720* owner = self->owner;
        uint32_t count = owner->count;
        if (*self->index < count)
            owner->count = count - 1;
        *arRemove = true;
    }
done:
    ++*self->index;
    return 1;
}
}   // namespace f4m_1402a7720

// @f4 0x1402a7880
// <lambda_5b9aedcc7c7f74a9a4be1e8e06e55d0c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402a7890 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5b9aedcc_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402a7890

// @f4 0x1402a7910
// <lambda_ff872916a6eeef9bc187c20812aea1b7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402a7920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ff872916_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402a7920

// @f4 0x1402a7960
// <lambda_ff872916a6eeef9bc187c20812aea1b7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402a7970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ff872916(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402a7970

// @f4 0x1402a7b70
// ArrayPartitionRecursive<BGSCharacterTint::Entry *,<lambda_4ca0cd413df6d902f019a1f39ee409a0>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1402a7b80 {
class PipboyObject;

namespace {
struct ItemEntrySorter {};
}

extern int lambda_4ca0cd41_op_call(const void* self, PipboyObject* apP0, PipboyObject* apP1);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef PipboyObject* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x140c14d10
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && lambda_4ca0cd41_op_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && lambda_4ca0cd41_op_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_1402a7b80

// @f4 0x1402a7c60
// ArrayQuickSortRecursive<BGSCharacterTint::Entry *,<lambda_4ca0cd413df6d902f019a1f39ee409a0>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1402a7c70 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1402a7c70

// @f4 0x1402a7cf0
// BSCRC32::CRC<BGSCharacterTint::Entry *>   bscrc32.h:107
namespace f4m_1402a7d00 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402a7d00

// @f4 0x1402a7d10
// BSCRC32::CRC<BGSCharacterTint::Entry *>   bscrc32.h:96
namespace f4m_1402a7d20 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1402a7d20

// @f4 0x1402a7d30
// ClearArray<BGSCharacterTint::Entry,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1402a7d40 {
struct OwnedEntry;

struct OwnedEntryDispatch
{
    void (*destroy)(OwnedEntry*, uint32_t flags);
};

struct OwnedEntry
{
    OwnedEntryDispatch* dispatch;
};

struct OwnedEntryArray
{
    OwnedEntry** entries;
    size_t capacity;
    uint32_t count;

    OwnedEntry** Begin()
    {
        return count == 0 ? 0 : entries;
    }

    OwnedEntry** End()
    {
        return count == 0 ? 0 : entries + count;
    }
};

void BSTArrayHeapAllocator_Deallocate(OwnedEntryArray* array);

void ClearArray_f(OwnedEntryArray* array, bool freeStorage)
{
    OwnedEntry** first = array->Begin();
    OwnedEntry** last = array->End();
    for (; first != last; ++first)
    {
        OwnedEntry* entry = *first;
        if (entry)
            entry->dispatch->destroy(entry, 1);
    }

    if (array->entries)
    {
        if (freeStorage)
            BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace f4m_1402a7d40

// @f4 0x1402a7dc0
// ClearArray<BGSCharacterTint::Template::Group,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1402a7dd0 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach_4(RecordArray* array, DestroyFunctor* functor);

void ClearArray_2(RecordArray* array, bool freeMemory)
{
    DestroyFunctor functor;
    BSTArray_ForEach_4(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1402a7dd0

// @f4 0x1402a8130
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_7848109bf802a7009696e3b40ab455ed> >   bstarray.h:614
namespace f4m_1402a8140 {
class BGSColorForm : public TESForm
{
public:
    virtual ~BGSColorForm();
};

class TESFile;

// One entry of the color list: a form ID while loading, the resolved form afterwards.
struct ColorEntry
{
    union
    {
        uint32_t formID;
        TESForm* form;
    };
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

struct ColorIterator
{
    ColorIterator(ColorEntry* entry) : entry(entry) {}
    // The end of an array of size entries starting at data (null when the array is empty).
    ColorIterator(ColorEntry* data, uint32_t size) : entry(!size ? 0 : data + size) {}
    ~ColorIterator() {}

    ColorEntry* entry;
};

struct ColorArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct FileHolder
{
    TESFile* file;
};

struct LoadCounters
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t remaining;
};

struct ResolveContext
{
    FileHolder* holder;
    uint32_t* processed;
    LoadCounters* counters;
};

void* TESForm_GetFile(TESFile* file, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formID, void* fileInfo);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

void BSTArray_ConditionalRemove_2(ColorArray* list, ResolveContext* context, bool keepOrder)
{
    uint32_t formID;
    ColorIterator it(!list->size ? 0 : static_cast<ColorEntry*>(list->data));
    while (it.entry != ColorIterator(static_cast<ColorEntry*>(list->data), list->size).entry && true)
    {
        bool failed = false;
        uint32_t entryID = it.entry->formID;
        formID = entryID;
        if (entryID != 0)
        {
            TESFile* file = context->holder->file;
            formID = entryID;
            if (!file)
                goto next;
            TESForm_AddCompileIndex(&formID, TESForm_GetFile(file, -1));
            it.entry->form = dynamic_cast<BGSColorForm*>(TESForm_GetFormByNumericID(formID));
            if (it.entry->form)
                goto next;
        }
        if (*context->processed < context->counters->remaining)
            context->counters->remaining = context->counters->remaining - 1;
        failed = true;
next:
        ++*context->processed;
        if (failed)
        {
            if (keepOrder)
            {
                uint32_t index = (uint32_t)(it.entry - static_cast<ColorEntry*>(list->data));
                uint32_t after = list->size - index - 1;
                uint32_t count = after < 1 ? after : 1;
                list->MoveItems(list->data, index, list->size - count, count, sizeof(ColorEntry));
                --list->size;
                it = ColorIterator(!list->size ? 0 : static_cast<ColorEntry*>(list->data) + index);
            }
            else
            {
                uint32_t index = (uint32_t)(it.entry - static_cast<ColorEntry*>(list->data));
                if (list->size == 1)
                {
                    if (list->data)
                        list->size = 0;
                }
                else
                {
                    list->MoveItems(list->data, index, index + 1, list->size - index - 1, sizeof(ColorEntry));
                    --list->size;
                }
                it = ColorIterator(!list->size ? 0 : static_cast<ColorEntry*>(list->data) + index);
            }
        }
        else
        {
            ++it.entry;
        }
    }
}
}   // namespace f4m_1402a8140

// @f4 0x1402a8400
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::CopyTo<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1402a8410 {
namespace BGSCharacterTint {
namespace Template {
class Palette
{
public:
    struct ColorValue
    {
        void* pColor;
        float fAlpha;
        uint32_t uiBlendOperation;
        uint16_t usTemplateIndex;
    };
};
}
}

typedef BGSCharacterTint::Template::Palette::ColorValue ColorValue_1402a8410;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

struct BGSCharacterTint_Template_Palette_ColorValue;

class BGSCharacterTint_Template_Palette_ColorValueArray
{
public:
    uint32_t Add(const BGSCharacterTint_Template_Palette_ColorValue& arItem);
};

template <>
inline uint32_t BSTArray<ColorValue_1402a8410, BSTArrayHeapAllocator>::Add(const ColorValue_1402a8410& arItem)
{
    return reinterpret_cast<BGSCharacterTint_Template_Palette_ColorValueArray*>(this)->Add(
        reinterpret_cast<const BGSCharacterTint_Template_Palette_ColorValue&>(arItem));
}

// src: PC_PDB_2019 0x1402a8410
template <>
template <>
bool BSTArray<ColorValue_1402a8410, BSTArrayHeapAllocator>::CopyTo<ColorValue_1402a8410, BSTArrayHeapAllocator>(BSTArray<ColorValue_1402a8410, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ColorValue_1402a8410)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1402a8410

// @f4 0x1402a8560
// Find<BGSCharacterTint::Entry *,ArrayEqualFunctor<BGSCharacterTint::Entry *,BGSCharacterTint::Entry *>,BSTArrayHeapAllocator,BGSCharacterTint::Entry *>   bstarrayalg.h:197
namespace f4m_1402a8570 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402a8570

// @f4 0x1402a85b0
// Find<BGSCharacterTint::Entry *,BSTArrayHeapAllocator,BGSCharacterTint::Entry *>   bstarrayalg.h:220
namespace f4m_1402a85c0 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BGSCharacterTint_EntryPtrArray& array, BGSCharacterTint_Entry*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSCharacterTint_Entry**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402a85c0

// @f4 0x1402a8600
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSCharacterTint::Entry> >   bstarray.h:676
namespace f4m_1402a8610 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_6();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_6()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1402a8610

// @f4 0x1402a8660
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group> >   bstarray.h:676
namespace f4m_1402a8670 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Base_FUN_141b427e0
{
public:
    ~Base_FUN_141b427e0() throw();
    char pad[0x10];
};

class RawArray_1402a8670 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~RawArray_1402a8670() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Entry_1402a8670 : public Base_FUN_141b427e0
{
public:
    ~Entry_1402a8670() throw() {}

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }

    RawArray_1402a8670 items;   // 0x10
};

class EntryArray_1402a8670 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    Entry_1402a8670** begin() { return size == 0 ? 0 : (Entry_1402a8670**)data; }
    Entry_1402a8670** end() { return size == 0 ? 0 : (Entry_1402a8670**)data + size; }

    int BSTArray_ForEach_4();
};

int EntryArray_1402a8670::BSTArray_ForEach_4()
{
    Entry_1402a8670** it = begin();
    Entry_1402a8670** last = end();
    for (; it != last; ++it)
    {
        Entry_1402a8670* entry = *it;
        if (entry)
            delete entry;
    }
    return 1;
}
}   // namespace f4m_1402a8670

// @f4 0x1402a8740
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_0fa6185551cee19df72b5378b2e67197> >   bstarray.h:712
namespace f4m_1402a8750 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int auiSeed);
}

template <class T>
class SimpleArrayIterator
{
public:
    SimpleArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    SimpleArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const SimpleArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T>
class SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline SimpleArrayIterator<T> begin() const
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = (T*)data;
        return SimpleArrayIterator<T>(pFirst);
    }

    __forceinline SimpleArrayIterator<T> end() const
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = (T*)data + size;
        return SimpleArrayIterator<T>(pLast);
    }
};

namespace BGSCharacterTint
{
class Entry
{
public:
    virtual ~Entry();

    void* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

namespace Template
{
class Entry
{
public:
    virtual ~Entry();

    unsigned char Name[0x8];
    void* pChargenConditions;
    unsigned int eSlot;
    unsigned short usUniqueID;
    unsigned char cFlags;
};

class Group
{
public:
    unsigned char Name[0x8];
    unsigned int uiID;
    unsigned int uiChargenIndex;
    SimpleArray<Entry*> Entries;
};
}
}

struct NoOpPreviousValueFunctor
{
};

struct TintScatterEntry;

bool BSTScatterTableKernel_SetAt(void* apTable, TintScatterEntry* apEntries, unsigned int auiHash, BGSCharacterTint::Entry* const& arKey, const unsigned int& arValue, NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash(void* apTable);

struct TintEntryHashPolicy
{
    __forceinline unsigned int operator()(BGSCharacterTint::Entry* const& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey, 0);
        return uiCRC;
    }
};

class TintPositionScatterTable
{
public:
    __forceinline void Insert(BGSCharacterTint::Entry* const& arKey, const unsigned int& arValue)
    {
        NoOpPreviousValueFunctor functor;
        unsigned int uiHash = TintEntryHashPolicy()(arKey);
        while (!BSTScatterTableKernel_SetAt(this, pEntries, uiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash(this);
    }

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    void* pEOL;
    unsigned __int64 uiPad18;
    TintScatterEntry* pEntries;
};

class TintPositionMap
{
public:
    unsigned __int64 uiPad00;
    TintPositionScatterTable kTable;
};

struct TintPositionFinder
{
    BGSCharacterTint::Entry*& rpEntry;
    TintPositionMap& rPositionInTemplateMap;
    unsigned int& ruiCursor;

    __forceinline BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* apGroup) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (BGSCharacterTint::Template::Entry* pTemplateEntry : apGroup->Entries)
        {
            if (rpEntry->usIDLink == pTemplateEntry->usUniqueID)
            {
                rPositionInTemplateMap.kTable.Insert(rpEntry, ruiCursor);
                eResult = BSContainer::kStop;
            }
            ++ruiCursor;
        }
        return eResult;
    }
};

class TintGroupArray : public SimpleArray<BGSCharacterTint::Template::Group*>
{
public:
    BSContainer::ForEachResult BSTArray_ForEach_7(const TintPositionFinder& arFunctor) const;
};

// BSTArray<BGSCharacterTint::Template::Group*>::ForEach over a BGSCharacterTint.cpp lambda
BSContainer::ForEachResult TintGroupArray::BSTArray_ForEach_7(const TintPositionFinder& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSCharacterTint::Template::Group* pGroup : *this)
    {
        eResult = arFunctor(pGroup);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1402a8750

// @f4 0x1402a88d0
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_14051744cef69d1b5ab394d5b2dde5ad> >   bstarray.h:712
namespace f4m_1402a88e0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BGSCharacterTint {
enum EntrySlot {
    kEntrySlot_Invalid = -1
};
}

struct BGSLocalizedString {
    BSFixedString StringData;
};

struct TESCondition {
    void* pHead;
};

namespace BGSCharacterTint {
namespace Template {
struct Entry;
struct Group;
}
}

struct BGSCharacterTint::Template::Entry {
    void* pVftable;
    BGSLocalizedString Name;
    TESCondition ChargenConditions;
    BGSCharacterTint::EntrySlot eSlot;
    uint16_t usUniqueID;
    uint8_t cFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* pCurrent;

        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const {
            return *pCurrent;
        }

        const_iterator& operator++() {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const_iterator it = begin();
        const_iterator itEnd = end();
        while (it != itEnd) {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue) {
                break;
            }
            ++it;
        }
        return eResult;
    }
};

struct BGSCharacterTint::Template::Group {
    BGSLocalizedString Name;
    uint32_t ID;
    uint32_t ChargenIndex;
    BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator> EntriesA;
};

struct FindEntryContext {
    BGSCharacterTint::EntrySlot* aeSlot;
    BGSCharacterTint::Template::Entry** pret;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Entry* pEntry) const {
        if (pEntry->eSlot == *aeSlot) {
            *pret = pEntry;
        }
        return *pret == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

struct ForEachEntryLambda {
    const FindEntryContext* t;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* pGroup) const {
        return pGroup->EntriesA.ForEach(*t);
    }
};

// src: PC_PDB_2019 0x1402a88e0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>::ForEach<ForEachEntryLambda>(const ForEachEntryLambda& functor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    while (it != itEnd) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue) {
            break;
        }
        ++it;
    }
    return eResult;
}
}   // namespace f4m_1402a88e0

// @f4 0x1402a89b0
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_1f408fee44eb9cbbc8b072094539564b> >   bstarray.h:712
namespace f4m_1402a89c0 {
struct Item;
struct Context;

uint32_t lambda_1f408fee_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_8(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_1f408fee_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402a89c0

// @f4 0x1402a8a20
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::ForEach<<lambda_36ffe065fbdda386759b07a5b5f614ab> >   bstarray.h:712
namespace f4m_1402a8a30 {
struct Item;
struct Context;

uint32_t lambda_36ffe065_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_9(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_36ffe065_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402a8a30

// @f4 0x1402a8a90
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::ForEach<<lambda_55a838d7757c9104bb4bcb5c1a0439ae> >   bstarray.h:712
namespace f4m_1402a8aa0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

namespace Tint {
struct Entry;
}

// Returns a new copy of a tint entry.  src: modding community (symbol map)
Tint::Entry* CloneCharacterTintEntry(Tint::Entry* entry);

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402a8aa0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown1402a8aa0Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<Tint::Entry*> on the heap allocator.
class Unknown1402a8aa0Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(Tint::Entry* const& item)
    {
        Unknown1402a8aa0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Tint::Entry*));
        functor.vtable = DAT_142c496c8;
        Tint::Entry** slot = static_cast<Tint::Entry**>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// Adds a copy of every visited entry to another array.
struct Unknown1402a8aa0Clone {
    Unknown1402a8aa0Result operator()(Tint::Entry* const& entry) const
    {
        Tint::Entry* copy = CloneCharacterTintEntry(entry);
        copies.Add(copy);
        return kContinue;
    }

    Unknown1402a8aa0Entries& copies;
};

// A position in the array.
class Unknown1402a8aa0Iterator {
public:
    explicit Unknown1402a8aa0Iterator(Tint::Entry** item) : item(item) {}
    Tint::Entry**& Get() { return item; }
    Tint::Entry*& operator*() const { return *item; }
    Unknown1402a8aa0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1402a8aa0Iterator& other) const { return item != other.item; }

    Tint::Entry** item;
};

// A BSTArray<BGSCharacterTint::Entry*> on the heap allocator.
class Unknown1402a8aa0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1402a8aa0Iterator begin()
    {
        Tint::Entry** first = nullptr;
        if (size) {
            first = static_cast<Tint::Entry**>(data);
        }
        return Unknown1402a8aa0Iterator(first);
    }
    Unknown1402a8aa0Iterator end()
    {
        Tint::Entry** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Tint::Entry**>(data) + size;
        }
        return Unknown1402a8aa0Iterator(last);
    }

    // Visits every entry until the functor stops.  src: PC_PDB_2019 0x1402a8aa0 (BSTArray::ForEach)
    Unknown1402a8aa0Result BSTArray_ForEach(Unknown1402a8aa0Clone& functor);
};

Unknown1402a8aa0Result Unknown1402a8aa0Array::BSTArray_ForEach(Unknown1402a8aa0Clone& functor)
{
    Unknown1402a8aa0Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1402a8aa0

// @f4 0x1402a8c40
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::ForEach<<lambda_859ff83ce246fbbabbc08848e3d24d88> >   bstarray.h:712
namespace f4m_1402a8c50 {
struct Record;
struct RecordWriter;
struct RecordCollection
{
    Record** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

int lambda_859ff83c_op_call(RecordWriter* writer, Record* record);

int BSTArray_ForEach_10(const RecordCollection* collection, RecordWriter* writer)
{
    Record** end = 0;
    Record** begin = end;
    if (collection->count)
        begin = collection->entries;
    if (collection->count)
        end = collection->entries + collection->count;

    int result = 1;
    for (; begin != end; ++begin)
    {
        const int status = lambda_859ff83c_op_call(writer, *begin);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402a8c50

// @f4 0x1402a8cb0
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::ForEach<<lambda_9143ac06a0bbe42cf4357290b2f14a89> >   bstarray.h:700
namespace f4m_1402a8cc0 {
struct Item;
struct Context;

uint32_t lambda_9143ac06_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_11(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_9143ac06_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402a8cc0

// @f4 0x1402a8d20
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_c2be6e5a2e056f46c56866542960fb0a> >   bstarray.h:712
namespace f4m_1402a8d30 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BGSCharacterTint
{
    namespace Template
    {
        class Option;
        class Group;
    }
}

class OptionVisitor
{
public:
    BSContainer::ForEachResult lambda_9143ac06_op_call(BGSCharacterTint::Template::Option* apOption) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    BSContainer::ForEachResult ForEachOption(const OptionVisitor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor.lambda_9143ac06_op_call(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Group
        {
        public:
            const char* pNameData;
            unsigned __int64 uiNamePad;
            BSTArray<Option*, BSTArrayHeapAllocator> OptionsA;
        };
    }
}

class GroupVisitor
{
public:
    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* apGroup) const { return apGroup->OptionsA.ForEachOption(rOptionFunctor); }

    const OptionVisitor& rOptionFunctor;
};

struct TintGroupArray : public BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
{
    BSContainer::ForEachResult BSTArray_ForEach_3(const GroupVisitor& functor) const;
};

// src: PC_PDB_2019 0x1402a8d30
BSContainer::ForEachResult TintGroupArray::BSTArray_ForEach_3(const GroupVisitor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1402a8d30

// @f4 0x1402a8df0
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_e19177eefed98e0676fca128fd987291> >   bstarray.h:712
namespace f4m_1402a8e00 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* ptr;

        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const_iterator it = begin(), endIt = end(); it != endIt; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Entry
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint32_t unk18;
            uint16_t usUniqueID;
        };

        class Group
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            BSTArray<Entry*, BSTArrayHeapAllocator> entries;
        };
    }
}

struct FindTintEntryInner
{
    const uint16_t* pID;
    BGSCharacterTint::Template::Entry** ppResult;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Entry* pEntry) const
    {
        if (pEntry->usUniqueID == *pID)
            *ppResult = pEntry;
        return *ppResult == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

struct FindTintGroupFunctor
{
    const FindTintEntryInner* pInner;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* pGroup) const
    {
        return pGroup->entries.ForEach(*pInner);
    }
};

struct TintGroupArray : BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
{
    BSContainer::ForEachResult BSTArray_ForEach_2(const FindTintGroupFunctor& functor) const;
};

BSContainer::ForEachResult TintGroupArray::BSTArray_ForEach_2(const FindTintGroupFunctor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const_iterator it = begin(), endIt = end(); it != endIt; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1402a8e00

// @f4 0x1402a8f40
// BGSCharacterTint::Template::Groups::ForEachEntry<<lambda_7d5d05b231756b97ed9a674cf2232872> >   bgscharactertint.h:219
namespace f4m_1402a8f50 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void BSTArray_ForEach_2(void*, void*);

void Template_Groups_ForEachEntry(void* a, void* b)
{
    void* first = a;
    void* value = b;
    BSTArray_ForEach_2(first, &value);
}
}   // namespace f4m_1402a8f50

// @f4 0x1402a8fd0
// BGSCharacterTint::Template::Groups::ForEachEntry<<lambda_81981a6f095aab698cb795623928c9f0> >   bgscharactertint.h:219
namespace f4m_1402a8fe0 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void BSTArray_ForEach_5(void*, void*);

void Template_Groups_ForEachEntry_2(void* a, void* b)
{
    void* first = a;
    void* value = b;
    BSTArray_ForEach_5(first, &value);
}
}   // namespace f4m_1402a8fe0

// @f4 0x1402a9000
// BGSCharacterTint::Template::Groups::ForEachEntry<<lambda_9143ac06a0bbe42cf4357290b2f14a89> >   bgscharactertint.h:219
namespace f4m_1402a9010 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void BSTArray_ForEach_3(void*, void*);

void Template_Groups_ForEachEntry_3(void* a, void* b)
{
    void* first = a;
    void* value = b;
    BSTArray_ForEach_3(first, &value);
}
}   // namespace f4m_1402a9010

// @f4 0x1402a9040
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:342
namespace f4m_1402a9050 {
struct Node
{
    void* key;
    uint32_t value;
    uint8_t unknown00c[4];
    Node* next;
};

struct BucketTable
{
    uint8_t unknown000[4];
    uint32_t count;
    uint8_t unknown008[8];
    Node* sentinel;
};

bool BSTScatterTableKernel_GetAt(BucketTable* table, Node* buckets, uint32_t mask, void** key, uint32_t* result)
{
    Node* found = NULL;
    if (buckets != NULL)
    {
        uint64_t index = (uint64_t)(table->count - 1) & mask;
        Node* node = &buckets[index];
        if (node != NULL && node->next != NULL)
        {
            void* searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            }
            while (node != NULL && node != table->sentinel);
        }
    }
    bool foundAny = (found != NULL);
    if (foundAny)
        *result = found->value;
    return foundAny;
}
}   // namespace f4m_1402a9050

// @f4 0x1402a90b0
// TESFile::GetChunkDataStructArrayStream<BGSCharacterTint::Template::Palette::ColorValue>   tesfile.h:665
namespace f4m_1402a90c0 {
// addr: 0x1402a90c0
// src: reasoned

struct ScrapStreamer_1402a90c0
{
    uint8_t* buffer;
    uint32_t size;
    uint8_t* cursor;
    uint16_t version;
};

struct FormHeader_1402a90c0
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t vcVersion;
};

struct ColorValue_1402a90c0
{
    void*    color;
    float    value;
    int32_t  blendOp;
    uint16_t swatchID;

    void Palette_ColorValue_LoadFrom(const ScrapStreamer_1402a90c0& streamer);
};

struct FileStream_1402a90c0
{
    bool TESFile_GetChunkData(void* data, uint32_t size);

    char                 pad0[0x29C];
    FormHeader_1402a90c0 currentForm;
    int32_t              currentChunkID;
    uint32_t             actualChunkSize;
};

extern "C" void __fastcall BSStreamer_ScrapAllocator_Allocate(void* streamer);
extern "C" void __fastcall BSStreamer_ScrapAllocator_Free(void* streamer);

bool __fastcall TESFile_GetChunkDataStructArrayStream(FileStream_1402a90c0* file, ColorValue_1402a90c0* data, uint32_t count)
{
    ScrapStreamer_1402a90c0 streamer;
    streamer.size = file->actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&streamer);
    streamer.cursor = streamer.buffer;
    streamer.version = file->currentForm.formVersion;
    bool ok = file->TESFile_GetChunkData(streamer.buffer, file->actualChunkSize);
    if (ok && count != 0)
    {
        for (uint64_t i = count; i != 0; --i)
        {
            data->Palette_ColorValue_LoadFrom(streamer);
            ++data;
        }
    }
    BSStreamer_ScrapAllocator_Free(&streamer);
    return ok;
}
}   // namespace f4m_1402a90c0

// @f4 0x1402a9160
// TESForm::InitItemTT<BGSColorForm,TESForm::DefaultFormIDResolver<BGSColorForm> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSColorForm_DEFINED")
namespace f4m_1402a9170 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSColorForm_DEFINED
#define F4_FORM_REFERENCE_BGSColorForm_DEFINED
class BGSColorForm : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSColorForm>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSColorForm*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402a9170
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSColorForm_DEFINED")

// @f4 0x1402a91e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:962
namespace f4m_1402a91f0 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_1402a91f0

// @f4 0x1402a9280
// QuickSort<BGSCharacterTint::Entry *,<lambda_4ca0cd413df6d902f019a1f39ee409a0>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1402a9290 {
// src: PDB 1.10.155
struct BGSCharacterTintEntry;

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator> layout:
// The template embeds the allocator functor (vtable at 0x00, data at 0x08, capacity at 0x10)
// followed by BSTArrayBase::size. But size is at 0x10 in the disassembly, so capacity and size
// share the offset — the template must lay out differently.
// Disassembly: mov esi, [rcx+0x10] reads size. So size is at 0x10.
struct BSTArray_BGSCharacterTintEntry {
    void* vtable;           // +0x00 (IAllocatorFunctor vtable)
    void* data;             // +0x08
    uint32_t size;          // +0x10
};

// Forward declarations for callees
unsigned int __fastcall ArrayPartitionRecursive_f(
    BSTArray_BGSCharacterTintEntry* array,
    void* functor,
    unsigned int lo,
    unsigned int hi);

void __fastcall ArrayQuickSortRecursive_f(
    BSTArray_BGSCharacterTintEntry* array,
    void* functor,
    unsigned int lo,
    unsigned int hi);

// QuickSort<BGSCharacterTint::Entry*,<lambda_4ca0cd413df6d902f019a1f39ee409a0>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
void __fastcall QuickSort_f(
    BSTArray_BGSCharacterTintEntry* array,
    void* functor)
{
    unsigned int iSize = array->size;
    if (iSize > 1)
    {
        unsigned int v5 = iSize - 1;
        if (v5 != 0)
        {
            unsigned int v6 = ArrayPartitionRecursive_f(array, functor, 0, v5);
            unsigned int v7 = v6;
            if (v6 != 0)
                ArrayQuickSortRecursive_f(array, functor, 0, v6 - 1);
            if (v7 < array->size - 1)
                ArrayQuickSortRecursive_f(array, functor, v7 + 1, v5);
        }
    }
}
}   // namespace f4m_1402a9290

// @f4 0x1402a9300
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:438
namespace f4m_1402a9310 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1402a9310

// @f4 0x1402a9470
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1058
namespace f4m_1402a9480 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1402a9480

// @f4 0x1402a9530
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402a9540 {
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
}   // namespace f4m_1402a9540

// @f4 0x1402a9550
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402a9560 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402a9560

// @f4 0x1402a9630
// BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *,unsigned int>::BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *,unsigned int>   bstscraphashmap.h:61
namespace f4m_1402a9640 {
extern const char DAT_1436dfe24[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_1436dfe24;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1402a9640

// @f4 0x1402a9690
// BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry *,unsigned int,BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *,unsigned int> > >::BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry    bsthashmap.h:151
namespace f4m_1402a96a0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436dfe24;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_1436dfe24;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1402a96a0

// @f4 0x1402a96f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1004
namespace f4m_1402a9700 {
extern const char DAT_1436dfe24[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor(Entry* entry)
{
    entry->field_10 = DAT_1436dfe24;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1402a9700

// @f4 0x1402a97b0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry   bstscraphashmap.h:32
namespace f4m_1402a97c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1402a97c0

// @f4 0x1402a97f0
// BSTScrapHashMap<BGSCharacterTint::Entry *,unsigned int>::BSTScrapHashMap<BGSCharacterTint::Entry *,unsigned int>   bstscraphashmap.h:81
namespace f4m_1402a9800 {
// The two handles the object takes from the database.
struct DatabaseHandles_1402a9800
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1402a9800
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1402a9800 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436dfe24;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1402a9800* BSTScrapHashMap_ctor(InitObject_1402a9800* self)
{
    self->vtable = &DAT_1436dfe24;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1402a9800 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1402a9800

// @f4 0x1402a9890
// BGSCharacterTint::Template::Entry::Entry   bgscharactertint.h:280
namespace f4m_1402a98a0 {
// BGSLocalizedString constructor. // src: PDB 1.10.155
extern void BGSLocalizedString_ctor(void* aName);

// TESCondition constructor. // src: PDB 1.10.155
extern void TESCondition_ctor(void* aConditions);

// Vftable of BGSCharacterTint::Template::Entry. // src: PDB 1.10.155
extern const unsigned char DAT_142c6ad58[];

// Layout of BGSCharacterTint::Template::Entry. // src: PDB 1.10.155
struct TintTemplateEntry
{
    const unsigned char* vftable; // 0x00
    char Name[8];                 // 0x08
    char ChargenConditions[8];    // 0x10
    int eSlot;                    // 0x18
    unsigned short usUniqueID;    // 0x1c
    unsigned char cFlags;         // 0x1e
};

// BGSCharacterTint::Template::Entry::Entry. // src: PDB 1.10.155
TintTemplateEntry* Template_Entry_ctor(TintTemplateEntry* aEntry, int aeSlot, unsigned short ausID)
{
    aEntry->vftable = DAT_142c6ad58;
    BGSLocalizedString_ctor(&aEntry->Name);
    TESCondition_ctor(&aEntry->ChargenConditions);
    aEntry->eSlot = aeSlot;
    aEntry->usUniqueID = ausID;
    aEntry->cFlags = 0;
    return aEntry;
}
}   // namespace f4m_1402a98a0

// @f4 0x1402a98f0
// BGSCharacterTint::Template::Group::Group   bgscharactertint.h:429
namespace f4m_1402a9900 {
class BGSLocalizedString {
public:
    BGSLocalizedString();

private:
    const char* data;
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

namespace BGSCharacterTint {
namespace Template {
class Entry;

class Group {
public:
    Group();

private:
    BGSLocalizedString name;
    int index;
    uint32_t flags;
    BSTArray<Entry*> entriesA;
};

// src: PC_PDB_2019 0x1402a9900
Group::Group() : index(-1), flags(0) {}
}
}
}   // namespace f4m_1402a9900

// @f4 0x1402a9930
// BGSCharacterTint::Template::Mask::Mask   bgscharactertint.h:302
namespace f4m_1402a9940 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
	Member10_Object k10;
	unsigned int u18;
	unsigned short u1c;
	unsigned char u1e;
	char pad1f[0x1];
	Member20_Object k20;
	unsigned int u28;
};

extern void* DAT_142c6ad58[];
extern void* DAT_142c6ad88[];
void BGSLocalizedString_ctor(void*);
void TESCondition_ctor(void*);
void BSFixedString_ctor(void*);

Object* Template_Mask_ctor(Object* apThis, unsigned int auiArg1, unsigned short auiArg2)
{
	apThis->pVtable = DAT_142c6ad58;
	BGSLocalizedString_ctor(&apThis->k8);
	TESCondition_ctor(&apThis->k10);
	apThis->pVtable = DAT_142c6ad88;
	apThis->u18 = (unsigned int)auiArg1;
	apThis->u1c = (unsigned short)((unsigned short)auiArg2);
	apThis->u1e = 0;
	BSFixedString_ctor(&apThis->k20);
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_1402a9940

// @f4 0x1402a99c0
// BGSCharacterTint::Template::Palette::Palette   bgscharactertint.h:342
namespace f4m_1402a99d0 {
namespace BGSCharacterTint {
namespace Template {

// The sub-objects the palette ctor builds by name; declared only.
// src: reasoned name (each address is the only call site)
class _FUN_1401b2cf0 {
public:
    _FUN_1401b2cf0();
    uint64_t m_pad;
};

class _FUN_14072aa00 {
public:
    _FUN_14072aa00();
    uint64_t m_pad;
};

class _FUN_141b41ca0 {
public:
    _FUN_141b41ca0();
    uint64_t m_pad;
};

class _FUN_141b10fd0 {
public:
    _FUN_141b10fd0();
    uint64_t m_pad[2];
};

class _FUN_141b10d00 {
public:
    _FUN_141b10d00();
    uint64_t m_pad[2];
};

// The tint template base: its vtable and the two sub-objects.  src: RTTI
// (??_7Entry@Template@BGSCharacterTint@@6B@)
class Entry {
public:
    Entry() {}
    virtual void Unknown0();

    _FUN_1401b2cf0 m_field08;  // 0x08
    _FUN_14072aa00 m_field10;  // 0x10
};

// A palette: the template plus the form, the flag pair and two arrays.
// src: RTTI (??_7Palette@Template@BGSCharacterTint@@6B@)
class Palette : public Entry {
public:
    Palette(int form, uint16_t flags);

private:
    int32_t m_form;              // 0x18
    uint16_t m_flags;            // 0x1c
    uint8_t m_flag;              // 0x1e
    _FUN_141b41ca0 m_field20;    // 0x20
    int32_t m_index;             // 0x28
    _FUN_141b10fd0 m_array30;    // 0x30
    _FUN_141b10d00 m_array40;    // 0x40
};

}  // namespace Template
}  // namespace BGSCharacterTint

// Builds a palette: the template base, the form and flags and the arrays.
// src: RTTI (the class keys name this constructor)
BGSCharacterTint::Template::Palette::Palette(int form, uint16_t flags)
    : m_form(form), m_flags(flags), m_flag(0)
{
    m_index = -1;
}
}   // namespace f4m_1402a99d0

// @f4 0x1402a9a70
// BGSCharacterTint::Template::TextureSet::TextureSet   bgscharactertint.h:395
namespace f4m_1402a9a80 {
struct Str { void* p; };
void BGSLocalizedString_ctor(void*);
void TESCondition_ctor(void*);
void BSFixedString_ctor(void*);
namespace BGSCharacterTint {
namespace Template {
class Entry {
public:
    virtual ~Entry() {}
    Str name; Str extra; unsigned int id; unsigned short slot; bool flag;
};
class TextureSet {
public:
    virtual ~TextureSet() {}
    Str name; Str extra; unsigned int id; unsigned short slot; bool flag;
    Str diffuse; Str normal; Str specular; struct Pair32 { unsigned int a, b; } extraData;
    TextureSet* Template_TextureSet_ctor(unsigned int id, unsigned short slot);
};
}
}
using namespace BGSCharacterTint::Template;
TextureSet* TextureSet::Template_TextureSet_ctor(unsigned int newId, unsigned short newSlot) {
    reinterpret_cast<Entry*>(this)->Entry::~Entry();
    BGSLocalizedString_ctor(&name);
    TESCondition_ctor(&extra);
    this->TextureSet::~TextureSet();
    id = newId;
    slot = newSlot;
    flag = false;
    BSFixedString_ctor(&diffuse);
    BSFixedString_ctor(&normal);
    BSFixedString_ctor(&specular);
    extraData.a = 0; extraData.b = 0;
    return this;
}
}   // namespace f4m_1402a9a80

// @f4 0x1402a9b10
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402a9b20 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_EntryPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402a9b20

// @f4 0x1402a9b50
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402a9b60 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_GroupPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402a9b60

// @f4 0x1402a9b90
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402a9ba0 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_Palette_ColorValueArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402a9ba0

// @f4 0x1402a9c70
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1024
namespace f4m_1402a9c80 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_1402a9c80

// @f4 0x1402a9d70
// BGSCharacterTint::Template::Entry::~Entry   bgscharactertint.h:235
namespace f4m_1402a9d80 {
extern "C" {
    void TESCondition_dtor(void* param);
    void BSFixedStringCS_dtor(void* param);
}

extern "C" {
    extern const void* DAT_142c6ad58[];
}

void Template_Entry_dtor(void* self) {
    *(const void**)self = DAT_142c6ad58;
    TESCondition_dtor((uint8_t*)self + 0x10);
    BSFixedStringCS_dtor((uint8_t*)self + 0x8);
}
}   // namespace f4m_1402a9d80

// @f4 0x1402a9df0
// BGSCharacterTint::Template::Mask::~Mask
namespace f4m_1402a9e00 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void* DAT_142c6ad58;

struct Entry_1402a9e00 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" void Template_Mask_dtor(Entry_1402a9e00* self)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142c6ad58;
    TESCondition_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1402a9e00

// @f4 0x1402a9e40
// BGSCharacterTint::Template::Palette::~Palette
namespace f4m_1402a9e50 {
// addr: 0x1402a9e50
// src: PC_PDB_2019 0x1402a9e50
// src: reasoned teardown of the tint palette through its member and base destructors.
extern "C" void BSTArrayHeapAllocator_Deallocate(void* p);
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);
extern "C" void BSFixedString_dtor(void* p);
extern "C" void TESCondition_dtor(void* p);
extern "C" void BSFixedStringCS_dtor(void* p);
extern unsigned char DAT_142c6ad58[];

struct PaletteAllocator_1402a9e50 {
    void* pData;
    unsigned int uiCapacity;
    ~PaletteAllocator_1402a9e50() { BSTArrayHeapAllocator_dtor(this); }
};
struct PaletteArrayBase_1402a9e50 {
    unsigned int uiSize;
    ~PaletteArrayBase_1402a9e50() { BSTArrayBase_dtor(this); }
};
struct PaletteColorArray_1402a9e50 {
    PaletteAllocator_1402a9e50 kAllocator;
    PaletteArrayBase_1402a9e50 kBase;
    ~PaletteColorArray_1402a9e50() {
        if (kAllocator.pData) {
            BSTArrayHeapAllocator_Deallocate(&kAllocator);
            kBase.uiSize = 0;
        }
    }
};
struct PaletteString_1402a9e50 {
    void* pEntry;
    ~PaletteString_1402a9e50() { BSFixedString_dtor(this); }
};
struct PaletteStringCS_1402a9e50 {
    void* pEntry;
    ~PaletteStringCS_1402a9e50() { BSFixedStringCS_dtor(this); }
};
struct PaletteCondition_1402a9e50 {
    void* pHead;
    ~PaletteCondition_1402a9e50() { TESCondition_dtor(this); }
};
struct TintEntry_1402a9e50 {
    void* pVtbl;
    PaletteStringCS_1402a9e50 kName;
    PaletteCondition_1402a9e50 kCondition;
    void* pPad;
    ~TintEntry_1402a9e50() { pVtbl = (void*)DAT_142c6ad58; }
};
struct Palette_1402a9e50 : TintEntry_1402a9e50 {
    PaletteString_1402a9e50 cMaskTextureName;
    unsigned int uiDefaultIndex;
    PaletteColorArray_1402a9e50 kColors;
    void Template_Palette_dtor();
};
void Palette_1402a9e50::Template_Palette_dtor() {
    kColors.~PaletteColorArray_1402a9e50();
    cMaskTextureName.~PaletteString_1402a9e50();
    TintEntry_1402a9e50::~TintEntry_1402a9e50();
}
}   // namespace f4m_1402a9e50

// @f4 0x1402a9ec0
// BGSCharacterTint::Template::TextureSet::~TextureSet
namespace f4m_1402a9ed0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void* DAT_142c6ad58;

struct Entry_1402a9ed0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" void Template_TextureSet_dtor(Entry_1402a9ed0* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x30);
    BSFixedString_dtor(p + 0x28);
    BSFixedString_dtor(p + 0x20);
    self->vtable = &DAT_142c6ad58;
    TESCondition_dtor(p + 0x10);
    BSFixedStringCS_dtor(p + 8);
}
}   // namespace f4m_1402a9ed0

// @f4 0x1402aa0d0
// BSContainer::ArrayElementDeleter<BGSCharacterTint::Entry>::operator()   bstarrayalg.h:114
namespace f4m_1402aa0e0 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1402aa0e0

// @f4 0x1402aa1a0
// TESForm::DefaultFormIDResolver<BGSColorForm>::operator()   tesform.h:1147
namespace f4m_1402aa1b0 {
// src: RTTI
class BGSColorForm : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSColorForm.
BGSColorForm* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSColorForm*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1402aa1b0

// @f4 0x1402aa1d0
// BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402aa1e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402aa1e0

// @f4 0x1402aa220
// BGSCharacterTint::Entry::`scalar deleting destructor'
namespace f4m_1402aa230 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6ac58;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSCharacterTint_Entry_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6ac58;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402aa230

// @f4 0x1402aa270
// BGSCharacterTint::Template::Entry::`scalar deleting destructor'
namespace f4m_1402aa280 {
extern "C" void* DAT_142c6ad58;
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Entry_1402aa280 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" Entry_1402aa280* Template_Entry_scalar_deleting_destructor(Entry_1402aa280* self, uint32_t flags)
{
    self->vtable = &DAT_142c6ad58;
    TESCondition_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1402aa280

// @f4 0x1402aa2e0
// BGSCharacterTint::Template::Group::`scalar deleting destructor'
namespace f4m_1402aa2f0 {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1402aa2f0 {
    uint64_t unk00;
    uint64_t unk08;
    BSTArrayHeapAllocator allocator;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" Cls_1402aa2f0* Template_Group_scalar_deleting_destructor(Cls_1402aa2f0* self, uint32_t flags)
{
    if (self->allocator.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&self->allocator);
        self->unk20 = 0;
    }
    BSTArrayBase_dtor(&self->unk20);
    BSTArrayHeapAllocator_dtor(&self->allocator);
    BSFixedStringCS_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1402aa2f0

// @f4 0x1402aa370
// BGSCharacterTint::Template::Mask::`scalar deleting destructor'
namespace f4m_1402aa380 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c6ad58;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Entry_1402aa380 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" Entry_1402aa380* Template_Mask_scalar_deleting_destructor(Entry_1402aa380* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142c6ad58;
    TESCondition_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1402aa380

// @f4 0x1402aa3f0
// BGSCharacterTint::MaskEntry::`scalar deleting destructor'
namespace f4m_1402aa400 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

namespace BGSCharacterTint
{
    class Entry
    {
    public:
        virtual ~Entry() {}
        Entry* BGSCharacterTint_MaskEntry_scalar_deleting_destructor(uint32_t deleteFlags);
    };
}

BGSCharacterTint::Entry* BGSCharacterTint::Entry::BGSCharacterTint_MaskEntry_scalar_deleting_destructor(uint32_t deleteFlags)
{
    this->Entry::~Entry();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402aa400

// @f4 0x1402aa440
// BGSCharacterTint::Template::Palette::`scalar deleting destructor'
namespace f4m_1402aa450 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct TintTemplateEntry;
void Template_Palette_dtor(TintTemplateEntry* entry);

TintTemplateEntry* Template_Palette_scalar_deleting_destructor(TintTemplateEntry* entry, uint32_t deletionFlags)
{
    Template_Palette_dtor(entry);
    if (deletionFlags & 1)
        FreeMemory(entry);
    return entry;
}
}   // namespace f4m_1402aa450

// @f4 0x1402aa4a0
// BGSCharacterTint::PaletteEntry::`scalar deleting destructor'
namespace f4m_1402aa4b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6ac58;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSCharacterTint_PaletteEntry_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6ac58;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402aa4b0

// @f4 0x1402aa4f0
// BGSCharacterTint::Template::TextureSet::`scalar deleting destructor'
namespace f4m_1402aa500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6ad58[];
extern unsigned char DAT_1438cc980[];
void* TESCondition_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*);

void* Template_TextureSet_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m30);
    BSFixedString_dtor(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m20);
    apArg1->m0 = DAT_142c6ad58;
    TESCondition_dtor(&apArg1->m10);
    BSFixedStringCS_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1402aa500

// @f4 0x1402aa580
// BGSCharacterTint::TextureSetEntry::`scalar deleting destructor'
namespace f4m_1402aa590 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6ac58;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSCharacterTint_TextureSetEntry_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6ac58;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402aa590

// @f4 0x1402aa5d0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1402aa5e0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1402aa5e0

// @f4 0x1402aa630
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402aa640 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(BGSCharacterTint_Entry* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_EntryPtrArray::BSTArray_Add_2(BGSCharacterTint_Entry* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Entry*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Entry**>(data)[index]) BGSCharacterTint_Entry*(item);
    }
    return index;
}
}   // namespace f4m_1402aa640

// @f4 0x1402aa690
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402aa6a0 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(BGSCharacterTint_Template_Entry* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_Template_EntryPtrArray::BSTArray_Add_3(BGSCharacterTint_Template_Entry* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Template_Entry*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Entry**>(data)[index]) BGSCharacterTint_Template_Entry*(item);
    }
    return index;
}
}   // namespace f4m_1402aa6a0

// @f4 0x1402aa6f0
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402aa700 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(BGSCharacterTint_Template_Group* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_Template_GroupPtrArray::BSTArray_Add_4(BGSCharacterTint_Template_Group* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Template_Group*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Group**>(data)[index]) BGSCharacterTint_Template_Group*(item);
    }
    return index;
}
}   // namespace f4m_1402aa700

// @f4 0x1402aa750
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402aa760 {
// BGSCharacterTint::Template::Palette::ColorValue
struct BGSCharacterTint_Template_Palette_ColorValue {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BGSCharacterTint_Template_Palette_ColorValue& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSCharacterTint_Template_Palette_ColorValueArray::Add(const BGSCharacterTint_Template_Palette_ColorValue& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Palette_ColorValue));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Palette_ColorValue*>(data)[index]) BGSCharacterTint_Template_Palette_ColorValue(item);
    }
    return index;
}
}   // namespace f4m_1402aa760

// @f4 0x1402aa7d0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402aa7e0 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_EntryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Entry*));
}
}   // namespace f4m_1402aa7e0

// @f4 0x1402aa810
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402aa820 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_EntryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Entry*));
}
}   // namespace f4m_1402aa820

// @f4 0x1402aa850
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402aa860 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_GroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Group*));
}
}   // namespace f4m_1402aa860

// @f4 0x1402aa890
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402aa8a0 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_Palette_ColorValueArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
}
}   // namespace f4m_1402aa8a0

// @f4 0x1402aa8f0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402aa900 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_EntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa900

// @f4 0x1402aa920
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402aa930 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_EntryPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa930

// @f4 0x1402aa950
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402aa960 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_GroupPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa960

// @f4 0x1402aa980
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402aa990 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_Palette_ColorValueArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402aa990

// @f4 0x1402aa9b0
// BGSCharacterTint::Entries::Clear   bgscharactertint.h:61
namespace f4m_1402aa9c0 {
// An object the array owns.
struct OwnedItem {
    virtual ~OwnedItem();
};

// An array of owned pointers, laid out as the engine's dynamic array.
struct OwnedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    OwnedItem** begin() { return empty() ? 0 : static_cast<OwnedItem**>(data); }
    OwnedItem** end() { return empty() ? 0 : static_cast<OwnedItem**>(data) + size; }

    void BGSCharacterTint_Entries_Clear();
};

// Deletes every item the array points to, then frees the array's storage.
void OwnedItemArray::BGSCharacterTint_Entries_Clear()
{
    OwnedItem** item = begin();
    OwnedItem** last = end();
    for (; item != last; ++item) {
        delete *item;
    }
    if (data) {
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1402aa9c0

// @f4 0x1402aaa30
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1402aaa40 {
void BSTArray_ConstructDefaultItems(uint8_t *self, uint32_t a1,uint32_t a2)
{
    struct { uint64_t v; } w_v1;
    uint64_t *v2;

    v2 = (uint64_t *)(*(int64_t *)self + (uint64_t)a1 * 0x18);
    if (a2 != 0) {
        w_v1.v = (uint64_t)a2;
        do {
            if (v2 != (uint64_t *)0x0) {
                *v2 = 0;
                v2[1] = 0;
                *(uint16_t *)(v2 + 2) = 0;
            }
            v2 = v2 + 3;
            w_v1.v = w_v1.v - 1;
        } while (w_v1.v != 0);
    }
    return;
}
}   // namespace f4m_1402aaa40

// @f4 0x1402aaa70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:209
namespace f4m_1402aaa80 {
struct S { void* f0; uint32_t f8; char pc[4]; void* f10; };
void BSTScatterTableKernel_ConstructEntry(S* self, void* b, void* c, uint32_t* d)
{
    if (!self) return;
    self->f0 = *(void**)c;
    self->f8 = *d;
    self->f10 = b;
}
}   // namespace f4m_1402aaa80

// @f4 0x1402aaa90
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscraphashmap.h:43
namespace f4m_1402aaaa0 {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace f4m_1402aaaa0

// @f4 0x1402aaaa0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:211
namespace f4m_1402aaab0 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1402aaab0

// @f4 0x1402aaab0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402aaac0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1402aaac0

// @f4 0x1402aaac0
// BSTArray<BGSCharacterTint::Template::Entry *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402aaad0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1402aaad0

// @f4 0x1402aaad0
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402aaae0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1402aaae0

// @f4 0x1402aaae0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402aaaf0 {
// Empty function: no references from any vtable, purpose unknown.
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_1402aaaf0

// @f4 0x1402aaaf0
// BSTHashMapBase<BSTHashMapTraits<BGSCharacterTint::Entry *,unsigned int,BSTDefaultScrapScatterTable<BGSCharacterTint::Entry *,unsigned int> > >::GetAt   bsthashmap.h:211
namespace f4m_1402aab00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1402aab00

// @f4 0x1402aab00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:301
namespace f4m_1402aab10 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1402aab10

// @f4 0x1402aab60
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1133
namespace f4m_1402aab70 {
// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    void* key;
    uint32_t value;   // 0x08
    uint32_t pad0c;
    MapEntry* next;   // 0x10
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);

// Hash map keyed by pointer with 32-bit values.
struct PointerMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad08[8];
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20

    // Walks the chain for hash looking for key; returns the entry or null.
    MapEntry* FindEntry(uint32_t hash, void* const* key) const
    {
        MapEntry* result = 0;
        if (entries)
        {
            MapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == *key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    bool BSTScatterTableBase_GetAtImpl(void* const* key, uint32_t* value) const;
};

// Looks key up and copies its value out when present.
bool PointerMap::BSTScatterTableBase_GetAtImpl(void* const* key, uint32_t* value) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    MapEntry* entry = FindEntry(hash, key);
    bool found = entry != 0;
    if (found)
        *value = entry->value;
    return found;
}
}   // namespace f4m_1402aab70

// @f4 0x1402aac40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:236
namespace f4m_1402aac50 {
// BSTScatterTableEntry<BGSCharacterTint::Entry*, uint>: one slot of the hash table.
struct BGSCharacterTint_EntryUintEntry {
    void* key;
    uint32_t value;
    BGSCharacterTint_EntryUintEntry* next;
};

// BSTScatterTableKernel for keys BGSCharacterTint::Entry* and values uint: the counts of a hash table.
struct BGSCharacterTint_EntryUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSCharacterTint_EntryUintEntry* BSTScatterTableKernel_GetNewEntry(BGSCharacterTint_EntryUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSCharacterTint_EntryUintEntry* BGSCharacterTint_EntryUintEntryKernel::BSTScatterTableKernel_GetNewEntry(BGSCharacterTint_EntryUintEntry* entries)
{
    BGSCharacterTint_EntryUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402aac50

// @f4 0x1402aacf0
// BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>::Hash   bstscattertable.h:1634
namespace f4m_1402aad00 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1402aad00

// @f4 0x1402aad80
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1402aad90 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1402aad90

// @f4 0x1402aadf0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1402aae00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1402aae00

// @f4 0x1402aae30
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1402aae40 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterTint_EntryPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSCharacterTint_Entry*));
}
}   // namespace f4m_1402aae40

// @f4 0x1402aae60
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1402aae70 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterTint_Template_Palette_ColorValueArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
}
}   // namespace f4m_1402aae70

// @f4 0x1402aae90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:148
namespace f4m_1402aaea0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402aaea0

// @f4 0x1402aaea0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1402aaeb0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaeb0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize(Owner_1402aaeb0* p) { return p->value; }
}   // namespace f4m_1402aaeb0

// @f4 0x1402aaeb0
// BGSCharacterTint::Template::Entry::QChargenConditions   bgscharactertint.h:253
namespace f4m_1402aaec0 {
struct ObjectWithField10 {
  void *unk00;
  void *unk08;
  void *field10;
};

void *Template_Entry_QChargenConditions(ObjectWithField10 *object) { return &object->field10; }
}   // namespace f4m_1402aaec0

// @f4 0x1402aaec0
// BGSColorForm::QColor   bgscolorform.h:49
namespace f4m_1402aaed0 {
// Reasoned: the value at 0x30, or 0 while flag 2 (at 0x40) is set.
struct FUN_1402aaed0_Object
{
    uint32_t BGSColorForm_QColor() const;

    uint8_t  unk00[0x30];
    uint32_t value; // 0x30
    uint8_t  unk34[0xc];
    uint8_t  flags; // 0x40
};

uint32_t FUN_1402aaed0_Object::BGSColorForm_QColor() const
{
    if (flags & 2)
        return 0;
    return value;
}
}   // namespace f4m_1402aaed0

// @f4 0x1402aaed0
// BGSCharacterTint::Template::Palette::QColorValues   bgscharactertint.h:361
namespace f4m_1402aaee0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* Template_Palette_QColorValues(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1402aaee0

// @f4 0x1402aaee0
// BGSCharacterTint::Entries::QEntries   bgscharactertint.h:82
namespace f4m_1402aaef0 {
// Returns the object itself.
void* BGSCharacterTint_Entries_QEntries(void* self) { return self; }
}   // namespace f4m_1402aaef0

// @f4 0x1402aaef0
// BGSCharacterTint::Template::Group::QEntriesA   bgscharactertint.h:445
namespace f4m_1402aaf00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* Template_Group_QEntriesA(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1402aaf00

// @f4 0x1402aaf00
// BGSCharacterTint::Template::Entry::QID   bgscharactertint.h:238
namespace f4m_1402aaf10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
};

unsigned int Template_Entry_QID(UnkObject* self) {
    return self->unk1C;
}
}   // namespace f4m_1402aaf10

// @f4 0x1402aaf10
// BGSCharacterTint::Entry::QIDLink   bgscharactertint.h:108
namespace f4m_1402aaf20 {
struct Object_1402aaf20
{
    uint8_t unk00[0x10];
    uint16_t value; // 0x10
};

// Returns the 16-bit field at offset 0x10.
uint32_t BGSCharacterTint_Entry_QIDLink(const Object_1402aaf20* object)
{
    return object->value;
}
}   // namespace f4m_1402aaf20

// @f4 0x1402aaf20
// BSTScatterTableDefaultKVStorage<BGSCharacterTint::Entry *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_1402aaf30 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1402aaf30

// @f4 0x1402aaf30
// BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402aaf40 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1402aaf40

// @f4 0x1402aaf40
// BGSCharacterTint::Template::Entry::QOnOffOnly   bgscharactertint.h:244
namespace f4m_1402aaf50 {
struct Record_1402aaf50
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned int unk18;
    unsigned short unk1c;
    unsigned char flags;
};

bool Template_Entry_QOnOffOnly(const Record_1402aaf50* record)
{
    return (record->flags & 1u) > 0u;
}
}   // namespace f4m_1402aaf50

// @f4 0x1402aaf50
// BGSCharacterTint::Entries::QSize   bgscharactertint.h:64
namespace f4m_1402aaf60 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaf60 {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int BGSCharacterTint_Entries_QSize(Owner_1402aaf60* p) { return p->value; }
}   // namespace f4m_1402aaf60

// @f4 0x1402aaf60
// BGSCharacterTint::Template::Entry::QSlot   bgscharactertint.h:241
namespace f4m_1402aaf70 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaf70 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int Template_Entry_QSlot(Owner_1402aaf70* p) { return p->value; }
}   // namespace f4m_1402aaf70

// @f4 0x1402aaf70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:163
namespace f4m_1402aaf80 {
// src: reasoned name

extern unsigned char DAT_1436dfe24[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436dfe24;
}
}   // namespace f4m_1402aaf80

// @f4 0x1402aaf80
// BGSCharacterTint::PaletteEntry::QTintingColor   bgscharactertint.h:159
namespace f4m_1402aaf90 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402aaf90 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int BGSCharacterTint_PaletteEntry_QTintingColor(Owner_1402aaf90* p) { return p->value; }
}   // namespace f4m_1402aaf90

// @f4 0x1402aaf90
// BSTScatterTableDefaultKVStorage<BGSCharacterTint::Entry *,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_1402aafa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402aafa0

// @f4 0x1402aafa0
// BSTScatterTableEntry<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402aafb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402aafb0

// @f4 0x1402aafb0
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:916
namespace f4m_1402aafc0 {
// Element of the hashed array (0x18 bytes).
struct Node1402aafc0 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1402aafc0 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node1402aafc0* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_2(Cls1402aafc0*, Node1402aafc0*, int, Node1402aafc0*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls1402aafc0::BSTScatterTableBase_Rehash()
{
    uint32_t count = f04;
    Node1402aafc0* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node1402aafc0* data = (Node1402aafc0*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node1402aafc0), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node1402aafc0* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node1402aafc0* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_1402aafc0

// @f4 0x1402ab080
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1402ab090 {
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
}   // namespace f4m_1402ab090

// @f4 0x1402ab0e0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1402ab0f0 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1402ab0f0

// @f4 0x1402ab140
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1402ab150 {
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
}   // namespace f4m_1402ab150

// @f4 0x1402ab1e0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1402ab1f0 {
struct ColorValue {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_RemoveAt_2(const VoltIter& it);
};

Iter NodeArray::BSTArray_RemoveAt_2(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace f4m_1402ab1f0

// @f4 0x1402ab2a0
// BGSCharacterTint::Entries::RemoveAt   bgscharactertint.h:65
namespace f4m_1402ab2b0 {
// src: REASONED from the item movement and count update.
void EraseArrayElements(uint8_t* fields, uint32_t first) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    if (oldCount == 1) {
        if (heap->data) entries->size = 0;
        return;
    }
    entries->MoveItems(heap->data, first, first + 1, oldCount - first - 1, 8);
    --entries->size;
}
}   // namespace f4m_1402ab2b0

// @f4 0x1402ab2f0
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1402ab300 {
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
}   // namespace f4m_1402ab300

// @f4 0x1402ab380
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1402ab390 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSCharacterTint_EntryPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BGSCharacterTint_Entry*));
    size -= count;
}
}   // namespace f4m_1402ab390

// @f4 0x1402ab3e0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1402ab3f0 {
struct Item_1402ab3f0 {
    uint8_t unk00[0x18];
};

struct Arr_1402ab3f0 {
    Item_1402ab3f0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item_1402ab3f0** BSTArray_RemoveFast_3(Arr_1402ab3f0* arr, Item_1402ab3f0** out, Item_1402ab3f0** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item_1402ab3f0));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}
}   // namespace f4m_1402ab3f0

// @f4 0x1402ab490
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1402ab4a0 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_4(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSCharacterTint_Template_Palette_ColorValueArray::BSTArray_RemoveFast_4(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
    size -= count;
}
}   // namespace f4m_1402ab4a0

// @f4 0x1402ab4f0
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1402ab500 {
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
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_1402ab500

// @f4 0x1402ab540
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAlloc   bstscattertable.h:370
namespace f4m_1402ab550 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402ab550

// @f4 0x1402ab690
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterTint::Entry *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSCharacterTint::Entry *>,BSTScatterTableScrapAllocat   bstscattertable.h:1077
namespace f4m_1402ab6a0 {
struct HashMap_1402ab6a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402ab6a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402ab6a0* map);

void BSTScatterTableBase_SetAtImpl(HashMap_1402ab6a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402ab6a0

// @f4 0x1402ab740
// BSTArray<BGSCharacterTint::Template::Palette::ColorValue,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1402ab750 {
extern "C" bool BSTArrayHeapAllocator_Allocate(void *self, unsigned int count, unsigned int elementSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void *self, unsigned int count, unsigned int old, unsigned int a4,
                              unsigned int a5, unsigned int elementSize);
extern "C" void BSTArray_ConstructDefaultItems(void *self, unsigned int old, unsigned int added);

struct VectorStub
{
    void *data;
    unsigned int capacity;
    unsigned int unk0c;
    unsigned int count;

    bool BSTArray_SetSize(unsigned int wanted);
};

bool VectorStub::BSTArray_SetSize(unsigned int wanted)
{
    bool ok = true;

    if (!wanted) {
        if (this->data)
            this->count = 0;
    } else if (wanted == this->count) {
        ok = true;
    } else {
        unsigned count = this->count;

        if (wanted > this->capacity) {
            ok = this->capacity == 0 ? BSTArrayHeapAllocator_Allocate(this, wanted, 24) : BSTArrayHeapAllocator_Reallocate(this, wanted, count, 0, 0, 24);

            if (!ok)
                goto ret;

            count = this->count;
            BSTArray_ConstructDefaultItems(this, count, wanted - count);
        } else if (wanted >= count) {
            BSTArray_ConstructDefaultItems(this, count, wanted - count);
        }
    }

    this->count = wanted;
ret:
    return ok;
}
}   // namespace f4m_1402ab750

// @f4 0x1429bf980
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429bf990 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429bf990

// @f4 0x1429bf9a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429bf9b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429bf9b0

// @f4 0x1429bf9c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bf9d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bf9d0

// @f4 0x1429bf9d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429bf9e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429bf9e0

// @f4 0x1429bf9f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429bfa00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429bfa00

// @f4 0x1429bfa10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429bfa20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429bfa20
