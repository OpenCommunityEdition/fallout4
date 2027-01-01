#include "f4_common.h"


// @f4 0x14203aa30
// Scaleform::SysAllocPaged::SysAllocPaged   sf_sysalloc.h:166
namespace f4m_14203aa40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eb8f08[];

Object* Scaleform_SysAllocPaged_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142eb8f08;
    return apArg1;
}
}   // namespace f4m_14203aa40

// @f4 0x14203aa40
// Scaleform::SysAllocStatic::SysAllocStatic   heappt_sysallocstatic.cpp:34
namespace f4m_14203aa50 {
extern uint8_t DAT_142eae470[];
extern void Scaleform_SysAllocStatic_AddMemSegment(uint64_t, uint64_t, uint64_t);
extern uint64_t HeapPT_AllocLite_ctor(uint64_t, uint64_t);

uint64_t * Scaleform_SysAllocStatic_ctor(uint64_t *argument1,int64_t argument2,uint64_t argument3,int64_t argument4, uint64_t argument5,int64_t argument6,uint64_t argument7,int64_t argument8, uint64_t argument9)
{
  uint64_t value1;

  argument1[1] = 0x1000;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142eae470);
  value1 = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  argument1[0x2c] = 0;
  if (argument1 + 4 != (uint64_t *)0x0) {
    value1 = HeapPT_AllocLite_ctor((uint64_t)(argument1 + 4), (uint64_t)(0x1000));
  }
  argument1[3] = value1;
  if (argument2 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  }
  if (argument4 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument5));
  }
  if (argument6 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(argument1), (uint64_t)(argument6), (uint64_t)(argument7));
  }
  if (argument8 != 0) {
    Scaleform_SysAllocStatic_AddMemSegment((uint64_t)(argument1), (uint64_t)(argument8), (uint64_t)(argument9));
  }
  return argument1;
}
}   // namespace f4m_14203aa50

// @f4 0x14203ab10
// Scaleform::SysAllocStatic::SysAllocStatic   heappt_sysallocstatic.cpp:50
namespace f4m_14203ab20 {
extern void* DAT_142eae470;

void* HeapPT_AllocLite_ctor(void* child);

struct Object_14203ab20 {
    void* vftable;           
    void* unk08;             
    void* unk10;             
    void* unk18;             
    void* unk20;             
    void* unk28;             
    uint8_t unk30[0x130];    
    void* unk160;            
};

Object_14203ab20* Scaleform_SysAllocStatic_ctor_2(Object_14203ab20* self, void* arg)
{
    self->unk08 = arg;
    self->vftable = &DAT_142eae470;
    void* result = 0;
    uintptr_t child = (uintptr_t)self;
    child += 0x20;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk160 = 0;
    if (child)
        result = HeapPT_AllocLite_ctor((void*)child);
    self->unk18 = result;
    return self;
}
}   // namespace f4m_14203ab20

// @f4 0x14203ab70
// Scaleform::SysAllocPaged::`scalar deleting destructor'
namespace f4m_14203ab80 {
void op_delete(void *object);

extern void *DAT_142c54c78;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_SysAllocPaged_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142c54c78;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_14203ab80

// @f4 0x14203aba0
// Scaleform::SysAllocStatic::`scalar deleting destructor'
namespace f4m_14203abb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c54c78[];
void op_delete(Object*, unsigned char);

void* Scaleform_SysAllocStatic_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54c78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14203abb0

// @f4 0x14203abd0
// Scaleform::SysAllocStatic::AddMemSegment   heappt_sysallocstatic.cpp:59
namespace f4m_14203abe0 {
namespace Scaleform {

class SysAllocPaged {
public:
    virtual ~SysAllocPaged() {}
};

namespace HeapPT {
    struct TreeSeg {
        unsigned __int64 dummy[4];
        void* Buffer;
        unsigned __int64 Size;
        unsigned __int64 UseCount;
        unsigned __int64 pad;
    };

    class AllocLite {
    public:
        void InitSegment(TreeSeg* seg);
    };
}

class SysAllocStatic : public SysAllocPaged {
public:
    enum { MaxSegments = 4 };

    // src: PC_PDB_2019 0x14203abe0
    void AddMemSegment(void* mem, unsigned __int64 size);

    unsigned __int64 MinSize;
    unsigned __int64 NumSegments;
    HeapPT::AllocLite* pAllocator;
    unsigned __int64 PrivateData[8];
    unsigned __int64 Segments[MaxSegments][8];
    unsigned __int64 TotalSpace;
};

void SysAllocStatic::AddMemSegment(void* mem, unsigned __int64 size)
{
    unsigned __int64 segMem = ((unsigned __int64)mem + MinSize - 1) & ~(MinSize - 1);
    unsigned __int64 segEnd = ((unsigned __int64)mem + size) & ~(MinSize - 1);
    if (NumSegments < MaxSegments)
    {
        HeapPT::TreeSeg* seg = (HeapPT::TreeSeg*)&Segments[NumSegments];
        seg->Buffer = (void*)segMem;
        seg->Size = segEnd - segMem;
        seg->UseCount = 0;
        TotalSpace += seg->Size;
        pAllocator->InitSegment(seg);
        NumSegments++;
    }
}

}
}   // namespace f4m_14203abe0

// @f4 0x14203ac40
// Scaleform::SysAllocStatic::Alloc   heappt_sysallocstatic.cpp:86
namespace f4m_14203ac50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void HeapPT_AllocLite_Alloc(void*, void*, void*, void*);

void Scaleform_SysAllocStatic_Alloc(Object* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    HeapPT_AllocLite_Alloc(apArg1->m18, apArg2, apArg3, &tmp);
}
}   // namespace f4m_14203ac50

// @f4 0x14203ac60
// Scaleform::SysAllocPaged::AllocSysDirect   sf_sysalloc.h:186
namespace f4m_14203ac70 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_AllocSysDirect();
};

int BGSActionData::Scaleform_SysAllocPaged_AllocSysDirect() {
    return 0;
}
}   // namespace f4m_14203ac70

// @f4 0x14203ac70
// Scaleform::SysAllocStatic::Free   heappt_sysallocstatic.cpp:115
namespace f4m_14203ac80 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_SysAllocStatic.cpp, SysAllocStatic::Free
// src: PC_PDB_2019 0x14203ac80

namespace Scaleform {

typedef uint64_t UPInt;
typedef uint8_t UByte;

namespace HeapPT {

struct TreeSeg
{
    TreeSeg*    AddrParent;
    TreeSeg*    AddrChild[2];
    void*       Headers;
    UByte*      Buffer;
    UPInt       Size;
    UPInt       UseCount;
    uint16_t    AlignShift;
    uint16_t    HeadBytes;
};

class AllocLite
{
public:
    void Free(TreeSeg* seg, void* ptr, UPInt size, UPInt alignSize);
};

} // HeapPT

class SysAllocStatic
{
public:
    virtual ~SysAllocStatic();
    virtual bool Free(void* ptr, UPInt size, UPInt alignment);

    UPInt               MinSize;
    UPInt               NumSegments;
    HeapPT::AllocLite*  pAllocator;
    UPInt               PrivateData[8];
    UPInt               Segments[4][8];
    UPInt               TotalSpace;
};

extern "C" void HeapPT_AllocLite_Free(HeapPT::AllocLite* allocator, HeapPT::TreeSeg* seg, void* ptr, UPInt size, UPInt alignSize);

bool SysAllocStatic::Free(void* ptr, UPInt size, UPInt alignment)
{
    UPInt i;
    for (i = 0; i < NumSegments; ++i)
    {
        HeapPT::TreeSeg* seg = (HeapPT::TreeSeg*)Segments[i];
        if ((UByte*)ptr >= seg->Buffer &&
            (UByte*)ptr <  seg->Buffer + seg->Size)
        {
            HeapPT_AllocLite_Free(pAllocator, seg, ptr, size, alignment);
            return true;
        }
    }
    return false;
}

} // Scaleform
}   // namespace f4m_14203ac80

// @f4 0x14203acf0
// Scaleform::SysAllocPaged::FreeSysDirect   sf_sysalloc.h:187
namespace f4m_14203ad00 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_SysAllocPaged_FreeSysDirect()
{
    return false;
}
}   // namespace f4m_14203ad00

// @f4 0x14203ad00
// Scaleform::SysAllocPaged::GetBase   sf_sysalloc.h:189
namespace f4m_14203ad10 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetBase();
};

int BGSActionData::Scaleform_SysAllocPaged_GetBase() {
    return 0;
}
}   // namespace f4m_14203ad10

// @f4 0x14203ad10
// Scaleform::SysAllocStatic::GetBase   heappt_sysallocstatic.cpp:141
namespace f4m_14203ad20 {
struct Slot_14203ad20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Container_14203ad20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t count;      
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
    Slot_14203ad20 slots[1];  
};

uint64_t Scaleform_SysAllocStatic_GetBase(Container_14203ad20* container)
{
    uint64_t result = ~0ULL;
    uint64_t count = container->count;
    if (count != 0)
    {
        Slot_14203ad20* slot = container->slots;
        do
        {
            if (slot->unk00 < result)
                result = slot->unk00;
            slot = (Slot_14203ad20*)((uint8_t*)slot + 0x40);
        } while (--count);
    }
    return result;
}
}   // namespace f4m_14203ad20

// @f4 0x14203ad50
// Scaleform::SysAllocPaged::GetFootprint   sf_sysalloc.h:192
namespace f4m_14203ad60 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetFootprint();
};

int BGSActionData::Scaleform_SysAllocPaged_GetFootprint() {
    return 0;
}
}   // namespace f4m_14203ad60

// @f4 0x14203ad60
// Scaleform::SysAllocStatic::GetFootprint   heappt_sysallocstatic.cpp:169
namespace f4m_14203ad70 {
struct Object;

struct Object
{
    uint8_t pad0[0x160];
    void* m160; // +0x160
};


void* Scaleform_SysAllocStatic_GetFootprint(Object* apArg1)
{
    return apArg1->m160;
}
}   // namespace f4m_14203ad70

// @f4 0x14203ad70
// Scaleform::HeapPT::AllocLite::GetFreeBytes   heappt_alloclite.h:152
namespace f4m_14203ad80 {
// src: PC_PDB_2019 0x14203ad80
//
// Returns the number of free bytes in the allocator's block granule.

namespace Scaleform {
    namespace HeapPT {
        class AllocLite {
        public:
            unsigned __int64 MinShift;     // +0x00
            unsigned __int64 MinSize;      // +0x08
            unsigned __int64 MinMask;      // +0x10
            void* SizeTree;                // +0x18
            void* AddrTree;                // +0x20
            unsigned __int64 FreeBlocks;   // +0x28

            unsigned __int64 GetFreeBytes() const;
        };
    }
}

unsigned __int64 Scaleform::HeapPT::AllocLite::GetFreeBytes() const
{
    return FreeBlocks << MinShift;
}
}   // namespace f4m_14203ad80

// @f4 0x14203ad80
// Scaleform::SysAllocStatic::GetInfo   heappt_sysallocstatic.cpp:76
namespace f4m_14203ad90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};


int Scaleform_SysAllocStatic_GetInfo(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m18->m8;
    apArg2->m28 = 1;
    apArg2->m8 = 0;
    apArg2->m10 = 0;
    apArg2->m0 = value;
    return 0;
}
}   // namespace f4m_14203ad90

// @f4 0x14203ada0
// Scaleform::HeapPT::AllocLite::GetMinSize   heappt_alloclite.h:151
namespace f4m_14203adb0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *HeapPT_AllocLite_GetMinSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::HeapPT_AllocLite_GetMinSize()
{
    return form;
}
}   // namespace f4m_14203adb0

// @f4 0x14203adb0
// Scaleform::SysAllocPaged::GetSize   sf_sysalloc.h:190
namespace f4m_14203adc0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetSize();
};

int BGSActionData::Scaleform_SysAllocPaged_GetSize() {
    return 0;
}
}   // namespace f4m_14203adc0

// @f4 0x14203adc0
// Scaleform::SysAllocStatic::GetSize   heappt_sysallocstatic.cpp:157
namespace f4m_14203add0 {
// src: PC_PDB_2019 0x14203add0
namespace Scaleform
{

namespace HeapPT
{
// One aligned block of system memory the static allocator hands out.
struct TreeSeg
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 Size;      // 0x28
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};
} // namespace HeapPT

class SysAllocStatic
{
public:
    virtual unsigned __int64 GetSize() const;

private:
    unsigned __int64       MinSize;          // 0x08
    unsigned __int64       NumSegments;      // 0x10
    void*                  pAllocator;       // 0x18
    unsigned __int64       PrivateData[8];   // 0x20
    HeapPT::TreeSeg        Segments[4];      // 0x60
    unsigned __int64       TotalSpace;       // 0x160
};

// Total size of the memory the active segments cover.
unsigned __int64 SysAllocStatic::GetSize() const
{
    unsigned __int64 i;
    unsigned __int64 s = 0;

    for (i = 0; i < NumSegments; ++i)
    {
        s += Segments[i].Size;
    }
    return s;
}

} // namespace Scaleform
}   // namespace f4m_14203add0

// @f4 0x14203ae30
// Scaleform::SysAllocPaged::GetUsedSpace   sf_sysalloc.h:193
namespace f4m_14203ae40 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_SysAllocPaged_GetUsedSpace();
};

int BGSActionData::Scaleform_SysAllocPaged_GetUsedSpace() {
    return 0;
}
}   // namespace f4m_14203ae40

// @f4 0x14203ae40
// Scaleform::SysAllocStatic::GetUsedSpace   heappt_sysallocstatic.cpp:175
namespace f4m_14203ae50 {
struct UnkInner_14203ae50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct UnkObject_14203ae50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    UnkInner_14203ae50* unk18;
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
};

uint64_t Scaleform_SysAllocStatic_GetUsedSpace(UnkObject_14203ae50* obj)
{
    UnkInner_14203ae50* inner = obj->unk18;
    uint64_t shift = inner->unk00;
    uint64_t amount = inner->unk28;
    return obj->unk160 - (amount << shift);
}
}   // namespace f4m_14203ae50

// @f4 0x14203ae60
// Scaleform::SysAllocPaged::ReallocInPlace   sf_sysalloc.h:180
namespace f4m_14203ae70 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_SysAllocPaged_ReallocInPlace()
{
    return false;
}
}   // namespace f4m_14203ae70

// @f4 0x14203ae70
// Scaleform::SysAllocStatic::ReallocInPlace   heappt_sysallocstatic.cpp:95
namespace f4m_14203ae80 {
namespace Scaleform
{
namespace HeapPT
{
struct TreeSeg;

class AllocLite
{
public:
    enum ReallocResult { Realloc_Failed, Realloc_Ok, Realloc_Moved };
    ReallocResult ReallocInPlace(TreeSeg* seg, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment);
};
}

class SysAllocPaged
{
public:
    virtual void Slot0();
};

class SysAllocStatic : public SysAllocPaged
{
public:
    struct Segment
    {
        char TreeSegHdr[0x20];
        unsigned __int64 Start;
        unsigned __int64 Size;
        char Extra[0x10];
    };

    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment);

    unsigned __int64 MinSize;           // 0x08
    unsigned __int64 NumSegments;       // 0x10
    HeapPT::AllocLite* pAllocator;      // 0x18
    unsigned __int64 PrivateData[8];    // 0x20
    Segment Segments[4];                // 0x60
    unsigned __int64 TotalSpace;        // 0x160
};

// src: PC_PDB_2019 0x14203ae80
bool SysAllocStatic::ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment)
{
    for (unsigned __int64 i = 0; i < NumSegments; ++i)
    {
        Segment& seg = Segments[i];
        if ((unsigned __int64)oldPtr >= seg.Start && (unsigned __int64)oldPtr < seg.Start + seg.Size)
            return pAllocator->ReallocInPlace((HeapPT::TreeSeg*)&seg, oldPtr, oldSize, newSize, alignment) < HeapPT::AllocLite::Realloc_Moved;
    }
    return false;
}
}
}   // namespace f4m_14203ae80

// @f4 0x14203af10
// Scaleform::SysAllocPaged::VisitMem   sf_sysalloc.h:194
namespace f4m_14203af20 {
// Empty stub: returns immediately without touching any state.
void Scaleform_SysAllocPaged_VisitMem() {
}
}   // namespace f4m_14203af20

// @f4 0x14203af20
// Scaleform::SysAllocStatic::VisitMem   heappt_sysallocstatic.cpp:133
namespace f4m_14203af30 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void HeapPT_AllocLite_VisitMem(void*, void*, int);

void Scaleform_SysAllocStatic_VisitMem(Object* apArg1, void* apArg2)
{
    HeapPT_AllocLite_VisitMem(apArg1->m18, apArg2, 1);
}
}   // namespace f4m_14203af30

// @f4 0x14203af30
// Scaleform::SysAllocPaged::VisitSegments   sf_sysalloc.h:195
namespace f4m_14203af40 {
// Empty stub: returns immediately without touching any state.
void Scaleform_SysAllocPaged_VisitSegments() {
}
}   // namespace f4m_14203af40
