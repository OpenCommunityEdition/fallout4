#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x1424177a0
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLDocument::MakeClassTraits   as3_obj_xml_xmldocument.cpp:108
namespace f4m_1424177b0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_xml_XMLDocumentCI;
extern const void* const DAT_142f19aa0[];
extern const void* const DAT_142f19a20[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_xml {
class XMLDocument
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLDocument(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f19aa0;
    }
    static Pickable<XMLDocument> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_xml {
class XMLDocument
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLDocument(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f19a20;
    }
};
}}

namespace Classes { namespace fl_xml {
class XMLDocument;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f19630 (TypeInfo "XMLDocument", package "flash.xml"; its factory slot is this function)
Pickable<ClassTraits::fl_xml::XMLDocument> ClassTraits::fl_xml::XMLDocument::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<XMLDocument> ctr(new (mh) XMLDocument(vm, AS3_fl_xml_XMLDocumentCI));
    Pickable<InstanceTraits::fl_xml::XMLDocument> itr(new (mh) InstanceTraits::fl_xml::XMLDocument(vm, AS3_fl_xml_XMLDocumentCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1424177b0

// @f4 0x142417880
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNodeType::MakeClassTraits   as3_obj_xml_xmlnodetype.cpp:64
namespace f4m_142417890 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_xml_XMLNodeTypeCI;
extern const void* const DAT_142f19b00[];
extern const void* const DAT_142f19b60[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_xml {
class XMLNodeType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNodeType(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f19b00;
    }
    static Pickable<XMLNodeType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_xml {
class XMLNodeType;
}}

namespace Classes { namespace fl_xml {
class XMLNodeType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t ELEMENT_NODE;
    uint32_t TEXT_NODE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNodeType(ClassTraits::fl_xml::XMLNodeType& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f19b60;
        ELEMENT_NODE = 1;
        TEXT_NODE = 3;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f191e0 (TypeInfo "XMLNodeType", package "flash.xml"; its factory slot is this function)
Pickable<ClassTraits::fl_xml::XMLNodeType> ClassTraits::fl_xml::XMLNodeType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<XMLNodeType> ctr(new (mh) XMLNodeType(vm, AS3_fl_xml_XMLNodeTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_xml::XMLNodeType> itr(static_cast<InstanceTraits::fl_xml::XMLNodeType*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_xml_XMLNodeTypeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_xml::XMLNodeType> cl(new (mh) Classes::fl_xml::XMLNodeType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142417890

// @f4 0x142417980
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNode::MakeClassTraits   as3_obj_xml_xmlnode.cpp:136
namespace f4m_142417990 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_xml_XMLNodeCI;
extern const void* const DAT_142f19920[];
extern const void* const DAT_142f198a0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_xml {
class XMLNode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNode(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f19920;
    }
    static Pickable<XMLNode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_xml {
class XMLNode
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNode(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f198a0;
    }
};
}}

namespace Classes { namespace fl_xml {
class XMLNode;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f19270 (TypeInfo "XMLNode", package "flash.xml"; its factory slot is this function)
Pickable<ClassTraits::fl_xml::XMLNode> ClassTraits::fl_xml::XMLNode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<XMLNode> ctr(new (mh) XMLNode(vm, AS3_fl_xml_XMLNodeCI));
    Pickable<InstanceTraits::fl_xml::XMLNode> itr(new (mh) InstanceTraits::fl_xml::XMLNode(vm, AS3_fl_xml_XMLNodeCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142417990

// @f4 0x142417a60
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument>   as3_value.h:712
namespace f4m_142417a70 {
void AS3_Value_Pick(void *);

void *AS3_Value_op_assign(void *object)
{
    AS3_Value_Pick(object);
    return object;
}
}   // namespace f4m_142417a70

// @f4 0x142417a80
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>   as3_value.h:712
namespace f4m_142417a90 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_2(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_142417a90

// @f4 0x142417aa0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument>   as3_value.h:675
namespace f4m_142417ab0 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142417ab0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_142417ab0 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_142417ab0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_142417ab0

// @f4 0x142417ab0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_xml::XMLNode>   as3_value.h:675
namespace f4m_142417ac0 {
// AS3_Value_Pick_3: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142417ac0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_142417ac0 a_pred);

void AS3_Value_Pick_3(void* a_first, void* a_last, Less_142417ac0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_142417ac0

// @f4 0x142417b00
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLDocument::XMLDocument   as3_obj_xml_xmldocument.cpp:101
namespace f4m_142417b10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19aa0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_xml_XMLDocument_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_xml_XMLDocument_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f19aa0;
    return this;
}
}   // namespace f4m_142417b10

// @f4 0x142417b30
// Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLDocument::XMLDocument   as3_obj_xml_xmldocument.cpp:79
namespace f4m_142417b40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19a20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_xml_XMLDocument_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_xml_XMLDocument_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f19a20;
    return this;
}
}   // namespace f4m_142417b40

// @f4 0x142417b60
// Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument::XMLDocument   as3_obj_xml_xmldocument.cpp:41
namespace f4m_142417b70 {
struct Object
{
	void** pVtable;
	char pad08[0x78];
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned char u90;
	char pad91[0x7];
	unsigned __int64 u98;
};
extern void* DAT_142f19980[];
void fl_xml_XMLNode_ctor(Object* apThis);

Object* fl_xml_XMLDocument_ctor_3(Object* apThis)
{
	fl_xml_XMLNode_ctor(apThis);
	apThis->pVtable = DAT_142f19980;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	return apThis;
}
}   // namespace f4m_142417b70

// @f4 0x142417ba0
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNode::XMLNode   as3_obj_xml_xmlnode.cpp:129
namespace f4m_142417bb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19920[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_xml_XMLNode_ctor_2();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_xml_XMLNode_ctor_2()
{
    fl_Object_ctor(this);
    vftable = DAT_142f19920;
    return this;
}
}   // namespace f4m_142417bb0

// @f4 0x142417bd0
// Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode::XMLNode   as3_obj_xml_xmlnode.cpp:107
namespace f4m_142417be0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f198a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_xml_XMLNode_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_xml_XMLNode_ctor_3()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f198a0;
    return this;
}
}   // namespace f4m_142417be0

// @f4 0x142417c00
// Scaleform::GFx::AS3::Instances::fl_xml::XMLNode::XMLNode   as3_obj_xml_xmlnode.cpp:45
namespace f4m_142417c10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20]; // +0x8
    Object2* m28; // +0x28
    uint8_t pad30[0x10]; // +0x30
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    int m60; // +0x60
    uint8_t pad64[0x4]; // +0x64
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x80]; // +0x0
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10]; // +0x0
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208]; // +0x0
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40]; // +0x0
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18]; // +0x0
    int m18; // +0x18
};

extern unsigned char DAT_142f19800[];
void fl_Object_ctor_3(Object*, void*, void*, void*);

void* fl_xml_XMLNode_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    fl_Object_ctor_3(apArg1, apArg2, apArg3, apArg4);
    apArg1->m0 = DAT_142f19800;
    (&apArg1->m40)[0] = 0;
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    Object5* nameStr = (Object5*)((uint8_t*)apArg1->m28->m80->m10->m208 + 0x40);
    apArg1->m58 = nameStr;
    ++((Object6*)nameStr)->m18;
    apArg1->m60 = 0;
    Object5* valueStr = (Object5*)((uint8_t*)apArg1->m28->m80->m10->m208 + 0x40);
    apArg1->m68 = valueStr;
    ++((Object6*)valueStr)->m18;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    return apArg1;
}
}   // namespace f4m_142417c10

// @f4 0x142417c80
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNodeType::XMLNodeType   as3_obj_xml_xmlnodetype.cpp:57
namespace f4m_142417c90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19b00[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_xml_XMLNodeType_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_xml_XMLNodeType_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f19b00;
    return this;
}
}   // namespace f4m_142417c90

// @f4 0x142417cb0
// Scaleform::GFx::AS3::Classes::fl_xml::XMLNodeType::XMLNodeType   as3_obj_xml_xmlnodetype.cpp:37
namespace f4m_142417cc0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
};
extern void* DAT_142f19b60[];
void AS3_Class_ctor(Object* apThis);

Object* fl_xml_XMLNodeType_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f19b60;
	apThis->u50 = 1;
	apThis->u54 = 3;
	return apThis;
}
}   // namespace f4m_142417cc0

// @f4 0x142417d10
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLDocument::~XMLDocument
namespace f4m_142417d20 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_xml_XMLDocument_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142417d20

// @f4 0x142417d80
// Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument::~XMLDocument
namespace f4m_142417d90 {
struct Counted_142417d90
{
    char pad00[0x20];
    uint32_t refs;              // 0x20
};

void AS3_RefCountBaseGC_ReleaseInternal(Counted_142417d90* object);

static inline void Release(uintptr_t* slot)
{
    uintptr_t value = *slot;
    if (value)
    {
        if (value & 1)
            *slot = value - 1;
        else
        {
            Counted_142417d90* object = (Counted_142417d90*)value;
            uint32_t count = object->refs;
            if (count & 0x3fffff)
            {
                object->refs = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }
}

class Owner_142417d90
{
public:
    void fl_xml_XMLDocument_dtor_2();
    void fl_xml_XMLNode_dtor();

    char pad00[0x80];
    uintptr_t c80;
    uintptr_t c88;
    char pad90[8];
    uintptr_t c98;
};

void Owner_142417d90::fl_xml_XMLDocument_dtor_2()
{
    Release(&c98);
    Release(&c88);
    Release(&c80);
    fl_xml_XMLNode_dtor();
}
}   // namespace f4m_142417d90

// @f4 0x142417e40
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNode::~XMLNode
namespace f4m_142417e50 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_xml_XMLNode_dtor_2(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142417e50

// @f4 0x142417eb0
// Scaleform::GFx::AS3::Instances::fl_xml::XMLNode::~XMLNode
namespace f4m_142417ec0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    unsigned RefCount;   // 20
private:
    void ReleaseInternal() const;
};

template <class T>
class SPtr {
public:
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
}}}

namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() {
        ASStringNode* pThisNode = pNode;
        if (--pThisNode->RefCount == 0)
            pThisNode->ReleaseNode();
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Object : public RefCountBaseGC<328> {
};
namespace Instances { namespace fl_xml {
// XMLNode as laid out after its base (the base destructor is AS3_Instance_dtor).
class XMLNode {
public:
    void fl_xml_XMLNode_dtor();   // XMLNode::~XMLNode
    void AS3_Instance_dtor();   // base class destructor
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    SPtr<Object> pFirstChild;      // 40
    SPtr<Object> pLastChild;       // 48
    SPtr<Object> pParent;          // 50
    ASString kLocalName;           // 58
    uint64_t unk60;
    ASString kNodeValue;           // 68
    SPtr<Object> pPrevSibling;     // 70
    SPtr<Object> pNextSibling;     // 78
};
}}
}
}}

// src: PC_PDB_2019 0x142417ec0 (XMLNode::~XMLNode: members in reverse order, then the base destructor)
void Scaleform::GFx::AS3::Instances::fl_xml::XMLNode::fl_xml_XMLNode_dtor() {
    pNextSibling.~SPtr();
    pPrevSibling.~SPtr();
    kNodeValue.~ASString();
    kLocalName.~ASString();
    pParent.~SPtr();
    pLastChild.~SPtr();
    pFirstChild.~SPtr();
    AS3_Instance_dtor();
}
}   // namespace f4m_142417ec0

// @f4 0x142417fd0
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNodeType::~XMLNodeType
namespace f4m_142417fe0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_xml_XMLNodeType_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_142417fe0

// @f4 0x142418040
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLDocument::`scalar deleting destructor'
namespace f4m_142418050 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_xml_XMLDocument_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142418050

// @f4 0x1424180b0
// Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLDocument::`scalar deleting destructor'
namespace f4m_1424180c0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1424180c0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1424180c0

// @f4 0x1424180f0
// Scaleform::GFx::AS3::Instances::fl_xml::XMLDocument::`scalar deleting destructor'
namespace f4m_142418100 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void fl_xml_XMLDocument_dtor_2(void* apThis);

void* fl_xml_XMLDocument_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_xml_XMLDocument_dtor_2(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142418100

// @f4 0x142418130
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNode::`scalar deleting destructor'
namespace f4m_142418140 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_xml_XMLNode_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142418140

// @f4 0x1424181a0
// Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode::`scalar deleting destructor'
namespace f4m_1424181b0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1424181b0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1424181b0

// @f4 0x1424181e0
// Scaleform::GFx::AS3::Instances::fl_xml::XMLNode::`scalar deleting destructor'
namespace f4m_1424181f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void fl_xml_XMLNode_dtor(void* apThis);

void* fl_xml_XMLNode_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_xml_XMLNode_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424181f0

// @f4 0x142418220
// Scaleform::GFx::AS3::ClassTraits::fl_xml::XMLNodeType::`scalar deleting destructor'
namespace f4m_142418230 {
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct CollectedObject {
    void AS3_RefCountBaseGC_ReleaseInternal();

    void Release()
    {
        if ((refCount & 0x3FFFFF) != 0) {
            --refCount;
            AS3_RefCountBaseGC_ReleaseInternal();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

// A counted reference to a collected object; bit 0 of the pointer marks a reference that does not count.
struct CollectedPointer {
    void Release()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }

    CollectedObject* object;
};

// The library's memory heap.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ScriptInstance {
    ~ScriptInstance()
    {
        reference.Release();
        AS3_Traits_dtor();
    }

    void AS3_Traits_dtor();
    ScriptInstance* fl_xml_XMLNodeType_scalar_deleting_destructor(uint32_t flags);

    uint64_t unk00;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    CollectedPointer reference;
};

// Destroys the instance (its reference at 0xC8, then the base class's teardown) and, when bit 0 of `flags` is set,
// returns its memory to the global heap; returns the instance's address.
ScriptInstance* ScriptInstance::fl_xml_XMLNodeType_scalar_deleting_destructor(uint32_t flags)
{
    this->~ScriptInstance();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_142418230

// @f4 0x142418290
// Scaleform::GFx::AS3::Classes::fl_xml::XMLNodeType::`scalar deleting destructor'
namespace f4m_1424182a0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_xml_XMLNodeType_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424182a0

// @f4 0x142418310
// Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLDocument::MakeInstance   as3_obj_xml_xmldocument.h:122
namespace f4m_142418320 {
struct MovieContext;

struct MovieObject
{
    const void* vtable;
};

struct MovieObjectState
{
    void* firstBinding;
    void* lastBinding;
    bool pendingUpdate;
    void* displayObject;
};

extern const void* DAT_142f19980[];
MovieObject* AS3_Traits_Alloc(MovieContext* context);
void fl_xml_XMLNode_ctor(MovieObject* object, MovieContext* context);

struct MovieObjectHandle
{
    MovieObject* object;

    explicit MovieObjectHandle(MovieObject* value) : object(value) {}
};

MovieObjectHandle fl_xml_XMLDocument_MakeInstance(MovieContext* context)
{
    MovieObject* object = AS3_Traits_Alloc(context);
    if (object)
    {
        fl_xml_XMLNode_ctor(object, context);
        MovieObjectHandle handle(object);
        object->vtable = DAT_142f19980;
        MovieObjectState& state = *reinterpret_cast<MovieObjectState*>(
            reinterpret_cast<unsigned char*>(object) + 0x80);
        state.firstBinding = 0;
        state.lastBinding = 0;
        state.pendingUpdate = false;
        state.displayObject = 0;
        return handle;
    }
    return MovieObjectHandle(object);
}
}   // namespace f4m_142418320

// @f4 0x1424183a0
// Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode::MakeInstance   as3_obj_xml_xmlnode.h:130
namespace f4m_1424183b0 {
void *AS3_Traits_Alloc(void *key);
void *fl_xml_XMLNode_ctor(void *parent, void *key);

void **fl_xml_XMLNode_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_xml_XMLNode_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1424183b0

// @f4 0x1424183f0
// Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLDocument::MakeObject   as3_obj_xml_xmldocument.cpp:86
namespace f4m_142418400 {
extern uint8_t DAT_142f19980;

void* AS3_Traits_Alloc(void* arg);
void* fl_xml_XMLNode_ctor(void*,void*);
void* AS3_Value_Pick(void* target, void* object);

void* fl_xml_XMLDocument_MakeObject(void* target, void* arg1, void* arg2)
{
    void* saved = arg1;
    void* object = AS3_Traits_Alloc(arg2);
    if (object)
    {
        fl_xml_XMLNode_ctor(object, arg2);
        *(void**)object = &DAT_142f19980;
        *(void**)((char*)object + 0x80) = 0;
        *(void**)((char*)object + 0x88) = 0;
        *(uint8_t*)((char*)object + 0x90) = 0;
        *(void**)((char*)object + 0x98) = 0;
    }
    else
    {
        object = 0;
    }
    return AS3_Value_Pick(saved, object);
}
}   // namespace f4m_142418400

// @f4 0x142418470
// Scaleform::GFx::AS3::InstanceTraits::fl_xml::XMLNode::MakeObject   as3_obj_xml_xmlnode.cpp:114
namespace f4m_142418480 {
void* AS3_Traits_Alloc(void* object);
void* fl_xml_XMLNode_ctor(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_xml_XMLNode_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_xml_XMLNode_ctor(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142418480
