#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>

// @f4 0x142314740
// Scaleform::GFx::GFxPlaceObjectBase::UnpackedData::UnpackedData
namespace f4m_142314750 {
void Render_Cxform_ctor(void* object);

struct Settings_142314750
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
    uint64_t unk28;                
    uint32_t unk30;                
    uint32_t unk34;                
    uint32_t unk38;                
    uint32_t unk3c;                
    uint64_t unk40;                
    uint64_t unk48;                
    uint32_t unk50;                
    uint32_t unk54;                
    uint64_t unk58;                
    uint32_t unk60;                
    uint8_t unk64;
    uint8_t unk64_hi;                
};

Settings_142314750* GFxPlaceObjectBase_UnpackedData_ctor(Settings_142314750* self)
{
    Render_Cxform_ctor(self);

    self->unk28 = 0;
    self->unk30 = 0;
    self->unk3c = 0;
    self->unk40 = 0;
    self->unk20 = 0x3f800000;
    *(uint64_t*)&self->unk34 = 0x3f800000;
    (&self->unk50)[0] = 0x40000;
    self->unk60 = 0;
    self->unk48 = 0;
    self->unk58 = 0;
    self->unk64 = 0x0; self->unk64_hi = 0x1;

    return self;
}
}   // namespace f4m_142314750

// @f4 0x142314840
// Scaleform::GFx::SpriteDef::~SpriteDef   gfx_spritedef.cpp:44
namespace f4m_142314850 {
extern "C" {
void TimelineDef_Frame_DestroyTags(void* element);
void Scaleform_HashSetBase_dtor(void* base);
extern void* Scaleform_Memory_pGlobalHeap;
extern char DAT_142eea2b0;
extern char DAT_142eafc20;
}

struct AllocVtbl {
    void* reserved[12];
    void (*deallocate)(void* self, void* ptr);
};

struct Allocator {
    AllocVtbl* vtbl;
};

struct Element {
    char bytes[16];
};

struct Target {
    void* vtable;
    char reserved0[0x20];
    BSSpinLock lock;
    char reserved1[0x08];
    Element* elements;
    size_t count;
    char reserved2[0x08];
    void* spare;
};

// The scalar deleting destructor takes an unused flags argument.
void GFx_SpriteDef_dtor(Target* self, unsigned int destructorFlags)
{
    unsigned int i = 0;
    self->vtable = &DAT_142eea2b0;
    for (; i < self->count; ++i) {
        TimelineDef_Frame_DestroyTags(&self->elements[i]);
    }
    ((Allocator*)Scaleform_Memory_pGlobalHeap)->vtbl->deallocate((Allocator*)Scaleform_Memory_pGlobalHeap, self->spare);
    ((Allocator*)Scaleform_Memory_pGlobalHeap)->vtbl->deallocate((Allocator*)Scaleform_Memory_pGlobalHeap, self->elements);
    Scaleform_HashSetBase_dtor(&self->lock);
    self->vtable = &DAT_142eafc20;
}
}   // namespace f4m_142314850

// @f4 0x142314b40
// Scaleform::GFx::SpriteDef::AddFrameName   gfx_spritedef.cpp:62
namespace f4m_142314b50 {
// src: PC_PDB_2019 0x142314b50 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (member, DataDesc, GetData, ToCStr, GetLength, operator[], operator==)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            uint8_t unknown008[0x4];
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        // the two low bits of the pointer tell the heap kind
        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~static_cast<unsigned __int64>(3));
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

        const char& operator[](int index) const { return GetData()->Data[index]; }
        bool operator==(const char* str) const { return SFstrcmp(GetData()->Data, str) == 0; }

        DataDesc* pData;
    };

    // src: PDB 1.10.155 (size)
    class StringLH : public String
    {
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members, NodeRef, NodeHashF, NodeAltHashF)
    template <class Item, class Hashing>
    struct StringLH_HashNode
    {
        struct NodeRef
        {
            NodeRef(const String& first, const Item& second) : pFirst(&first), pSecond(&second) {}

            const String* pFirst;
            const Item* pSecond;
        };

        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
        };

        StringLH First;
        Item Second;
    };

    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    };

    // src: PDB 1.10.155 (member, GetAlt, Set)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        template <class Arg>
        const T* GetAlt(const Arg& key) const;

        template <class Ref>
        void Set(void* heapAddress, const Ref& key);

        void* pTable;
    };

    // src: PDB 1.10.155 (base, Set)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    public:
        template <class Ref>
        void Set(const Ref& key) { HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>::Set(this, key); }
    };

    // src: PDB 1.10.155 (member, GetAlt, Set)
    template <class Item, int Id, class Hashing, class Node, class EntryType>
    class StringHashLH
    {
    public:
        bool GetAlt(const String& key, Item* valueOut) const
        {
            const Node* p = mHash.GetAlt(key);
            if (p)
            {
                if (valueOut)
                {
                    *valueOut = p->Second;
                }
                return true;
            }
            return false;
        }

        void Set(const String& key, const Item& value)
        {
            typename Node::NodeRef ref(key, value);
            mHash.Set(ref);
        }

        HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<Item, Id>, EntryType> mHash;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slot, LogError)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();

            void LogError(const char* fmt, ...) const;
        };

        // src: PDB 1.10.155 (slot, size)
        class State
        {
        public:
            virtual ~State();

            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class LogState : public State, public LogBase<LogState>
        {
        };

        typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> FrameNameNode;

        // src: PDB 1.10.155 (members, AddFrameName)
        class SpriteDef
        {
        public:
            virtual void AddFrameName(const String& name, LogState* plog);

            uint8_t unknown008[0x20];
            StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, FrameNameNode,
                         HashsetCachedNodeEntry<FrameNameNode, FrameNameNode::NodeHashF> > NamedFrames;
            int FrameCount;
            int LoadingFrame;
            uint8_t unknown038[0x20];
            unsigned char Flags;
        };

        void SpriteDef::AddFrameName(const String& name, LogState* plog)
        {
            if (LoadingFrame < 0 || LoadingFrame >= FrameCount)
            {
                if (plog)
                {
                    plog->LogError("AddFrameName(%d, '%s') -- frame is out of range (frameCount = %d; skipping",
                                   LoadingFrame, name.ToCStr(), FrameCount);
                }
                return;
            }

            unsigned int previousFrame = 0;
            if (NamedFrames.GetAlt(name, &previousFrame))
            {
                if (plog)
                {
                    plog->LogError("AddFrameName(%d, '%s') -- frame name already assigned to frame %d; overriding",
                                   LoadingFrame, name.ToCStr(), previousFrame);
                }
            }

            // labels that start with an underscore may name a button state
            if (name.GetLength() > 0 && name[0] == '_')
            {
                if (name == "_up")
                {
                    Flags |= 1;
                }
                else if (name == "_down")
                {
                    Flags |= 2;
                }
                else if (name == "_over")
                {
                    Flags |= 4;
                }
            }
            NamedFrames.Set(name, LoadingFrame);
        }
    }
}
}   // namespace f4m_142314b50

// @f4 0x142314cd0
// Scaleform::GFx::GFxPlaceObjectUnpacked::AddToTimelineSnapshot   gfx_spritedef.cpp:447
namespace f4m_142314ce0 {
// src: PC_PDB_2019 0x142314ce0

extern "C" {
extern char DAT_142c55330[];
}

namespace Scaleform {
namespace GFx {

class TimelineSnapshot;
class GFxPlaceObjectUnpacked;

struct PlaceObjectVtblBase {
    virtual void tag0() {}
    virtual void tag1() {}
    virtual void tag2() {}
    virtual void tag3() {}
    virtual void tag4() {}
    virtual void tag5() {}
    virtual void tag6() {}
    virtual void tag7(void* arg) {}
    void* basePad;
};

struct CharPosInfo {
    unsigned char gap[0x4c];
    __int32 key;
};

class TimelineSnapshot {
public:
    struct SourceTags {
        GFxPlaceObjectUnpacked* tags[10];
        unsigned char clearByte;
        unsigned char flags;
        void SetType(unsigned char t) { clearByte = t; }
        void SetFlag() { flags |= 1; }
        void Assign(GFxPlaceObjectUnpacked* tag) {
            tags[9] = tag;
            tags[8] = tag;
            tags[7] = tag;
            tags[6] = tag;
            tags[5] = tag;
            tags[4] = tag;
            tags[3] = tag;
            tags[2] = tag;
            tags[1] = tag;
            tags[0] = tag;
        }
    };
    struct SnapshotElement {
        unsigned char pad0[0x10];
        unsigned int storedFrame;
        __int32 sortKey;
        SourceTags Tags;
    };

    SnapshotElement* Add(int key);
    unsigned char snapshotHeap[0x28];
    SnapshotElement** sortedData;
    __int64 sortedCount;
};

typedef TimelineSnapshot::SnapshotElement SnapshotElement;

class GFxPlaceObjectUnpacked : public PlaceObjectVtblBase {
public:
    virtual void AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned int frame);
    CharPosInfo Pos;
};

void GFxPlaceObjectUnpacked::AddToTimelineSnapshot(TimelineSnapshot* psnapshot, unsigned int frame)
{
    tag7(&DAT_142c55330);

    const __int32 key = Pos.key;
    __int64 count = psnapshot->sortedCount;
    __int64 low = 0;

    while (count > 0) {
        __int64 half = count >> 1;
        __int64 idx = low + half;
        SnapshotElement* mid = psnapshot->sortedData[idx];
        if (key < mid->sortKey) {
            count = half;
        } else {
            low = idx + 1;
            count = count - half - 1;
        }
    }

    SnapshotElement* pse = 0;
    if (low != 0) {
        SnapshotElement* element = psnapshot->sortedData[low - 1];
        if (psnapshot->sortedData[low-1]->sortKey == key && psnapshot->sortedData[low-1] && !(element->Tags.flags & 2))
            pse = element;
    }
    if (!pse) {
        pse = psnapshot->Add(key);
        pse->Tags.Assign(this);
        pse->storedFrame = frame;
        pse->Tags.SetType(0);
        pse->Tags.SetFlag();
        return;
    }
    pse->Tags.Assign(this);
    pse->storedFrame = frame;
    pse->Tags.SetFlag();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142314ce0

// @f4 0x1423157a0
// Scaleform::GFx::PlaceObject2Tag::ComputeDataSize   gfx_spritedef.cpp:643
namespace f4m_1423157b0 {
struct Object
{
    uint8_t unknown000[0x4c];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
};

int32_t GFx_Stream_GetTagEndPosition();

int64_t GFx_PlaceObject2Tag_ComputeDataSize(Object* object)
{
    int32_t value = object->field054 - object->field050 + object->field04c;
    return GFx_Stream_GetTagEndPosition() - value;
}
}   // namespace f4m_1423157b0

// @f4 0x1423157c0
// Scaleform::GFx::PlaceObject3Tag::ComputeDataSize   gfx_spritedef.cpp:940
namespace f4m_1423157d0 {
struct Object
{
    uint8_t unknown000[0x4c];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
};

int32_t GFx_Stream_GetTagEndPosition();

int64_t GFx_PlaceObject3Tag_ComputeDataSize(Object* object)
{
    int32_t value = object->field054 - object->field050 + object->field04c;
    return GFx_Stream_GetTagEndPosition() - value;
}
}   // namespace f4m_1423157d0

// @f4 0x1423157e0
// Scaleform::GFx::PlaceObjectTag::ComputeDataSize   gfx_spritedef.cpp:544
namespace f4m_1423157f0 {
struct Object
{
    uint8_t unknown000[0x4c];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
};

int32_t GFx_Stream_GetTagEndPosition();

int64_t GFx_PlaceObjectTag_ComputeDataSize(Object* object)
{
    int32_t value = object->field054 - object->field050 + object->field04c;
    return GFx_Stream_GetTagEndPosition() - value;
}
}   // namespace f4m_1423157f0

// @f4 0x1423158d0
// Scaleform::GFx::GFxPlaceObjectUnpacked::Execute   gfx_spritedef.cpp:527
namespace f4m_1423158e0 {
struct Part {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Part part;
};

class Target {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Dispatch(void* a, Part** held, uint64_t b, uint64_t c, int32_t d, int32_t e, uint64_t f, uint64_t g);
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

Owner* GFx_InteractiveObject_GetStringManager(Target* obj);
void GFx_ASStringNode_ReleaseNode(Part* c);

void GFx_GFxPlaceObjectUnpacked_Execute(Holder* self, Target* obj)
{
    Part* held = &GFx_InteractiveObject_GetStringManager(obj)->part;
    ++held->refCount;
    obj->Dispatch(&self->unk10, &held, 0, 0, -1, 4, 0, 0);
    Part* part = held;
    if (--part->refCount == 0)
        GFx_ASStringNode_ReleaseNode(part);
}
}   // namespace f4m_1423158e0

// @f4 0x142315cf0
// Scaleform::GFx::RemoveObject2Tag::Execute   gfx_spritedef.cpp:1458
namespace f4m_142315d00 {
uint64_t GFx_DisplayObjContainer_RemoveDisplayObject(uint64_t, uint32_t, uint64_t);

uint64_t GFx_RemoveObject2Tag_Execute(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x8);
    outputValue1 = 0x40000;
    const uint64_t callResult1 = GFx_DisplayObjContainer_RemoveDisplayObject(arg2, static_cast<uint32_t>(value1), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_142315d00

// @f4 0x142315d20
// Scaleform::GFx::RemoveObjectTag::Execute   gfx_spritedef.cpp:1432
namespace f4m_142315d30 {
struct Object
{
    uint8_t unknown000[8];
    uint16_t unknown008;
    uint8_t unknown00a[6];
    uint16_t unknown010;
};

void GFx_DisplayObjContainer_RemoveDisplayObject(uint64_t object, uint16_t first, uint32_t* out);

void GFx_RemoveObjectTag_Execute(Object* object, uint64_t value)
{
    uint32_t result = object->unknown010;
    GFx_DisplayObjContainer_RemoveDisplayObject(value, object->unknown008, &result);
}
}   // namespace f4m_142315d30

// @f4 0x142315d50
// Scaleform::GFx::SetBackgroundColorTag::Execute   gfx_spritedef.cpp:1528
namespace f4m_142315d60 {
struct Target_142315d60
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100(uint32_t* value) = 0;
    virtual void unk108() = 0;
    virtual float unk110() = 0;
    uint8_t unk08Data[0x2f78];   
    uint32_t flags;              
};

union Color_142315d60
{
    uint32_t value;              
    uint8_t bytes[4];            
};

struct Output_142315d60
{
    uint64_t unk00;              
    Color_142315d60 color;       
};

struct Holder_142315d60
{
    uint8_t unk00[0x10];         
    Target_142315d60* target;    
};

struct Context_142315d60
{
    uint8_t unk00[0x20];         
    Holder_142315d60* holder;    
};

void GFx_SetBackgroundColorTag_Execute(Output_142315d60* output, Context_142315d60* context)
{
    Target_142315d60* target = context->holder->target;
    if ((uint8_t)(target->flags >> 17) & 1)
        return;

    float scaled = target->unk110() * 255.0f;
    double adjusted;
    if (scaled > 0.0f)
        adjusted = scaled + 0.5;
    else
        adjusted = scaled - 0.5;
    int rounded = (int)adjusted;

    output->color.bytes[3] = (uint8_t)rounded;
    uint32_t packed = output->color.value;
    target->unk100(&packed);
    target->flags |= 0x20000;
}
}   // namespace f4m_142315d60

// @f4 0x142316570
// Scaleform::GFx::PlaceObjectTag::GetFlags   gfx_spritedef.cpp:578
namespace f4m_142316580 {
struct Settings {
    uint8_t pad0[0x8];
    uint8_t enabled;
};

uint16_t* GFx_PlaceObjectTag_GetFlags(Settings* settings, uint16_t* result)
{
    uint8_t mask = settings->enabled != 0 ? 0xFF : 0x00;
    *result = (uint16_t)((mask & 8) | 7);
    return result;
}
}   // namespace f4m_142316580

// @f4 0x142316780
// Scaleform::GFx::PlaceObject2Tag::GetPlaceType   gfx_spritedef.cpp:763
namespace f4m_142316790 {
// src: PC_PDB_2019 0x142316790

namespace Scaleform
{
namespace GFx
{

class GFxPlaceObjectBase
{
public:
    enum PlaceActionType
    {
        PlaceActionType_Place = 0,
        PlaceActionType_Move = 1,
        PlaceActionType_Replace = 2
    };

    char m_base[8];
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    PlaceActionType GetPlaceType() const;

    unsigned char pData[1];
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;

Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType
Scaleform::GFx::PlaceObject3Tag::GetPlaceType() const
{
    const unsigned char po2Flags = pData[0];
    const bool hasChar = (po2Flags & 2) != 0;
    const bool flagMove = (po2Flags & 1) != 0;

    if (hasChar && flagMove)
        return PlaceActionType_Replace;
    else if (!hasChar && flagMove)
        return PlaceActionType_Move;
    return PlaceActionType_Place;
}
}   // namespace f4m_142316790

// @f4 0x1423167b0
// Scaleform::GFx::PlaceObject3Tag::GetPlaceType   gfx_spritedef.cpp:1094
namespace f4m_1423167c0 {
// src: PC_PDB_2019 0x1423167c0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace Scaleform
{
namespace GFx
{

class GFxPlaceObjectBase
{
public:
    enum PlaceActionType
    {
        PlaceActionType_Place = 0,
        PlaceActionType_Move = 1,
        PlaceActionType_Replace = 2
    };

    char m_base[8];
};

class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    PlaceActionType GetPlaceType_1423167c0() const;

    unsigned char pData[1];
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;

Scaleform::GFx::GFxPlaceObjectBase::PlaceActionType
Scaleform::GFx::PlaceObject3Tag::GetPlaceType_1423167c0() const
{
    const unsigned char po2Flags = pData[0];
    const bool hasChar = (po2Flags & 2) != 0;
    const bool flagMove = (po2Flags & 1) != 0;

    if (hasChar && flagMove)
        return PlaceActionType_Replace;
    else if (!hasChar && flagMove)
        return PlaceActionType_Move;
    return PlaceActionType_Place;
}
}   // namespace f4m_1423167c0

// @f4 0x1423168b0
// Scaleform::GFx::PlaceObject2Tag::HasEventHandlers   gfx_spritedef.cpp:831
namespace f4m_1423168c0 {
struct ByteStreamReader {
    char pad0[0x29];
    bool pendingBits;
    char pad2a[0x22];
    uint32_t position;
    uint32_t bufferEnd;
    uint32_t streamEnd;
    char pad58[8];
    uint8_t* buffer;
};

void GFx_Stream_PopulateBuffer1(ByteStreamReader* reader);
void GFx_Stream_SetPosition(ByteStreamReader* reader, uint32_t offset);

// Reads one byte and returns its top bit
// src: reasoned name
uint32_t GFx_PlaceObject2Tag_HasEventHandlers(ByteStreamReader* reader)
{
    reader->pendingBits = false;
    if (static_cast<int>(reader->bufferEnd - reader->position) < 1) {
        GFx_Stream_PopulateBuffer1(reader);
    }
    uint8_t value = reader->buffer[reader->position];
    reader->position++;
    GFx_Stream_SetPosition(reader, reader->position + (reader->streamEnd - reader->bufferEnd - 1));
    return value >> 7;
}
}   // namespace f4m_1423168c0

// @f4 0x142316940
// Scaleform::GFx::SpriteDef::InitEmptyClipDef   gfx_spritedef.cpp:182
namespace f4m_142316950 {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

void Scaleform_ArrayData_Resize(void*, unsigned int);

void GFx_SpriteDef_InitEmptyClipDef(Object* apThis)
{
	apThis->u30 = 1;
	Scaleform_ArrayData_Resize(&apThis->k38, 1);
}
}   // namespace f4m_142316950

// @f4 0x142316ad0
// Scaleform::GFx::RemoveObject2Tag::Read   gfx_spritedef.cpp:1453
namespace f4m_142316ae0 {
// src: PC_PDB_2019 0x142316ae0

namespace Scaleform {
namespace GFx {

class Stream {
private:
    bool PopulateBuffer(int size);

public:
    virtual ~Stream();

    char pad08[0x20];
    unsigned char CurrentByte; // 0x28
    unsigned char UnusedBits;   // 0x29
    char pad2A[0x22];
    unsigned int Pos;          // 0x4C
    int DataSize;              // 0x50
    char pad54[0x0C];
    unsigned char* pBuffer;    // 0x60

    inline unsigned short ReadU16() {
        UnusedBits = 0;
        if (DataSize - (int)Pos < 2) {
            PopulateBuffer(2);
        }
        unsigned short v = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return v;
    }
};

class LoadProcess {
public:
    char pad00[0x50];
    Stream ProcessInfo;        // 0x50
    char padProcessInfo[0x418 - (0x50 + sizeof(Stream))];
    Stream* pAltStream;        // 0x418

    inline Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessInfo;
    }

    inline unsigned short ReadU16() {
        return GetStream()->ReadU16();
    }
};

class ExecuteTag {
public:
    virtual ~ExecuteTag();
};

class RemoveObject2Tag : public ExecuteTag {
public:
    unsigned short Depth; // offset 0x08

    virtual void Read(LoadProcess* p);
};

void RemoveObject2Tag::Read(LoadProcess* p) {
    Depth = p->ReadU16();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142316ae0

// @f4 0x142316b40
// Scaleform::GFx::RemoveObjectTag::Read   gfx_spritedef.cpp:1426
namespace f4m_142316b50 {
namespace Scaleform {
namespace GFx {

class Stream {
public:
    uint8_t pad00[0x29];
    bool ResyncFile;        // +0x29
    uint8_t pad2a[0x22];
    unsigned int Pos;       // +0x4c
    unsigned int DataSize;  // +0x50
    uint8_t pad54[0x0c];
    uint8_t* pBuffer;       // +0x60

private:
    bool PopulateBuffer(int size);

public:

    uint16_t ReadU16() {
        ResyncFile = false;
        if (static_cast<int>(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        uint16_t val = static_cast<uint16_t>((static_cast<uint16_t>(pBuffer[Pos + 1]) << 8) | pBuffer[Pos]);
        Pos += 2;
        return val;
    }
};

class LoadProcess {
public:
    uint8_t pad00[0x50];
    Stream ProcessStream;   // +0x50
    uint8_t padb8[0x418 - 0xb8];
    Stream* pAltStream;     // +0x418

    Stream* GetStream() {
        return pAltStream ? pAltStream : &ProcessStream;
    }

    uint16_t ReadU16() {
        return GetStream()->ReadU16();
    }
};

class RemoveObject2Tag {
public:
    virtual ~RemoveObject2Tag();
    virtual void Read(LoadProcess* p);
    uint16_t Depth;         // +0x08
};

class RemoveObjectTag : public RemoveObject2Tag {
public:
    uint16_t Id;            // +0x10
    virtual void Read(LoadProcess* p);
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142316b50
void Scaleform::GFx::RemoveObjectTag::Read(LoadProcess* p) {
    Id = p->ReadU16();
    Depth = p->ReadU16();
}
}   // namespace f4m_142316b50

// @f4 0x142316c20
// Scaleform::GFx::SetBackgroundColorTag::Read   gfx_spritedef.cpp:1540
namespace f4m_142316c30 {
// Three one-byte colour components, stored blue-first; the trace below names them
// red-first.
struct ColorBgr
{
    uint8_t blue;  // +0x00
    uint8_t green; // +0x01
    uint8_t red;   // +0x02
};

// The pending operation: a small vtable object carrying one colour at +0x08.
struct ColorOperation
{
    void* vtable;   // +0x00
    ColorBgr color; // +0x08
};

// The object the operation is applied to. It owns a trace stream at +0x20, an embedded
// change sink at +0x50 and, at +0x418, the sink actually in use when there is one.
struct StateOwner
{
    uint64_t field00;     // +0x00
    uint64_t field08;     // +0x08
    uint64_t field10;     // +0x10
    uint64_t field18;     // +0x18
    uint64_t traceStream; // +0x20
    uint8_t gap28[0x28];  // +0x28
    uint64_t defaultSink; // +0x50
    uint8_t gap58[0x3c0]; // +0x58
    uint64_t* sink;       // +0x418
};

void GFx_Stream_ReadRgb(uint64_t* sink, const ColorBgr* color);
void GFx_LogBase_LogParse(void* stream, const char* format, int first, int second, int third);

// Hands the operation's colour to the owner's change sink and notes it on the owner's
// trace stream.
// src: STRING "  SetBackgroundColor: (%d %d %d)\n"
void TraceSetBackgroundColor(ColorOperation* operation, StateOwner* owner)
{
    uint64_t* sink = owner->sink;
    if (sink == 0) {
        sink = &owner->defaultSink;
    }

    GFx_Stream_ReadRgb(sink, &operation->color);

    GFx_LogBase_LogParse(&owner->traceStream, "  SetBackgroundColor: (%d %d %d)\n",
                  operation->color.red, operation->color.green, operation->color.blue);
}
}   // namespace f4m_142316c30

// @f4 0x142317060
// Scaleform::GFx::TimelineSnapshot::Remove   gfx_spritedef.cpp:250
namespace f4m_142317070 {
namespace Scaleform {
namespace GFx {

struct SnapshotElement  // src: PDB 1.10.155
{
    SnapshotElement* prev;  // +0x00
    SnapshotElement* next;  // +0x08
    char pad10[4];          // +0x10
    int32_t depth;          // +0x14
};

struct TimelineSnapshot  // src: PDB 1.10.155
{
    char snapshotHeap[0x18];          // +0x00
    SnapshotElement* firstEmptySlot;  // +0x18
    char heapTail[8];                 // +0x20
    SnapshotElement** sortedData;     // +0x28
    int64_t sortedCount;              // +0x30
    char tail[0x30];                  // +0x38

    void Remove(int depth);  // src: PC_PDB_2019 0x142317070
};

}  // namespace GFx
}  // namespace Scaleform

void Scaleform_ArrayBase_RemoveAt(Scaleform::GFx::SnapshotElement*** array, int64_t index);

void Scaleform::GFx::TimelineSnapshot::Remove(int depth)  // src: PC_PDB_2019 0x142317070
{
    int64_t size = sortedCount;
    int64_t low = 0;
    if (size > 0)
    {
        SnapshotElement** data = sortedData;
        do
        {
            int64_t half = size >> 1;
            int64_t mid = half + low;
            SnapshotElement* node = data[mid];
            if (depth < node->depth)
                size = half;
            else
            {
                low = mid + 1;
                size += -1 - half;
            }
        } while (size > 0);

        if (low != 0)
        {
            int64_t index = low - 1;
            SnapshotElement* found = data[index];
            if (found->depth == depth)
            {
                if (data[index] != nullptr)
                {
                    found->prev->next = found->next;
                    found->next->prev = found->prev;
                    Scaleform_ArrayBase_RemoveAt(&sortedData, index);
                    found->prev = firstEmptySlot;
                    firstEmptySlot = found;
                }
            }
        }
    }
}
}   // namespace f4m_142317070

// @f4 0x142317600
// Scaleform::GFx::SpriteDef::SetLoadingPlaylistFrame   gfx_spritedef.h:138
namespace f4m_142317610 {
extern const char DAT_142eea390[];

namespace Scaleform {

class Log
{
public:
    void LogError(const char* fmt, ...);
};

Log* Scaleform_Log_GetGlobalLog();   // Log::GetGlobalLog

namespace GFx {

class ExecuteTag;

struct TimelineDef
{
    struct Frame
    {
        ExecuteTag** pTagPtrList;
        unsigned int TagCount;
    };
};

class LogState
{
public:
    Log* GetLog() const
    {
        return pLog ? pLog : Scaleform_Log_GetGlobalLog();
    }

    char pad00[0x20];
    Log* pLog;              // 0x20
};

class TimelineIODef
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();

    char pad08[0x18];
};

class SpriteDef : public TimelineIODef
{
public:
    virtual void SetLoadingPlaylistFrame(const TimelineDef::Frame& frame, LogState* plog);

    void* pMovieDef;                        // 0x20
    void* NamedFrames;                      // 0x28
    int FrameCount;                         // 0x30
    int LoadingFrame;                       // 0x34
    TimelineDef::Frame* PlaylistData;       // 0x38
    uint64_t PlaylistSize;                  // 0x40
};

// src: PC_PDB_2019 0x142317610
void SpriteDef::SetLoadingPlaylistFrame(const TimelineDef::Frame& frame, LogState* plog)
{
    if ((int)PlaylistSize <= LoadingFrame)
    {
        if (plog && plog->GetLog())
        {
            uint64_t count = PlaylistSize;
            plog->GetLog()->LogError(DAT_142eea390, LoadingFrame + 1, (unsigned int)count);
        }
        return;
    }
    TimelineDef::Frame& dst = PlaylistData[LoadingFrame];
    dst.pTagPtrList = frame.pTagPtrList;
    dst.TagCount = frame.TagCount;
}

} }
}   // namespace f4m_142317610

// @f4 0x142b24520
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:518
namespace f4m_142b24530 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24530
