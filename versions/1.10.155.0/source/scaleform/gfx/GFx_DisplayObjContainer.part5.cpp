#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142208750
// Scaleform::GFx::DisplayObjContainer::DisplayObjContainer   gfx_displayobjcontainer.cpp:33
namespace f4m_142208760 {
struct Base;
struct Member;

// A 4-byte handle with a user copy, so it is passed by address.  src: reasoned name
struct Handle {
    uint32_t value;
    Handle(const Handle& other) : value(other.value) {}
};

void GFx_InteractiveObject_ctor(Base* base, void* a, void* b, void* c, Handle handle) throw();
void GFx_DisplayList_ctor(Member* member) throw();

// src: reasoned name
extern void* DAT_142ecaf30[];
extern void* DAT_142ecb310[];

// src: reasoned name
struct Base {
    void** vtable;
    char unknown008[0x10];
    void** vtable2;
    char unknown020[0x4a];
    uint16_t flags;
    char unknown06c[0xd8 - 0x6c];
    Base(void* a, void* b, void* c, Handle handle) { GFx_InteractiveObject_ctor(this, a, b, c, handle); }
};

// src: reasoned name
struct Head : Base {
    Head(void* a, void* b, void* c, const Handle& handle) : Base(a, b, c, handle)
    {
        vtable = DAT_142ecaf30;
        vtable2 = DAT_142ecb310;
    }
};

// src: reasoned name
struct Member {
    char unknown000[0x30];
    Member() { GFx_DisplayList_ctor(this); }
};

// src: reasoned name
struct Object : Head {
    Member member;
    void* unknown108;

    Object(void* a, void* b, void* c, const Handle& handle);
};

Object::Object(void* a, void* b, void* c, const Handle& handle)
    : Head(a, b, c, handle), unknown108(0)
{
    flags |= 0x200;
}
}   // namespace f4m_142208760

// @f4 0x142208830
// Scaleform::GFx::DisplayObjContainer::~DisplayObjContainer   gfx_displayobjcontainer.cpp:38
namespace f4m_142208840 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142ecaf30[];
extern uint8_t DAT_142ecb310[];
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void GFx_DisplayObjectBase_SetDirtyFlag(uint64_t);
extern void GFx_InteractiveObject_dtor(uint64_t);
extern void Scaleform_ArrayDataBase_dtor(uint64_t);
extern void GFx_DisplayList_Clear(uint64_t, uint64_t);

void GFx_DisplayObjContainer_dtor(uint64_t *argument1)
{
  int *value1;
  int64_t value2;
  uint64_t *value3;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142ecaf30);
  argument1[3] = reinterpret_cast<uint64_t>(DAT_142ecb310);
  if (argument1[0x21] != 0) {
    value1 = (int *)(argument1[0x21] + 0x18);
    *value1 = *value1 + -1;
    value2 = argument1[0x21];
    if (*(int *)(value2 + 0x18) == 0) {
      *(uint64_t *)(*(int64_t *)(value2 + 8) + 0x10) = *(uint64_t *)(value2 + 0x10);
      *(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8) = *(uint64_t *)(value2 + 8);
      value3 = (uint64_t *)argument1[0x21];
      if (value3 != (uint64_t *)0x0) {
        ((Callback2V)(*(uint64_t *)*value3))((uint64_t)(value3), (uint64_t)(1));
      }
    }
  }
  GFx_DisplayList_Clear((uint64_t)(argument1 + 0x1b), (uint64_t)(argument1));
  GFx_DisplayObjectBase_SetDirtyFlag((uint64_t)(argument1));
  value3 = (uint64_t *)argument1[0x1e];
  if (value3 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*value3));
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value3));
  }
  Scaleform_ArrayDataBase_dtor((uint64_t)(argument1 + 0x1b));
  GFx_InteractiveObject_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142208840

// @f4 0x142208bc0
// Scaleform::GFx::DisplayObjContainer::CalcDisplayListHitTestMaskArray   gfx_displayobjcontainer.cpp:295
namespace f4m_142208bd0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    void Reserve(void const* poldAddr, uint64_t newCapacity);
};

template <class T, int SID, class Policy>
class Array : public ArrayDataBase<T, AllocatorGH<T, SID>, Policy> {
public:
    T*       pData;
    uint64_t Size;
    uint64_t Capacity;
};

namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;
};

template <class T>
class Matrix2x4 {
public:
    void TransformByInverse(Point<T>* pout, Point<T> const& pt) const;

    float M[2][4];
};

}

namespace GFx {

class DisplayObjectBase;

struct DisplayListEntry {
    DisplayObjectBase* pObject;
    uint64_t           Unused08;
};

class DisplayObjectBase {
public:
    virtual void UnusedV00();
    virtual void UnusedV01();
    virtual Render::Matrix2x4<float>* GetMatrix();
    virtual void UnusedA03();
    virtual void UnusedA04();
    virtual void UnusedA05();
    virtual void UnusedA06();
    virtual void UnusedA07();
    virtual void UnusedA08();
    virtual void UnusedA09();
    virtual void UnusedA10();
    virtual void UnusedA11();
    virtual void UnusedA12();
    virtual void UnusedA13();
    virtual void UnusedA14();
    virtual void UnusedA15();
    virtual void UnusedA16();
    virtual void UnusedA17();
    virtual void UnusedA18();
    virtual void UnusedA19();
    virtual void UnusedA20();
    virtual void UnusedA21();
    virtual void UnusedA22();
    virtual void UnusedA23();
    virtual void UnusedA24();
    virtual void UnusedA25();
    virtual void UnusedA26();
    virtual void UnusedA27();
    virtual void UnusedA28();
    virtual void UnusedA29();
    virtual void UnusedA30();
    virtual void UnusedA31();
    virtual void UnusedA32();
    virtual void UnusedA33();
    virtual void UnusedA34();
    virtual void UnusedA35();
    virtual void UnusedA36();
    virtual void UnusedA37();
    virtual void UnusedA38();
    virtual void UnusedA39();
    virtual void UnusedA40();
    virtual void UnusedA41();
    virtual void UnusedA42();
    virtual void UnusedA43();
    virtual void UnusedA44();
    virtual void UnusedA45();
    virtual void UnusedA46();
    virtual void UnusedA47();
    virtual void UnusedA48();
    virtual void UnusedA49();
    virtual void UnusedA50();
    virtual void UnusedA51();
    virtual void UnusedA52();
    virtual void UnusedA53();
    virtual void UnusedA54();
    virtual void UnusedA55();
    virtual void UnusedA56();
    virtual void UnusedA57();
    virtual void UnusedA58();
    virtual void UnusedA59();
    virtual void UnusedA60();
    virtual void UnusedA61();
    virtual void UnusedA62();
    virtual unsigned char HitTest(Render::Point<float>* ppt, bool testShape);

    uint8_t  UnusedData08[0x24];
    int32_t  Depth;
    uint8_t  UnusedData30[0x38];
    uint16_t Mask;
};

class DisplayList {
public:
    DisplayListEntry* pEntry;
    uint64_t          Size;
    uint64_t          Capacity;
    uint8_t           Unused18[0x18];
};

class DisplayObjContainer {
public:
    // src: PC_PDB_2019 0x142208bd0
    void CalcDisplayListHitTestMaskArray(Array<unsigned char, 2, ArrayDefaultPolicy>* phitTest,
                                         Render::Point<float> const& pt, bool testShape) const;

    uint8_t     Unused00[0xd8];
    DisplayList mDisplayList;
    void*       pRootNode;
};

}
}

// src: PC_PDB_2019 0x142208bd0
void Scaleform::GFx::DisplayObjContainer::CalcDisplayListHitTestMaskArray(
        Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* phitTest,
        Scaleform::Render::Point<float> const& pt, bool testShape) const
{
    uint64_t n = mDisplayList.Size;
    uint64_t i = 0;

    if (!n)
        return;

    do
    {
        DisplayObjectBase* m = mDisplayList.pEntry[i].pObject;
        if (m->Mask > 0)
        {
            if (!phitTest->Size)
            {
                if (n > phitTest->Capacity)
                    phitTest->Reserve(phitTest, n + (n >> 2));
                uint64_t* psz = &phitTest->Size;
                *psz = n;
                memset(phitTest->pData, 1, *psz);
            }
            Render::Matrix2x4<float>  mtx;
            Render::Matrix2x4<float>* __restrict pmat = m->GetMatrix();
            mtx.M[0][0] = pmat->M[0][0];
            mtx.M[0][1] = pmat->M[0][1];
            mtx.M[0][2] = pmat->M[0][2];
            mtx.M[0][3] = pmat->M[0][3];
            mtx.M[1][0] = pmat->M[1][0];
            mtx.M[1][1] = pmat->M[1][1];
            mtx.M[1][2] = pmat->M[1][2];
            mtx.M[1][3] = pmat->M[1][3];

            Render::Point<float> ptLocal;
            mtx.TransformByInverse(&ptLocal, pt);

            unsigned char* phitData = phitTest->pData;
            unsigned char* pslot = phitData + i;
            *pslot = m->HitTest(&ptLocal, true);

            uint64_t j;
            for (j = i + 1; j < n; ++j)
            {
                DisplayObjectBase* p = mDisplayList.pEntry[j].pObject;
                if (p && p->Depth > (int)m->Mask)
                    break;
                phitTest->pData[j] = phitTest->pData[i];
            }
            i = j - 1;
        }
        ++i;
    } while (i < n);
}
}   // namespace f4m_142208bd0

// @f4 0x142208ff0
// Scaleform::GFx::DisplayObjContainer::FillTabableArray   gfx_displayobjcontainer.cpp:698
namespace f4m_142209000 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct InteractiveObject
{
    struct FillTabableParams
    {
        uint8_t unknown000[1];
    };

    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual InteractiveObject* unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0(FillTabableParams* params);
};

struct DisplayObjContainer
{
    uint32_t slots[1];
    uint8_t unknown004[0x69];
    uint8_t tabIndex;
};

}}

void GFx_DisplayObjContainer_FillTabableArray(Scaleform::GFx::DisplayObjContainer* object,
                   Scaleform::GFx::InteractiveObject::FillTabableParams* params)
{
    uint8_t count = object->tabIndex;
    if (count == 0)
        return;
    Scaleform::GFx::InteractiveObject* parent =
        ((Scaleform::GFx::InteractiveObject*)&object->slots[count])->unknown028();
    parent->unknown0b0(params);
}
}   // namespace f4m_142209000

// @f4 0x142209030
// Scaleform::GFx::DisplayObjContainer::FindRootNode   gfx_displayobjcontainer.cpp:99
namespace f4m_142209040 {
// src: PC_PDB_2019 0x142209040

namespace Scaleform {
namespace GFx {

class MovieDefRootNode;

class DisplayObject
{
public:
    unsigned char mObject[0x38];   // 0x00
    DisplayObject* pParent;        // 0x38
};

class InteractiveObject : public DisplayObject
{
public:
    unsigned char mInteractive[0x2a];   // 0x40
    unsigned short Flags;               // 0x6a
};

class DisplayList
{
public:
    unsigned char mList[0x30];
};

class DisplayObjContainer : public InteractiveObject
{
public:
    MovieDefRootNode* FindRootNode() const;

    unsigned char mContainer[0x68];   // 0x70
    DisplayList mDisplayList;         // 0xd8
    MovieDefRootNode* pRootNode;      // 0x108
};

MovieDefRootNode* DisplayObjContainer::FindRootNode() const
{
    const DisplayObjContainer* p = this;

    while (p)
    {
        bool bRoot = (p->Flags >> 9) & 1;
        const DisplayObjContainer* pRoot = bRoot ? p : 0;
        if (pRoot && pRoot->pRootNode)
            return pRoot->pRootNode;
        p = (const DisplayObjContainer*)p->pParent;
    }
    return 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142209040

// @f4 0x1422090a0
// Scaleform::GFx::DisplayObjContainer::GetCharacterAtDepth   gfx_displayobjcontainer.cpp:236
namespace f4m_1422090b0 {
extern uint64_t GFx_DisplayList_GetDisplayIndex(uint64_t);

uint64_t GFx_DisplayObjContainer_GetCharacterAtDepth(int64_t argument1)
{
  int64_t value1;

  value1 = GFx_DisplayList_GetDisplayIndex((uint64_t)((int64_t *)(argument1 + 0xd8)));
  if (value1 == -1) {
    return 0;
  }
  return *(uint64_t *)(*(int64_t *)(argument1 + 0xd8) + value1 * 0x10);
}
}   // namespace f4m_1422090b0

// @f4 0x1422090e0
// Scaleform::GFx::DisplayObjContainer::GetChildAt   gfx_displayobjcontainer.cpp:221
namespace f4m_1422090f0 {
struct Table_1422090f0
{
    uint8_t unk00[0xd8];
    void** items;      
    uint64_t count;    
};

void* GFx_DisplayObjContainer_GetChildAt(const Table_1422090f0* table, uint32_t index)
{
    uint64_t i = index;
    if (i >= table->count)
        return 0;
    return table->items[i * 2];
}
}   // namespace f4m_1422090f0

// @f4 0x142209cb0
// Scaleform::GFx::DisplayObjContainer::Has3D   gfx_displayobjcontainer.cpp:831
namespace f4m_142209cc0 {
namespace Scaleform { namespace GFx {

struct NodeData
{
    char pad[0xa];
    unsigned short Flags;       // 0x0a
    bool Is3D() const { return (Flags >> 9) & 1; }
};

struct NodeEntry
{
    char data[56];
};

struct NodePage
{
    char pad00[0x20];
    NodeData** pTable;          // 0x20
    char pad28[0x38 - 0x28];
    NodeEntry Entries[1];       // 0x38
};

class DisplayObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual bool Has3D();       // 0x70
};

struct DisplayEntry
{
    DisplayObject* pObject;
    void* pad;
};

class DisplayObjContainer : public DisplayObject
{
public:
    virtual bool Has3D();

    char pad[0x48 - 8];
    NodeEntry* pNode;           // 0x48
    char pad50[0xd8 - 0x50];
    DisplayEntry* pEntries;     // 0xd8
    unsigned __int64 Count;     // 0xe0
};

// src: PC_PDB_2019 0x142209cc0
bool DisplayObjContainer::Has3D()
{
    if (pNode)
    {
        NodePage* page = (NodePage*)((unsigned __int64)pNode & ~0xfffULL);
        unsigned index = (unsigned)(pNode - page->Entries);
        if (page->pTable[(unsigned __int64)index + 5]->Is3D())
            return true;
    }
    unsigned __int64 count = Count;
    for (unsigned __int64 i = 0; i < count; ++i)
    {
        DisplayObject* child = pEntries[i].pObject;
        if (child && child->Has3D())
            return true;
    }
    return false;
}

} }
}   // namespace f4m_142209cc0

// @f4 0x142209de0
// Scaleform::GFx::DisplayObjContainer::OnInsertionAsLevel   gfx_displayobjcontainer.cpp:117
namespace f4m_142209df0 {
namespace Scaleform { namespace GFx {

class MovieNode_142209df0 {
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
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual bool CheckFlag();                   // 0x2c0
};

struct MovieLink_142209df0 {
    char pad00[0x50];
    MovieNode_142209df0* pMovie;                // 0x50
};

struct MovieOwner_142209df0 {
    char pad00[0x10];
    MovieLink_142209df0* pLink;                 // 0x10
};

class InteractiveObject {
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
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual void Dummy88();
    virtual void Dummy89();
    virtual void Dummy90();
    virtual void Dummy91();
    virtual void Dummy92();
    virtual void Dummy93();
    virtual void Dummy94();
    virtual void Dummy95();
    virtual void Dummy96();
    virtual void Dummy97();
    virtual void Dummy98();
    virtual void Dummy99();
    virtual void Dummy100();
    virtual void Dummy101();
    virtual void Dummy102();
    virtual int GetPlayListMode(bool flag);     // 0x338
    void AddToOptimizedPlayList();

    char pad08[0x18];
    MovieOwner_142209df0* pOwner;               // 0x20
    char pad28[0xb8 - 0x28];
    uint32_t Flags;                             // 0xb8
    char padbc[2];
    uint16_t LastIndex;                         // 0xbe

    bool GetFlagA() const { return (Flags >> 21) & 1; }
    bool GetFlagB() const { return (Flags >> 22) & 1; }
};

namespace AS3 { void GFx_InteractiveObject_AddToPlayList(InteractiveObject* object); }

class DisplayObjContainer : public InteractiveObject {
public:
    virtual void OnInsertionAsLevel(int level);
};

// src: PC_PDB_2019 0x142209df0
void DisplayObjContainer::OnInsertionAsLevel(int level)
{
    if (level == 0)
    {
        Flags |= 0x180;
    }
    else if (level > 0)
    {
        MovieNode_142209df0* movie = pOwner->pLink->pMovie;
        if (movie)
        {
            if (movie->CheckFlag())
            {
                Flags |= 0x180;
            }
            else
            {
                Flags &= ~0x80;
                Flags |= 0x100;
            }
        }
    }
    AS3::GFx_InteractiveObject_AddToPlayList(this);
    int mode = GetPlayListMode((GetFlagA() && !GetFlagB()));
    switch (mode)
    {
    case -1:
        Flags |= 0x400000;
        break;
    case 1:
        AddToOptimizedPlayList();
        break;
    }
    LastIndex = 0xffff;
}

}}
}   // namespace f4m_142209df0

// @f4 0x14220a3c0
// Scaleform::GFx::DisplayObjContainer::PropagateKeyEvent   gfx_displayobjcontainer.cpp:278
namespace f4m_14220a3d0 {
struct CountedPtr_142207b40;

struct Object_14220a3d0;

void GFx_DisplayList_PropagateKeyEvent(void* self, void* arg1, void* arg2);
void Scaleform_RefCountNTSImpl_Release(CountedPtr_142207b40*);

struct Object_14220a3d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual bool unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300(void* arg1, void* arg2);

    long refCount;              
    char unk0C[0xCC];           
    char subD8[0x228];          
};

void GFx_DisplayObjContainer_PropagateKeyEvent(Object_14220a3d0* self, void* arg1, void* arg2)
{
    if (self)
        ++self->refCount;

    if (self->unk1d8())
    {
        GFx_DisplayList_PropagateKeyEvent(self->subD8, arg1, arg2);
        self->unk300(arg1, arg2);
    }

    Scaleform_RefCountNTSImpl_Release((CountedPtr_142207b40*)self);
}
}   // namespace f4m_14220a3d0

// @f4 0x14220a430
// Scaleform::GFx::DisplayObjContainer::PropagateMouseEvent   gfx_displayobjcontainer.cpp:255
namespace f4m_14220a440 {
struct EventData_14220a440
{
    int32_t type;              
    uint8_t unk04[0x0d];       
    int8_t value;              
};

struct SubStruct_14220a440
{
    uint8_t unk00[0x2220];     
    uint32_t count;            
};

struct SubHolder_14220a440
{
    uint8_t unk00[0x10];       
    SubStruct_14220a440* sub;  
};

struct Result_14220a440
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void process(EventData_14220a440* data);   
};

struct Handler_14220a440
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Result_14220a440* getResult();   
};

struct Object_14220a440
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual bool shouldProcess();   

    int32_t counter;                 
    uint8_t unk0c[0x14];             
    SubHolder_14220a440* subHolder;  
    uint8_t fill28[0x45];            
    uint8_t stateIndex;              
    uint8_t unk6e[0x6a];             
    uint8_t contextD8[1];            
};

void GFx_InteractiveObject_DoMouseDrag(Object_14220a440* object, int value, SubStruct_14220a440* sub);
void GFx_DisplayList_PropagateMouseEvent(uint8_t* context, EventData_14220a440* data);
void* Scaleform_RefCountNTSImpl_Release(Object_14220a440* object);

void* GFx_DisplayObjContainer_PropagateMouseEvent(Object_14220a440* object, EventData_14220a440* data)
{
    if (object)
        ++object->counter;

    if (data->type == 8)
    {
        SubStruct_14220a440* sub = object->subHolder->sub;
        if (sub->count > 0u)
            GFx_InteractiveObject_DoMouseDrag(object, static_cast<int>(data->value), sub);
    }

    if (object->shouldProcess())
    {
        GFx_DisplayList_PropagateMouseEvent(object->contextD8, data);

        uint8_t index = object->stateIndex;
        if (index)
        {
            uint32_t* slots = reinterpret_cast<uint32_t*>(object);
            Handler_14220a440* handler = reinterpret_cast<Handler_14220a440*>(slots + index);
            Result_14220a440* result = handler->getResult();
            result->process(data);
        }
    }

    return Scaleform_RefCountNTSImpl_Release(object);
}
}   // namespace f4m_14220a440

// @f4 0x14220a710
// Scaleform::GFx::DisplayObjContainer::ReplaceDisplayObject   gfx_displayobjcontainer.cpp:179
namespace f4m_14220a720 {
// src: PC_PDB_2019 0x14220a720
namespace Scaleform {
namespace GFx {

class CharPosInfo;
class DisplayObjectBase;
class DisplayObject;

struct ASStringNode
{
    char pad[0x20];
    unsigned int Size;
};

class ASString
{
public:
    ASStringNode* pNode;
    bool IsEmpty() const { return pNode->Size == 0; }
};

class ASMovieRootBase
{
public:
    struct VTable
    {
        void* slots[40];
        void (*Slot40)(ASMovieRootBase* self, DisplayObjectBase* ch); // +0x140
    };
    VTable* vtbl;
};

class DisplayObjectBase
{
public:
    void* vtbl;
    char pad08[0x18];
    ASMovieRootBase* pASRoot; // +0x20
    char pad28[0x42];
    volatile unsigned char FlagsLo; // +0x6a
    unsigned char FlagsHi;    // +0x6b

    bool IsDisplayObject() const { return (FlagsHi & 1) != 0; }
    bool IsFlag7() const { unsigned char f = FlagsLo >> 7; return f & 1; }
    DisplayObject* CharToDisplayObject_Unsafe() { return (DisplayObject*)this; }
    void SetDirtyFlag();
};

class DisplayObject : public DisplayObjectBase
{
public:
    void SetName(const ASString& name);
};

class DisplayList
{
public:
    void ReplaceDisplayObject(DisplayObjectBase* powner, const CharPosInfo& pos, DisplayObjectBase* ch);
};

class DisplayObjContainer : public DisplayObjectBase
{
public:
    char pad70[0x68];
    DisplayList mDisplayList; // +0xd8

    void ReplaceDisplayObject(const CharPosInfo& pos, DisplayObjectBase* ch, const ASString& name);
};

void DisplayObjContainer::ReplaceDisplayObject(const CharPosInfo& pos, DisplayObjectBase* ch, const ASString& name)
{
    if (!name.IsEmpty() && IsDisplayObject())
        ch->CharToDisplayObject_Unsafe()->SetName(name);
    mDisplayList.ReplaceDisplayObject(this, pos, ch);
    if (!name.IsEmpty() && ch->IsFlag7())
        pASRoot->vtbl->Slot40(pASRoot, ch);
    SetDirtyFlag();
}

}
}
}   // namespace f4m_14220a720

// @f4 0x14220aa90
// Scaleform::GFx::DisplayObjContainer::SetStateChangeFlags   gfx_displayobjcontainer.cpp:733
namespace f4m_14220aaa0 {
namespace Scaleform { namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void SetStateChangeFlags(unsigned char flags);   // 278
};
class DisplayList {
public:
    struct DisplayEntry {
        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
        DisplayObjectBase* pCharacter;
        uint64_t unk08;
    };
    unsigned long long GetCount() const { return Size; }
    DisplayObjectBase* GetDisplayObject(unsigned long long index) const { return Data[index].GetDisplayObject(); }
    DisplayEntry* Data;           // 00
    unsigned long long Size;      // 08
};
class InteractiveObject : public DisplayObjectBase {
public:
    virtual void SetStateChangeFlags(unsigned char flags) {
        Flags &= ~0xF0000u;
        Flags |= (flags & 0xFu) << 16;
    }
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint32_t Flags;   // b8
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
};
class DisplayObjContainer : public InteractiveObject {
public:
    virtual void SetStateChangeFlags(unsigned char flags);
    DisplayList mDisplayList;   // d8
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14220aaa0
void DisplayObjContainer::SetStateChangeFlags(unsigned char flags) {
    InteractiveObject::SetStateChangeFlags(flags);
    unsigned long long n = mDisplayList.GetCount();
    for (unsigned long long i = 0; i < n; ++i)
        mDisplayList.GetDisplayObject(i)->SetStateChangeFlags(flags);
}
}   // namespace f4m_14220aaa0

// @f4 0x14220ab10
// Scaleform::GFx::DisplayObjContainer::UpdateViewAndPerspective   gfx_displayobjcontainer.cpp:846
namespace f4m_14220ab20 {
void GFx_DisplayObjectBase_UpdateViewAndPerspective(void* self);

class Item_14220ab20
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
};

struct ItemArray_14220ab20
{
    uint8_t unk000[0xd8];
    Item_14220ab20** items;
    uint64_t count;
};

void GFx_DisplayObjContainer_UpdateViewAndPerspective(ItemArray_14220ab20* self)
{
    GFx_DisplayObjectBase_UpdateViewAndPerspective(self);

    uint64_t count = self->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            Item_14220ab20* item = *(Item_14220ab20**)((uint8_t*)self->items + offset);
            if (item != 0)
                item->unk60();
            offset += 0x10;
            --count;
        } while (count != 0);
    }
}
}   // namespace f4m_14220ab20

// @f4 0x142b1b0b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b1b0c0 {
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
}   // namespace f4m_142b1b0c0
