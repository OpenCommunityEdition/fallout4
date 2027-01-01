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
