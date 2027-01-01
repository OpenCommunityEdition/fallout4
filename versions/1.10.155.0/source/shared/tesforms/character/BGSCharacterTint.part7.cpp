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
