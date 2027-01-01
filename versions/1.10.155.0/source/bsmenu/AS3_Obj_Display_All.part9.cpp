#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <algorithm>
#include <string.h>

// @f4 0x14222d760
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPathCommand::MakeClassTraits   as3_obj_display_graphicspathcommand.cpp:74
namespace f4m_14222d770 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_display_GraphicsPathCommandCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142edcf40[];
extern const void* const DAT_142edcfa0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class GraphicsPathCommand : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class GraphicsPathCommand : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    GraphicsPathCommand(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142edcf40;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class GraphicsPathCommandClass : public Class
{
public:
    __declspec(nothrow) explicit GraphicsPathCommandClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142edcfa0;
        f0 = 6;
        f1 = 3;
        f2 = 2;
        f3 = 1;
        f4 = 0;
        f5 = 5;
        f6 = 4;
    }

private:
    unsigned int f0;
    unsigned int f1;
    unsigned int f2;
    unsigned int f3;
    unsigned int f4;
    unsigned int f5;
    unsigned int f6;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14222d770
Pickable<Traits> GraphicsPathCommand::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(GraphicsPathCommand), 0)) GraphicsPathCommand(vm, AS3_fl_display_GraphicsPathCommandCI));
    InstanceTraits::fl_display::GraphicsPathCommand* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::GraphicsPathCommand), 0))
            InstanceTraits::fl_display::GraphicsPathCommand;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_display_GraphicsPathCommandCI) : instance);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(GraphicsPathCommandClass), 0)) GraphicsPathCommandClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14222d770

// @f4 0x14222dda0
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageDisplayState::MakeClassTraits   as3_obj_display_stagedisplaystate.cpp:66
namespace f4m_14222ddb0 {
struct MemoryHeap_14222ddb0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14222ddb0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14222ddb0 {
    uint8_t unk00[0x30];
    MemoryHeap_14222ddb0* heap;
};

struct ClassTraitsObj_14222ddb0 {
    void* vtbl;
};

struct InstanceTraitsObj_14222ddb0 {
    void* vtbl;
};

struct ClassObj_14222ddb0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_14222ddb0 {
    ClassTraitsObj_14222ddb0* pV;
    PickableClassTraits_14222ddb0(ClassTraitsObj_14222ddb0* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_display_StageDisplayStateCI;
extern uint8_t DAT_142edeea0;
extern uint8_t DAT_142edef00;
void fl_Object_ctor(ClassTraitsObj_14222ddb0* self, VM_14222ddb0& vm, const void* ci);
InstanceTraitsObj_14222ddb0* fl_Object_ctor_2(void* mem, VM_14222ddb0& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_14222ddb0* ct, InstanceTraitsObj_14222ddb0* it);
void AS3_Class_ctor(ClassObj_14222ddb0* self, ClassTraitsObj_14222ddb0& ct);
}

// src: PC_PDB_2019 0x14222ddb0
PickableClassTraits_14222ddb0 MakeClassTraits_14222ddb0(VM_14222ddb0& vm) {
    MemoryHeap_14222ddb0* heap = vm.heap;
    ClassTraitsObj_14222ddb0* ct = (ClassTraitsObj_14222ddb0*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_display_StageDisplayStateCI);
        ct->vtbl = &DAT_142edeea0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14222ddb0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14222ddb0* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_display_StageDisplayStateCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_14222ddb0* cls = (ClassObj_14222ddb0*)heap->Alloc(0x68, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142edef00;
        cls->s0 = "fullScreen";
        cls->s1 = "fullScreenInteractive";
        cls->s2 = "normal";
    }
    return result;
}
}   // namespace f4m_14222ddb0

// @f4 0x14222f360
// Scaleform::GFx::AS3::ClassTraits::fl_display::GraphicsPathWinding::MakeClassTraits   as3_obj_display_graphicspathwinding.cpp:64
namespace f4m_14222f370 {
// src: PC_PDB_2019 0x14222f370

class Traits;

class MemoryHeap {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void* Alloc(unsigned long long size, unsigned int alignment);
};

class VM {
public:
    char m_pad[0x30];
    MemoryHeap* MHeap;
};

class ClassObject {
public:
    void* m_vtable;
    char m_pad[0xc8];
};

class InstanceObject {
public:
    void* m_vtable;
    char m_pad[0xe8];
};

class ClassClass {
public:
    void* m_vtable;
    char m_pad[0x48];
    const char* m_name;
    const char* m_alternateName;
};

class Pickable {
public:
    Traits* pV;

    explicit Pickable(Traits* value) : pV(value) {}
    Pickable(Pickable const& other);
};

extern char AS3_fl_display_GraphicsPathWindingCI[];
extern char DAT_142edd070[];
extern char DAT_142edd0d0[];

extern void fl_Object_ctor(void* self, VM* vm, void* classInfo);
extern void* fl_Object_ctor_2(void* self, VM* vm, void* classInfo);
extern void ClassTraits_Traits_SetInstanceTraits(void* traits, void* instanceTraits);
extern void AS3_Class_ctor(void* self, void* traits);

Pickable fl_display_GraphicsPathWinding_MakeClassTraits(VM* vm) {
    MemoryHeap* heap = vm->MHeap;
    ClassObject* classObject = static_cast<ClassObject*>(heap->Alloc(sizeof(ClassObject), 0));
    if (classObject) {
        fl_Object_ctor(classObject, vm, AS3_fl_display_GraphicsPathWindingCI);
        classObject->m_vtable = DAT_142edd070;
    } else {
        classObject = 0;
    }
    Pickable result(reinterpret_cast<Traits*>(classObject));
    InstanceObject* instance = 0;
    InstanceObject* instanceAlloc = static_cast<InstanceObject*>(heap->Alloc(sizeof(InstanceObject), 0));
    if (instanceAlloc)
        instance = static_cast<InstanceObject*>(fl_Object_ctor_2(instanceAlloc, vm, AS3_fl_display_GraphicsPathWindingCI));
    ClassTraits_Traits_SetInstanceTraits(result.pV, instance);
    ClassClass* classClass = static_cast<ClassClass*>(heap->Alloc(sizeof(ClassClass), 0));
    if (classClass) {
        AS3_Class_ctor(classClass, result.pV);
        classClass->m_vtable = DAT_142edd0d0;
        classClass->m_name = "evenOdd";
        classClass->m_alternateName = "nonZero";
    }
    return result;
}
}   // namespace f4m_14222f370

// @f4 0x14222f8e0
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageQuality::MakeClassTraits   as3_obj_display_stagequality.cpp:68
namespace f4m_14222f8f0 {
struct MemoryHeap_14222f8f0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14222f8f0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14222f8f0 {
    uint8_t unk00[0x30];
    MemoryHeap_14222f8f0* heap;
};

struct ClassTraitsObj_14222f8f0 {
    void* vtbl;
};

struct InstanceTraitsObj_14222f8f0 {
    void* vtbl;
};

struct ClassObj_14222f8f0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits_14222f8f0 {
    ClassTraitsObj_14222f8f0* pV;
    PickableClassTraits_14222f8f0(ClassTraitsObj_14222f8f0* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_display_StageQualityCI;
extern uint8_t DAT_142edefe0;
extern uint8_t DAT_142edf040;
extern uint8_t DAT_142edf118;
void fl_Object_ctor(ClassTraitsObj_14222f8f0* self, VM_14222f8f0& vm, const void* ci);
InstanceTraitsObj_14222f8f0* fl_Object_ctor_2(void* mem, VM_14222f8f0& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_14222f8f0* ct, InstanceTraitsObj_14222f8f0* it);
void AS3_Class_ctor(ClassObj_14222f8f0* self, ClassTraitsObj_14222f8f0& ct);
}

// src: PC_PDB_2019 0x14222f8f0
PickableClassTraits_14222f8f0 MakeClassTraits_14222f8f0(VM_14222f8f0& vm) {
    MemoryHeap_14222f8f0* heap = vm.heap;
    ClassTraitsObj_14222f8f0* ct = (ClassTraitsObj_14222f8f0*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_display_StageQualityCI);
        ct->vtbl = &DAT_142edefe0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14222f8f0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14222f8f0* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_display_StageQualityCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_14222f8f0* cls = (ClassObj_14222f8f0*)heap->Alloc(0x70, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142edf040;
        cls->f0 = "best";
        cls->f1 = "high";
        cls->f2 = (const char*)&DAT_142edf118;
        cls->f3 = "medium";
    }
    return result;
}
}   // namespace f4m_14222f8f0

// @f4 0x14222fb10
// Scaleform::GFx::AS3::ClassTraits::fl_display::IBitmapDrawable::MakeClassTraits   as3_obj_display_ibitmapdrawable.cpp:44
namespace f4m_14222fb20 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14222fb20)

struct Heap_14222fb20 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14222fb20 {
    uint64_t f0[6];
    Heap_14222fb20* MHeap;
};

struct Traits_14222fb20 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14222fb20 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14222fb20 {
    uint8_t data[80];
};

struct Pickable_14222fb20 {
    Traits_14222fb20* p;
    Pickable_14222fb20(Traits_14222fb20* q) : p(q) {}
    Pickable_14222fb20(const Pickable_14222fb20& o) : p(o.p) {}
};

extern "C" void* AS3_fl_display_IBitmapDrawableCI;
extern "C" void* DAT_142edb900;
extern "C" void fl_Object_ctor(Traits_14222fb20* t, VM_14222fb20* vm, void* ci);
extern "C" InstTraits_14222fb20* InstanceTraits_Interface_ctor(InstTraits_14222fb20* t, VM_14222fb20* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14222fb20* t, InstTraits_14222fb20* it);
extern "C" void AS3_Class_ctor(Ctor_14222fb20* c, Traits_14222fb20* t);

Pickable_14222fb20 fl_display_IBitmapDrawable_MakeClassTraits(VM_14222fb20& vm) {
    Heap_14222fb20* heap = vm.MHeap;
    Traits_14222fb20* mem = static_cast<Traits_14222fb20*>(heap->Alloc(0xd0, 0));
    Pickable_14222fb20 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_display_IBitmapDrawableCI), mem->vftable = &DAT_142edb900, mem) : nullptr);
    InstTraits_14222fb20* mem2 = static_cast<InstTraits_14222fb20*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? InstanceTraits_Interface_ctor(mem2, &vm, &AS3_fl_display_IBitmapDrawableCI) : nullptr);
    Ctor_14222fb20* mem3 = static_cast<Ctor_14222fb20*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14222fb20

// @f4 0x142230910
// Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle::MakeClassTraits   as3_obj_display_capsstyle.cpp:66
namespace f4m_142230920 {
struct MemoryHeap_142230920 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142230920*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142230920 {
    uint8_t unk00[0x30];
    MemoryHeap_142230920* heap;
};

struct ClassTraitsObj_142230920 {
    void* vtbl;
};

struct InstanceTraitsObj_142230920 {
    void* vtbl;
};

struct ClassObj_142230920 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_142230920 {
    ClassTraitsObj_142230920* pV;
    PickableClassTraits_142230920(ClassTraitsObj_142230920* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_display_CapsStyleCI;
extern uint8_t DAT_142edbd30;
extern uint8_t DAT_142edbd90;
void fl_Object_ctor(ClassTraitsObj_142230920* self, VM_142230920& vm, const void* ci);
InstanceTraitsObj_142230920* fl_Object_ctor_2(void* mem, VM_142230920& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_142230920* ct, InstanceTraitsObj_142230920* it);
void AS3_Class_ctor(ClassObj_142230920* self, ClassTraitsObj_142230920& ct);
}

// src: PC_PDB_2019 0x142230920
PickableClassTraits_142230920 MakeClassTraits_142230920(VM_142230920& vm) {
    MemoryHeap_142230920* heap = vm.heap;
    ClassTraitsObj_142230920* ct = (ClassTraitsObj_142230920*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_display_CapsStyleCI);
        ct->vtbl = &DAT_142edbd30;
    } else {
        ct = 0;
    }
    PickableClassTraits_142230920 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142230920* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_display_CapsStyleCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_142230920* cls = (ClassObj_142230920*)heap->Alloc(0x68, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142edbd90;
        cls->s0 = "none";
        cls->s1 = "round";
        cls->s2 = "square";
    }
    return result;
}
}   // namespace f4m_142230920

// @f4 0x142231820
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageScaleMode::MakeClassTraits   as3_obj_display_stagescalemode.cpp:68
namespace f4m_142231830 {
struct MemoryHeap_142231830 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142231830*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142231830 {
    uint8_t unk00[0x30];
    MemoryHeap_142231830* heap;
};

struct ClassTraitsObj_142231830 {
    void* vtbl;
};

struct InstanceTraitsObj_142231830 {
    void* vtbl;
};

struct ClassObj_142231830 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits_142231830 {
    ClassTraitsObj_142231830* pV;
    PickableClassTraits_142231830(ClassTraitsObj_142231830* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_display_StageScaleModeCI;
extern uint8_t DAT_142edf130;
extern uint8_t DAT_142edf190;
void fl_Object_ctor(ClassTraitsObj_142231830* self, VM_142231830& vm, const void* ci);
InstanceTraitsObj_142231830* fl_Object_ctor_2(void* mem, VM_142231830& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_142231830* ct, InstanceTraitsObj_142231830* it);
void AS3_Class_ctor(ClassObj_142231830* self, ClassTraitsObj_142231830& ct);
}

// src: PC_PDB_2019 0x142231830
PickableClassTraits_142231830 MakeClassTraits_142231830(VM_142231830& vm) {
    MemoryHeap_142231830* heap = vm.heap;
    ClassTraitsObj_142231830* ct = (ClassTraitsObj_142231830*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_display_StageScaleModeCI);
        ct->vtbl = &DAT_142edf130;
    } else {
        ct = 0;
    }
    PickableClassTraits_142231830 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142231830* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_display_StageScaleModeCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_142231830* cls = (ClassObj_142231830*)heap->Alloc(0x70, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142edf190;
        cls->f0 = "exactFit";
        cls->f1 = "noBorder";
        cls->f2 = "noScale";
        cls->f3 = "showAll";
    }
    return result;
}
}   // namespace f4m_142231830

// @f4 0x142232ea0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GF   as3_marshalling.h:2636
namespace f4m_142232eb0 {
namespace Scaleform
{
	namespace GFx
	{
		class ASStringManager;

		// Shared, reference-counted string data.
		class ASStringNode
		{
		public:
			const char* pData;			// 00
			ASStringManager* pManager;	// 08
			ASStringNode* pNextAlloc;	// 10
			unsigned RefCount;			// 18
			unsigned HashFlags;			// 1C
			unsigned Size;				// 20

			// Scaleform::GFx::ASStringNode::ReleaseNode
			void GFx_ASStringNode_ReleaseNode() throw();

			void AddRef()
			{
				++RefCount;
			}

			void Release()
			{
				if (--RefCount == 0)
					GFx_ASStringNode_ReleaseNode();
			}
		};

		// Owner of all string nodes; holds the empty and null string nodes.
		class ASStringManager
		{
		public:
			char pad00[0x40];
			ASStringNode EmptyStringNode;	// 40
			ASStringNode NullStringNode;	// 68

			ASStringNode* GetEmptyStringNode()
			{
				return &EmptyStringNode;
			}

			ASStringNode* GetNullStringNode()
			{
				return &NullStringNode;
			}
		};

		class ASString
		{
		public:
			ASStringNode* pNode;

			explicit ASString(ASStringNode* node) : pNode(node)
			{
				pNode->AddRef();
			}

			ASString(const ASString& other) : pNode(other.pNode)
			{
				pNode->AddRef();
			}

			void Release()
			{
				pNode->Release();
			}

			ASStringManager* GetManager() const
			{
				return pNode->pManager;
			}

			void AssignNode(ASStringNode* node)
			{
				node->AddRef();
				pNode->Release();
				pNode = node;
			}
		};

		namespace AS3
		{
			struct ThunkInfo;

			namespace Instances
			{
				namespace fl_display
				{
					class DisplayObject;
					class __multiple_inheritance DisplayObjectContainer;
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr() : pObject(0)
				{
				}
			};

			// Holds the built-in strings of the VM.
			class StringManager
			{
			public:
				char pad000[0x208];
				ASStringManager* pStringManager;	// 208

				ASString CreateEmptyString()
				{
					return ASString(pStringManager->GetEmptyStringNode());
				}
			};

			// Result of a conversion.
			struct CheckResult
			{
				bool Result;
			};

			class Value
			{
			public:
				unsigned long Flags;	// 00
				void* Bonus;			// 08
				void* pObject;			// 10

				enum { kKindMask = 0x1f, kString = 10, kObject = 12, kLastObject = 15 };

				unsigned GetKind() const
				{
					return Flags & kKindMask;
				}

				bool IsNull() const
				{
					unsigned kind = GetKind();
					return (kind - kObject <= kLastObject - kObject || kind == kString) && pObject == 0;
				}

				void* GetObject() const
				{
					return pObject;
				}

				// Scaleform::GFx::AS3::Value::Convert2String
				CheckResult AS3_Value_Convert2String(ASString& result) const throw();
			};

			class VM
			{
			public:
				char pad000[0x10];
				StringManager& StringManagerRef;	// 10
				char pad018[0xa8 - 0x18];
				bool HandleException;				// A8

				StringManager& GetStringManager()
				{
					return StringManagerRef;
				}

				bool IsException() const
				{
					return HandleException;
				}
			};

			// Default argument values of a one-argument thunk.
			template <class A0>
			struct DefArgs1
			{
				ASString _0;

				DefArgs1(const ASString& a0) : _0(a0)
				{
				}
			};

			// Unboxed result and first argument of a thunk call.
			template <class R, class A0>
			class UnboxArgV1
			{
			public:
				VM& vm;
				Value& result;
				R r;
				ASString _0;

				UnboxArgV1(VM& v, Value& res, unsigned argc, const Value* argv, const DefArgs1<const ASString&>& da)
					: vm(v), result(res), _0(da._0)
				{
					if (argc > 0)
					{
						const Value& arg = argv[0];
						if (arg.IsNull())
							_0.AssignNode(_0.GetManager()->GetNullStringNode());
						else
							arg.AS3_Value_Convert2String(_0);
					}
				}

				// Destructor: releases the result and the argument.
				void AS3_UnboxArgV1_dtor() throw();
			};

			template <class T, int N, class R, class A0>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw();
			};
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// The DisplayObjectContainer method the thunk calls.
extern void (DisplayObjectContainer::*AS3_ThunkFunc1_Method_22)(SPtr<DisplayObject>& result, const ASString& name);

// src: PC_PDB_2019 0x142232eb0
// Calls DisplayObjectContainer method 11 (one string argument, returns a DisplayObject).
template <>
void ThunkFunc1<DisplayObjectContainer, 11, SPtr<DisplayObject>, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw()
{
	DisplayObjectContainer* real_obj = static_cast<DisplayObjectContainer*>(obj.GetObject());
	ASString empty(vm.GetStringManager().pStringManager->GetEmptyStringNode());
	DefArgs1<const ASString&> defaults(empty);
	empty.Release();
	UnboxArgV1<SPtr<DisplayObject>, const ASString&> args(vm, result, argc, argv, defaults);
	if (!vm.IsException())
		(real_obj->*AS3_ThunkFunc1_Method_22)(args.r, args._0);
	args.AS3_UnboxArgV1_dtor();
	defaults._0.Release();
}
}   // namespace f4m_142232eb0

// @f4 0x1422338c0
// Scaleform::GFx::AS3::ClassTraits::fl_display::SWFVersion::MakeClassTraits   as3_obj_display_swfversion.cpp:78
namespace f4m_1422338d0 {
struct MemoryHeap_1422338d0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1422338d0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_1422338d0 {
    uint8_t unk00[0x30];
    MemoryHeap_1422338d0* heap;
};

struct ClassTraitsObj_1422338d0 {
    void* vtbl;
};

struct InstanceTraitsObj_1422338d0 {
    void* vtbl;
};

struct ClassObj_1422338d0 {
    void* vtbl;
    uint8_t unk8[0x48];
    uint32_t f0;
    uint32_t f1;
    uint32_t f2;
    uint32_t f3;
    uint32_t f4;
    uint32_t f5;
    uint32_t f6;
    uint32_t f7;
    uint32_t f8;
};

struct PickableClassTraits_1422338d0 {
    ClassTraitsObj_1422338d0* pV;
    PickableClassTraits_1422338d0(ClassTraitsObj_1422338d0* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_display_SWFVersionCI;
extern uint8_t DAT_142edf260;
extern uint8_t DAT_142edf2c0;
void fl_Object_ctor(ClassTraitsObj_1422338d0* self, VM_1422338d0& vm, const void* ci);
InstanceTraitsObj_1422338d0* fl_Object_ctor_2(void* mem, VM_1422338d0& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_1422338d0* ct, InstanceTraitsObj_1422338d0* it);
void AS3_Class_ctor(ClassObj_1422338d0* self, ClassTraitsObj_1422338d0& ct);
}

// src: PC_PDB_2019 0x1422338d0
PickableClassTraits_1422338d0 MakeClassTraits_1422338d0(VM_1422338d0& vm) {
    MemoryHeap_1422338d0* heap = vm.heap;
    ClassTraitsObj_1422338d0* ct = (ClassTraitsObj_1422338d0*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_display_SWFVersionCI);
        ct->vtbl = &DAT_142edf260;
    } else {
        ct = 0;
    }
    PickableClassTraits_1422338d0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_1422338d0* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_display_SWFVersionCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_1422338d0* cls = (ClassObj_1422338d0*)heap->Alloc(0x78, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142edf2c0;
        cls->f0 = 1;
        cls->f1 = 2;
        cls->f2 = 3;
        cls->f3 = 4;
        cls->f4 = 5;
        cls->f5 = 6;
        cls->f6 = 7;
        cls->f7 = 8;
        cls->f8 = 9;
    }
    return result;
}
}   // namespace f4m_1422338d0

// @f4 0x142235160
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,16,Scaleform::GFx::AS3::Value const ,long,long>::Func   as3_marshalling.h:2653
namespace f4m_142235170 {
struct CheckResult_142235170 { bool ok; };
struct Value_142235170 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_142235170 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_142235170 { void* a; };
struct BaseB_142235170 { void* b; };
struct Obj_142235170 : BaseA_142235170, BaseB_142235170 {};

typedef void (Obj_142235170::*Method_142235170)(const Value_142235170&, int32_t, int32_t);
extern "C" Method_142235170 AS3_ThunkFunc2_Method_5;
extern "C" CheckResult_142235170* AS3_Value_Convert2Int32(const Value_142235170* self, CheckResult_142235170* outRet, int32_t* outVal);

struct CallState_142235170 {
    VM_142235170& vm;
    Value_142235170& result;
    int32_t a1;
    uint32_t pad14;
    int32_t a2;
    CallState_142235170(VM_142235170& v, Value_142235170& r) : vm(v), result(r), a1(0) {}
};

// Dispatches a 2-argument Scaleform AS3 method with a const Value result reference.
// src: PC_PDB_2019 0x142235170
void Func_142235170(
    const void* ti,
    VM_142235170& vm,
    const Value_142235170& selfVal,
    Value_142235170& result,
    uint32_t argc,
    const Value_142235170* argv)
{
    (void)ti;
    Obj_142235170* obj = reinterpret_cast<Obj_142235170*>(selfVal.val0);
    CallState_142235170 st(vm, result);
    if (argc > 0) {
        CheckResult_142235170 cr;
        AS3_Value_Convert2Int32(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult_142235170 cr;
            AS3_Value_Convert2Int32(&argv[1], &cr, &st.a2);
        }
        if (!vm.exception) {
            (obj->*AS3_ThunkFunc2_Method_5)(st.result, st.a1, st.a2);
        }
    }
}
}   // namespace f4m_142235170

// @f4 0x1422354d0
// Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::Graphics,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::I   as3_marshalling.h:2690
namespace f4m_1422354e0 {
extern void (*AS3_ThunkFunc4_Method)(void* self, void* result, void* bitmap, void* matrix, bool a, bool b);
extern int DAT_1465800a8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display { class Graphics; class BitmapData; }
namespace fl_geom { class Matrix; }
}

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    bool Convert2Boolean() const;
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

template <class A, class B> struct DefArgs2
{
    A _0;
    B _1;
};

template <class A, class B, class C> struct DefArgs3 : public DefArgs2<A, B>
{
    C _2;
};

template <class A, class B, class C, class D> struct DefArgs4 : public DefArgs3<A, B, C>
{
    D _3;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    VM* vm;
    Value* result;
    T1 a0;
    T2 a1;
    void* tail[2];
};

template <class Obj, int N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422354e0
template <>
void ThunkFunc4<Instances::fl_display::Graphics, 0, const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*, bool, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    DefArgs4<Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*, bool, bool> def_ags;
    def_ags._0 = 0;
    def_ags._1 = 0;
    const bool d2 = true;
    const bool d3 = false;
    def_ags._2 = d2;
    def_ags._3 = d3;
    UnboxArgV2<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*> args(vm, result, argc, argv, def_ags);
    bool a2 = d2;
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
    bool a3 = d3;
    if (!vm.HandleException && argc > 3)
        a3 = argv[3].Convert2Boolean();
    if (!vm.HandleException)
        AS3_ThunkFunc4_Method((char*)self + DAT_1465800a8, args.result, args.a0, args.a1, a2, a3);
}
}   // namespace f4m_1422354e0

// @f4 0x142235dc0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,1,Scaleform::GFx::AS3::Value const ,unsigned long,double>::Func   as3_marshalling.h:2653
namespace f4m_142235dd0 {
extern void (*AS3_ThunkFunc2_Method_6)(void* self, void* result, unsigned long a0, double a1);
extern int DAT_1465800b8;
extern double DAT_142c5ac18;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() throw() {}
    bool ok;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    CheckResult Convert2Number(double& v) const;
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    void* object2;
};

namespace Instances { namespace fl_display { class Graphics; } }

template <class Obj, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

}
}
}

using namespace Scaleform::GFx::AS3;

struct UnboxArgV2_142235dd0
{
    VM* vm;
    Value* result;
    unsigned long a0;
    double a1;
};

// src: PC_PDB_2019 0x142235dd0
template <>
void ThunkFunc2<Instances::fl_display::Graphics, 1, const Value, unsigned long, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    UnboxArgV2_142235dd0 a;
    a.vm = &vm;
    a.result = &result;
    a.a0 = 0;
    if (argc > 0)
        argv[0].Convert2UInt32(a.a0);
    a.a1 = DAT_142c5ac18;
    if (!vm.HandleException && argc > 1)
        argv[1].Convert2Number(a.a1);
    if (!vm.HandleException)
        AS3_ThunkFunc2_Method_6((char*)self + DAT_1465800b8, a.result, a.a0, a.a1);
}
}   // namespace f4m_142235dd0

// @f4 0x142235ee0
// Scaleform::GFx::AS3::ClassTraits::fl_display::ShaderData::MakeClassTraits   as3_obj_display_shaderdata.cpp:44
namespace f4m_142235ef0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x142235ef0)

struct Heap_142235ef0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_142235ef0 {
    uint64_t f0[6];
    Heap_142235ef0* MHeap;
};

struct Traits_142235ef0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_142235ef0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_142235ef0 {
    uint8_t data[80];
};

struct Pickable_142235ef0 {
    Traits_142235ef0* p;
    Pickable_142235ef0(Traits_142235ef0* q) : p(q) {}
    Pickable_142235ef0(const Pickable_142235ef0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_display_ShaderDataCI;
extern "C" void* DAT_142edf390;
extern "C" void fl_Object_ctor(Traits_142235ef0* t, VM_142235ef0* vm, void* ci);
extern "C" InstTraits_142235ef0* fl_Object_ctor_2(InstTraits_142235ef0* t, VM_142235ef0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_142235ef0* t, InstTraits_142235ef0* it);
extern "C" void AS3_Class_ctor(Ctor_142235ef0* c, Traits_142235ef0* t);

Pickable_142235ef0 fl_display_ShaderData_MakeClassTraits(VM_142235ef0& vm) {
    Heap_142235ef0* heap = vm.MHeap;
    Traits_142235ef0* mem = static_cast<Traits_142235ef0*>(heap->Alloc(0xd0, 0));
    Pickable_142235ef0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_display_ShaderDataCI), mem->vftable = &DAT_142edf390, mem) : nullptr);
    InstTraits_142235ef0* mem2 = static_cast<InstTraits_142235ef0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? fl_Object_ctor_2(mem2, &vm, &AS3_fl_display_ShaderDataCI) : nullptr);
    Ctor_142235ef0* mem3 = static_cast<Ctor_142235ef0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_142235ef0

// @f4 0x142236030
// Scaleform::GFx::AS3::ClassTraits::fl_display::BlendMode::MakeClassTraits   as3_obj_display_blendmode.cpp:122
namespace f4m_142236040 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_display_BlendModeCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142edb960[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class BlendMode : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class BlendMode : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    BlendMode(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142edb960;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_display
{
class BlendMode
{
    friend class ClassTraits::fl_display::BlendMode;

private:
    __declspec(nothrow) explicit BlendMode(ClassTraits::Traits& traits);

    char ClassState[0xc0];
};
}
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x142236040
Pickable<Traits> BlendMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(BlendMode), 0)) BlendMode(vm, AS3_fl_display_BlendModeCI));
    InstanceTraits::fl_display::BlendMode* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::BlendMode), 0)) InstanceTraits::fl_display::BlendMode;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_display_BlendModeCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_display::BlendMode), 0)) Classes::fl_display::BlendMode(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142236040

// @f4 0x142236c40
// Scaleform::GFx::AS3::ClassTraits::fl_display::InterpolationMethod::MakeClassTraits   as3_obj_display_interpolationmethod.cpp:64
namespace f4m_142236c50 {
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
extern const ClassInfo AS3_fl_display_InterpolationMethodCI;
extern const void* const DAT_142edd340[];
extern const void* const DAT_142edd3a0[];
extern const void* const DAT_142ebe630[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_display {
class InterpolationMethod
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InterpolationMethod(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142edd340;
    }
    static Pickable<InterpolationMethod> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_display {
class InterpolationMethod;
}}

namespace Classes { namespace fl_display {
class InterpolationMethod
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* LINEAR_RGB;
    const char* RGB;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InterpolationMethod(ClassTraits::fl_display::InterpolationMethod& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142edd3a0;
        LINEAR_RGB = "linearRGB";
        RGB = (const char*)DAT_142ebe630;
    }
};
}}

}}}

// src: PC_PDB_2019 0x142236c50
Pickable<ClassTraits::fl_display::InterpolationMethod> ClassTraits::fl_display::InterpolationMethod::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<InterpolationMethod> ctr(new (mh) InterpolationMethod(vm, AS3_fl_display_InterpolationMethodCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_display::InterpolationMethod> itr(static_cast<InstanceTraits::fl_display::InterpolationMethod*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_display_InterpolationMethodCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_display::InterpolationMethod> cl(new (mh) Classes::fl_display::InterpolationMethod(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142236c50

// @f4 0x1422370c0
// Scaleform::GFx::AS3::ClassTraits::fl_display::Shader::MakeClassTraits   as3_obj_display_shader.cpp:70
namespace f4m_1422370d0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422370d0)

struct Heap_1422370d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422370d0 {
    uint64_t f0[6];
    Heap_1422370d0* MHeap;
};

struct Traits_1422370d0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422370d0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422370d0 {
    uint8_t data[80];
};

struct Pickable_1422370d0 {
    Traits_1422370d0* p;
    Pickable_1422370d0(Traits_1422370d0* q) : p(q) {}
    Pickable_1422370d0(const Pickable_1422370d0& o) : p(o.p) {}
};

extern "C" void* AS3_fl_display_ShaderCI;
extern "C" void* DAT_142edf3f0;
extern "C" void fl_Object_ctor(Traits_1422370d0* t, VM_1422370d0* vm, void* ci);
extern "C" InstTraits_1422370d0* fl_Object_ctor_2(InstTraits_1422370d0* t, VM_1422370d0* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_1422370d0* t, InstTraits_1422370d0* it);
extern "C" void AS3_Class_ctor(Ctor_1422370d0* c, Traits_1422370d0* t);

Pickable_1422370d0 fl_display_Shader_MakeClassTraits(VM_1422370d0& vm) {
    Heap_1422370d0* heap = vm.MHeap;
    Traits_1422370d0* mem = static_cast<Traits_1422370d0*>(heap->Alloc(0xd0, 0));
    Pickable_1422370d0 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_display_ShaderCI), mem->vftable = &DAT_142edf3f0, mem) : nullptr);
    InstTraits_1422370d0* mem2 = static_cast<InstTraits_1422370d0*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? fl_Object_ctor_2(mem2, &vm, &AS3_fl_display_ShaderCI) : nullptr);
    Ctor_1422370d0* mem3 = static_cast<Ctor_1422370d0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422370d0

// @f4 0x142238b40
// Scaleform::GFx::AS3::ClassTraits::fl_display::JointStyle::MakeClassTraits   as3_obj_display_jointstyle.cpp:66
namespace f4m_142238b50 {
struct MemoryHeap_142238b50 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142238b50*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142238b50 {
    uint8_t unk00[0x30];
    MemoryHeap_142238b50* heap;
};

struct ClassTraitsObj_142238b50 {
    void* vtbl;
};

struct InstanceTraitsObj_142238b50 {
    void* vtbl;
};

struct ClassObj_142238b50 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_142238b50 {
    ClassTraitsObj_142238b50* pV;
    PickableClassTraits_142238b50(ClassTraitsObj_142238b50* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_display_JointStyleCI;
extern uint8_t DAT_142edd470;
extern uint8_t DAT_142edd4d0;
void fl_Object_ctor(ClassTraitsObj_142238b50* self, VM_142238b50& vm, const void* ci);
InstanceTraitsObj_142238b50* fl_Object_ctor_2(void* mem, VM_142238b50& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_142238b50* ct, InstanceTraitsObj_142238b50* it);
void AS3_Class_ctor(ClassObj_142238b50* self, ClassTraitsObj_142238b50& ct);
}

// src: PC_PDB_2019 0x142238b50
PickableClassTraits_142238b50 MakeClassTraits_142238b50(VM_142238b50& vm) {
    MemoryHeap_142238b50* heap = vm.heap;
    ClassTraitsObj_142238b50* ct = (ClassTraitsObj_142238b50*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_display_JointStyleCI);
        ct->vtbl = &DAT_142edd470;
    } else {
        ct = 0;
    }
    PickableClassTraits_142238b50 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142238b50* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_display_JointStyleCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_142238b50* cls = (ClassObj_142238b50*)heap->Alloc(0x68, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142edd4d0;
        cls->s0 = "bevel";
        cls->s1 = "miter";
        cls->s2 = "round";
    }
    return result;
}
}   // namespace f4m_142238b50

// @f4 0x142238e60
// Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,24,Scaleform::GFx::AS3::Value const ,long,unsigned long,unsigned long,unsigned long,bool>::Func   as3_marshalling.h:2710
namespace f4m_142238e70 {
struct CheckResult_142238e70 { bool result; };
struct Value_142238e70;
extern CheckResult_142238e70* AS3_Value_Convert2Int32(const Value_142238e70* val, CheckResult_142238e70* cr, int32_t& out);
extern CheckResult_142238e70* AS3_Value_Convert2UInt32(const Value_142238e70* val, CheckResult_142238e70* cr, uint32_t& out);
extern bool AS3_Value_Convert2Boolean(const Value_142238e70* val);

struct VU_142238e70 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    
};

struct Value_142238e70 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142238e70 value;

};

struct VM_142238e70 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_142238e70 { uint64_t a; };
struct BaseB_142238e70 { uint64_t b; };
struct Target_142238e70 : BaseA_142238e70, BaseB_142238e70 {};

typedef void (Target_142238e70::*MethodPtr_142238e70)(Value_142238e70&, int32_t, uint32_t, uint32_t, uint32_t, bool);
extern MethodPtr_142238e70 AS3_ThunkFunc5_Method_2;

struct UnboxBase_142238e70 {
    VM_142238e70* vm;
    Value_142238e70* result;

    __forceinline UnboxBase_142238e70(VM_142238e70& v, Value_142238e70& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1_142238e70 : UnboxBase_142238e70 {
    int32_t a1;

    __forceinline UnboxArgV1_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1)
        : UnboxBase_142238e70(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_142238e70 cr; AS3_Value_Convert2Int32(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_142238e70 : UnboxArgV1_142238e70 {
    uint32_t a2;

    __forceinline UnboxArgV2_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1, uint32_t d2)
        : UnboxArgV1_142238e70(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_142238e70 cr; AS3_Value_Convert2UInt32(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_142238e70 : UnboxArgV2_142238e70 {
    uint32_t a3;

    __forceinline UnboxArgV3_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1, uint32_t d2, uint32_t d3)
        : UnboxArgV2_142238e70(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            CheckResult_142238e70 cr; AS3_Value_Convert2UInt32(&argv[2], &cr, a3);
        }
    }
};
struct UnboxArgV4_142238e70 : UnboxArgV3_142238e70 {
    uint32_t a4;

    __forceinline UnboxArgV4_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1, uint32_t d2, uint32_t d3, uint32_t d4)
        : UnboxArgV3_142238e70(v, res, argc, argv, d1, d2, d3), a4(d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_142238e70 cr; AS3_Value_Convert2UInt32(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_142238e70 : UnboxArgV4_142238e70 {
    bool a5;

    __forceinline UnboxArgV5_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, bool d5)
        : UnboxArgV4_142238e70(v, res, argc, argv, d1, d2, d3, d4), a5(d5) {
        if (!v.handleException && argc > 4) {
            a5 = AS3_Value_Convert2Boolean(&argv[4]);
        }
    }
};

struct ThunkInfo_142238e70 {};

struct ThunkFunc5_142238e70 {
    static void Func(const ThunkInfo_142238e70& ti, VM_142238e70& vm, const Value_142238e70& _this, Value_142238e70& result, uint32_t argc, const Value_142238e70* argv);
};

// src: PC_PDB_2019 0x142238e70
void ThunkFunc5_142238e70::Func(const ThunkInfo_142238e70& ti, VM_142238e70& vm, const Value_142238e70& _this, Value_142238e70& result, uint32_t argc, const Value_142238e70* argv) {
    Target_142238e70* obj = (Target_142238e70*)_this.value.vptr.p1;
    UnboxArgV5_142238e70 args(vm, result, argc, argv, 0, 0u, 0xFFu, 7u, false);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc5_Method_2)(*args.result, args.a1, args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_142238e70

// @f4 0x14223a690
// Scaleform::GFx::AS3::ClassTraits::fl_display::LineScaleMode::MakeClassTraits   as3_obj_display_linescalemode.cpp:68
namespace f4m_14223a6a0 {
struct MemoryHeap_14223a6a0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14223a6a0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14223a6a0 {
    uint8_t unk00[0x30];
    MemoryHeap_14223a6a0* heap;
};

struct ClassTraitsObj_14223a6a0 {
    void* vtbl;
};

struct InstanceTraitsObj_14223a6a0 {
    void* vtbl;
};

struct ClassObj_14223a6a0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits_14223a6a0 {
    ClassTraitsObj_14223a6a0* pV;
    PickableClassTraits_14223a6a0(ClassTraitsObj_14223a6a0* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_display_LineScaleModeCI;
extern uint8_t DAT_142edd5a0;
extern uint8_t DAT_142edd600;
void fl_Object_ctor(ClassTraitsObj_14223a6a0* self, VM_14223a6a0& vm, const void* ci);
InstanceTraitsObj_14223a6a0* fl_Object_ctor_2(void* mem, VM_14223a6a0& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_14223a6a0* ct, InstanceTraitsObj_14223a6a0* it);
void AS3_Class_ctor(ClassObj_14223a6a0* self, ClassTraitsObj_14223a6a0& ct);
}

// src: PC_PDB_2019 0x14223a6a0
PickableClassTraits_14223a6a0 MakeClassTraits_14223a6a0(VM_14223a6a0& vm) {
    MemoryHeap_14223a6a0* heap = vm.heap;
    ClassTraitsObj_14223a6a0* ct = (ClassTraitsObj_14223a6a0*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_display_LineScaleModeCI);
        ct->vtbl = &DAT_142edd5a0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14223a6a0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14223a6a0* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_display_LineScaleModeCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_14223a6a0* cls = (ClassObj_14223a6a0*)heap->Alloc(0x70, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142edd600;
        cls->f0 = "horizontal";
        cls->f1 = "none";
        cls->f2 = "normal";
        cls->f3 = "vertical";
    }
    return result;
}
}   // namespace f4m_14223a6a0

// @f4 0x14223a7a0
// Scaleform::GFx::AS3::ClassTraits::fl_display::GradientType::MakeClassTraits   as3_obj_display_gradienttype.cpp:64
namespace f4m_14223a7b0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_display_GradientTypeCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142edcb30[];
extern const void* const DAT_142edcb90[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class GradientType : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class GradientType : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    GradientType(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142edcb30;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class GradientTypeClass : public Class
{
public:
    __declspec(nothrow) explicit GradientTypeClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142edcb90;
        linear = "linear";
        radial = "radial";
    }

private:
    const char* linear;
    const char* radial;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223a7b0
Pickable<Traits> GradientType::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(GradientType), 0)) GradientType(vm, AS3_fl_display_GradientTypeCI));
    InstanceTraits::fl_display::GradientType* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::GradientType), 0)) InstanceTraits::fl_display::GradientType;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_display_GradientTypeCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(GradientTypeClass), 0)) GradientTypeClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14223a7b0

// @f4 0x14223a8a0
// Scaleform::GFx::AS3::ClassTraits::fl_display::ActionScriptVersion::MakeClassTraits   as3_obj_display_actionscriptversion.cpp:64
namespace f4m_14223a8b0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_display_ActionScriptVersionCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142edafe0[];
extern const void* const DAT_142edb040[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class ActionScriptVersion : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class ActionScriptVersion : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ActionScriptVersion(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142edafe0;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class ActionScriptVersionClass : public Class
{
public:
    __declspec(nothrow) explicit ActionScriptVersionClass(ClassTraits::Traits& traits) : Class(traits)
    {
        major = 2;
        VirtualTable = DAT_142edb040;
        minor = 3;
    }

private:
    int major;
    int minor;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223a8b0
Pickable<Traits> ActionScriptVersion::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ActionScriptVersion), 0)) ActionScriptVersion(vm, AS3_fl_display_ActionScriptVersionCI));
    InstanceTraits::fl_display::ActionScriptVersion* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::ActionScriptVersion), 0)) InstanceTraits::fl_display::ActionScriptVersion;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_display_ActionScriptVersionCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ActionScriptVersionClass), 0)) ActionScriptVersionClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14223a8b0

// @f4 0x14223b380
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Loader,6,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14223b390 {
extern int DAT_146580358;
extern void (*AS3_ThunkFunc1_Method_42)(intptr_t base, void* arg, uint8_t flag);

uint8_t AS3_Value_Convert2Boolean(void* arg);

struct Context_14223b390 {
    uint8_t unk00[0xa8];
    uint8_t flag;                 
};

void AS3_ThunkFunc1_Func_32(void* unused, Context_14223b390* context, void* source, void* arg, uint32_t count, void* extra)
{
    void* base = *(void**)((char*)source + 0x10);
    uint8_t result = 1;

    if (count > 0)
        result = AS3_Value_Convert2Boolean(extra);

    if (context->flag == 0)
    {
        intptr_t offset = DAT_146580358;
        AS3_ThunkFunc1_Method_42(offset + (intptr_t)base, arg, result);
    }
}
}   // namespace f4m_14223b390

// @f4 0x14223b630
// Scaleform::GFx::AS3::ClassTraits::fl_display::IGraphicsPath::MakeClassTraits   as3_obj_display_igraphicspath.cpp:44
namespace f4m_14223b640 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14223b640)

struct Heap_14223b640 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14223b640 {
    uint64_t f0[6];
    Heap_14223b640* MHeap;
};

struct Traits_14223b640 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14223b640 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14223b640 {
    uint8_t data[80];
};

struct Pickable_14223b640 {
    Traits_14223b640* p;
    Pickable_14223b640(Traits_14223b640* q) : p(q) {}
    Pickable_14223b640(const Pickable_14223b640& o) : p(o.p) {}
};

extern "C" void* AS3_fl_display_IGraphicsPathCI;
extern "C" void* DAT_142edce80;
extern "C" void fl_Object_ctor(Traits_14223b640* t, VM_14223b640* vm, void* ci);
extern "C" InstTraits_14223b640* InstanceTraits_Interface_ctor(InstTraits_14223b640* t, VM_14223b640* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14223b640* t, InstTraits_14223b640* it);
extern "C" void AS3_Class_ctor(Ctor_14223b640* c, Traits_14223b640* t);

Pickable_14223b640 fl_display_IGraphicsPath_MakeClassTraits(VM_14223b640& vm) {
    Heap_14223b640* heap = vm.MHeap;
    Traits_14223b640* mem = static_cast<Traits_14223b640*>(heap->Alloc(0xd0, 0));
    Pickable_14223b640 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_display_IGraphicsPathCI), mem->vftable = &DAT_142edce80, mem) : nullptr);
    InstTraits_14223b640* mem2 = static_cast<InstTraits_14223b640*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? InstanceTraits_Interface_ctor(mem2, &vm, &AS3_fl_display_IGraphicsPathCI) : nullptr);
    Ctor_14223b640* mem3 = static_cast<Ctor_14223b640*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14223b640

// @f4 0x14223ba30
// Scaleform::GFx::AS3::ClassTraits::fl_display::StageAlign::MakeClassTraits   as3_obj_display_stagealign.cpp:76
namespace f4m_14223ba40 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo AS3_fl_display_StageAlignCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* fl_Object_ctor_2(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142eded60[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class StageAlign : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class StageAlign : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    StageAlign(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142eded60;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_display
{
class StageAlign
{
    friend class ClassTraits::fl_display::StageAlign;

private:
    __declspec(nothrow) explicit StageAlign(ClassTraits::Traits& traits);

    char ClassState[0x90];
};
}
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223ba40
Pickable<Traits> StageAlign::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(StageAlign), 0)) StageAlign(vm, AS3_fl_display_StageAlignCI));
    InstanceTraits::fl_display::StageAlign* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::StageAlign), 0)) InstanceTraits::fl_display::StageAlign;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? fl_Object_ctor_2(instance, vm, AS3_fl_display_StageAlignCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_display::StageAlign), 0)) Classes::fl_display::StageAlign(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14223ba40

// @f4 0x14223be80
// Scaleform::GFx::AS3::ClassTraits::fl_display::SpreadMethod::MakeClassTraits   as3_obj_display_spreadmethod.cpp:66
namespace f4m_14223be90 {
struct MemoryHeap_14223be90 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14223be90*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14223be90 {
    uint8_t unk00[0x30];
    MemoryHeap_14223be90* heap;
};

struct ClassTraitsObj_14223be90 {
    void* vtbl;
};

struct InstanceTraitsObj_14223be90 {
    void* vtbl;
};

struct ClassObj_14223be90 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_14223be90 {
    ClassTraitsObj_14223be90* pV;
    PickableClassTraits_14223be90(ClassTraitsObj_14223be90* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_display_SpreadMethodCI;
extern uint8_t DAT_142ede5b0;
extern uint8_t DAT_142ede610;
extern uint8_t DAT_142dd2024;
void fl_Object_ctor(ClassTraitsObj_14223be90* self, VM_14223be90& vm, const void* ci);
InstanceTraitsObj_14223be90* fl_Object_ctor_2(void* mem, VM_14223be90& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_14223be90* ct, InstanceTraitsObj_14223be90* it);
void AS3_Class_ctor(ClassObj_14223be90* self, ClassTraitsObj_14223be90& ct);
}

// src: PC_PDB_2019 0x14223be90
PickableClassTraits_14223be90 MakeClassTraits_14223be90(VM_14223be90& vm) {
    MemoryHeap_14223be90* heap = vm.heap;
    ClassTraitsObj_14223be90* ct = (ClassTraitsObj_14223be90*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_display_SpreadMethodCI);
        ct->vtbl = &DAT_142ede5b0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14223be90 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14223be90* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_display_SpreadMethodCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_14223be90* cls = (ClassObj_14223be90*)heap->Alloc(0x68, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142ede610;
        cls->s0 = (const char*)&DAT_142dd2024;
        cls->s1 = "reflect";
        cls->s2 = "repeat";
    }
    return result;
}
}   // namespace f4m_14223be90

// @f4 0x14223bf90
// Scaleform::GFx::AS3::ClassTraits::fl_display::PixelSnapping::MakeClassTraits   as3_obj_display_pixelsnapping.cpp:66
namespace f4m_14223bfa0 {
struct MemoryHeap_14223bfa0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14223bfa0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14223bfa0 {
    uint8_t unk00[0x30];
    MemoryHeap_14223bfa0* heap;
};

struct ClassTraitsObj_14223bfa0 {
    void* vtbl;
};

struct InstanceTraitsObj_14223bfa0 {
    void* vtbl;
};

struct ClassObj_14223bfa0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_14223bfa0 {
    ClassTraitsObj_14223bfa0* pV;
    PickableClassTraits_14223bfa0(ClassTraitsObj_14223bfa0* p) : pV(p) {}
};

extern "C" {
extern uint8_t AS3_fl_display_PixelSnappingCI;
extern uint8_t DAT_142ede0a0;
extern uint8_t DAT_142ede100;
void fl_Object_ctor(ClassTraitsObj_14223bfa0* self, VM_14223bfa0& vm, const void* ci);
InstanceTraitsObj_14223bfa0* fl_Object_ctor_2(void* mem, VM_14223bfa0& vm, const void* ci);
void ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj_14223bfa0* ct, InstanceTraitsObj_14223bfa0* it);
void AS3_Class_ctor(ClassObj_14223bfa0* self, ClassTraitsObj_14223bfa0& ct);
}

// src: PC_PDB_2019 0x14223bfa0
PickableClassTraits_14223bfa0 MakeClassTraits_14223bfa0(VM_14223bfa0& vm) {
    MemoryHeap_14223bfa0* heap = vm.heap;
    ClassTraitsObj_14223bfa0* ct = (ClassTraitsObj_14223bfa0*)heap->Alloc(0xd0, 0);
    if (ct) {
        fl_Object_ctor(ct, vm, &AS3_fl_display_PixelSnappingCI);
        ct->vtbl = &DAT_142ede0a0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14223bfa0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14223bfa0* it = 0;
    if (itMem) {
        it = fl_Object_ctor_2(itMem, vm, &AS3_fl_display_PixelSnappingCI);
    }
    ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj_14223bfa0* cls = (ClassObj_14223bfa0*)heap->Alloc(0x68, 0);
    if (cls) {
        AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &DAT_142ede100;
        cls->s0 = "always";
        cls->s1 = "auto";
        cls->s2 = "never";
    }
    return result;
}
}   // namespace f4m_14223bfa0

// @f4 0x14223c360
// Scaleform::GFx::AS3::ClassTraits::fl_display::IGraphicsData::MakeClassTraits   as3_obj_display_igraphicsdata.cpp:44
namespace f4m_14223c370 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14223c370)

struct Heap_14223c370 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14223c370 {
    uint64_t f0[6];
    Heap_14223c370* MHeap;
};

struct Traits_14223c370 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14223c370 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14223c370 {
    uint8_t data[80];
};

struct Pickable_14223c370 {
    Traits_14223c370* p;
    Pickable_14223c370(Traits_14223c370* q) : p(q) {}
    Pickable_14223c370(const Pickable_14223c370& o) : p(o.p) {}
};

extern "C" void* AS3_fl_display_IGraphicsDataCI;
extern "C" void* DAT_142edcee0;
extern "C" void fl_Object_ctor(Traits_14223c370* t, VM_14223c370* vm, void* ci);
extern "C" InstTraits_14223c370* InstanceTraits_Interface_ctor(InstTraits_14223c370* t, VM_14223c370* vm, void* ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(Traits_14223c370* t, InstTraits_14223c370* it);
extern "C" void AS3_Class_ctor(Ctor_14223c370* c, Traits_14223c370* t);

Pickable_14223c370 fl_display_IGraphicsData_MakeClassTraits(VM_14223c370& vm) {
    Heap_14223c370* heap = vm.MHeap;
    Traits_14223c370* mem = static_cast<Traits_14223c370*>(heap->Alloc(0xd0, 0));
    Pickable_14223c370 result(mem ? (fl_Object_ctor(mem, &vm, &AS3_fl_display_IGraphicsDataCI), mem->vftable = &DAT_142edcee0, mem) : nullptr);
    InstTraits_14223c370* mem2 = static_cast<InstTraits_14223c370*>(heap->Alloc(0xf0, 0));
    ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? InstanceTraits_Interface_ctor(mem2, &vm, &AS3_fl_display_IGraphicsDataCI) : nullptr);
    Ctor_14223c370* mem3 = static_cast<Ctor_14223c370*>(heap->Alloc(0x50, 0));
    if (mem3) {
        AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14223c370

// @f4 0x14223c580
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapDataChannel::MakeClassTraits   as3_obj_display_bitmapdatachannel.cpp:68
namespace f4m_14223c590 {
// src: PC_PDB_2019 0x14223c590
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapDataChannel::MakeClassTraits

// Memory allocator exposing its allocation routine in virtual slot 0x50.  src: reasoned name (vtable slot).
struct AllocatorVTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* (__fastcall* allocate)(void* self, uint32_t byteCount, uint32_t flags);
};

struct Allocator {
    AllocatorVTable* vtable;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Allocator* allocator;
};

struct Result {
    void* first;
};

extern "C" {
extern char AS3_fl_display_BitmapDataChannelCI[];
extern char DAT_142edbba0[];
extern char DAT_142edbc00[];
void fl_Object_ctor(void* object, Context* context, const void* tag);
void* fl_Object_ctor_2(void* object, Context* context, const void* tag);
void ClassTraits_Traits_SetInstanceTraits(void* first, void* second);
void AS3_Class_ctor(void* object, void* first);
}

Result* fl_display_BitmapDataChannel_MakeClassTraits(Result* result, Context* context)
{
    void* first;
    void* second = nullptr;
    Allocator* allocator = context->allocator;
    if (void* p = allocator->vtable->allocate(allocator, 0xd0, 0))
    {
        fl_Object_ctor(p, context, &AS3_fl_display_BitmapDataChannelCI);
        *(void**)p = &DAT_142edbba0;
        first = p;
    }
    else
    {
        first = nullptr;
    }

    AllocatorVTable* vtable = allocator->vtable;
    result->first = first;
    if (void* q = vtable->allocate(allocator, 0xf0, 0))
    {
        second = fl_Object_ctor_2(q, context, &AS3_fl_display_BitmapDataChannelCI);
    }
    else
    {
        second = nullptr;
    }
    ClassTraits_Traits_SetInstanceTraits(result->first, second);

    if (void* r = allocator->vtable->allocate(allocator, 0x60, 0))
    {
        AS3_Class_ctor(r, result->first);
        *(void**)r = &DAT_142edbc00;
        *(uint32_t*)((char*)r + 0x50) = 8;
        *(uint32_t*)((char*)r + 0x54) = 4;
        *(uint32_t*)((char*)r + 0x58) = 2;
        *(uint32_t*)((char*)r + 0x5c) = 1;
    }
    return result;
}
}   // namespace f4m_14223c590

// @f4 0x14223e5a0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,11,3,Scaleform::GFx::ASString const &>   as3_obj_display_bitmapdata.cpp:105
namespace f4m_14223e5b0 {
struct ResultHolder140000000_14223e5b0
{
    void* unk00;
};

struct SourceObject140000000_14223e5b0
{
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
    void* handler;
};

struct CreatedObject140000000_14223e5b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* GFx_ASStringManager_CreateConstStringNode(void* arg0, const char* name, uint32_t flags, uint32_t unk);

ResultHolder140000000_14223e5b0* AS3_Impl_GetMethodDefArg(ResultHolder140000000_14223e5b0* result, SourceObject140000000_14223e5b0* source)
{
    void* handler = source->handler;
    void* object = GFx_ASStringManager_CreateConstStringNode(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject140000000_14223e5b0*)object)->refCount;
    return result;
}
}   // namespace f4m_14223e5b0

// @f4 0x14223e690
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,15,2,bool>   as3_obj_display_bitmapdata.cpp:112
namespace f4m_1425ac930 {
// Always true (a trivial override).
bool AS3_Impl_GetMethodDefArg_2()
{
    return true;
}
}   // namespace f4m_1425ac930

// @f4 0x14223e9c0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,16,1,long>   as3_obj_display_displayobjectcontainer.cpp:44
namespace f4m_1425ac8c0 {
int AS3_Impl_GetMethodDefArg_10()
{
    return 237;
}
}   // namespace f4m_1425ac8c0

// @f4 0x14223eb80
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::Graphics,8,2,Scaleform::GFx::ASString const &>   as3_obj_display_graphics.cpp:59
namespace f4m_14223eb90 {
// addr: 0x14223eb90
// src: Fallout symbol name and disassembly

struct ASString_14223eb90
{
    void* value;
    ASString_14223eb90(void* p) : value(p) {}
    ASString_14223eb90(const ASString_14223eb90& o) : value(o.value) {}
};

struct StringManager_14223eb90
{
    uint8_t unk00[0x208];
    void* unk208;
};

extern "C" void* GFx_ASStringManager_CreateConstStringNode(void* a, const char* b, uint32_t c, void* d);

struct Holder_14223eb90
{
    static ASString_14223eb90 AS3_Impl_GetMethodDefArg_11(StringManager_14223eb90& mgr);
};

ASString_14223eb90 Holder_14223eb90::AS3_Impl_GetMethodDefArg_11(StringManager_14223eb90& mgr)
{
    void* m = mgr.unk208;
    ASString_14223eb90 s(GFx_ASStringManager_CreateConstStringNode(m, "evenOdd", 7, 0));
    ++(*(uint32_t*)((char*)s.value + 0x18));
    return s;
}
}   // namespace f4m_14223eb90

// @f4 0x14223f0c0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,13,1,Scaleform::GFx::AS3::Value const &>   as3_obj_display_movieclip.cpp:46
namespace f4m_14223f0d0 {
namespace Scaleform { namespace GFx { namespace AS3
{
    typedef uint32_t UInt32;

    class StringManager;

    namespace Instances { namespace fl_display
    {
        class MovieClip;
    } }

    class Value
    {
    public:
        enum KindType
        {
            kUndefined,
            kBoolean,
            kInt,
            kUInt,
            kNumber,
            kThunk,
            kVTableInd,
            kVTableIndClosure,
            kInstanceTraits,
            kClassTraits,
            kString
        };

        enum { kKindMask = 0x1F, kWeakRef = 9 };

        Value(const Value& other)
            : Flags(other.Flags)
            , Bonus(other.Bonus)
            , value(other.value)
        {
            if (other.IsRefCounted())
                other.AddRef();
        }

        static const Value& GetNull();

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kClassTraits; }
        bool IsWeakRef() const { return ((Flags >> kWeakRef) & 1) != 0; }

    private:
        void AddRef() const
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }

        void AddRefWeakRef() const;
        void AddRefInternal() const;

        struct ValueUnion
        {
            void* VS1;
            void* VS2;
        };

        UInt32     Flags;
        void*      Bonus;
        ValueUnion value;
    };

    namespace Impl
    {
        // src: PC_PDB_2019 0x14223f0d0
        template <typename T, int N, int M, typename R>
        Value GetMethodDefArg(StringManager&)
        {
            return Value::GetNull();
        }

        template Value GetMethodDefArg<Instances::fl_display::MovieClip, 13, 1, const Value&>(StringManager&);
    }
} } }
}   // namespace f4m_14223f0d0

// @f4 0x14223f180
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,14,1,Scaleform::GFx::AS3::Value const &>   as3_obj_display_movieclip.cpp:53
namespace f4m_14223f190 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f190
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_14223f190

// @f4 0x142244600
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Val   as3_marshalling.h:2342
namespace f4m_142244610 {
struct AS3Value_142244610;
struct ASStringNode_142244610;
struct ASString_142244610;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142244610* v);
void AS3_Value_ReleaseInternal(AS3Value_142244610* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142244610* outVal, const AS3Value_142244610* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_142244610* node);
struct CheckResult_142244610 { bool ok; };
CheckResult_142244610* AS3_Value_Convert2String(const AS3Value_142244610* self, CheckResult_142244610* out, ASString_142244610& res);
extern uint8_t AS3_fl_display_InteractiveObjectTI;
}

struct ASStringManager_142244610 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_142244610 {
    uint8_t unk00[0x08];
    ASStringManager_142244610* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_142244610 {
    ASStringNode_142244610* pNode;

    ASString_142244610(ASStringNode_142244610* n) : pNode(n) {}
    ASString_142244610(const ASString_142244610& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_142244610* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_142244610 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142244610() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_142244610();
};

AS3Value_142244610::~AS3Value_142244610() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_142244610 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_142244610 {
    void* d1;
    ASString_142244610 d2;
};

struct UnboxArgV2_142244610 {
    VM_142244610* vm;
    AS3Value_142244610* result;
    void* v1;
    ASString_142244610 v2;

    UnboxArgV2_142244610() : v2(static_cast<ASStringNode_142244610*>(0)) {}
};

// src: PC_PDB_2019 0x142244610
UnboxArgV2_142244610* AS3_UnboxArgV2_ctor_8(UnboxArgV2_142244610* self, VM_142244610& vm_, AS3Value_142244610& r_, uint32_t argc, const AS3Value_142244610* argv, const DefPair_142244610& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_142244610 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_display_InteractiveObjectTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_142244610* nn = reinterpret_cast<ASStringNode_142244610*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_142244610 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_142244610

// @f4 0x142246940
// Scaleform::GFx::AS3::ClassTraits::fl_display::AVM1Movie::AVM1Movie   as3_obj_display_avm1movie.cpp:76
namespace f4m_142246950 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb3f0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_AVM1Movie_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142edb3f0;
    apArg1->m78 = 0x15;
    return apArg1;
}
}   // namespace f4m_142246950

// @f4 0x142246970
// Scaleform::GFx::AS3::InstanceTraits::fl_display::AVM1Movie::AVM1Movie   as3_obj_display_avm1movie.cpp:53
namespace f4m_142246980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb370[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_AVM1Movie_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142edb370;
    apArg1->m78 = 0x15;
    return apArg1;
}
}   // namespace f4m_142246980

// @f4 0x142246a30
// Scaleform::GFx::AS3::ClassTraits::fl_display::Bitmap::Bitmap   as3_obj_display_bitmap.cpp:318
namespace f4m_142246a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb700[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_Bitmap_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142edb700;
    apArg1->m78 = 0x16;
    return apArg1;
}
}   // namespace f4m_142246a40

// @f4 0x142246a60
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Bitmap::Bitmap   as3_obj_display_bitmap.cpp:295
namespace f4m_142246a70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb680[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_Bitmap_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142edb680;
    apArg1->m78 = 0x16;
    return apArg1;
}
}   // namespace f4m_142246a70

// @f4 0x142246b20
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::BitmapData   as3_obj_display_bitmapdata.cpp:219
namespace f4m_142246b30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
};

extern unsigned char DAT_142edb450[];
void fl_Object_ctor_3(void*);

void* fl_display_BitmapData_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142edb450;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 1;
    apArg1->m64 = 0;
    return apArg1;
}
}   // namespace f4m_142246b30

// @f4 0x142246b90
// Scaleform::GFx::AS3::Classes::fl_display::BitmapDataChannel::BitmapDataChannel   as3_obj_display_bitmapdatachannel.cpp:39
namespace f4m_142246ba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
};

extern unsigned char DAT_142edbc00[];
void AS3_Class_ctor(void*);

void* fl_display_BitmapDataChannel_ctor_2(Object* apArg1)
{
    AS3_Class_ctor(apArg1);
    apArg1->m0 = DAT_142edbc00;
    apArg1->m50 = 8;
    apArg1->m54 = 4;
    apArg1->m58 = 2;
    apArg1->m5c = 1;
    return apArg1;
}
}   // namespace f4m_142246ba0

// @f4 0x142246c00
// Scaleform::GFx::AS3::Classes::fl_display::BlendMode::BlendMode   as3_obj_display_blendmode.cpp:49
namespace f4m_142246c10 {
extern uint8_t DAT_142c9f3ac[];
extern uint8_t DAT_142edb9c0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_BlendMode_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edb9c0);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142c9f3ac);
  argument1[0xb] = (uint64_t)"alpha";
  argument1[0xc] = (uint64_t)"darken";
  argument1[0xd] = (uint64_t)"difference";
  argument1[0xe] = (uint64_t)"erase";
  argument1[0xf] = (uint64_t)"hardlight";
  argument1[0x10] = (uint64_t)"invert";
  argument1[0x11] = (uint64_t)"layer";
  argument1[0x12] = (uint64_t)"lighten";
  argument1[0x13] = (uint64_t)"multiply";
  argument1[0x14] = (uint64_t)"normal";
  argument1[0x15] = (uint64_t)"overlay";
  argument1[0x16] = (uint64_t)"screen";
  argument1[0x17] = (uint64_t)"subtract";
  return argument1;
}
}   // namespace f4m_142246c10

// @f4 0x142246d10
// Scaleform::GFx::AS3::Classes::fl_display::CapsStyle::CapsStyle   as3_obj_display_capsstyle.cpp:38
namespace f4m_142246d20 {
extern uint8_t DAT_142c9c200[];
extern uint8_t DAT_142edbd90[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_CapsStyle_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edbd90);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142c9c200);
  argument1[0xb] = (uint64_t)"round";
  argument1[0xc] = (uint64_t)"square";
  return argument1;
}
}   // namespace f4m_142246d20

// @f4 0x142246e60
// Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObject::DisplayObject   as3_obj_display_displayobject.cpp:1412
namespace f4m_142246e70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb260[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_DisplayObject_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142edb260;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace f4m_142246e70

// @f4 0x142246e90
// Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject::DisplayObject   as3_obj_display_displayobject.cpp:1389
namespace f4m_142246ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb1e0[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_DisplayObject_ctor_3(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142edb1e0;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace f4m_142246ea0

// @f4 0x142246ec0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::DisplayObject   as3_obj_display_displayobject.cpp:184
namespace f4m_142246ed0 {
extern const void* DAT_142edb130[];
extern const void* DAT_142edc630[];

namespace Scaleform {

struct AllocInfo {
    unsigned int StatId;
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info = 0);
};

class RefCountImplCore {
public:
    volatile int RefCount;

    RefCountImplCore() {
        RefCount = 1;
    }

    virtual ~RefCountImplCore();
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}

    Ptr<T>& operator=(T* p) {
        if (pObject)
            pObject->Base.Release();
        pObject = p;
        return *this;
    }
};

namespace GFx {

class DisplayObject;

namespace AS3 {

template <int Stat>
struct PtrReleaseProxy {
    RefCountVImpl Base;
    void* Data;
    size_t Size;
    size_t Capacity;

    PtrReleaseProxy() : Base() {
        *reinterpret_cast<const void**>(&Base) = DAT_142edc630;
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    void* operator new(size_t sz, const void* thisPtr);
    void operator delete(void*, const void*) {}
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
};

namespace InstanceTraits {
class Traits;
}

namespace Instances {

namespace fl_events {
class EventDispatcher {
public:
    const void* pVtable;
    uint64_t f08[10];

protected:
    EventDispatcher(InstanceTraits::Traits& t);
};
}

namespace fl_display {

class LoaderInfo;

class DisplayObjectBase : public fl_events::EventDispatcher {
protected:
    DisplayObjectBase(InstanceTraits::Traits& t) : fl_events::EventDispatcher(t) {
        pVtable = DAT_142edb130;
    }
};

class DisplayObject : public DisplayObjectBase {
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;

protected:
    DisplayObject(InstanceTraits::Traits& t);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <int Stat>
inline void* Scaleform::GFx::AS3::PtrReleaseProxy<Stat>::operator new(size_t sz, const void* thisPtr) {
    Scaleform::AllocInfo info;
    info.StatId = Stat;
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, sz, &info);
}

// src: PC_PDB_2019 0x142246ed0
Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::DisplayObject(
    Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : DisplayObjectBase(t)
    , pLoaderInfo()
    , pDispObj()
    , pReleaseProxy()
{
    pReleaseProxy = new (this) PtrReleaseProxy<328>();
}
}   // namespace f4m_142246ed0

// @f4 0x142246f70
// Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObjectContainer::DisplayObjectContainer   as3_obj_display_displayobjectcontainer.cpp:603
namespace f4m_142246f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edbf90[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_DisplayObjectContainer_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142edbf90;
    apArg1->m78 = 0x18;
    return apArg1;
}
}   // namespace f4m_142246f80

// @f4 0x142246fa0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer::DisplayObjectContainer   as3_obj_display_displayobjectcontainer.cpp:580
namespace f4m_142246fb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edbf10[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_DisplayObjectContainer_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142edbf10;
    apArg1->m78 = 0x18;
    return apArg1;
}
}   // namespace f4m_142246fb0

// @f4 0x142247060
// Scaleform::GFx::AS3::Instances::fl_display::FrameLabel::FrameLabel   as3_obj_display_framelabel.cpp:44
namespace f4m_142247070 {
// src: PC_PDB_2019 0x142247070

namespace Scaleform { namespace GFx { namespace AS3 {

// The vtable the game's FrameLabel instances carry.
extern "C" const char DAT_142edc9b0[];

class Global;
class StringManager;

// A reference counted line of string data; ASString points at one.
class ASStringNode
{
public:
    void*    pVTable;    // 0x00
    void*    unk08;      // 0x08
    void*    unk10;      // 0x10
    unsigned RefCount;   // 0x18

    void AddRef() { ++RefCount; }
};

// The block the string manager keeps its shared strings in.
class StringStorage
{
public:
    char         unk00[0x40];   // 0x00
    ASStringNode EmptyNode;     // 0x40
};

// One counted pointer to string data.
class ASString
{
public:
    ASStringNode* pNode;        // 0x00

    ASString& operator=(ASStringNode* pnode)
    {
        pNode = pnode;
        pnode->AddRef();
        return *this;
    }
};

class StringManager
{
public:
    char              unk000[0x208];   // 0x000
    StringStorage*    pStorage;        // 0x208
};

class Global
{
public:
    void*          unk00;           // 0x00
    void*          unk08;           // 0x08
    StringManager* pStringManager;  // 0x10
};

// Common base of the instance-traits and class-traits objects.
class Traits
{
public:
    char     unk00[0x80];   // 0x00
    Global*  pGlobal;       // 0x80
};

namespace InstanceTraits
{
class Traits : public Scaleform::GFx::AS3::Traits
{
};
}

namespace Instances { namespace fl
{

// Base of every ActionScript instance: reference count, traits and the slots
// each generated class adds after it.
class Object
{
public:
    const void*                vfptr;     // 0x00
    void*                      unk08;     // 0x08
    void*                      unk10;     // 0x10
    void*                      unk18;     // 0x18
    unsigned                   RefCount;  // 0x20
    unsigned                   unk24;     // 0x24
    Scaleform::GFx::AS3::InstanceTraits::Traits* pTraits;   // 0x28
    void*                      unk30;     // 0x30
    void*                      unk38;     // 0x38

protected:
    Object(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}}

namespace Instances { namespace fl_display
{

class FrameLabel : public Scaleform::GFx::AS3::Instances::fl::Object
{
public:
    unsigned long  FrameNumber;   // 0x40
    ASString       FrameName;     // 0x48

protected:
    FrameLabel(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

FrameLabel::FrameLabel(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : Scaleform::GFx::AS3::Instances::fl::Object(t)
{
    FrameNumber = (unsigned long)-1;
    vfptr = DAT_142edc9b0;
    FrameName = &pTraits->pGlobal->pStringManager->pStorage->EmptyNode;
}

}}

} } }
}   // namespace f4m_142247070

// @f4 0x142247220
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::GraphicsPath   as3_obj_display_graphicspath.cpp:57
namespace f4m_142247230 {
extern "C" char DAT_142edd1a0;
extern "C" char DAT_142ebe638;

struct ResultObject_142247230 {
    uint8_t unk00[0x18];             
    uint32_t refCount;               
};

struct TypeC_142247230 {
    uint8_t unk00[0x208];            
    void* unk208;                    
};

struct TypeB_142247230 {
    uint8_t unk00[0x10];             
    TypeC_142247230* unk10;          
};

struct TypeA_142247230 {
    uint8_t unk00[0x80];             
    TypeB_142247230* unk80;          
};

struct Object_142247230 {
    const void* vtable;              
    uint8_t unk08[0x28 - 0x08];      
    TypeA_142247230* unk28;          
    uint8_t unk30[0x40 - 0x30];      
    void* unk40;                     
    void* unk48;                     
    ResultObject_142247230* result;  
};

extern "C" void fl_Object_ctor_3(void* object);
extern "C" ResultObject_142247230* GFx_ASStringManager_CreateStringNode(void* arg, const char* name);

Object_142247230* fl_display_GraphicsPath_ctor_3(Object_142247230* object)
{
    fl_Object_ctor_3(object);
    object->vtable = &DAT_142edd1a0;
    object->unk40 = 0;
    object->unk48 = 0;

    void* arg = object->unk28->unk80->unk10->unk208;
    ResultObject_142247230* result = GFx_ASStringManager_CreateStringNode(arg, &DAT_142ebe638);
    object->result = result;
    ++result->refCount;
    return object;
}
}   // namespace f4m_142247230

// @f4 0x142247400
// Scaleform::GFx::ImageResource::ImageResource   gfx_imageresource.h:91
namespace f4m_142247410 {
// src: PC_PDB_2019 0x142247410
// Scaleform::GFx::ImageResource::ImageResource(Render::ImageBase* pimage, Resource::ResourceUse use)
// (Scaleform/GFx/GFx_ImageResource.cpp): an image resource whose delegate image forwards to the wrapped image;
// an image source is kept as the source, a plain image as the image.

extern const void* const DAT_142eafc20[];   // Scaleform::GFx::Resource vtable
extern const void* const DAT_142eb02b0[];   // Scaleform::GFx::ImageResource vtable
extern const void* const DAT_142eb01e0[];   // Scaleform::GFx::ImageResource::ImageDelegate vtable

namespace Scaleform
{
    // src: Scaleform SDK (AtomicInt: a volatile value)
    template <class T>
    class AtomicInt
    {
    public:
        // Reads the previous value (kept for its volatile access), then stores the new one.
        void Store_Release(T val)
        {
            T old = Value;
            old = Value;
            Value = val;
        }

        volatile T Value;
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Stores the pointer, then reads it back.
        void Store_Release(T* val)
        {
            Value = val;
            T* check = Value;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

namespace Render
{
    // src: Scaleform SDK (Render::ImageBase)
    class ImageBase : public RefCountImplCore
    {
    public:
        enum ImageType
        {
            Type_Image = 0
        };

        virtual int GetFormat() const;
        virtual int GetFormatNoConv() const;
        virtual ImageType GetImageType() const;
    };

    class Texture;

    // src: Scaleform SDK (Render::Image, reduced)
    class Image : public ImageBase
    {
    public:
        Image() : pUpdateSync(0), pInverseMatrix(0), pMatrix(0) {}
        virtual ~Image();

        AtomicPtr<Texture> pTexture;   // 10
        void* pUpdateSync;          // 18
        void* pInverseMatrix;       // 20
        void* pMatrix;              // 28
    };

    class ImageSource;
}

namespace GFx
{
    // src: Scaleform SDK (ResourceKey)
    class ResourceKey
    {
    public:
        ResourceKey();

        void* pKeyInterface;   // 00
        void* hKeyData;        // 08
    };

    // src: Scaleform SDK (Resource: ref count and owning library)
    class Resource
    {
    public:
        enum ResourceUse
        {
            Use_None = 0,
            Use_Bitmap = 1
        };

        // The derived class passes its vtable: the base one is in place while the count is set.
        Resource(const void* const* pvtable)
        {
            vfptr = DAT_142eafc20;
            RefCount.Store_Release(1);
            pLib = 0;
            vfptr = pvtable;
        }

        const void* const* vfptr;   // 00
        AtomicInt<int> RefCount;    // 08
        void* pLib;                 // 10
    };

    // src: Scaleform SDK (ImageResource)
    class ImageResource : public Resource
    {
    public:
        // src: Scaleform SDK (ImageResource::ImageDelegate)
        class ImageDelegate : public Render::Image
        {
        public:
            ImageDelegate()
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142eb01e0;
            }
        };

        ImageResource(Render::ImageBase* pimage, ResourceUse use) throw();

        void SetImage(Render::Image* pimage);
        void SetImageSource(Render::ImageSource* pimage);

        Render::ImageBase* pImage;   // 18
        ImageDelegate Delegate;      // 20
        ResourceKey Key;             // 50
        ResourceUse UseType;         // 60
    };

    ImageResource::ImageResource(Render::ImageBase* pimage, ResourceUse use) throw()
        : Resource(DAT_142eb02b0), pImage(0), UseType(use)
    {
        if (pimage) {
            if (pimage->GetImageType() != Render::ImageBase::Type_Image)
                SetImageSource((Render::ImageSource*)pimage);
            else
                SetImage((Render::Image*)pimage);
        }
    }
}
}
}   // namespace f4m_142247410

// @f4 0x1422474e0
// Scaleform::GFx::AS3::ClassTraits::fl_display::InteractiveObject::InteractiveObject   as3_obj_display_interactiveobject.cpp:263
namespace f4m_1422474f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb890[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_InteractiveObject_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142edb890;
    apArg1->m78 = 0x12;
    return apArg1;
}
}   // namespace f4m_1422474f0

// @f4 0x142247510
// Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject::InteractiveObject   as3_obj_display_interactiveobject.cpp:240
namespace f4m_142247520 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb810[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_InteractiveObject_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142edb810;
    apArg1->m78 = 0x12;
    return apArg1;
}
}   // namespace f4m_142247520

// @f4 0x1422475a0
// Scaleform::GFx::AS3::Classes::fl_display::InterpolationMethod::InterpolationMethod   as3_obj_display_interpolationmethod.cpp:37
namespace f4m_1422475b0 {
extern uint8_t DAT_142ebe630[];
extern uint8_t DAT_142edd3a0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_InterpolationMethod_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edd3a0);
  argument1[10] = (uint64_t)"linearRGB";
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142ebe630);
  return argument1;
}
}   // namespace f4m_1422475b0

// @f4 0x142247610
// Scaleform::GFx::AS3::Classes::fl_display::JointStyle::JointStyle   as3_obj_display_jointstyle.cpp:38
namespace f4m_142247620 {
extern uint8_t DAT_142edd4d0[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_JointStyle_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edd4d0);
  argument1[10] = (uint64_t)"bevel";
  argument1[0xb] = (uint64_t)"miter";
  argument1[0xc] = (uint64_t)"round";
  return argument1;
}
}   // namespace f4m_142247620

// @f4 0x142247690
// Scaleform::GFx::AS3::Classes::fl_display::LineScaleMode::LineScaleMode   as3_obj_display_linescalemode.cpp:39
namespace f4m_1422476a0 {
extern uint8_t DAT_142c9c200[];
extern uint8_t DAT_142edd600[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_LineScaleMode_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edd600);
  argument1[10] = (uint64_t)"horizontal";
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142c9c200);
  argument1[0xc] = (uint64_t)"normal";
  argument1[0xd] = (uint64_t)"vertical";
  return argument1;
}
}   // namespace f4m_1422476a0

// @f4 0x1422476e0
// Scaleform::GFx::AS3::ClassTraits::fl_display::Loader::Loader   as3_obj_display_loader.cpp:401
namespace f4m_1422476f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edc120[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_Loader_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142edc120;
    apArg1->m78 = 0x1c;
    return apArg1;
}
}   // namespace f4m_1422476f0

// @f4 0x142247710
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Loader::Loader   as3_obj_display_loader.cpp:378
namespace f4m_142247720 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edc0a0[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_Loader_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142edc0a0;
    apArg1->m78 = 0x1c;
    return apArg1;
}
}   // namespace f4m_142247720

// @f4 0x142247770
// Scaleform::GFx::AS3::ClassTraits::fl_display::LoaderInfo::LoaderInfo   as3_obj_display_loaderinfo.cpp:553
namespace f4m_142247780 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc500[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_LoaderInfo_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142edc500;
    return apArg1;
}
}   // namespace f4m_142247780

// @f4 0x142247800
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::LoaderInfo   as3_obj_display_loaderinfo.cpp:99
namespace f4m_142247810 {
extern const char DAT_142edc3e0;

void fl_events_EventDispatcher_ctor_3();

void* AS3_VM_GetFrameAppDomain(void* arg);

struct Object_142247810
{
    const char* vtable;                 
    char unk08[0x20];                   
    void* unk28;                        
    char unk30[0x28];                   
    void* unk58;                        
    void* unk60;                        
    void* unk68;                        
    void* unk70;                        
};

struct Nested_142247810
{
    char unk00[0x20];                   
    uint32_t flags;                     
};

Object_142247810* fl_display_LoaderInfo_ctor_4(Object_142247810* self)
{
    fl_events_EventDispatcher_ctor_3();

    self->vtable = &DAT_142edc3e0;
    self->unk58 = 0;
    self->unk60 = 0;
    self->unk68 = 0;

    void* ptr = *(void**)((char*)self->unk28 + 0x80);
    Nested_142247810* nested = (Nested_142247810*)AS3_VM_GetFrameAppDomain(ptr);
    self->unk70 = nested;

    if (nested != 0) {
        uint32_t flags = nested->flags;
        ++flags;
        flags &= 0x8fbfffff;
        nested->flags = flags;
    }

    return self;
}
}   // namespace f4m_142247810

// @f4 0x142247860
// Scaleform::GFx::AS3::ClassTraits::fl_display::MorphShape::MorphShape   as3_obj_display_morphshape.cpp:76
namespace f4m_142247870 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddb60[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_MorphShape_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142eddb60;
    apArg1->m78 = 0x14;
    return apArg1;
}
}   // namespace f4m_142247870

// @f4 0x142247890
// Scaleform::GFx::AS3::InstanceTraits::fl_display::MorphShape::MorphShape   as3_obj_display_morphshape.cpp:53
namespace f4m_1422478a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddae0[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_MorphShape_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142eddae0;
    apArg1->m78 = 0x14;
    return apArg1;
}
}   // namespace f4m_1422478a0

// @f4 0x1422478c0
// Scaleform::GFx::AS3::Instances::fl_display::MorphShape::MorphShape   as3_obj_display_morphshape.cpp:37
namespace f4m_1422478d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edda30[];
void fl_display_DisplayObject_ctor(void*);

void* fl_display_MorphShape_ctor_3(Object* apArg1)
{
    fl_display_DisplayObject_ctor(apArg1);
    apArg1->m0 = DAT_142edda30;
    return apArg1;
}
}   // namespace f4m_1422478d0

// @f4 0x1422478f0
// Scaleform::GFx::AS3::ClassTraits::fl_display::MovieClip::MovieClip   as3_obj_display_movieclip.cpp:1017
namespace f4m_142247900 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddea0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_MovieClip_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142eddea0;
    apArg1->m78 = 0x1a;
    return apArg1;
}
}   // namespace f4m_142247900

// @f4 0x142247920
// Scaleform::GFx::AS3::InstanceTraits::fl_display::MovieClip::MovieClip   as3_obj_display_movieclip.cpp:994
namespace f4m_142247930 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edde20[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_MovieClip_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142edde20;
    apArg1->m78 = 0x1a;
    return apArg1;
}
}   // namespace f4m_142247930

// @f4 0x142247950
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::MovieClip   as3_obj_display_movieclip.cpp:111
namespace f4m_142247960 {
struct Object;

struct Object
{
    void* m0; // +0x0
    bool pad8[0x68];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    int m88; // +0x88
};

extern unsigned char DAT_142eddd60[];
void fl_display_DisplayObject_ctor(void*);

void* fl_display_MovieClip_ctor_3(Object* apArg1)
{
    fl_display_DisplayObject_ctor(apArg1);
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    (&apArg1->m0)[0] = DAT_142eddd60;
    (&apArg1->m80)[0] = 0;
    (&apArg1->m88)[0] = 0;
    return apArg1;
}
}   // namespace f4m_142247960

// @f4 0x1422479c0
// Scaleform::GFx::AS3::Classes::fl_display::PixelSnapping::PixelSnapping   as3_obj_display_pixelsnapping.cpp:38
namespace f4m_1422479d0 {
extern uint8_t DAT_142ca0dd4[];
extern uint8_t DAT_142edb8f8[];
extern uint8_t DAT_142ede100[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_PixelSnapping_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ede100);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142edb8f8);
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142ca0dd4);
  argument1[0xc] = (uint64_t)"never";
  return argument1;
}
}   // namespace f4m_1422479d0

// @f4 0x142247b60
// Scaleform::GFx::AS3::ClassTraits::fl_display::ShaderData::ShaderData   as3_obj_display_shaderdata.cpp:37
namespace f4m_142247b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edf390[];
void fl_Object_ctor(void*);

void* fl_display_ShaderData_ctor(Object* apArg1)
{
    fl_Object_ctor(apArg1);
    apArg1->m0 = DAT_142edf390;
    return apArg1;
}
}   // namespace f4m_142247b70

// @f4 0x142247b90
// Scaleform::GFx::AS3::ClassTraits::fl_display::Shape::Shape   as3_obj_display_shape.cpp:154
namespace f4m_142247ba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ede320[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_Shape_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ede320;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace f4m_142247ba0

// @f4 0x142247bc0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Shape::Shape   as3_obj_display_shape.cpp:132
namespace f4m_142247bd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ede2a0[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_Shape_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ede2a0;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace f4m_142247bd0

// @f4 0x142247c20
// Scaleform::GFx::AS3::ClassTraits::fl_display::SimpleButton::SimpleButton   as3_obj_display_simplebutton.cpp:397
namespace f4m_142247c30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ede4b0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_SimpleButton_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142ede4b0;
    apArg1->m78 = 0x17;
    return apArg1;
}
}   // namespace f4m_142247c30

// @f4 0x142247c50
// Scaleform::GFx::AS3::InstanceTraits::fl_display::SimpleButton::SimpleButton   as3_obj_display_simplebutton.cpp:374
namespace f4m_142247c60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ede430[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_SimpleButton_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142ede430;
    apArg1->m78 = 0x17;
    return apArg1;
}
}   // namespace f4m_142247c60

// @f4 0x142247cf0
// Scaleform::GFx::AS3::Classes::fl_display::SpreadMethod::SpreadMethod   as3_obj_display_spreadmethod.cpp:38
namespace f4m_142247d00 {
extern uint8_t DAT_142dd2024[];
extern uint8_t DAT_142ede610[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_SpreadMethod_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ede610);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142dd2024);
  argument1[0xb] = (uint64_t)"reflect";
  argument1[0xc] = (uint64_t)"repeat";
  return argument1;
}
}   // namespace f4m_142247d00

// @f4 0x142247d40
// Scaleform::GFx::AS3::ClassTraits::fl_display::Sprite::Sprite   as3_obj_display_sprite.cpp:496
namespace f4m_142247d50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddd00[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_Sprite_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142eddd00;
    apArg1->m78 = 0x19;
    return apArg1;
}
}   // namespace f4m_142247d50

// @f4 0x142247d70
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite::Sprite   as3_obj_display_sprite.cpp:473
namespace f4m_142247d80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddc80[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_Sprite_ctor_2(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142eddc80;
    apArg1->m78 = 0x19;
    return apArg1;
}
}   // namespace f4m_142247d80

// @f4 0x142247dd0
// Scaleform::GFx::AS3::ClassTraits::fl_display::Stage::Stage   as3_obj_display_stage.cpp:847
namespace f4m_142247de0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edc2b0[];
void fl_events_EventDispatcher_ctor(void*);

void* fl_display_Stage_ctor(Object* apArg1)
{
    fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = DAT_142edc2b0;
    apArg1->m78 = 0x1b;
    return apArg1;
}
}   // namespace f4m_142247de0

// @f4 0x142247e30
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Stage::Stage   as3_obj_display_stage.cpp:787
namespace f4m_142247e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edc230[];
void fl_events_EventDispatcher_ctor_2(void*);

void* fl_display_Stage_ctor_3(Object* apArg1)
{
    fl_events_EventDispatcher_ctor_2(apArg1);
    apArg1->m0 = DAT_142edc230;
    apArg1->m78 = 0x1b;
    return apArg1;
}
}   // namespace f4m_142247e40

// @f4 0x142247f70
// Scaleform::GFx::AS3::Classes::fl_display::StageDisplayState::StageDisplayState   as3_obj_display_stagedisplaystate.cpp:38
namespace f4m_142247f80 {
extern uint8_t DAT_142edef00[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_StageDisplayState_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edef00);
  argument1[10] = (uint64_t)"fullScreen";
  argument1[0xb] = (uint64_t)"fullScreenInteractive";
  argument1[0xc] = (uint64_t)"normal";
  return argument1;
}
}   // namespace f4m_142247f80

// @f4 0x142247ff0
// Scaleform::GFx::AS3::Classes::fl_display::StageQuality::StageQuality   as3_obj_display_stagequality.cpp:39
namespace f4m_142248000 {
extern uint8_t DAT_142edf040[];
extern uint8_t DAT_142edf108[];
extern uint8_t DAT_142edf110[];
extern uint8_t DAT_142edf118[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_StageQuality_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edf040);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142edf108);
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142edf110);
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142edf118);
  argument1[0xd] = (uint64_t)"medium";
  return argument1;
}
}   // namespace f4m_142248000

// @f4 0x142248070
// Scaleform::GFx::AS3::Classes::fl_display::StageScaleMode::StageScaleMode   as3_obj_display_stagescalemode.cpp:39
namespace f4m_142248080 {
extern uint8_t DAT_142edf190[];
extern void AS3_Class_ctor(void);

uint64_t * fl_display_StageScaleMode_ctor_2(uint64_t *argument1)
{
  AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edf190);
  argument1[10] = (uint64_t)"exactFit";
  argument1[0xb] = (uint64_t)"noBorder";
  argument1[0xc] = (uint64_t)"noScale";
  argument1[0xd] = (uint64_t)"showAll";
  return argument1;
}
}   // namespace f4m_142248080

// @f4 0x142248160
// Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2,Scaleform::ArrayDefaultPolicy>::~ArrayDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_142248170 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_ArrayDH_dtor(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_RefCountNTSImpl_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_142248170

// @f4 0x142248520
// Scaleform::GFx::AS3::PtrReleaseProxy<328>::~PtrReleaseProxy<328>
namespace f4m_142248530 {
struct RefCounted_142248530
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Holder_142248530
{
    uint64_t unk00;
    uint64_t unk08;
    void* field10;
    void* field18;
    void* field20;
};

void Scaleform_RefCountImpl_Release(void* p);
void Scaleform_RefCountNTSImpl_Release(void* p);
void Scaleform_RefCountImplCore_dtor(Holder_142248530* self);
void AS3_RefCountBaseGC_ReleaseInternal(void*);

void AS3_PtrReleaseProxy_dtor(Holder_142248530* self)
{
    if (self->field20 != 0)
        Scaleform_RefCountImpl_Release(self->field20);

    void* field18 = self->field18;
    if (field18 != 0)
    {
        if (((uintptr_t)field18 & 1) != 0)
        {
            self->field18 = (void*)((uintptr_t)field18 - 1);
        }
        else
        {
            RefCounted_142248530* ref = (RefCounted_142248530*)field18;
            uint32_t count = ref->refCount;
            if ((count & 0x3fffff) != 0)
            {
                ref->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal((void*)ref);
            }
        }
    }

    if (self->field10 != 0)
        Scaleform_RefCountNTSImpl_Release(self->field10);

    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace f4m_142248530

// @f4 0x1422496a0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform:
namespace f4m_1422496b0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422496b0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422496b0

// @f4 0x142249890
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_dis
namespace f4m_1422498a0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422498a0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422498a0

// @f4 0x142249930
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<Scaleform
namespace f4m_142249940 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249940(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249940

// @f4 0x142249a70
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scale
namespace f4m_142249a80 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249a80(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249a80

// @f4 0x142249b10
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scale
namespace f4m_142249b20 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249b20(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249b20

// @f4 0x142249bb0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Sc
namespace f4m_142249bc0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249bc0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249bc0

// @f4 0x142249cf0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<Scaleform::GFx::
namespace f4m_142249d00 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249d00(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249d00

// @f4 0x142249d90
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV1<Scaleform::GFx::AS3::SP
namespace f4m_142249da0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249da0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249da0

// @f4 0x142249e30
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Sc
namespace f4m_142249e40 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249e40(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249e40

// @f4 0x142249ed0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV1<Scaleform::GFx::AS3::S
namespace f4m_142249ee0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249ee0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249ee0

// @f4 0x14224a600
// Scaleform::GFx::AS3::ClassTraits::fl_display::AVM1Movie::~AVM1Movie
namespace f4m_14224a610 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224a610 : public Traits {
    virtual ~TraitsSub_14224a610();
};

TraitsSub_14224a610::~TraitsSub_14224a610() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224a610

// @f4 0x14224a9f0
// Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObject::~DisplayObject
namespace f4m_14224aa00 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224aa00 : public Traits {
    virtual ~TraitsSub_14224aa00();
};

TraitsSub_14224aa00::~TraitsSub_14224aa00() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224aa00

// @f4 0x14224aa60
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::~DisplayObject   as3_obj_display_displayobject.cpp:1173
namespace f4m_14224aa70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    void* m28;
    uint8_t pad30[0x28];
    Object7* m58;
    Object2* m60;
    Object6* m68;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
    uint8_t padc[0x61];
    unsigned char m6d;
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30;
    uint8_t pad38[0x48];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x94];
    unsigned char m94;
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142edb130[];
extern "C" void AS3_AvmDisplayObj_ReleaseAS3Obj(void*);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void*);
extern "C" void Scaleform_RefCountImpl_Release(void*);
extern "C" void Scaleform_RefCountNTSImpl_Release(void*);
extern "C" void fl_events_EventDispatcher_dtor(void*);
extern "C" void AS3_RefCountCollector_AddDelayedReleaseProxy(void*, void*);

void fl_display_DisplayObject_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142edb130;
    if (apArg1->m60 != 0)
    {
        AS3_AvmDisplayObj_ReleaseAS3Obj((uint8_t*)apArg1->m60 + ((unsigned __int64)(unsigned int)apArg1->m60->m6d) * 4);
        Object3* sub = (Object3*)(((unsigned __int64)apArg1->m28) & 0xfffffffffffffffe);
        if ((sub->m80->m18->m94 & 4) != 0)
        {
            Object6* value6 = apArg1->m68;
            if (apArg1->m60 != 0)
            {
                ++apArg1->m60->m8;
            }
            if (value6->m10 != 0)
            {
                Scaleform_RefCountNTSImpl_Release(value6->m10);
            }
            value6->m10 = apArg1->m60;
            Object3* sub2 = (Object3*)(((unsigned __int64)apArg1->m28) & 0xfffffffffffffffe);
            AS3_RefCountCollector_AddDelayedReleaseProxy(sub2->m80->m18, apArg1->m68);
        }
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    if (apArg1->m60 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        if ((((unsigned __int64)apArg1->m58) & 1) != 0)
        {
            apArg1->m58 = (Object7*)((uint8_t*)apArg1->m58 - 1);
        }
        else
        {
            if ((apArg1->m58->m20 & 0x3fffff) != 0)
            {
                void* value11 = apArg1->m58;
                apArg1->m58->m20 = apArg1->m58->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value11);
            }
        }
    }
    return fl_events_EventDispatcher_dtor(apArg1);
}
}   // namespace f4m_14224aa70

// @f4 0x14224ab60
// Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObjectContainer::~DisplayObjectContainer
namespace f4m_14224ab70 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224ab70 : public Traits {
    virtual ~TraitsSub_14224ab70();
};

TraitsSub_14224ab70::~TraitsSub_14224ab70() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224ab70

// @f4 0x14224abd0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::~DisplayObjectContainer   as3_obj_display_displayobjectcontainer.cpp:493
namespace f4m_14224abe0 {
extern void* DAT_142edb760;

void fl_display_DisplayObject_dtor(void* object);
void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_14224abe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;     
    uint32_t unk24;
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
};

void fl_display_DisplayObjectContainer_dtor(RefCounted_14224abe0* object)
{
    *(void**)object = &DAT_142edb760;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            fl_display_DisplayObject_dtor(object);
            return;
        }

        RefCounted_14224abe0* inner = (RefCounted_14224abe0*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(inner);
        }
    }

    fl_display_DisplayObject_dtor(object);
}
}   // namespace f4m_14224abe0

// @f4 0x14224ae60
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::~GraphicsPath
namespace f4m_14224ae70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
    Object3* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void AS3_Instance_dtor(void*);
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void GFx_ASStringNode_ReleaseNode(void*);

void fl_display_GraphicsPath_dtor(Object* apArg1)
{
    void* value = apArg1->m50;
    if (--apArg1->m50->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value);
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value4 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value4);
            }
        }
    }
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object4*)((uint8_t*)apArg1->m40 - 1);
            AS3_Instance_dtor(apArg1);
            return;
        }
        if ((apArg1->m40->m20 & 0x3fffff) != 0)
        {
            void* value6 = apArg1->m40;
            apArg1->m40->m20 = apArg1->m40->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value6);
        }
    }
    AS3_Instance_dtor(apArg1);
}
}   // namespace f4m_14224ae70

// @f4 0x14224b0f0
// Scaleform::GFx::AS3::ClassTraits::fl_display::InteractiveObject::~InteractiveObject
namespace f4m_14224b100 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b100 : public Traits {
    virtual ~TraitsSub_14224b100();
};

TraitsSub_14224b100::~TraitsSub_14224b100() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b100

// @f4 0x14224b310
// Scaleform::GFx::AS3::ClassTraits::fl_display::Loader::~Loader
namespace f4m_14224b320 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b320 : public Traits {
    virtual ~TraitsSub_14224b320();
};

TraitsSub_14224b320::~TraitsSub_14224b320() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b320

// @f4 0x14224b380
// Scaleform::GFx::AS3::Instances::fl_display::Loader::~Loader   as3_obj_display_loader.cpp:202
namespace f4m_14224b390 {
struct Object;
struct Object2;
struct Object3;
struct ObjectV;

struct Object
{
    void* volatile m0;
    uint8_t pad8[0x68];
    Object3* m70;
    Object2* m78;
};

struct ObjectV
{
    uint8_t pad0[0x70];
    void* volatile m70;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142edb760[];
extern unsigned char DAT_142edbff0[];
void AS3_RefCountBaseGC_ReleaseInternal(void*);
void fl_display_DisplayObject_dtor(void*);

void fl_display_Loader_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142edbff0;
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    apArg1->m0 = DAT_142edb760;
    Object3* value3 = (Object3*)((ObjectV*)apArg1)->m70;
    if (value3 != 0)
    {
        if ((((unsigned __int64)value3) & 1) != 0)
        {
            apArg1->m70 = (Object3*)((uint8_t*)value3 - 1);
            fl_display_DisplayObject_dtor(apArg1);
            return;
        }
        if ((value3->m20 & 0x3fffff) != 0)
        {
            void* value4 = value3;
            value3->m20 = value3->m20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(value4);
        }
    }
    fl_display_DisplayObject_dtor(apArg1);
}
}   // namespace f4m_14224b390

// @f4 0x14224b410
// Scaleform::GFx::AS3::ClassTraits::fl_display::LoaderInfo::~LoaderInfo
namespace f4m_14224b420 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b420 : public Traits {
    virtual ~TraitsSub_14224b420();
};

TraitsSub_14224b420::~TraitsSub_14224b420() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b420

// @f4 0x14224b540
// Scaleform::GFx::AS3::ClassTraits::fl_display::MorphShape::~MorphShape
namespace f4m_14224b550 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b550 : public Traits {
    virtual ~TraitsSub_14224b550();
};

TraitsSub_14224b550::~TraitsSub_14224b550() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b550

// @f4 0x14224b5c0
// Scaleform::GFx::AS3::ClassTraits::fl_display::MovieClip::~MovieClip
namespace f4m_14224b5d0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b5d0 : public Traits {
    virtual ~TraitsSub_14224b5d0();
};

TraitsSub_14224b5d0::~TraitsSub_14224b5d0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b5d0

// @f4 0x14224b630
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::~MovieClip
namespace f4m_14224b640 {
extern void fl_display_Sprite_dtor(uint64_t);
extern void MovieClip_FrameScript_Clear(uint64_t);

void fl_display_MovieClip_dtor(int64_t argument1)
{
  MovieClip_FrameScript_Clear((uint64_t)(argument1 + 0x80));
  fl_display_Sprite_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14224b640

// @f4 0x14224b830
// Scaleform::GFx::AS3::ClassTraits::fl_display::ShaderData::~ShaderData
namespace f4m_14224b840 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b840 : public Traits {
    virtual ~TraitsSub_14224b840();
};

TraitsSub_14224b840::~TraitsSub_14224b840() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b840

// @f4 0x14224b890
// Scaleform::GFx::AS3::ClassTraits::fl_display::Shape::~Shape
namespace f4m_14224b8a0 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b8a0 : public Traits {
    virtual ~TraitsSub_14224b8a0();
};

TraitsSub_14224b8a0::~TraitsSub_14224b8a0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b8a0

// @f4 0x14224b960
// Scaleform::GFx::AS3::ClassTraits::fl_display::SimpleButton::~SimpleButton
namespace f4m_14224b970 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b970 : public Traits {
    virtual ~TraitsSub_14224b970();
};

TraitsSub_14224b970::~TraitsSub_14224b970() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b970

// @f4 0x14224bbd0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::~Sprite   as3_obj_display_sprite.cpp:335
namespace f4m_14224bbe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object3* m70; // +0x70
    Object2* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    uint32_t m20; // +0x20
};

extern uint8_t DAT_142edb760[];
extern unsigned char DAT_142eddbc0[];
void* AS3_RefCountBaseGC_ReleaseInternal(void*) throw();
void fl_display_DisplayObject_dtor(void*);

void fl_display_Sprite_dtor(Object* __restrict apArg1)
{
    apArg1->m0 = DAT_142eddbc0;
    if (apArg1->m78 != 0)
    {
        if (0 != (((unsigned __int64)apArg1->m78) & 1))
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((0x3fffff & apArg1->m78->m20) != 0)
            {
                apArg1->m78->m20 = (apArg1->m78->m20) - 1;
                void* value2;
                value2 = apArg1->m78;
                AS3_RefCountBaseGC_ReleaseInternal(value2);
            }
        }
    }
    apArg1->m0 = DAT_142edb760;
    if ((&apArg1->m70)[0] != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            auto t1 = (uint8_t*)apArg1->m70;
            apArg1->m70 = (Object3*)(t1 - 1);
            fl_display_DisplayObject_dtor(apArg1);
            return;
        }
        if ((apArg1->m70->m20 & 0x3fffff) != 0)
        {
            apArg1->m70->m20 = apArg1->m70->m20 - 1;
            void* value4;
            value4 = apArg1->m70;
            AS3_RefCountBaseGC_ReleaseInternal(value4);
        }
    }
    fl_display_DisplayObject_dtor(apArg1);
}
}   // namespace f4m_14224bbe0

// @f4 0x14224bc60
// Scaleform::GFx::AS3::ClassTraits::fl_display::Stage::~Stage
namespace f4m_14224bc70 {
extern "C" void __fastcall AS3_RefCountBaseGC_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224bc70 : public Traits {
    virtual ~TraitsSub_14224bc70();
};

TraitsSub_14224bc70::~TraitsSub_14224bc70() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224bc70

// @f4 0x14224bce0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::~Stage   as3_obj_display_stage.cpp:665
namespace f4m_14224bcf0 {
extern void* DAT_142edb760;

void fl_display_DisplayObject_dtor(void* object);
void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefCounted_14224bcf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;     
    uint32_t unk24;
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
};

void fl_display_Stage_dtor(RefCounted_14224bcf0* object)
{
    *(void**)object = &DAT_142edb760;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            fl_display_DisplayObject_dtor(object);
            return;
        }

        RefCounted_14224bcf0* inner = (RefCounted_14224bcf0*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(inner);
        }
    }

    fl_display_DisplayObject_dtor(object);
}
}   // namespace f4m_14224bcf0

// @f4 0x14224c8d0
// Scaleform::GFx::AS3::PtrReleaseProxy<328>::`scalar deleting destructor'
namespace f4m_14224c8e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    Object2* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*, int);
void* Scaleform_RefCountNTSImpl_Release(void*);

void* AS3_PtrReleaseProxy_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20, apArg2);
    }
    if (apArg1->m18 != 0)
    {
        if ((((unsigned __int64)apArg1->m18) & 1) != 0)
        {
            apArg1->m18 = (Object2*)((uint8_t*)apArg1->m18 - 1);
        }
        else
        {
            if ((apArg1->m18->m20 & 0x3fffff) != 0)
            {
                void* value3 = apArg1->m18;
                apArg1->m18->m20 = apArg1->m18->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value3);
            }
        }
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224c8e0

// @f4 0x14224ca00
// Scaleform::GFx::AS3::ClassTraits::fl_display::AVM1Movie::`scalar deleting destructor'
namespace f4m_14224ca10 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224ca10(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224ca10

// @f4 0x14224ca70
// Scaleform::GFx::AS3::InstanceTraits::fl_display::AVM1Movie::`scalar deleting destructor'
namespace f4m_14224ca80 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_AVM1Movie_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224ca80

// @f4 0x14224cba0
// Scaleform::GFx::AS3::ClassTraits::fl_display::Bitmap::`scalar deleting destructor'
namespace f4m_14224cbb0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224cbb0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224cbb0

// @f4 0x14224cc10
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Bitmap::`scalar deleting destructor'
namespace f4m_14224cc20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_Bitmap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224cc20

// @f4 0x14224ce50
// Scaleform::GFx::AS3::Classes::fl_display::BitmapDataChannel::`scalar deleting destructor'
namespace f4m_14224ce60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_BitmapDataChannel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224ce60

// @f4 0x14224cf00
// Scaleform::GFx::AS3::Classes::fl_display::BlendMode::`scalar deleting destructor'
namespace f4m_14224cf10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_BlendMode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224cf10

// @f4 0x14224cfb0
// Scaleform::GFx::AS3::Classes::fl_display::CapsStyle::`scalar deleting destructor'
namespace f4m_14224cfc0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_CapsStyle_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224cfc0

// @f4 0x14224d070
// Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObject::`scalar deleting destructor'
namespace f4m_14224d080 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224d080(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224d080

// @f4 0x14224d0e0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject::`scalar deleting destructor'
namespace f4m_14224d0f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_DisplayObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d0f0

// @f4 0x14224d160
// Scaleform::GFx::AS3::ClassTraits::fl_display::DisplayObjectContainer::`scalar deleting destructor'
namespace f4m_14224d170 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224d170(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224d170

// @f4 0x14224d1d0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer::`scalar deleting destructor'
namespace f4m_14224d1e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_DisplayObjectContainer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d1e0

// @f4 0x14224d210
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::`scalar deleting destructor'
namespace f4m_14224d220 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142edb760[];
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);
void fl_display_DisplayObject_dtor(void*);

void* fl_display_DisplayObjectContainer_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142edb760;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    fl_display_DisplayObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d220

// @f4 0x14224d5f0
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::`scalar deleting destructor'
namespace f4m_14224d600 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_display_GraphicsPath_dtor(void*, int);

void* fl_display_GraphicsPath_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_display_GraphicsPath_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d600

// @f4 0x14224d8e0
// Scaleform::GFx::AS3::ClassTraits::fl_display::InteractiveObject::`scalar deleting destructor'
namespace f4m_14224d8f0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224d8f0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224d8f0

// @f4 0x14224d950
// Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject::`scalar deleting destructor'
namespace f4m_14224d960 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_InteractiveObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224d960

// @f4 0x14224da80
// Scaleform::GFx::AS3::Classes::fl_display::InterpolationMethod::`scalar deleting destructor'
namespace f4m_14224da90 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_InterpolationMethod_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224da90

// @f4 0x14224db30
// Scaleform::GFx::AS3::Classes::fl_display::JointStyle::`scalar deleting destructor'
namespace f4m_14224db40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_JointStyle_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224db40

// @f4 0x14224dbe0
// Scaleform::GFx::AS3::Classes::fl_display::LineScaleMode::`scalar deleting destructor'
namespace f4m_14224dbf0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_LineScaleMode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dbf0

// @f4 0x14224dc20
// Scaleform::GFx::AS3::ClassTraits::fl_display::Loader::`scalar deleting destructor'
namespace f4m_14224dc30 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224dc30(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224dc30

// @f4 0x14224dc90
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Loader::`scalar deleting destructor'
namespace f4m_14224dca0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_Loader_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dca0

// @f4 0x14224dd10
// Scaleform::GFx::AS3::ClassTraits::fl_display::LoaderInfo::`scalar deleting destructor'
namespace f4m_14224dd20 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224dd20(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224dd20

// @f4 0x14224de40
// Scaleform::GFx::AS3::ClassTraits::fl_display::MorphShape::`scalar deleting destructor'
namespace f4m_14224de50 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224de50(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224de50

// @f4 0x14224deb0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::MorphShape::`scalar deleting destructor'
namespace f4m_14224dec0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_MorphShape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dec0

// @f4 0x14224def0
// Scaleform::GFx::AS3::Instances::fl_display::MorphShape::`scalar deleting destructor'
namespace f4m_14224df00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void fl_display_DisplayObject_dtor(void*, int);

void* fl_display_MorphShape_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    fl_display_DisplayObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224df00

// @f4 0x14224df30
// Scaleform::GFx::AS3::ClassTraits::fl_display::MovieClip::`scalar deleting destructor'
namespace f4m_14224df40 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224df40(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224df40

// @f4 0x14224dfa0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::MovieClip::`scalar deleting destructor'
namespace f4m_14224dfb0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_MovieClip_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224dfb0

// @f4 0x14224dfe0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::`scalar deleting destructor'
namespace f4m_14224dff0 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void MovieClip_FrameScript_Clear(void* object);
extern "C" void fl_display_Sprite_dtor(void* object);

struct Manager_14224dff0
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
    virtual void unk60(void* object);
};

void* fl_display_MovieClip_scalar_deleting_destructor_2(void* object, uint32_t flags)
{
    MovieClip_FrameScript_Clear((uint8_t*)object + 0x80);
    fl_display_Sprite_dtor(object);
    if (flags & 1)
    {
        Manager_14224dff0* manager = (Manager_14224dff0*)Scaleform_Memory_pGlobalHeap;
        manager->unk60(object);
    }
    return object;
}
}   // namespace f4m_14224dff0

// @f4 0x14224e0a0
// Scaleform::GFx::AS3::Classes::fl_display::PixelSnapping::`scalar deleting destructor'
namespace f4m_14224e0b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_PixelSnapping_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e0b0

// @f4 0x14224e300
// Scaleform::GFx::AS3::ClassTraits::fl_display::ShaderData::`scalar deleting destructor'
namespace f4m_14224e310 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224e310(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224e310

// @f4 0x14224e370
// Scaleform::GFx::AS3::ClassTraits::fl_display::Shape::`scalar deleting destructor'
namespace f4m_14224e380 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224e380(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224e380

// @f4 0x14224e3e0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Shape::`scalar deleting destructor'
namespace f4m_14224e3f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_Shape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e3f0

// @f4 0x14224e4a0
// Scaleform::GFx::AS3::ClassTraits::fl_display::SimpleButton::`scalar deleting destructor'
namespace f4m_14224e4b0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224e4b0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224e4b0

// @f4 0x14224e510
// Scaleform::GFx::AS3::InstanceTraits::fl_display::SimpleButton::`scalar deleting destructor'
namespace f4m_14224e520 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_SimpleButton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e520

// @f4 0x14224e600
// Scaleform::GFx::AS3::Classes::fl_display::SpreadMethod::`scalar deleting destructor'
namespace f4m_14224e610 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_SpreadMethod_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e610

// @f4 0x14224e640
// Scaleform::GFx::AS3::ClassTraits::fl_display::Sprite::`scalar deleting destructor'
namespace f4m_14224e650 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);
extern "C" void AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_14224e650(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace f4m_14224e650

// @f4 0x14224e6b0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite::`scalar deleting destructor'
namespace f4m_14224e6c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_Sprite_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e6c0

// @f4 0x14224e730
// Scaleform::GFx::AS3::ClassTraits::fl_display::Stage::`scalar deleting destructor'
namespace f4m_14224e740 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct StageClassTraits;
struct Object2;
struct Object3;

struct StageClassTraits
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* AS3_Traits_dtor(void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*, int);

// src: PC_PDB_2019 0x14224e740 (Scaleform::GFx::AS3::ClassTraits::fl_display::Stage scalar deleting destructor)
void* StageClassTraits_ScalarDeletingDestructor(StageClassTraits* self, int flags)
{
    if (self->mc8 != 0)
    {
        if ((((unsigned __int64)self->mc8) & 1) != 0)
        {
            self->mc8 = (Object2*)((uint8_t*)self->mc8 - 1);
        }
        else
        {
            if ((self->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = self->mc8;
                self->mc8->m20 = self->mc8->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, flags);
            }
        }
    }
    AS3_Traits_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace f4m_14224e740

// @f4 0x14224e7e0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Stage::`scalar deleting destructor'
namespace f4m_14224e7f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void InstanceTraits_CTraits_dtor(void*, int);

void* fl_display_Stage_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e7f0

// @f4 0x14224e820
// Scaleform::GFx::AS3::Instances::fl_display::Stage::`scalar deleting destructor'
namespace f4m_14224e830 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142edb760[];
void AS3_RefCountBaseGC_ReleaseInternal(void*, int);
void fl_display_DisplayObject_dtor(void*);

void* fl_display_Stage_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142edb760;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value2, apArg2);
            }
        }
    }
    fl_display_DisplayObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e830

// @f4 0x14224e9c0
// Scaleform::GFx::AS3::Classes::fl_display::StageDisplayState::`scalar deleting destructor'
namespace f4m_14224e9d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_StageDisplayState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224e9d0

// @f4 0x14224ea70
// Scaleform::GFx::AS3::Classes::fl_display::StageQuality::`scalar deleting destructor'
namespace f4m_14224ea80 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_StageQuality_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224ea80

// @f4 0x14224eb20
// Scaleform::GFx::AS3::Classes::fl_display::StageScaleMode::`scalar deleting destructor'
namespace f4m_14224eb30 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void*, int);

void* fl_display_StageScaleMode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224eb30

// @f4 0x14224ef20
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::AS3Constructor   as3_obj_display_simplebutton.cpp:242
namespace f4m_14224ef30 {
extern "C" const char DAT_142eb0500[];  // "flash.display.DisplayObject"

// Type layouts from the project's symbol data; offsets are the ones the code reads.
struct VMAppDomain;

struct VM {
    char pad0[0x1A0];
    VMAppDomain* CurrentDomain;
};

struct Traits {
    char pad0[0x80];
    VM* pVM;
};

struct DisplayObject {
    char pad0[0x6D];
    unsigned char AvmObjOffset;
    char pad6E[0x12];
};

struct AvmButton {
    char opaque;
};

struct StateObject {
    char pad0[0x60];
    DisplayObject* pLower;
};

struct Value {
    char pad0[0x10];
    StateObject* pState;
    char pad18[0x8];
};

struct SimpleButton {
    char pad0[0x28];
    Traits* pTraits;
    char pad30[0x30];
    DisplayObject* pDispObj;
    char pad68[0x38];
};

extern "C" bool AS3_VM_IsOfType(VM* vm, const Value& value, const char* typeName, VMAppDomain* domain);
extern "C" void AS3_AvmButton_SetUpStateObject(AvmButton* button, DisplayObject* object);
extern "C" void AS3_AvmButton_SetOverStateObject(AvmButton* button, DisplayObject* object);
extern "C" void AS3_AvmButton_SetDownStateObject(AvmButton* button, DisplayObject* object);
extern "C" void AS3_AvmButton_SetHitStateObject(AvmButton* button, DisplayObject* object);

extern "C" void fl_display_SimpleButton_AS3Constructor(SimpleButton* thisPtr, unsigned int argc, const Value* argv)
{
    AvmButton* hitButton = nullptr;

    if (argc >= 1 && AS3_VM_IsOfType(thisPtr->pTraits->pVM, argv[0], DAT_142eb0500, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[0].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        AS3_AvmButton_SetUpStateObject(displayObject == nullptr ? nullptr : (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4), state);
    }

    if (argc >= 2 && AS3_VM_IsOfType(thisPtr->pTraits->pVM, argv[1], DAT_142eb0500, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[1].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        AS3_AvmButton_SetOverStateObject(displayObject == nullptr ? nullptr : (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4), state);
    }

    if (argc >= 3 && AS3_VM_IsOfType(thisPtr->pTraits->pVM, argv[2], DAT_142eb0500, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[2].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        AS3_AvmButton_SetDownStateObject(displayObject == nullptr ? nullptr : (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4), state);
    }

    if (argc >= 4 && AS3_VM_IsOfType(thisPtr->pTraits->pVM, argv[3], DAT_142eb0500, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[3].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        if (displayObject != nullptr)
            hitButton = (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4);
        AS3_AvmButton_SetHitStateObject(hitButton, state);
    }
}
}   // namespace f4m_14224ef30

// @f4 0x14224f090
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::AS3Constructor   as3_obj_display_sprite.cpp:340
namespace f4m_14224f0a0 {
extern void AS3_AvmSprite_CreateChildren(uint64_t);

void fl_display_Sprite_AS3Constructor(int64_t argument1)
{
  AS3_AvmSprite_CreateChildren((uint64_t)(*(int64_t *)(argument1 + 0x60) +
                (uint64_t)*(uint8_t *)(*(int64_t *)(argument1 + 0x60) + 0x6d) * 4));
  return;
}
}   // namespace f4m_14224f0a0

// @f4 0x14224f520
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Clear   as3_obj_display_movieclip.cpp:881
namespace f4m_14224f530 {
struct FrameScriptEntry {
    uint32_t flags;
    uint8_t pad04[0x24];
};

struct FrameScriptHandler {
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
    virtual void onDone(uint8_t* data);
};

extern "C" FrameScriptHandler* Scaleform_Memory_pGlobalHeap;

extern "C" void AS3_Value_ReleaseInternal(FrameScriptEntry* entry, uint32_t kind) throw();
extern "C" void AS3_Value_ReleaseWeakRef(void* value) throw();

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value_24f530 {
public:
    void ReleaseWeakRef();
};

namespace Instances {
namespace fl_display {
namespace MovieClip {

class FrameScript {
public:
    void Clear();

    uint8_t* pData;
    uint16_t DescrCnt;
    uint16_t FrameCnt;
};

}}}}}}

// src: PC_PDB_2019 0x14224f530
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Clear()
{
    uint8_t* data = pData;
    if (data == 0)
        return;

    int offset = ((FrameCnt + 31) / 32) * 4;
    FrameScriptEntry* entries = (FrameScriptEntry*)(data + offset);

    for (uint32_t index = 0; index < DescrCnt; ++index) {
        FrameScriptEntry* entry = &entries[index];
        uint32_t flags = entry->flags;
        uint32_t kind = flags & 31;
        if ((signed char)kind > 9) {
            uint8_t bit = (uint8_t)(flags >> 9);
            if ((bit & 1) != 0)
                AS3_Value_ReleaseWeakRef(entry);
            else
                AS3_Value_ReleaseInternal(entry, kind);
        }
    }

    Scaleform_Memory_pGlobalHeap->onDone(pData);
    pData = 0;
}
}   // namespace f4m_14224f530

// @f4 0x14224f5f0
// Scaleform::Alg::OperatorLess<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr>::Compare   sf_alg.h:151
namespace f4m_14224f600 {
struct Entry_14224f600 { unsigned char unknown[0x20]; unsigned key; };

bool Alg_OperatorLess_Compare(const Entry_14224f600* left, const Entry_14224f600* right)
{
    return left->key < right->key;
}
}   // namespace f4m_14224f600

// @f4 0x14224f6f0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::CreateFakeScene   as3_obj_display_movieclip.cpp:628
namespace f4m_14224f700 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x30];
    Object5* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct Object4
{
    Object6* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct StackObj30
{
    void* m0; // +0x0
    __int64 m8; // +0x8
};

extern unsigned char DAT_142ede080[];
void* AS3_VM_GetClass(void*, void*, void*);
void* AS3_ASVM_constructInstance(void*, void*, void*, int, __int64);
void* Scaleform_RefCountNTSImpl_Release(void*);

void* fl_display_MovieClip_CreateFakeScene(Object* apArg1, Object4* apArg2)
{
    StackObj30 tmp;
    Object2* value = apArg1->m28;
    tmp.m8 = 0x13;
    Object3* value2 = value->m80;
    tmp.m0 = DAT_142ede080;
    void* result = AS3_VM_GetClass(value2, &tmp, value2->m1a0);
    apArg2->m0 = 0;
    AS3_ASVM_constructInstance(value2, apArg2, result, 0, 0);
    void* value7 = apArg1->m60;
    Object6* value8 = apArg2->m0;
    if (apArg1->m60 != 0)
    {
        void* value5 = apArg1->m60;
        void* value6 = apArg2->m0;
        ++apArg1->m60->m8;
        value7 = value5;
        value8 = (Object6*)value6;
    }
    if (value8->m48 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(value8->m48);
    }
    value8->m48 = value7;
    return apArg2;
}
}   // namespace f4m_14224f700

// @f4 0x142250340
// Scaleform::GFx::AS3::Instances::fl_display::Loader::CreateStageObject   as3_obj_display_loader.cpp:246
namespace f4m_142250350 {
struct RefCounted_142255760;

struct Result_142250350;
struct Source_142250350;
struct Worker_142250350;
struct Owner_142250350;

struct Factory_142250350 {
    virtual void unk00_142250350() = 0; 
    virtual void unk08_142250350() = 0; 
    virtual void unk10_142250350() = 0; 
    virtual void unk18_142250350() = 0; 
    virtual void unk20_142250350() = 0; 
    virtual void unk28_142250350() = 0; 
    virtual void unk30_142250350() = 0; 
    virtual void unk38_142250350() = 0; 
    virtual void unk40_142250350() = 0; 
    virtual void unk48_142250350() = 0; 
    virtual void* create_142250350(uint32_t size, int zero) = 0; 
};

struct Accessor_142250350 {
    uint8_t unk00_142250350[0x40]; 
    Factory_142250350* factory; 
    void* parameter; 
};

struct Worker_142250350 {
    uint8_t unk00_142250350[0x10]; 
    Accessor_142250350* accessor; 
};

struct Subsystem_142250350 {
    uint8_t unk00_142250350[0x2d0]; 
    Worker_142250350* worker; 
};

struct Source_142250350 {
    uint8_t unk00_142250350[0x80]; 
    Subsystem_142250350* subsystem; 
};

struct Result_142250350 {
    uint32_t entries[1]; 
    uint8_t unk04_142250350[0x69]; 
    uint8_t selector; 
};

struct Owner_142250350 {
    uint8_t unk00_142250350[0x28]; 
    Source_142250350* source; 
    uint8_t unk30_142250350[0x30]; 
    Result_142250350* cached; 
};

Result_142250350* AS3_AvmLoader_ctor(void* created, Worker_142250350* context, void* parameter, int zero, uint32_t* flags);
void Scaleform_RefCountNTSImpl_Release(RefCounted_142255760*);
void AS3_AvmDisplayObj_AssignAS3Obj(void* target, Owner_142250350* owner);
void* AS3_Traits_GetAppDomain(Source_142250350* source);
void AS3_AvmDisplayObj_SetAppDomain(void* target, void* value);
void AS3_MovieRoot_AddScriptableMovieClip(Worker_142250350* worker, Result_142250350* cached);

Result_142250350* fl_display_Loader_CreateStageObject(Owner_142250350* owner)
{
    if (owner->cached != 0)
        goto done;

    Worker_142250350* worker = owner->source->subsystem->worker;

    void* target;
    Result_142250350* result;

    void* created = worker->accessor->factory->create_142250350(0x160, 0);

    target = 0;
    if (created != 0) {
        uint32_t flags = 0x40000;
        void* parameter = worker->accessor->parameter;
        result = AS3_AvmLoader_ctor(created, worker, parameter, 0, &flags);
    } else {
        result = (Result_142250350*)target;
    }

    Result_142250350* previous = owner->cached;
    if (previous != 0)
        Scaleform_RefCountNTSImpl_Release((RefCounted_142255760*)previous);
    owner->cached = result;

    if (result != 0)
        target = &result->entries[result->selector];

    AS3_AvmDisplayObj_AssignAS3Obj(target, owner);
    AS3_AvmDisplayObj_SetAppDomain(target, AS3_Traits_GetAppDomain(owner->source));
    AS3_MovieRoot_AddScriptableMovieClip(worker, owner->cached);

done:
    return owner->cached;
}
}   // namespace f4m_142250350

// @f4 0x142250430
// Scaleform::GFx::AS3::Instances::fl_display::Shape::CreateStageObject   as3_obj_display_shape.cpp:97
namespace f4m_142250440 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {

class ResourceId {
public:
    ResourceId(uint32_t id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}
    uint32_t Id;
};

struct CharacterCreateInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class DisplayObject : public RefCountNTSImpl {
public:
    uint32_t unk00[0x1b];
    uint8_t unk6c;
    uint8_t AvmObjOffset;
};

class MovieDefImpl {
public:
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId id);
};

class MovieImpl {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    MovieDefImpl* pMainMovieDef;
};

class ASSupport {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual DisplayObject* CreateCharacterInstance(MovieImpl* pmovieImpl, const CharacterCreateInfo& ccinfo, void* pparent, ResourceId rid, uint32_t type) = 0;
};

class ASMovieRootBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* pMovieImpl;
    ASSupport* pASSupport;
};

namespace AS3 {

class VMAppDomain;
class Traits {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    struct VM {
        uint64_t unk00[0x5a];
        ASMovieRootBase* pMovieRoot;
    };
    VM* pVM;

    VMAppDomain& GetAppDomain() const;
};

namespace Instances {
namespace fl_display {

class DisplayObject {
public:
    virtual GFx::DisplayObject* CreateStageObject();
    uint64_t unk08, unk10, unk18, unk20;
    Traits* pTraits;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58;
    GFx::DisplayObject* pDispObj;
};

class Shape : public DisplayObject {
protected:
    virtual GFx::DisplayObject* CreateStageObject();
};

} // namespace fl_display
} // namespace Instances

class AvmDisplayObj {
public:
    void AssignAS3Obj(Instances::fl_display::DisplayObject* pas3obj);
    void SetAppDomain(VMAppDomain& appDomain);
};

namespace Instances {
namespace fl_display {

// src: PC_PDB_2019 0x142250440
GFx::DisplayObject* Shape::CreateStageObject() {
    if (!pDispObj) {
        ASMovieRootBase* proot = pTraits->pVM->pMovieRoot;
        CharacterCreateInfo ccinfo = proot->pMovieImpl->pMainMovieDef->GetCharacterCreateInfo(ResourceId(0x10004));
        GFx::DisplayObject* pobj = proot->pASSupport->CreateCharacterInstance(
            proot->pMovieImpl, ccinfo, 0, ResourceId(0x10001), 1);

        if (pDispObj) {
            pDispObj->Release();
        }
        pDispObj = pobj;

        AvmDisplayObj* pavm = reinterpret_cast<AvmDisplayObj*>(pobj);
        if (pobj) {
            pavm = reinterpret_cast<AvmDisplayObj*>(&pobj->unk00[pobj->AvmObjOffset]);
        }
        pavm->AssignAS3Obj(this);
        pavm->SetAppDomain(pTraits->GetAppDomain());
    }
    return pDispObj;
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142250440

// @f4 0x142250510
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::CreateStageObject   as3_obj_display_simplebutton.cpp:284
namespace f4m_142250520 {
// src: PC_PDB_2019 0x142250520 (function name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the assignment from a reference, which takes over a
    // reference the caller already holds)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr& operator=(ObjT& src)
        {
            if (pObject)
                pObject->Release();
            pObject = &src;
            return *this;
        }

        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (class, Release)
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    namespace GFx
    {
        class CharacterDef;
        class Resource;
        class MovieImpl;
        class MovieDefImpl;

        // src: PDB 1.10.155 (class, member Id, the constructors; the default id is the invalid-id literal 0x40000)
        class ResourceId
        {
        public:
            ResourceId() : Id(0x40000) {}
            ResourceId(const ResourceId& other) : Id(other.Id) {}
            ResourceId(unsigned long id) : Id(id) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (struct, members, the default constructor)
        struct CharacterCreateInfo
        {
            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}

            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (class, GetCharacterCreateInfo); the members are one gap
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);

        private:
            unsigned char unknown000[0x40];
        };

        // src: PDB 1.10.155 (class, base, member AvmObjOffset); the members before it are one gap
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown000[0x6d];
            unsigned char AvmObjOffset;
            unsigned char unknown06e[2];
        };

        // src: PDB 1.10.155 (class, base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (class, base, CreateCharacters)
        class Button : public InteractiveObject
        {
        public:
            void CreateCharacters();
        };

        // src: PDB 1.10.155 (class, the virtual slots up to CreateCharacterInstance; the first four named by the PDB, the types of
        // their parameters are incomplete here)
        class ASSupport
        {
        public:
            virtual ~ASSupport();
            virtual void CreateMovie(void* memoryContext) = 0;
            virtual void CreateASIMEManager() = 0;
            virtual void CreateMemoryContext() = 0;
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* proot, const CharacterCreateInfo& ccinfo, InteractiveObject* parent,
                                                               ResourceId rid, int type) = 0;

            unsigned char unknown008[0x10];
        };

        // src: PDB 1.10.155 (class, members pMovieImpl and pASSupport, GetMovieImpl, GetASSupport); the members before them are one gap
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            ASSupport* GetASSupport() const { return pASSupport; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
            ASSupport* pASSupport;
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Object;
                }
            }

            class Class;
            class VMAppDomain;
            class VMAbcFile;

            namespace Abc
            {
                // src: PDB 1.10.155 (class, the members are one gap)
                class File
                {
                    unsigned char unknown000[0x170];
                };
            }

            template <int Id>
            class RefCountCollector;

            // the character type of a button: a literal, the PDB lacks the enumerator
            namespace CharacterTypes
            {
                enum { Button = 6, EmptyButton = 0x10003 };
            }

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (class template, member RefCount, the first three virtual slots, AddRef, Release); the
            // collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, the members up to the file pointer, GetFile)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

            private:
                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                unsigned char unknown030[0x58];
            };

            // src: PDB 1.10.155 (class template, members Size and Pages, GetSize, Back, operator[]); the pages hold
            // sixty-four frames each
            template <class Elem, int PageBits>
            class ArrayPagedCC
            {
            public:
                unsigned __int64 GetSize() const { return Size; }
                Elem& operator[](unsigned __int64 i) const { return Pages[i >> PageBits][i & ((1u << PageBits) - 1)]; }
                Elem& Back() const { return (*this)[Size - 1]; }

                unsigned char unknown000[8];
                unsigned __int64 Size;
                unsigned __int64 NumPages;
                unsigned __int64 MaxPages;
                Elem** Pages;
            };

            // src: PDB 1.10.155 (class, member CallStack, GetCallStack, GetCurrCallFrame); the members between are gaps
            class VM
            {
            public:
                const ArrayPagedCC<CallFrame, 6>& GetCallStack() const { return CallStack; }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }

            private:
                unsigned char unknown000[0xe8];
                ArrayPagedCC<CallFrame, 6> CallStack;
                unsigned char unknown110[0x1c0];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetResourceMovieDef, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                // the nested class holding the movie definition of a loaded file
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    Ptr<MovieDefImpl> pDefImpl;
                };

                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* obj) const;
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

            private:
                MovieRoot* pMovieRoot;
                unsigned char unknown2d8[0xf0];
            };

            // src: PDB 1.10.155 (class, member File; the base before it is one gap; GetAbcFile)
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File.GetPtr(); }

            private:
                unsigned char unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (class, members up to the application domain, SetAppDomain, AssignAS3Obj)
            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                }
            }

            class AvmDisplayObj
            {
            public:
                void AssignAS3Obj(Instances::fl_display::DisplayObject* obj);
                void SetAppDomain(VMAppDomain& domain);
            };

            // the AS3 object of a stage object: the avm part lives a fixed number of words after the display object
            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* obj)
            {
                if (!obj)
                    return 0;
                return reinterpret_cast<AvmDisplayObj*>(reinterpret_cast<unsigned*>(obj) + obj->AvmObjOffset);
            }

            // src: PDB 1.10.155 (class, base, member pVM, GetVM, GetAppDomain); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                VMAppDomain& GetAppDomain() const;

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, member pTraits, GetVM, GetInstanceTraits)
                    class Object : public GASRefCountBase
                    {
                    public:
                        VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }
                        const Traits& GetInstanceTraits() const { return *pTraits.GetPtr(); }

                        SPtr<Traits> pTraits;

                    private:
                        unsigned char unknown030[0x10];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj, FindLibarySymbol, CreateStageObject); the members before
                    // the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        bool FindLibarySymbol(CharacterCreateInfo* ccinfo, MovieDefImpl* pdefImpl) const;

                    protected:
                        virtual GFx::DisplayObject* CreateStageObject();

                        unsigned char unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[8];
                    };

                    // src: PDB 1.10.155 (class, base, CreateStageObject)
                    class SimpleButton : public DisplayObject
                    {
                    protected:
                        virtual GFx::DisplayObject* CreateStageObject();
                    };

                    // written after the Scaleform GFx 4.3 source: makes the stage object of a button the first time it is wanted: the
                    // library symbol of the script class, else the empty button, bound to the movie definition of the running call frame (or of the
                    // resource when no code runs), instanced through the script support, tied to this script object and given its application domain
                    GFx::DisplayObject* SimpleButton::CreateStageObject()
                    {
                        if (!pDispObj.GetPtr())
                        {
                            ASVM& asvm = static_cast<ASVM&>(GetVM());
                            MovieRoot* proot = static_cast<const ASVM&>(GetVM()).GetMovieRoot();
                            MovieDefImpl* pdefImpl = asvm.GetResourceMovieDef(this);

                            if (pdefImpl)
                            {
                                CharacterCreateInfo ccinfo;
                                ccinfo.pCharDef = 0;

                                FindLibarySymbol(&ccinfo, pdefImpl);

                                if (!ccinfo.pCharDef)
                                {
                                    ccinfo = pdefImpl->GetCharacterCreateInfo(ResourceId(CharacterTypes::EmptyButton));

                                    if (GetVM().GetCallStack().GetSize() > 0)
                                    {
                                        const VMAbcFile& abcFile = GetVM().GetCurrCallFrame().GetFile();
                                        ccinfo.pBindDefImpl = static_cast<const ASVM::AbcFileWithMovieDef&>(abcFile.GetAbcFile()).pDefImpl.GetPtr();
                                    }
                                    else
                                        ccinfo.pBindDefImpl = pdefImpl;
                                }

                                pDispObj = *static_cast<GFx::DisplayObject*>(proot->GetASSupport()->CreateCharacterInstance(
                                    proot->GetMovieImpl(), ccinfo, 0, ResourceId(), CharacterTypes::Button));
                                AvmDisplayObj* pAvmObj = ToAvmDisplayObj(pDispObj.GetPtr());
                                pAvmObj->AssignAS3Obj(this);
                                pAvmObj->SetAppDomain(GetInstanceTraits().GetAppDomain());
                                static_cast<Button*>(pDispObj.GetPtr())->CreateCharacters();
                            }
                        }
                        return pDispObj.GetPtr();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142250520

// @f4 0x1422506e0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::CreateStageObject   as3_obj_display_sprite.cpp:381
namespace f4m_1422506f0 {
// src: PC_PDB_2019 0x1422506f0 (function name, local name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, virtual
// slots, the header helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, the destructor in slot 0)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void Release() const;
    };

    // src: PDB 1.10.155 (member, the assignment that takes over a reference, operator*, the conversion to a pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        const Ptr& operator=(Pointee& object)
        {
            if (pObject)
                pObject->Release();
            pObject = &object;
            return *this;
        }

        Pointee& operator*() const { return *pObject; }
        operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (class); its range is a gap here
    template <class Element, int Id>
    class AllocatorPagedCC
    {
    private:
        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (base, members, GetSize, At, Back)
    template <class Element, int Shift, int Growth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        const Element& At(unsigned __int64 index) const
        {
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        const Element& Back() const { return At(Size - 1); }

    private:
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Element** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Shift, int Growth, int Id>
    class ArrayPagedCC : public ArrayPagedBase<Element, Shift, Growth, AllocatorPagedCC<Element, Id> >
    {
    };

    namespace GFx
    {
        class MovieImpl;
        class MovieDefImpl;
        class CharacterDef;
        class Resource;
        class InteractiveObject;

        // src: PDB 1.10.155 (member, constructors)
        class ResourceId
        {
        public:
            // InvalidId (src: PDB 1.10.155)
            ResourceId() { Id = 0x40000; }
            explicit ResourceId(unsigned long id) { Id = id; }
            ResourceId(const ResourceId& source) { Id = source.Id; }

        private:
            unsigned long Id;
        };

        // src: PDB 1.10.155 (enumerator)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Sprite = 3
            };
        };

        // src: PDB 1.10.155 (members, constructor)
        struct CharacterCreateInfo
        {
            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}

            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (GetCharacterCreateInfo and its parameter)
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);
        };

        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (base, member, GetAvmObjImpl): the Avm object sits AvmObjOffset 32-bit words into the
        // display object; the range this function does not touch is a gap
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown010[0x5d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (the destructor in slot 0, slot 4 CreateCharacterInstance); the other slots are named by
        // their vtable offsets
        class ASSupport
        {
        public:
            virtual ~ASSupport();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* movie, const CharacterCreateInfo& createInfo,
                                                               InteractiveObject* parent, ResourceId resourceId,
                                                               CharacterDef::CharacterDefType defType) = 0;
        };

        // src: PDB 1.10.155 (members, GetMovieImpl, GetASSupport); the base class's range is a gap here
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            ASSupport* GetASSupport() const { return pASSupport; }

        private:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
        };

        // src: PDB 1.10.155 (the destructor in slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            class VMAppDomain;

            namespace Abc
            {
                // src: PDB 1.10.155 (class)
                class File
                {
                };
            }

            // src: PDB 1.10.155 (member, GetAbcFile); the range this function does not touch is a gap
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File; }

            private:
                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (member, GetFile); the ranges this function does not touch are gaps
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

            private:
                uint8_t unknown000[0x28];
                VMAbcFile* pFile;
                uint8_t unknown030[0x58];
            };

            // src: PDB 1.10.155 (slots, member); the slots are named by their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

            private:
                mutable Pointee* pObject;
            };

            class VM;

            // src: PDB 1.10.155 (base, member, GetVM, GetAppDomain); the range this function does not touch is a gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                VMAppDomain& GetAppDomain() const;

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            // src: PDB 1.10.155 (base, member, both GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                Traits& GetTraits() { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base, GetInstanceTraits)
            class Instance : public Object
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() { return static_cast<InstanceTraits::Traits&>(GetTraits()); }
            };

            // src: PDB 1.10.155 (member, GetCallStack, GetCurrCallFrame); the range this function does not touch is a
            // gap
            class VM
            {
            public:
                typedef ArrayPagedCC<CallFrame, 6, 64, 329> CallStackType;

                const CallStackType& GetCallStack() const { return CallStack; }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }

            private:
                uint8_t unknown000[0xe8];
                CallStackType CallStack;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member, FindLibarySymbol and its parameters, virtual slot 20); the
                    // slots this function does not call are named by their vtable offsets, the range it does not
                    // touch is a gap
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual void unknown018();
                        virtual void unknown020();
                        virtual void unknown028();
                        virtual void unknownVirtual030();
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
                        virtual GFx::DisplayObject* CreateStageObject();

                        bool FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* pdefImpl) const;

                    protected:
                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // src: PDB 1.10.155 (base)
                    class InteractiveObject : public DisplayObject
                    {
                    };

                    // src: PDB 1.10.155 (base)
                    class DisplayObjectContainer : public InteractiveObject
                    {
                    };

                    // src: PDB 1.10.155 (base, CreateStageObject)
                    class Sprite : public DisplayObjectContainer
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();
                    };
                }
            }

            // src: PDB 1.10.155 (base, FindLibrarySymbolInAllABCs and its parameters)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                bool FindLibrarySymbolInAllABCs(const Instances::fl_display::DisplayObject* dobj,
                                                CharacterCreateInfo* pccinfo);
            };

            // src: PDB 1.10.155 (base, member, the nested AbcFileWithMovieDef, GetMovieRoot, GetResourceMovieDef and
            // its parameter); the base class's range is a gap here
            class ASVM : public VM
            {
            public:
                // src: PDB 1.10.155 (base, member); the base class's range is a gap here
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    uint8_t unknown000[0x170];
                    Ptr<MovieDefImpl> pDefImpl;
                };

                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;

            private:
                uint8_t unknown110[0x1c0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (base, AssignAS3Obj, SetAppDomain and their parameters)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                void AssignAS3Obj(Instances::fl_display::DisplayObject* pas3obj);
                void SetAppDomain(VMAppDomain& appDomain);
            };

            // src: PDB 1.10.155 (ToAvmDisplayObj and its parameter)
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // The display object of this sprite, created on first use: the library symbol linked to its
                    // class, from its movie or from any movie's code, or else an empty movie clip bound to the movie
                    // of the code now running. It is then tied to this sprite and its application domain.
                    GFx::DisplayObject* Sprite::CreateStageObject()
                    {
                        if (!pDispObj)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            MovieRoot* root = vm.GetMovieRoot();

                            MovieDefImpl* movieDef = vm.GetResourceMovieDef(this);

                            if (movieDef)
                            {
                                CharacterCreateInfo ccinfo;
                                ccinfo.pCharDef = 0;

                                FindLibarySymbol(&ccinfo, movieDef);

                                if (!ccinfo.pCharDef)
                                {
                                    if (!root->FindLibrarySymbolInAllABCs(this, &ccinfo))
                                    {
                                        // the empty movie clip's internal character id
                                        ccinfo = movieDef->GetCharacterCreateInfo(ResourceId(0x10001));
                                        if (GetVM().GetCallStack().GetSize() > 0)
                                        {
                                            const VMAbcFile& file = GetVM().GetCurrCallFrame().GetFile();
                                            ccinfo.pBindDefImpl = static_cast<const ASVM::AbcFileWithMovieDef&>(
                                                file.GetAbcFile()).pDefImpl;
                                        }
                                        else
                                        {
                                            ccinfo.pBindDefImpl = movieDef;
                                        }
                                    }
                                }

                                pDispObj = *static_cast<GFx::DisplayObject*>(root->GetASSupport()->CreateCharacterInstance(
                                    root->GetMovieImpl(), ccinfo, 0, ResourceId(), CharacterDef::Sprite));
                                AvmDisplayObj* avmObject = ToAvmDisplayObj(pDispObj);
                                avmObject->AssignAS3Obj(this);
                                avmObject->SetAppDomain(GetInstanceTraits().GetAppDomain());
                            }
                        }
                        return pDispObj;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422506f0

// @f4 0x142250990
// Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteCompleteEvent   as3_obj_display_loader.cpp:271
namespace f4m_1422509a0 {
struct Object_1422509a0 {
    char pad00[0x78];
    void* pTarget;
};

void fl_display_LoaderInfo_ExecuteCompleteEvent(void* target);

void fl_display_Loader_ExecuteCompleteEvent(Object_1422509a0* object)
{
    void* target = object->pTarget;
    if (target != 0)
        fl_display_LoaderInfo_ExecuteCompleteEvent(target);
}
}   // namespace f4m_1422509a0

// @f4 0x1422509a0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::ExecuteCompleteEvent   as3_obj_display_loaderinfo.cpp:362
namespace f4m_1422509b0 {
void AS3_RefCountBaseGC_ReleaseInternal(__int64);          // ReleaseInternal
void AS3_SPtr_SetPtr(__int64, __int64); // SPtr<Object>::SetPtr
void GFx_ASStringNode_ReleaseNode(__int64);          // ASStringNode::ReleaseNode
void fl_events_EventDispatcher_CreateEventObject(__int64, __int64, __int64, bool, bool);
void fl_events_EventDispatcher_DispatchSingleEvent(__int64, __int64, bool);
bool fl_events_EventDispatcher_HasEventHandler(__int64, __int64, bool);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class ASStringNode  // src: PDB 1.10.155
{
public:
    char pad00[0x18];
    int RefCount;  // 0x18
};

class ASString  // src: PDB 1.10.155
{
public:
    ASStringNode* pNode;
};

template <class T>
class SPtr  // src: PDB 1.10.155
{
public:
    T* pObject;
};

class VM;  // src: PDB 1.10.155

class RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad00[0x20];
    unsigned int RefCount;  // 0x20
};

class VM  // src: PDB 1.10.155
{
public:
    char pad00[0x298];
    ASStringNode* pEventName;  // 0x298, vtable slot 83
};

namespace fl
{
class Object : public RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad24[0x2C];
    SPtr<Object> Target;  // 0x50
    char pad58[0x278];
    VM* pVM;  // 0x2d0
};
}  // namespace fl

namespace fl_events
{
class Event : public fl::Object  // src: PDB 1.10.155
{
};
}  // namespace fl_events

class VMPTraits  // src: PDB 1.10.155
{
public:
    char pad00[0x80];
    fl::Object* pObject;  // 0x80
};

namespace fl_net
{
class URLLoader_1422509b0  // src: PDB 1.10.155
{
public:
    char pad00[0x28];
    VMPTraits* pTraits;  // 0x28

    void ExecuteCompleteEvent();  // src: PC_PDB_2019 0x1422509b0
};

// Dispatches the complete event when the loader has a listener.
void URLLoader_1422509b0::ExecuteCompleteEvent()
{
    ASString evtName;
    evtName.pNode = this->pTraits->pObject->pVM->pEventName;
    ++evtName.pNode->RefCount;
    if (fl_events_EventDispatcher_HasEventHandler((__int64)this, (__int64)&evtName, false))
    {
        SPtr<fl_events::Event> efe;
        fl_events_EventDispatcher_CreateEventObject((__int64)this, (__int64)&efe, (__int64)&evtName, false, false);
        AS3_SPtr_SetPtr((__int64)&efe.pObject->Target, (__int64)this);
        fl_events_EventDispatcher_DispatchSingleEvent((__int64)this, (__int64)efe.pObject, false);
        fl_events::Event* pObject = efe.pObject;
        if (pObject != nullptr && ((__int64)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal((__int64)pObject);
            }
        }
    }
    ASStringNode* pNode = evtName.pNode;
    if (--evtName.pNode->RefCount == 0)
        GFx_ASStringNode_ReleaseNode((__int64)pNode);
}
}  // namespace fl_net
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422509b0

// @f4 0x142250a50
// Scaleform::GFx::AS3::Instances::fl_display::ExecuteCompleteEventCFunc   as3_obj_display_loader.cpp:276
namespace f4m_142250a60 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
class URLLoader_1422509b0 { public: void ExecuteCompleteEvent(); };
}}}}}
struct LoaderContext { unsigned char unknown[0x78]; Scaleform::GFx::AS3::Instances::fl_net::URLLoader_1422509b0* loader; };
struct LoaderTask { unsigned char unknown[0x18]; LoaderContext* context; };

void Instances_fl_display_ExecuteCompleteEventCFunc(LoaderTask* task)
{
    if (task->context->loader)
        task->context->loader->ExecuteCompleteEvent();
}
}   // namespace f4m_142250a60

// @f4 0x142250b30
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::ExecuteErrorEvent   as3_obj_display_loaderinfo.cpp:374
namespace f4m_142250b40 {
struct Node_142250b40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;              
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void fl_events_EventDispatcher_CreateIOErrorEventObject(void* owner, Node_142250b40** out, void* arg);
extern "C" void AS3_SPtr_SetPtr(void* ptr, void* owner);
extern "C" void fl_events_EventDispatcher_DispatchSingleEvent(void* owner, void* node, uint32_t flags);
void AS3_RefCountBaseGC_ReleaseInternal();

void fl_display_LoaderInfo_ExecuteErrorEvent(void* owner, void* arg)
{
    Node_142250b40* node;
    fl_events_EventDispatcher_CreateIOErrorEventObject(owner, &node, arg);
    AS3_SPtr_SetPtr((char*)node + 0x50, owner);
    fl_events_EventDispatcher_DispatchSingleEvent(owner, node, 0);

    if (node != 0 && ((uint8_t)(uintptr_t)node & 1) == 0)
    {
        uint32_t flags = node->flags;
        if ((flags & 0x3fffff) != 0)
        {
            node->flags = flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal();
        }
    }
}
}   // namespace f4m_142250b40

// @f4 0x142250b90
// Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteInitEvent   as3_obj_display_loader.cpp:318
namespace f4m_142250ba0 {
namespace Scaleform
{
namespace GFx
{

class DisplayObject
{
};

namespace AS3
{
namespace Instances
{
namespace fl_display
{

class LoaderPrefix
{
public:
    void* m_unknown00; // 0x00
    void* m_unknown08; // 0x08
    void* m_unknown10; // 0x10
    void* m_unknown18; // 0x18
    void* m_unknown20; // 0x20
    void* m_unknown28; // 0x28
    void* m_unknown30; // 0x30
    void* m_unknown38; // 0x38
    void* m_unknown40; // 0x40
    void* m_unknown48; // 0x48
    void* m_unknown50; // 0x50
    void* m_unknown58; // 0x58
    void* m_unknown60; // 0x60
    void* m_unknown68; // 0x68
    void* m_unknown70; // 0x70
};

class Loader : public LoaderPrefix
{
public:
    // src: PC_PDB_2019 0x142250ba0
    void ExecuteInitEvent(Scaleform::GFx::DisplayObject* apObject);

private:
    void* m_pContentLoaderInfo; // 0x78
};

}
}
}
}
}

void fl_display_LoaderInfo_ExecuteInitEvent(void* apLoaderInfo, Scaleform::GFx::DisplayObject* apObject);

void Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteInitEvent(Scaleform::GFx::DisplayObject* apObject)
{
    if (m_pContentLoaderInfo != 0)
        fl_display_LoaderInfo_ExecuteInitEvent(m_pContentLoaderInfo, apObject);
}
}   // namespace f4m_142250ba0

// @f4 0x142250ca0
// Scaleform::GFx::AS3::Instances::fl_display::ExecuteInitEventCFunc   as3_obj_display_loader.cpp:296
namespace f4m_142250cb0 {
namespace Scaleform {
namespace GFx {

class DisplayObject;

namespace AS3 {
namespace Instances {
namespace fl_display {

class LoaderInfo {
public:
    void ExecuteInitEvent(DisplayObject* obj);
};

struct CallbackObject {
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void Invoke() = 0;
};

struct LoaderHost {
    char pad_00[0x78];
    LoaderInfo* loaderInfo;
};

struct ActionEntry {
    char pad_00[0x10];
    DisplayObject* displayObj;
    LoaderHost* host;
    char pad_20[0x40];
    CallbackObject* callback;
};

// src: PC_PDB_2019 0x142250cb0
void ExecuteInitEventCFunc(ActionEntry* ae) {
    LoaderInfo* loaderInfo = ae->host->loaderInfo;
    if (loaderInfo) {
        loaderInfo->ExecuteInitEvent(ae->displayObj);
    }
    if (ae->callback) {
        ae->callback->Invoke();
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142250cb0

// @f4 0x142250ce0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteOpenEvent   as3_obj_display_loader.cpp:333
namespace f4m_142250cf0 {
// src: PC_PDB_2019 0x142250cf0
//
// Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteOpenEvent: when the
// loader already has its loader info, the event is forwarded to it.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			// A reference-counted pointer to an AS3 object.
			template <class T>
			class SPtr
			{
			public:
				T* operator->() const
				{
					return m_pObject;
				}
				operator T*() const
				{
					return m_pObject;
				}

				T* m_pObject;
			};

			namespace Instances
			{
				namespace fl_display
				{
					class LoaderInfo
					{
					public:
						void ExecuteOpenEvent();
					};

					// The inherited half of a display object container.
					class DisplayObjectContainer
					{
					public:
						unsigned char m_reserved[0x78];
					};

					class Loader : public DisplayObjectContainer
					{
					public:
						void ExecuteOpenEvent();

						SPtr<LoaderInfo> pContentLoaderInfo;   // +0x78
					};
				}
			}
		}
	}
}

void Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteOpenEvent()
{
	if (pContentLoaderInfo)
		pContentLoaderInfo->ExecuteOpenEvent();
}
}   // namespace f4m_142250cf0

// @f4 0x142251000
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::ForEachChild_GC   as3_obj_display_bitmap.cpp:142
namespace f4m_142251010 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void fl_events_EventDispatcher_ForEachChild_GC(void);

void fl_display_Bitmap_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  if (*(int64_t *)(argument1 + 0x70) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x70));
  }
  return;
}
}   // namespace f4m_142251010

// @f4 0x142251050
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::ForEachChild_GC   as3_obj_display_displayobject.cpp:1211
namespace f4m_142251060 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void fl_events_EventDispatcher_ForEachChild_GC(void);

void fl_display_DisplayObject_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  return;
}
}   // namespace f4m_142251060

// @f4 0x142251090
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::ForEachChild_GC   as3_obj_display_displayobjectcontainer.cpp:497
namespace f4m_1422510a0 {
// src: PC_PDB_2019 0x1422510a0

namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase;
        class DisplayObjContainer;

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            template <int Stat>
            class RefCountCollector
            {
            public:
                char          m_pad00[0x94];    // +0x00
                unsigned char Flags;            // +0x94
            };

            enum
            {
                CollectorFlag_SkipChildren = 4
            };

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                static void ReleaseCall(RefCountCollector<Stat>* prcc,
                    const RefCountBaseGC<Stat>** ppobj);
            };

            typedef void (*ForEachChildFn)(RefCountCollector<328>*,
                const RefCountBaseGC<328>**);

            namespace Instances
            {
                namespace fl_events
                {
                    class EventDispatcher
                    {
                    protected:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            ForEachChildFn pfnForEach) const;

                    private:
                        char m_padEvent[0x50];  // +0x08
                    };

                    typedef ForEachChildFn ForEachChildFnAlias;
                }
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObjectContainer : public fl_events::EventDispatcher
                    {
                    protected:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            ForEachChildFn pfnForEach) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild58;      // +0x58
                        GFx::DisplayObjContainer*  m_pContainer60;  // +0x60
                        char                       m_pad68[0x08];   // +0x68
                        const RefCountBaseGC<328>* m_pChild70;      // +0x70
                    };
                }
            }
        }

        // The player side object an AS3 display object stands for.
        class DisplayObjectBase
        {
        public:
            // The slot in which this object is registered while it takes part
            // in collection.
            const AS3::RefCountBaseGC<328>** GetGCRef() const
            {
                return (const AS3::RefCountBaseGC<328>**)
                    ((const unsigned int*)this + 2 + (unsigned int)m_gcRefIndex);
            }

            char          m_pad00[0x6b];    // +0x00
            unsigned char m_bCollectable;   // +0x6b
            char          m_pad6c;          // +0x6c
            unsigned char m_gcRefIndex;     // +0x6d
        };

        // The container that holds the child display objects.
        class DisplayObjContainer
        {
        public:
            DisplayObjectBase* GetChildAt(unsigned int index) const;

            unsigned int GetNumChildren() const
            {
                return m_numChildren;
            }

            char         m_pad00[0xe0];     // +0x00
            unsigned int m_numChildren;     // +0xe0
        };
    }
}

extern "C" const char AS3_RefCountBaseGC_DisableCall[];

// Hands the object references this container owns to the collector, after the
// references of the base class, and then walks the child display objects.
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    Scaleform::GFx::AS3::ForEachChildFn pfnForEach) const
{
    typedef Scaleform::GFx::AS3::ForEachChildFn ForEachChildFn;

    fl_events::EventDispatcher::ForEachChild_GC(prcc, pfnForEach);

    if (m_pChild58)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild58);

    if (m_pChild70)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild70);

    Scaleform::GFx::DisplayObjContainer* pcontainer = m_pContainer60;
    if (!pcontainer)
        return;

    unsigned int count = pcontainer->GetNumChildren();
    for (unsigned int i = 0; i < count; ++i)
    {
        Scaleform::GFx::DisplayObjectBase* pchild = pcontainer->GetChildAt(i);

        // Only the children that take part in collection carry a slot.
        Scaleform::GFx::DisplayObjectBase* ptarget =
            (pchild->m_bCollectable & 1) ? pchild : 0;
        if (!ptarget)
            continue;

        const Scaleform::GFx::AS3::RefCountBaseGC<328>** pslot = ptarget->GetGCRef();
        if (!pslot)
            continue;

        if ((prcc->Flags & Scaleform::GFx::AS3::CollectorFlag_SkipChildren) != 0 ||
            (pfnForEach != (ForEachChildFn)(const void*)AS3_RefCountBaseGC_DisableCall &&
             pfnForEach != Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseCall))
        {
            if (*pslot)
                pfnForEach(prcc, pslot);
        }
    }
}
}   // namespace f4m_1422510a0

// @f4 0x142251170
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::ForEachChild_GC   as3_obj_display_movieclip.cpp:897
namespace f4m_142251180 {
// src: PC_PDB_2019 0x142251180
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC;
template <int Stat> class RefCountCollector;

class Value
{
public:
    enum KindType { kNamespace = 10 };
    unsigned int Flags;
    char pad04[4];
    void* Bonus;
    char value[0x18];
    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsGarbageCollectable() const { return GetKind() > kNamespace && !IsWeakRef(); }
};

void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& v, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

namespace Instances { namespace fl_display {

class MovieClip
{
public:
    class FrameScript
    {
    public:
        void* pData;
        unsigned short Count;      // +0x08
        unsigned short BitCount;   // +0x0a

        const Value* GetValues() const { return (const Value*)((char*)pData + ((BitCount + 31) / 32) * 4); }
        void ForEachChild_GC(RefCountCollector<328>* prcc, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;
    };
};

void MovieClip::FrameScript::ForEachChild_GC(RefCountCollector<328>* prcc, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const
{
    if (pData)
    {
        const Value* values = GetValues();
        for (unsigned int i = 0; i < Count; ++i)
        {
            const Value& v = values[i];
            if (v.IsGarbageCollectable())
                ForEachChild_GC_Internal(prcc, v, op);
        }
    }
}

} }
} } }
}   // namespace f4m_142251180

// @f4 0x142251210
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::ForEachChild_GC   as3_obj_display_interactiveobject.cpp:192
namespace f4m_142251220 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void fl_events_EventDispatcher_ForEachChild_GC(void);

void fl_display_InteractiveObject_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  if (*(int64_t *)(argument1 + 0x70) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x70));
  }
  return;
}
}   // namespace f4m_142251220

// @f4 0x142251260
// Scaleform::GFx::AS3::Instances::fl_display::Loader::ForEachChild_GC   as3_obj_display_loader.cpp:206
namespace f4m_142251270 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void fl_display_DisplayObjectContainer_ForEachChild_GC(void);

void fl_display_Loader_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  fl_display_DisplayObjectContainer_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x78) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));
  }
  return;
}
}   // namespace f4m_142251270

// @f4 0x1422512a0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::ForEachChild_GC   as3_obj_display_loaderinfo.cpp:431
namespace f4m_1422512b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void fl_events_EventDispatcher_ForEachChild_GC(void);

void fl_display_LoaderInfo_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x60) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x60));
  }
  if (*(int64_t *)(argument1 + 0x68) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x68));
  }
  return;
}
}   // namespace f4m_1422512b0

// @f4 0x1422512f0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::ForEachChild_GC   as3_obj_display_movieclip.cpp:909
namespace f4m_142251300 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void fl_display_DisplayObjectContainer_ForEachChild_GC(void);
extern void MovieClip_FrameScript_ForEachChild_GC(uint64_t, uint64_t, uint64_t);

void fl_display_MovieClip_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  fl_display_DisplayObjectContainer_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x78) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));
  }
  MovieClip_FrameScript_ForEachChild_GC((uint64_t)(argument1 + 0x80), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_142251300

// @f4 0x142251340
// Scaleform::GFx::AS3::Instances::fl_display::Shape::ForEachChild_GC   as3_obj_display_shape.cpp:80
namespace f4m_142251350 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void fl_events_EventDispatcher_ForEachChild_GC(void);

void fl_display_Shape_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x58) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x58));
  }
  if (*(int64_t *)(argument1 + 0x70) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x70));
  }
  return;
}
}   // namespace f4m_142251350

// @f4 0x142251390
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::ForEachChild_GC   as3_obj_display_sprite.cpp:375
namespace f4m_1422513a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void fl_display_DisplayObjectContainer_ForEachChild_GC(void);

void fl_display_Sprite_ForEachChild_GC(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  fl_display_DisplayObjectContainer_ForEachChild_GC();
  if (*(int64_t *)(argument1 + 0x78) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));
  }
  return;
}
}   // namespace f4m_1422513a0

// @f4 0x142251520
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Get   as3_obj_display_movieclip.cpp:866
namespace f4m_142251530 {
// src: PC_PDB_2019 0x142251530 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (LowerBoundSized)
        // the first position in a sorted run whose element is not less than the key
        template <class Items, class Key>
        unsigned __int64 LowerBoundSized(const Items& items, unsigned __int64 count, const Key& key)
        {
            __int64 first = 0;
            __int64 remaining = count;
            while (remaining > 0)
            {
                __int64 half = remaining >> 1;
                __int64 middle = first + half;
                if (items[middle] < key)
                {
                    first = middle + 1;
                    remaining = remaining - half - 1;
                }
                else
                {
                    remaining = half;
                }
            }
            return first;
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (members, unions, copy constructor, destructor, kind helpers, reference helpers, GetUndefined)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                // the value slot is two 8-byte halves
                struct VStruct
                {
                    uint64_t unknown000;
                    uint64_t unknown008;
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        other.AddRef();
                    }
                }
                ~Value() { Release(); }

                static const Value& GetUndefined();

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        AddRefWeakRef();
                    }
                    else
                    {
                        AddRefInternal();
                    }
                }

                void AddRefWeakRef() const;
                void AddRefInternal() const;
                void ReleaseWeakRef();
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (nested FrameScript with members, GetDescs, Get; Descr with members, constructor, operator<)
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            struct Descr
                            {
                                Descr(unsigned int frame, const Value& method) : Method(method), Frame(frame) {}

                                bool operator<(const Descr& other) const { return Frame < other.Frame; }

                                Value Method;
                                unsigned int Frame;
                            };

                            // the descriptors follow the frame bit set, which is padded to whole 32-bit words
                            Descr* GetDescs() const { return reinterpret_cast<Descr*>(pData + (FrameCnt + 31) / 32 * 4); }

                            const Descr* Get(unsigned int frameNum);

                            unsigned char* pData;
                            unsigned short DescrCnt;
                            unsigned short FrameCnt;
                        };
                    };

                    const MovieClip::FrameScript::Descr* MovieClip::FrameScript::Get(unsigned int frameNum)
                    {
                        // one bit per frame says whether the frame has a script; the scripts are sorted by frame
                        if (frameNum < FrameCnt && (pData[frameNum >> 3] & (1 << (frameNum & 7))))
                        {
                            const Descr* descs = GetDescs();
                            unsigned __int64 index = Alg::LowerBoundSized(descs, DescrCnt, Descr(frameNum, Value::GetUndefined()));
                            if (descs[index].Frame == frameNum)
                            {
                                return &descs[index];
                            }
                        }
                        return 0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142251530

// @f4 0x1422517f0
// Scaleform::GFx::AS3::Classes::fl_display::BlendMode::GetBlendMode   as3_obj_display_blendmode.cpp:55
namespace f4m_142251800 {
// src: blend mode name strings
int GetBlendMode(const char*** self)
{
    const char* name = **self;
    int mode = 0;
    if (strcmp(name, "normal") == 0)
        mode = 1;
    else if (strcmp(name, "add") == 0)
        mode = 8;
    else if (strcmp(name, "alpha") == 0)
        mode = 11;
    else if (strcmp(name, "multiply") == 0)
        mode = 3;
    else if (strcmp(name, "subtract") == 0)
        mode = 9;
    else if (strcmp(name, "layer") == 0)
        mode = 2;
    else if (strcmp(name, "screen") == 0)
        mode = 4;
    else if (strcmp(name, "lighten") == 0)
        mode = 5;
    else if (strcmp(name, "darken") == 0)
        mode = 6;
    else if (strcmp(name, "difference") == 0)
        mode = 7;
    else if (strcmp(name, "invert") == 0)
        mode = 10;
    else if (strcmp(name, "erase") == 0)
        mode = 12;
    else if (strcmp(name, "overlay") == 0)
        mode = 13;
    else if (strcmp(name, "hardlight") == 0)
        mode = 14;
    return mode;
}
}   // namespace f4m_142251800

// @f4 0x142251c40
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::GetFrameScript   as3_obj_display_movieclip.cpp:921
namespace f4m_142251c50 {
struct Node_142251c50
{
    uint32_t flags;          
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;             
};

void* MovieClip_FrameScript_Get(void* base);
void AS3_Value_Assign_2(void* target, Node_142251c50* node);

bool fl_display_MovieClip_GetFrameScript(void* base, void* unused, void* target)
{
    Node_142251c50* node = static_cast<Node_142251c50*>(MovieClip_FrameScript_Get(static_cast<char*>(base) + 0x80));
    if (node != 0)
    {
        int kind = node->flags & 0x1f;
        if (kind < 0xc)
        {
            if ((uint32_t)(kind - 5) > 2)
                return false;
        }
        if ((uint32_t)(kind - 0xc) <= 3 || kind == 0xa)
        {
            if (node->unk10 == 0)
                return false;
        }
        AS3_Value_Assign_2(target, node);
        return true;
    }
    return false;
}
}   // namespace f4m_142251c50

// @f4 0x142251f30
// Scaleform::GFx::AS3::AS3Vectoruint_DIPixelProvider::GetLength   as3_obj_display_bitmapdata.cpp:86
namespace f4m_142251f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void fl_vec_Vector_uint_lengthGet(void*, void*);

int AS3_AS3Vectoruint_DIPixelProvider_GetLength(Object* apArg1)
{
    int tmp;
    fl_vec_Vector_uint_lengthGet(apArg1->m10, &tmp);
    return tmp;
}
}   // namespace f4m_142251f40

// @f4 0x142252240
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::GetSceneInfo   as3_obj_display_movieclip.cpp:644
namespace f4m_142252250 {
namespace Scaleform {
namespace GFx {

namespace MovieDataDef {
struct SceneInfo
{
    uint8_t pad0[0x10];
    uint32_t Offset;
    uint32_t NumFrames;
    uint8_t pad18[0x20];
};
}

namespace AS3 {
namespace Instances {
namespace fl_display {

struct LoadTaskData
{
    uint8_t pad0[0x40];
};

struct MovieClip
{
    uint8_t pad0[0x60];
    void* sub60;

    const MovieDataDef::SceneInfo* GetSceneInfo(unsigned int frameNumber) const;
};

}
}
}
}
}

extern "C" Scaleform::GFx::MovieDataDef::SceneInfo* MovieDataDef_LoadTaskData_GetScenes(Scaleform::GFx::AS3::Instances::fl_display::LoadTaskData* task, uint64_t* cnt);

// src: PC_PDB_2019 0x142252250
const Scaleform::GFx::MovieDataDef::SceneInfo* Scaleform::GFx::AS3::Instances::fl_display::MovieClip::GetSceneInfo(unsigned int frameNumber) const
{
    void** sub = *(void***)((uint8_t*)this + 0x60);
    void* taskObj = *(void**)((uint8_t*)sub + 0x110);
    void*** taskVtbl = (void***)taskObj;
    int state = ((int (*)(void*))(*taskVtbl)[4])(taskObj);
    if (state == 2)
    {
        uint64_t cnt = 0;
        void*** subVtbl = (void***)sub;
        void* movieData = ((void* (*)(void*))(*subVtbl)[66])(sub);
        void* holder = *(void**)((uint8_t*)movieData + 0x38);
        void* data = *(void**)((uint8_t*)holder + 0x18);
        void* task = *(void**)((uint8_t*)data + 0x40);
        Scaleform::GFx::MovieDataDef::SceneInfo* scenes = MovieDataDef_LoadTaskData_GetScenes((LoadTaskData*)task, &cnt);

        if (cnt)
        {
            uint64_t index = 0;
            uint32_t* fields = (uint32_t*)((uint8_t*)scenes + 0x10);
            do
            {
                uint32_t offset = fields[0];
                if (frameNumber >= offset)
                {
                    uint32_t end = fields[1] + offset;
                    if (frameNumber < end)
                        return scenes + index;
                }
                ++index;
                fields = (uint32_t*)((uint8_t*)fields + 0x38);
            } while (index < cnt);
        }
    }
    return nullptr;
}
}   // namespace f4m_142252250

// @f4 0x1422522f0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::GetSceneInfoByName   as3_obj_display_movieclip.cpp:669
namespace f4m_142252300 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            int RefCount;
            char Data[1];
        };

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringDH : public String
    {
    public:
        void* pHeap;
    };

    namespace GFx
    {
        struct ASStringNode
        {
            const char* pData;
        };

        class ASString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        class MovieDataDef
        {
        public:
            struct SceneInfo
            {
                StringDH Name;
                unsigned long Offset;
                unsigned long NumFrames;
                void* Labels[4];
            };

            class LoadTaskData
            {
            public:
                // GetScenes: unnamed in the symbol map
                SceneInfo* MovieDataDef_LoadTaskData_GetScenes(UPInt* count) const;
            };

            void* unk00[8];
            LoadTaskData* pData;
        };

        // stand-in: the movie def keeps its data def at 0x18
        class MovieDefBindData
        {
        public:
            void* unk00[3];
            MovieDataDef* pDataDef;
        };

        class MovieDefImpl
        {
        public:
            MovieDataDef* GetDataDef() const { return pBindData->pDataDef; }

            void* unk00[7];
            MovieDefBindData* pBindData;
        };

        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Sprite = 2
            };

            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual CharacterDefType GetType() const;
        };

        class Sprite
        {
        public:
                virtual void vf000();
                virtual void vf008();
                virtual void vf010();
                virtual void vf018();
                virtual void vf020();
                virtual void vf028();
                virtual void vf030();
                virtual void vf038();
                virtual void vf040();
                virtual void vf048();
                virtual void vf050();
                virtual void vf058();
                virtual void vf060();
                virtual void vf068();
                virtual void vf070();
                virtual void vf078();
                virtual void vf080();
                virtual void vf088();
                virtual void vf090();
                virtual void vf098();
                virtual void vf0a0();
                virtual void vf0a8();
                virtual void vf0b0();
                virtual void vf0b8();
                virtual void vf0c0();
                virtual void vf0c8();
                virtual void vf0d0();
                virtual void vf0d8();
                virtual void vf0e0();
                virtual void vf0e8();
                virtual void vf0f0();
                virtual void vf0f8();
                virtual void vf100();
                virtual void vf108();
                virtual void vf110();
                virtual void vf118();
                virtual void vf120();
                virtual void vf128();
                virtual void vf130();
                virtual void vf138();
                virtual void vf140();
                virtual void vf148();
                virtual void vf150();
                virtual void vf158();
                virtual void vf160();
                virtual void vf168();
                virtual void vf170();
                virtual void vf178();
                virtual void vf180();
                virtual void vf188();
                virtual void vf190();
                virtual void vf198();
                virtual void vf1a0();
                virtual void vf1a8();
                virtual void vf1b0();
                virtual void vf1b8();
                virtual void vf1c0();
                virtual void vf1c8();
                virtual void vf1d0();
                virtual void vf1d8();
                virtual void vf1e0();
                virtual void vf1e8();
                virtual void vf1f0();
                virtual void vf1f8();
                virtual void vf200();
                virtual void vf208();
                virtual MovieDefImpl* GetResourceMovieDef() const;

                CharacterDef* GetDef() const { return pDef; }

                void* unk08[33];
                CharacterDef* pDef;
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl_display
                {
                    // stand-in: the display object is at 0x60
                    class MovieClip
                    {
                    public:
                        Sprite* GetSprite() const { return pDispObj; }
                        const MovieDataDef::SceneInfo* GetSceneInfoByName(const ASString& name) const;

                        void* unk00[12];
                        Sprite* pDispObj;
                    };

                    // src: PC_PDB_2019 0x142252300
                    const MovieDataDef::SceneInfo* MovieClip::GetSceneInfoByName(const ASString& name) const
                    {
                        Sprite* spr = GetSprite();
                        if (spr->GetDef()->GetType() == CharacterDef::Sprite)
                        {
                            UPInt cnt = 0;
                            MovieDataDef::LoadTaskData* pdata = spr->GetResourceMovieDef()->GetDataDef()->pData;
                            const MovieDataDef::SceneInfo* scenes = pdata->MovieDataDef_LoadTaskData_GetScenes(&cnt);
                            for (UPInt i = 0; i < cnt; ++i)
                            {
                                if (strcmp(name.ToCStr(), scenes[i].Name.ToCStr()) == 0)
                                    return &scenes[i];
                            }
                        }
                        return NULL;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142252300

// @f4 0x142252880
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::HasFrameScript   as3_obj_display_movieclip.cpp:916
namespace f4m_142252890 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned short m88; // +0x88
};


bool fl_display_MovieClip_HasFrameScript(Object* apArg1)
{
    return (apArg1->m88 != 0);
}
}   // namespace f4m_142252890

// @f4 0x1422528a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::HasLoaderInfo   as3_obj_display_displayobject.cpp:1206
namespace f4m_1422528b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};


bool fl_display_DisplayObject_HasLoaderInfo(Object* apArg1)
{
    return (apArg1->m58 != 0);
}
}   // namespace f4m_1422528b0

// @f4 0x142252a10
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::InitInstance   as3_obj_display_simplebutton.cpp:278
namespace f4m_142252a20 {
void fl_display_SimpleButton_CreateStageObject(void* self);

void fl_display_SimpleButton_InitInstance(void* self, uint8_t flag)
{
    if (flag)
        return;
    fl_display_SimpleButton_CreateStageObject(self);
}
}   // namespace f4m_142252a20

// @f4 0x142252a20
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::InitInstance   as3_obj_display_sprite.cpp:350
namespace f4m_142252a30 {
typedef uint64_t (*Callback1R)(uint64_t);
extern void AS3_MovieRoot_AddScriptableMovieClip(uint64_t, uint64_t);
extern uint64_t AS3_AvmDisplayObj_GetAS3Root(uint64_t);
extern void fl_display_Sprite_CreateStageObject(void);

void fl_display_Sprite_InitInstance(int64_t *argument1,char argument2)
{
  int64_t value1;
  char value2;
  uint64_t value3;

  if (argument2 == '\0') {
    fl_display_Sprite_CreateStageObject();
    value1 = argument1[0xc];
    value3 = AS3_AvmDisplayObj_GetAS3Root((uint64_t)(value1 + (uint64_t)*(uint8_t *)(value1 + 0x6d) * 4));
    AS3_MovieRoot_AddScriptableMovieClip((uint64_t)(value3), (uint64_t)(value1));
  }
  value2 = (char)(((Callback1R)(*(uint64_t *)(*argument1 + 0xb8)))((uint64_t)(argument1)));
  if (value2 != '\0') {
    *(uint16_t *)(argument1[0xc] + 0x6a) = *(uint16_t *)(argument1[0xc] + 0x6a) | 0x800;
  }
  return;
}
}   // namespace f4m_142252a30

// @f4 0x142252b40
// Scaleform::GFx::AS3::IsSprite   as3_object.h:464
namespace f4m_142252b50 {
bool GFx_AS3_IsSprite(uint32_t value)
{
    return value - 0x19 <= 1;
}
}   // namespace f4m_142252b50

// @f4 0x142252b80
// Scaleform::GFx::AS3::InstanceTraits::fl_display::AVM1Movie::MakeInstance   as3_obj_display_avm1movie.h:106
namespace f4m_142252b90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb2c0[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_display_DisplayObject_ctor(Object2*, void*);

void* fl_display_AVM1Movie_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_display_DisplayObject_ctor(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142edb2c0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142252b90

// @f4 0x142252c40
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Bitmap::MakeInstance   as3_obj_display_bitmap.h:196
namespace f4m_142252c50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* fl_display_Bitmap_MakeInstance(void* apArg2) throw();
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68u];
    void* m70; // +0x70
    int m78; // +0x78
    unsigned char m7c; // +0x7c
};

extern bool DAT_142edb5d0[];
Object2* AS3_Traits_Alloc(void*, void*) throw();
void fl_display_DisplayObject_ctor(Object2*, void*) throw();
void* Object::fl_display_Bitmap_MakeInstance(void* apArg2)
{
    Object2* __restrict result = AS3_Traits_Alloc(apArg2, apArg2);
    if (nullptr != result)
    {
        fl_display_DisplayObject_ctor(result, apArg2);
        (&this->m0)[0] = result;
        result->m0 = DAT_142edb5d0;
        (&result->m70)[0] = 0;
        result->m78 = 0;
        result->m7c = 1;
        return this;
    }
    this->m0 = result;
    return this;
}
}   // namespace f4m_142252c50

// @f4 0x142252cc0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::BitmapData::MakeInstance   as3_obj_display_bitmapdata.h:410
namespace f4m_142252cd0 {
extern "C" const void* const DAT_142edb450[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_display
{
class BitmapData : public fl::Object
{
public:
    explicit BitmapData(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = DAT_142edb450;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
        bool* flag = &flag60;
        *flag = 1;
        field64 = 0;
    }

private:
    double x;
    double y;
    double z;
    double w;
    bool flag60;
    int field64;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class BitmapData : public fl::Object
{
public:
    static Pickable<Instances::fl_display::BitmapData> MakeInstance(BitmapData& t);
};

// src: PC_PDB_2019 0x142252cd0
Pickable<Instances::fl_display::BitmapData> BitmapData::MakeInstance(BitmapData& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::BitmapData>(
        storage ? new (storage) Instances::fl_display::BitmapData(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142252cd0

// @f4 0x142252d90
// Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer::MakeInstance   as3_obj_display_displayobjectcontainer.h:257
namespace f4m_142252da0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edbe60[];
Object* AS3_Traits_Alloc(void*, void*);
void fl_display_DisplayObject_ctor(Object*, void*);

void* fl_display_DisplayObjectContainer_MakeInstance(Object2* apArg1, void* apArg2)
{
    Object* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_display_DisplayObject_ctor(result, apArg2);
        result->m70 = 0;
        result->m0 = DAT_142edbe60;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142252da0

// @f4 0x142252e10
// Scaleform::GFx::AS3::InstanceTraits::fl_display::FrameLabel::MakeInstance   as3_obj_display_framelabel.h:152
namespace f4m_142252e20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object3* m28;
    uint8_t pad30[0x10];
    unsigned int m40;
    uint8_t pad44[0x4];
    void* m48;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10;
};

struct Object5
{
    uint8_t pad0[0x208];
    Object6* m208;
};

struct Object6
{
    uint8_t pad0[0x40];
    uint8_t m40;
};

struct Object7
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142edc9b0[];
Object* AS3_Traits_Alloc(void*, void*);
void fl_Object_ctor_3(Object*, void*);

void* fl_display_FrameLabel_MakeInstance(Object2* __restrict apArg1, void* apArg2)
{
    Object* result = (Object*)AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg2);
        Object3* value3 = result->m28;
        result->m40 = 0xffffffff;
        apArg1->m0 = result;
        result->m0 = DAT_142edc9b0;
        unsigned char* hoist0 = &value3->m80->m10->m208->m40;
        result->m48 = hoist0;
        Object7* sub = (Object7*)hoist0;
        ++(&sub->m18)[0];
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142252e20

// @f4 0x142252f20
// Scaleform::GFx::AS3::InstanceTraits::fl_display::GraphicsPath::MakeInstance   as3_obj_display_graphicspath.h:187
namespace f4m_142252f30 {
extern "C" const void* const DAT_142edd1a0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    volatile int RefCount;
};

class ASStringManager
{
public:
    __declspec(nothrow) ASStringNode* CreateStringNode(const char* str);
};

namespace AS3
{
class MovieRoot
{
public:
    char rootState[0x208];
    ASStringManager* pStringMgr;
};

class VM
{
public:
    char vmState[0x10];
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_display { class GraphicsPath; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class GraphicsPath : public fl::Object
{
public:
    static Pickable<Instances::fl_display::GraphicsPath> MakeInstance(GraphicsPath& t);
};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) Object(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_display
{
class GraphicsPath : public fl::Object
{
public:
    __forceinline explicit GraphicsPath(InstanceTraits::Traits& traits) : Object(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = DAT_142edd1a0;
        field40 = 0;
        field48 = 0;
        ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
        ASStringNode* node = mgr->CreateStringNode("evenOdd");
        field50 = node;
        ++node->RefCount;
    }

private:
    __int64 field40;
    __int64 field48;
    ASStringNode* field50;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x142252f30
Pickable<Instances::fl_display::GraphicsPath> GraphicsPath::MakeInstance(GraphicsPath& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::GraphicsPath>(
        storage ? new (storage) Instances::fl_display::GraphicsPath(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142252f30

// @f4 0x142252fc0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject::MakeInstance   as3_obj_display_interactiveobject.h:224
namespace f4m_142252fd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

extern unsigned char DAT_142edb760[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_display_DisplayObject_ctor(Object2*, void*);

void* fl_display_InteractiveObject_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_display_DisplayObject_ctor(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142edb760;
        result->m70 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142252fd0

// @f4 0x142253040
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Loader::MakeInstance   as3_obj_display_loader.h:219
namespace f4m_142253050 {
extern "C" const void* const DAT_142edbff0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class Loader : public DisplayObject
{
public:
    explicit Loader(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        ((const void**)this)[0] = DAT_142edbff0;
        field78 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class Loader : public DisplayObjectContainer
{
public:
    static Pickable<Instances::fl_display::Loader> MakeInstance(Loader& t);
};

// src: PC_PDB_2019 0x142253050
Pickable<Instances::fl_display::Loader> Loader::MakeInstance(Loader& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::Loader>(
        storage ? new (storage) Instances::fl_display::Loader(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142253050

// @f4 0x142253150
// Scaleform::GFx::AS3::InstanceTraits::fl_display::MorphShape::MakeInstance   as3_obj_display_morphshape.h:106
namespace f4m_142253160 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edda30[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_display_DisplayObject_ctor(Object2*, void*);

void* fl_display_MorphShape_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_display_DisplayObject_ctor(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142edda30;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142253160

// @f4 0x1422531c0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::MovieClip::MakeInstance   as3_obj_display_movieclip.h:328
namespace f4m_1422531d0 {
extern "C" const void* const DAT_142eddd60[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
class Sprite : public DisplayObjectContainer {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class MovieClip : public DisplayObject
{
public:
    explicit MovieClip(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        field78 = 0;
        ((const void**)this)[0] = DAT_142eddd60;
        field80 = 0;
        field88 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
    __int64 field80;
    int field88;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class MovieClip : public Sprite
{
public:
    static Pickable<Instances::fl_display::MovieClip> MakeInstance(MovieClip& t);
};

// src: PC_PDB_2019 0x1422531d0
Pickable<Instances::fl_display::MovieClip> MovieClip::MakeInstance(MovieClip& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::MovieClip>(
        storage ? new (storage) Instances::fl_display::MovieClip(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1422531d0

// @f4 0x142253240
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Scene::MakeInstance   as3_obj_display_scene.h:153
namespace f4m_142253250 {
extern "C" const void* const DAT_142eddf00[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_display
{
class Scene : public fl::Object
{
public:
    explicit Scene(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = DAT_142eddf00;
        x = 0.0;
        y = 0.0;
    }

private:
    double x;
    double y;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class Scene : public fl::Object
{
public:
    static Pickable<Instances::fl_display::Scene> MakeInstance(Scene& t);
};

// src: PC_PDB_2019 0x142253250
Pickable<Instances::fl_display::Scene> Scene::MakeInstance(Scene& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::Scene>(
        storage ? new (storage) Instances::fl_display::Scene(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142253250

// @f4 0x1422532b0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Shape::MakeInstance   as3_obj_display_shape.h:131
namespace f4m_1422532c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

extern unsigned char DAT_142ede1f0[];
Object2* AS3_Traits_Alloc(void*, void*);
void fl_display_DisplayObject_ctor(Object2*, void*);

void* fl_display_Shape_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_display_DisplayObject_ctor(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ede1f0;
        result->m70 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422532c0

// @f4 0x142253330
// Scaleform::GFx::AS3::InstanceTraits::fl_display::SimpleButton::MakeInstance   as3_obj_display_simplebutton.h:229
namespace f4m_142253340 {
extern "C" const void* const DAT_142ede380[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
class Sprite : public DisplayObjectContainer {};
class InteractiveObject : public DisplayObjectContainer {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class SimpleButton : public DisplayObject
{
public:
    explicit SimpleButton(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        ((const void**)this)[0] = DAT_142ede380;
        field78 = 0;
        field80 = 0;
        field88 = 0;
        field90 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
    __int64 field80;
    __int64 field88;
    __int64 field90;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class SimpleButton : public InteractiveObject
{
public:
    static Pickable<Instances::fl_display::SimpleButton> MakeInstance(SimpleButton& t);
};

// src: PC_PDB_2019 0x142253340
Pickable<Instances::fl_display::SimpleButton> SimpleButton::MakeInstance(SimpleButton& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::SimpleButton>(
        storage ? new (storage) Instances::fl_display::SimpleButton(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142253340

// @f4 0x1422533c0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite::MakeInstance   as3_obj_display_sprite.h:238
namespace f4m_1422533d0 {
extern "C" const void* const DAT_142eddbc0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class Loader : public DisplayObject
{
public:
    explicit Loader(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        ((const void**)this)[0] = DAT_142eddbc0;
        field78 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class Loader : public DisplayObjectContainer
{
public:
    static Pickable<Instances::fl_display::Loader> fl_display_Sprite_MakeInstance(Loader& t);
};

// src: PC_PDB_2019 0x142253050
Pickable<Instances::fl_display::Loader> Loader::fl_display_Sprite_MakeInstance(Loader& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::Loader>(
        storage ? new (storage) Instances::fl_display::Loader(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1422533d0

// @f4 0x142253430
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Stage::MakeInstance   as3_obj_display_stage.h:501
namespace f4m_142253440 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc180[];
Object* AS3_Traits_Alloc(void*, void*);
void fl_display_DisplayObject_ctor(Object*, void*);

void* fl_display_Stage_MakeInstance(Object2* apArg1, void* apArg2)
{
    Object* result = AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        fl_display_DisplayObject_ctor(result, apArg2);
        result->m70 = 0;
        result->m0 = DAT_142edc180;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142253440

// @f4 0x1422534b0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::AVM1Movie::MakeObject   as3_obj_display_avm1movie.cpp:61
namespace f4m_1422534c0 {
extern unsigned char DAT_142edb2c0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_display_DisplayObject_ctor(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_display_AVM1Movie_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_display_DisplayObject_ctor(created, source);
        created->unknown000 = DAT_142edb2c0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1422534c0

// @f4 0x142253510
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Bitmap::MakeObject   as3_obj_display_bitmap.cpp:303
namespace f4m_142253520 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    int m78; // +0x78
    unsigned char m7c; // +0x7c
};

extern unsigned char DAT_142edb5d0[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_display_DisplayObject_ctor(Object*, void*);

void fl_display_Bitmap_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        fl_display_DisplayObject_ctor(result, apArg3);
        result->m0 = DAT_142edb5d0;
        (&result->m70)[0] = 0;
        result->m78 = 0;
        result->m7c = 1;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    AS3_Value_Pick(apArg2, value4);
}
}   // namespace f4m_142253520

// @f4 0x142253580
// Scaleform::GFx::AS3::InstanceTraits::fl_display::BitmapData::MakeObject   as3_obj_display_bitmapdata.cpp:1392
namespace f4m_142253590 {
// src: PC_PDB_2019 0x142253590 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142edb450[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void AS3_Value_Pick(uint8_t*, uint8_t*);
void fl_Object_ctor_3(uint8_t*, uint8_t*);

void fl_display_BitmapData_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        fl_Object_ctor_3(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142edb450;
        *(uint64_t*)(r0 + 0x40) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x48) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x50) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x58) = (uint64_t)0;
        ((uint8_t*)(r0 + 0x60))[0] = (uint8_t)0x1;
        *(uint32_t*)(r0 + 0x64) = 0;
        v0 = 0;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    AS3_Value_Pick(a1, v1);
}
}   // namespace f4m_142253590

// @f4 0x142253600
// Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObject::MakeObject   as3_obj_display_displayobject.cpp:1397
namespace f4m_142253610 {
void* AS3_Traits_Alloc(void* object);
void* fl_display_DisplayObject_ctor(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_display_DisplayObject_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_display_DisplayObject_ctor(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_142253610

// @f4 0x142253640
// Scaleform::GFx::AS3::InstanceTraits::fl_display::DisplayObjectContainer::MakeObject   as3_obj_display_displayobjectcontainer.cpp:588
namespace f4m_142253650 {
extern uint8_t DAT_142edbe60;

void* AS3_Traits_Alloc(void* arg);
void* fl_display_DisplayObject_ctor(void*,void*);
void AS3_Value_Pick(void* target, void* object);

void fl_display_DisplayObjectContainer_MakeObject(void* target, void* arg1, void* arg2)
{
    void* object = AS3_Traits_Alloc(arg2);
    if (object != 0)
    {
        fl_display_DisplayObject_ctor(object, arg2);
        *(void**)((uint8_t*)object + 0x70) = 0;
        *(void**)object = &DAT_142edbe60;
    }
    else
    {
        object = 0;
    }
    AS3_Value_Pick(arg1, object);
}
}   // namespace f4m_142253650

// @f4 0x1422536a0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::FrameLabel::MakeObject   as3_obj_display_framelabel.cpp:92
namespace f4m_1422536b0 {
extern uint8_t DAT_142edc9b0;

struct Counted_1422536b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint32_t counter;                
};

struct Owner_1422536b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    Counted_1422536b0 counted;       
};

struct LevelC_1422536b0
{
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
    uint64_t unk168;                 
    uint64_t unk170;                 
    uint64_t unk178;                 
    uint64_t unk180;                 
    uint64_t unk188;                 
    uint64_t unk190;                 
    uint64_t unk198;                 
    uint64_t unk1A0;                 
    uint64_t unk1A8;                 
    uint64_t unk1B0;                 
    uint64_t unk1B8;                 
    uint64_t unk1C0;                 
    uint64_t unk1C8;                 
    uint64_t unk1D0;                 
    uint64_t unk1D8;                 
    uint64_t unk1E0;                 
    uint64_t unk1E8;                 
    uint64_t unk1F0;                 
    uint64_t unk1F8;                 
    uint64_t unk200;                 
    Owner_1422536b0* field208;       
};

struct LevelB_1422536b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    LevelC_1422536b0* field10;       
};

struct LevelA_1422536b0
{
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
    LevelB_1422536b0* field80;       
};

struct Object_1422536b0
{
    void* vtable;                    
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    LevelA_1422536b0* unk28;         
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint32_t status;                 
    uint32_t unk44;                  
    Counted_1422536b0* unk48;        
};
void* AS3_Traits_Alloc(void*);
void fl_Object_ctor_3(Object_1422536b0* object, void* tag);
void AS3_Value_Pick(void* output, void* object);

void fl_display_FrameLabel_MakeObject(void* self, void* output, void* tag)
{
    Object_1422536b0* object = reinterpret_cast<Object_1422536b0*>(AS3_Traits_Alloc(tag));
    void* result;

    if (object != 0)
    {
        fl_Object_ctor_3(object, tag);
        object->status = -1;
        object->vtable = &DAT_142edc9b0;

        LevelA_1422536b0* a = object->unk28;
        LevelB_1422536b0* b = a->field80;
        LevelC_1422536b0* c = b->field10;
        Owner_1422536b0* owner = c->field208;
        Counted_1422536b0* counted = &owner->counted;

        object->unk48 = counted;
        ++counted->counter;

        result = object;
    }
    else
    {
        result = 0;
    }

    AS3_Value_Pick(output, result);
}
}   // namespace f4m_1422536b0

// @f4 0x142253720
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Graphics::MakeObject   as3_obj_display_graphics.cpp:934
namespace f4m_142253730 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142edcc70[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void fl_Object_ctor_3(Object*, void*);

void fl_display_Graphics_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m0 = DAT_142edcc70;
        (&result->m40)[0] = 0;
        result->m48 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    AS3_Value_Pick(apArg2, value4);
}
}   // namespace f4m_142253730

// @f4 0x142253790
// Scaleform::GFx::AS3::InstanceTraits::fl_display::GraphicsPath::MakeObject   as3_obj_display_graphicspath.cpp:211
namespace f4m_1422537a0 {
// src: PC_PDB_2019 0x1422537a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ebe638[];
extern uint8_t DAT_142edd1a0[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
uint8_t* GFx_ASStringManager_CreateStringNode(uint8_t*, uint8_t*);
void AS3_Value_Pick(uint8_t*, uint8_t*);
void fl_Object_ctor_3(uint8_t*, uint8_t*);

void fl_display_GraphicsPath_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        fl_Object_ctor_3(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142edd1a0;
        ((uint64_t*)(r0 + 0x40))[0] = (uint64_t)0;
        *(uint64_t*)(r0 + 0x48) = (uint64_t)0;
        t1 = ((uint64_t*)(r0 + 0x28))[0];
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x208);
        r5 = GFx_ASStringManager_CreateStringNode((uint8_t*)t4, DAT_142ebe638);
        *(uint64_t*)(r0 + 0x50) = (uint64_t)r5;
        *(uint32_t*)(r5 + 0x18) = (*(uint32_t*)(r5 + 0x18) + 1);
        v0 = r5;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    AS3_Value_Pick(a1, v1);
}
}   // namespace f4m_1422537a0

// @f4 0x142253830
// Scaleform::GFx::AS3::InstanceTraits::fl_display::InteractiveObject::MakeObject   as3_obj_display_interactiveobject.cpp:248
namespace f4m_142253840 {
extern uint8_t DAT_142edb760;

struct Object_142253840
{
    void* unk00;             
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
};
void* AS3_Traits_Alloc(void*);
void* fl_display_DisplayObject_ctor(void*, void*);
void AS3_Value_Pick(void*, void*);

void fl_display_InteractiveObject_MakeObject(void* unused, void* container, void* type)
{
    Object_142253840* object = reinterpret_cast<Object_142253840*>(AS3_Traits_Alloc(type));
    if (object != 0)
    {
        fl_display_DisplayObject_ctor(object, type);
        void** slot = &object->unk00;
        *slot = &DAT_142edb760;
        object->unk70 = 0;
    }
    else
    {
        object = 0;
    }
    AS3_Value_Pick(container, object);
}
}   // namespace f4m_142253840

// @f4 0x142253890
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Loader::MakeObject   as3_obj_display_loader.cpp:386
namespace f4m_1422538a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    void* m78; // +0x78
};

extern unsigned char DAT_142edbff0[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void* fl_display_DisplayObject_ctor(Object*, void*);

void fl_display_Loader_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value4;
    if (result)
    {
        fl_display_DisplayObject_ctor(result, apArg3);
        result->m70 = 0;
        (&result->m0)[0] = DAT_142edbff0;
        (&result->m78)[0] = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    AS3_Value_Pick(apArg2, value4);
}
}   // namespace f4m_1422538a0

// @f4 0x142253900
// Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo::MakeObject   as3_obj_display_loaderinfo.cpp:506
namespace f4m_142253910 {
// Final vtable of Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo (not in the symbol map)
extern const void* const DAT_142edc3e0[];

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Object;
    class VM;

    // src: Scaleform SDK (garbage-collected ref count: AddRef clears the buffered flag and the colour bits)
    class RefCountBaseGC
    {
    public:
        void AddRef()
        {
            ++RefCount;
            RefCount &= ~0x70400000u;
        }

        char RefCountData[0x20];
        unsigned RefCount;   // 20
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VMAppDomain)
    class VMAppDomain : public RefCountBaseGC
    {
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
    class VM
    {
    public:
        VMAppDomain& GetFrameAppDomain() const throw();
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Traits, reduced)
    class Traits
    {
    public:
        void* Alloc() const throw();
        VM& GetVM() const { return *pVM; }

        char TraitsData[0x80];
        VM* pVM;   // 80
    };

    // src: Scaleform SDK (AS3::Value, reduced)
    class Value
    {
    public:
        void Pick(Object* v) throw();

        unsigned Flags;   // 00
        void* Bonus;      // 08
        void* value[2];   // 10
    };

    namespace InstanceTraits
    {
        // src: PC_PDB_2019 (Scaleform::GFx::AS3::InstanceTraits::Traits)
        class Traits : public AS3::Traits
        {
        };
    }

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        const void* const* vtable;   // 00
        char ObjectData[0x20];
        Traits* pTraits;             // 28
    };

    namespace Instances
    {
        namespace fl_events
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher, reduced)
            class EventDispatcher : public Object
            {
            protected:
                EventDispatcher(InstanceTraits::Traits& t) throw();

                char EventDispatcherData[0x28];
            };
        }

        namespace fl_display
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo, reduced)
            class LoaderInfo : public fl_events::EventDispatcher
            {
            public:
                LoaderInfo(InstanceTraits::Traits& t)
                    : EventDispatcher(t)
                {
                    vtable = DAT_142edc3e0;
                    pContent = 0;
                    pLoader = 0;
                    pBytes = 0;
                    pAppDomain = &GetVM().GetFrameAppDomain();
                    if (pAppDomain)
                        pAppDomain->AddRef();
                }

                void* pContent;            // 58
                void* pLoader;             // 60
                void* pBytes;              // 68
                VMAppDomain* pAppDomain;   // 70
            };
        }
    }

    namespace InstanceTraits
    {
        namespace fl_display
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo)
            class LoaderInfo : public InstanceTraits::Traits
            {
            public:
                virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
            };

            // src: PC_PDB_2019 0x142253910
            void LoaderInfo::MakeObject(Value& result, InstanceTraits::Traits& t)
            {
                result.Pick(new (t.Alloc()) Instances::fl_display::LoaderInfo(t));
            }
        }
    }
}
}
}
}   // namespace f4m_142253910

// @f4 0x142253990
// Scaleform::GFx::AS3::InstanceTraits::fl_display::MorphShape::MakeObject   as3_obj_display_morphshape.cpp:61
namespace f4m_1422539a0 {
extern unsigned char DAT_142edda30[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_display_DisplayObject_ctor(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_display_MorphShape_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_display_DisplayObject_ctor(created, source);
        created->unknown000 = DAT_142edda30;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1422539a0

// @f4 0x1422539f0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::MovieClip::MakeObject   as3_obj_display_movieclip.cpp:1002
namespace f4m_142253a00 {
// src: PC_PDB_2019 0x142253a00 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eddd60[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void AS3_Value_Pick(uint8_t*, uint8_t*);
void fl_display_DisplayObject_ctor(uint8_t*, uint8_t*);

void fl_display_MovieClip_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        fl_display_DisplayObject_ctor(r0, a2);
        *(uint64_t*)(r0 + 0x70) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x78) = (uint64_t)0;
        *(uint64_t*)(r0) = (uint64_t)DAT_142eddd60;
        ((uint64_t*)(r0 + 0x80))[0] = (uint64_t)0;
        *(uint32_t*)(r0 + 0x88) = 0;
        v0 = 0;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    AS3_Value_Pick(a1, v1);
}
}   // namespace f4m_142253a00

// @f4 0x142253a60
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Scene::MakeObject   as3_obj_display_scene.cpp:177
namespace f4m_142253a70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142eddf00[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void* fl_Object_ctor_3(Object*, void*);

void fl_display_Scene_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        fl_Object_ctor_3(result, apArg3);
        result->m40 = 0;
        result->m0 = DAT_142eddf00;
        result->m48 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    AS3_Value_Pick(apArg2, value4);
}
}   // namespace f4m_142253a70

// @f4 0x142253ad0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Shape::MakeObject   as3_obj_display_shape.cpp:139
namespace f4m_142253ae0 {
extern uint8_t DAT_142ede1f0;

struct Object_142253ae0
{
    void* unk00;             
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
};
void* AS3_Traits_Alloc(void*);
void* fl_display_DisplayObject_ctor(void*, void*);
void AS3_Value_Pick(void*, void*);

void fl_display_Shape_MakeObject(void* unused, void* container, void* type)
{
    Object_142253ae0* object = reinterpret_cast<Object_142253ae0*>(AS3_Traits_Alloc(type));
    if (object != 0)
    {
        fl_display_DisplayObject_ctor(object, type);
        void** slot = &object->unk00;
        *slot = &DAT_142ede1f0;
        object->unk70 = 0;
    }
    else
    {
        object = 0;
    }
    AS3_Value_Pick(container, object);
}
}   // namespace f4m_142253ae0

// @f4 0x142253b30
// Scaleform::GFx::AS3::InstanceTraits::fl_display::SimpleButton::MakeObject   as3_obj_display_simplebutton.cpp:382
namespace f4m_142253b40 {
// src: PC_PDB_2019 0x142253b40 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ede380[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void AS3_Value_Pick(uint8_t*, uint8_t*);
void fl_display_DisplayObject_ctor(uint8_t*, uint8_t*);

void fl_display_SimpleButton_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        fl_display_DisplayObject_ctor(r0, a2);
        *(uint64_t*)(r0 + 0x70) = (uint64_t)0;
        ((uint64_t*)(r0))[0] = (uint64_t)DAT_142ede380;
        *(uint64_t*)(r0 + 0x78) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x80) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x88) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x90) = (uint64_t)0;
        v0 = 0;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    AS3_Value_Pick(a1, v1);
}
}   // namespace f4m_142253b40

// @f4 0x142253bb0
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Sprite::MakeObject   as3_obj_display_sprite.cpp:481
namespace f4m_142253bc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    void* m78; // +0x78
};

extern unsigned char DAT_142eddbc0[];
Object* AS3_Traits_Alloc(void*, void*, void*);
void AS3_Value_Pick(void*, Object*);
void* fl_display_DisplayObject_ctor(Object*, void*);

void fl_display_Sprite_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value4;
    if (result)
    {
        fl_display_DisplayObject_ctor(result, apArg3);
        result->m70 = 0;
        (&result->m0)[0] = DAT_142eddbc0;
        (&result->m78)[0] = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    AS3_Value_Pick(apArg2, value4);
}
}   // namespace f4m_142253bc0

// @f4 0x142253c20
// Scaleform::GFx::AS3::InstanceTraits::fl_display::Stage::MakeObject   as3_obj_display_stage.cpp:795
namespace f4m_142253c30 {
extern uint8_t DAT_142edc180;

void* AS3_Traits_Alloc(void* arg);
void* fl_display_DisplayObject_ctor(void*,void*);
void AS3_Value_Pick(void* target, void* object);

void fl_display_Stage_MakeObject(void* target, void* arg1, void* arg2)
{
    void* object = AS3_Traits_Alloc(arg2);
    if (object != 0)
    {
        fl_display_DisplayObject_ctor(object, arg2);
        *(void**)((uint8_t*)object + 0x70) = 0;
        *(void**)object = &DAT_142edc180;
    }
    else
    {
        object = 0;
    }
    AS3_Value_Pick(arg1, object);
}
}   // namespace f4m_142253c30

// @f4 0x1422540f0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::QueueCompleteEvent   as3_obj_display_loader.cpp:283
namespace f4m_142254100 {
extern uint8_t Instances_fl_display_ExecuteCompleteEventCFunc_2;

namespace Scaleform
{

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void Release() const;

    int32_t RefCount;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr& operator=(T* p)
    {
        if (p)
            ++p->RefCount;
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    uint32_t Flags;
    uint32_t Unk04;
    uint64_t Unk08;
    uint64_t Unk10;
    uint64_t Unk18;

    void SetUndefined()
    {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1f) > 9)
        {
            if (static_cast<uint8_t>(f >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
        Flags &= ~0x1fu;
    }
};

namespace Instances
{
namespace fl_display
{

class DisplayObject;
class LoaderInfo;

}
}

template <class T>
class SPtr
{
public:
    T* pObject;

    SPtr& SetPtr(T* p);
};

class MovieRoot
{
public:
    enum ActionLevel
    {
        AL_Frame = 6
    };

    struct ActionEntry
    {
        uint64_t Unk00;
        uint32_t Type;
        uint32_t Unk0c;
        Ptr<RefCountNTSImpl> pCharacter;
        SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
        uint64_t Unk20;
        uint64_t Unk28;
        uint64_t Unk30;
        Value Function;
        void* pCFunction;
        Ptr<RefCountVImpl> pEvent;
    };

    struct ActionQueueType
    {
        ActionEntry* InsertEntry(ActionLevel level);
    };

    uint8_t Unk00[0x88];
    ActionQueueType ActionQueue;
};

struct VM
{
    uint8_t Unk00[0x2d0];
    MovieRoot* pMovieRoot;
};

struct Traits
{
    uint8_t Unk00[0x80];
    VM* pVM;
};

namespace Instances
{
namespace fl_display
{

class DisplayObject
{
public:
    uint8_t Unk00[0x28];
    Traits* pTraits;
    uint8_t Unk30[0x30];
    RefCountNTSImpl* pDispObj;
    uint8_t Unk68[0x10];
};

class DisplayObjectContainer : public DisplayObject
{
};

class Loader : public DisplayObjectContainer
{
public:
    SPtr<LoaderInfo> pContentLoaderInfo;

    void QueueCompleteEvent();
};

// src: PC_PDB_2019 0x142254100
void Loader::QueueCompleteEvent()
{
    if (pContentLoaderInfo.pObject)
    {
        MovieRoot::ActionEntry* pEntry = pTraits->pVM->pMovieRoot->ActionQueue.InsertEntry(MovieRoot::AL_Frame);
        if (pEntry)
        {
            RefCountNTSImpl* pChar = pDispObj;
            pEntry->Type = 3;
            pEntry->pCharacter = pChar;
            pEntry->pAS3Obj.SetPtr(this);
            pEntry->pCFunction = &Instances_fl_display_ExecuteCompleteEventCFunc_2;
            pEntry->Function.SetUndefined();
            pEntry->pEvent.Clear();
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142254100

// @f4 0x142254a10
// Scaleform::GFx::AS3::Instances::fl_display::Loader::ResetContent   as3_obj_display_loader.cpp:262
namespace f4m_142254a20 {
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
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    SPtr& operator=(T* p) {
        if (p != pObject) {
            Release();
            pObject = p;
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
namespace Instances { namespace fl_display {
class DisplayObject : public Object {};
class LoaderInfo : public Object {
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    SPtr<DisplayObject> pContent;   // 60
};
class Loader : public Object {
public:
    void ResetContent();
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
    SPtr<LoaderInfo> pContentLoaderInfo;   // 78
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142254a20
void Instances::fl_display::Loader::ResetContent() {
    pContentLoaderInfo.GetPtr()->pContent = 0;
}
}   // namespace f4m_142254a20

// @f4 0x142254b10
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_142254b20 {
struct Array_142254b20 {
    uint32_t* data;
    uint64_t count;
};

struct Object_142254b20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Array_142254b20 array;
};

uint8_t* AS3_ArrayBase_CheckFixed(Object_142254b20* object, uint8_t* local, uint64_t count);
void Scaleform_ArrayDataDH_Resize(Array_142254b20* array, uint64_t count);

bool* AS3_VectorBase_Resize(Object_142254b20* object, bool* result, uint64_t count)
{
    uint8_t local;
    uint8_t* status = AS3_ArrayBase_CheckFixed(object, &local, count);
    if (*status != 0)
    {
        uint64_t oldCount = object->array.count;
        Scaleform_ArrayDataDH_Resize(&object->array, count);
        for (uint64_t index = oldCount; index < count; ++index)
            object->array.data[index] = 0;
        *result = true;
    }
    else
    {
        *result = false;
    }
    return result;
}
}   // namespace f4m_142254b20

// @f4 0x142255050
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_142255060 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    unsigned char reserved[0x18];
    unsigned long RefCount;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult() {}
    CheckResult(bool value) : Result(value) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    bool Result;
};

// Q14: Reserve pointer-sized storage for a returned check result.
struct CheckResultBuffer
{
    CheckResult result;
    unsigned char storage[7];
};

struct Value
{
    union Extra
    {
        void* pWeakProxy;
    };

    union FirstValue
    {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        void* pointer;
    };

    union SecondValue
    {
        void* pTraits;
    };

    struct ValueStruct
    {
        FirstValue _1;
        SecondValue _2;
    };

    union ValueUnion
    {
        ValueStruct VS;
        unsigned __int64 words[2];
    };

    unsigned long Flags;
    unsigned long reserved;
    Extra Bonus;
    ValueUnion value;

    Value() : Flags(0) { Bonus.pWeakProxy = nullptr; }
    inline ~Value();
};

namespace ClassTraits {
struct Traits {};
}

class VM
{
public:
    struct Error
    {
        unsigned __int64 reserved;
        struct MessageType
        {
            GFx::ASStringNode* pNode;
        } Message;
    };
};

struct ArrayBase
{
    void* reserved;
    bool Fixed;
    unsigned char padding[7];
    VM* VMRef;
};

struct ArrayData
{
    unsigned long* Data;
    unsigned __int64 Size;
    unsigned __int64 allocatedSize;
    unsigned __int64 reserved;
};

struct Array
{
    ArrayData Data;
};

template <typename Element>
class VectorBase;

template <>
class VectorBase<unsigned long> : public ArrayBase
{
public:
    Array ValueA;

    CheckResult Set(unsigned long ind, const Value& v, const ClassTraits::Traits& tr);
};

}}
}

extern "C" {
Scaleform::GFx::AS3::VM::Error* VM_Error_ctor(Scaleform::GFx::AS3::VM::Error* error, int code, Scaleform::GFx::AS3::VM* vm);
void AS3_VM_ThrowRangeError(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VM::Error* error);
void GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);
void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);
void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);
void Scaleform_ArrayDataDH_Resize(Scaleform::GFx::AS3::ArrayData* data, unsigned long size);
Scaleform::GFx::AS3::CheckResult* AS3_ArrayBase_CheckFixed(Scaleform::GFx::AS3::ArrayBase* array, Scaleform::GFx::AS3::CheckResult* result);
Scaleform::GFx::AS3::CheckResult* AS3_ArrayBase_CheckCoerce(Scaleform::GFx::AS3::ArrayBase* array, Scaleform::GFx::AS3::CheckResult* result, const Scaleform::GFx::AS3::ClassTraits::Traits* traits, const Scaleform::GFx::AS3::Value* value, Scaleform::GFx::AS3::Value* converted);
}

inline Scaleform::GFx::AS3::Value::~Value()
{
    // Q14: Preserve the signed value-kind and shifted weak-reference tests.
    if (static_cast<int>(Flags & 0x1F) > 9)
    {
        unsigned char weakFlags = static_cast<unsigned char>(Flags >> 9);
        if (weakFlags & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

// src: PC_PDB_2019 0x142255060
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<unsigned long>::Set(
    unsigned long ind,
    const Scaleform::GFx::AS3::Value& v,
    const Scaleform::GFx::AS3::ClassTraits::Traits& tr)
{
    using namespace Scaleform::GFx::AS3;

    unsigned long elementIndex = ind;
    VM::Error error;
    if (Fixed && elementIndex >= static_cast<unsigned long>(ValueA.Data.Size))
    {
        VM* vm = VMRef;
        VM::Error* errorResult = VM_Error_ctor(&error, 1125, vm);
        AS3_VM_ThrowRangeError(vm, errorResult);
        ASStringNode* messageNode = error.Message.pNode;
        if (--messageNode->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(messageNode);
        return false;
    }

    {
        unsigned long size = static_cast<unsigned long>(ValueA.Data.Size);
        if (static_cast<unsigned long>(elementIndex) > size)
        {
            VM* vm = VMRef;
            VM::Error* errorResult = VM_Error_ctor(&error, 1125, vm);
            AS3_VM_ThrowRangeError(vm, errorResult);
            ASStringNode* messageNode = error.Message.pNode;
            if (--messageNode->RefCount == 0)
                GFx_ASStringNode_ReleaseNode(messageNode);
            return false;
        }

        CheckResultBuffer checkResult;
        if (static_cast<unsigned long>(elementIndex) == size)
        {
            unsigned __int64 newSize = elementIndex + 1;
            if (AS3_ArrayBase_CheckFixed(this, &checkResult.result)->Result)
            {
                unsigned __int64 currentSize = ValueA.Data.Size;
                Scaleform_ArrayDataDH_Resize(&ValueA.Data, static_cast<unsigned long>(newSize));
                for (; currentSize < newSize; ValueA.Data.Data[currentSize - 1] = 0)
                    ++currentSize;
            }
            else
            {
                return false;
            }
        }

        Value converted;
        if (!AS3_ArrayBase_CheckCoerce(this, &checkResult.result, &tr, &v, &converted)->Result)
        {
            return false;
        }
        ValueA.Data.Data[elementIndex] = converted.value.VS._1.VInt;
        return true;
    }
}
}   // namespace f4m_142255060

// @f4 0x142255750
// Scaleform::GFx::AS3::Instances::fl_display::Scene::Set   as3_obj_display_scene.cpp:144
namespace f4m_142255760 {
struct RefCounted_142255760 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;   
};

struct Holder_142255760 {
    char unk00[0x48];
    RefCounted_142255760* item;   
};

void Scaleform_RefCountNTSImpl_Release(RefCounted_142255760* item);

void fl_display_Scene_Set(Holder_142255760* holder, RefCounted_142255760* item)
{
    if (item != 0)
        ++item->refCount;

    RefCounted_142255760* old = holder->item;
    if (old != 0)
        Scaleform_RefCountNTSImpl_Release(old);

    holder->item = item;
}
}   // namespace f4m_142255760

// @f4 0x142255890
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::SetAppDomain   as3_obj_display_loaderinfo.cpp:410
namespace f4m_1422558a0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
    char pad[0x20 - 4];
    uint32_t refCountFlags;             // 0x20
    void Release() const throw()
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            const_cast<RefCountBaseGC*>(this)->refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const throw();
};

class VM;
template <class T> class SPtr;

class VMAppDomain : public RefCountBaseGC<328>
{
public:
    char pad2[0x40 - 0x24];
    SPtr<VMAppDomain> AddNewChild(VM& vm) throw();
};

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    ~SPtr() throw()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }
    SPtr& operator=(const SPtr& other) throw();
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

class VM
{
public:
    VMAppDomain& GetFrameAppDomain() const throw();
};


namespace Instances {
namespace fl_system {
class ApplicationDomain
{
public:
    char pad[0x40];
    SPtr<VMAppDomain> VMDomain;
};
}
namespace fl_display {

struct VMHolder { char pad[0x80]; VM* pVM; };

class LoaderInfo
{
public:
    char pad[0x28];
    VMHolder* pHolder;
    char pad2[0x70 - 0x30];
    SPtr<VMAppDomain> AppDomain;
    void SetAppDomain(fl_system::ApplicationDomain* appDomain) throw();
};

// src: PC_PDB_2019 0x1422558a0
void LoaderInfo::SetAppDomain(fl_system::ApplicationDomain* appDomain) throw()
{
    if (appDomain)
    {
        AppDomain.SetPtr(appDomain->VMDomain.pObject);
    }
    else
    {
        VM& vm = *pHolder->pVM;
        AppDomain = vm.GetFrameAppDomain().AddNewChild(vm);
    }
}
}
}
}
}
}
}   // namespace f4m_1422558a0

// @f4 0x142255a00
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::SetLoaderInfo   as3_obj_display_displayobject.cpp:1193
namespace f4m_142255a10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void AS3_SPtr_SetPtr_3(void*, void*);

void fl_display_DisplayObject_SetLoaderInfo(Object2* apArg1, Object* apArg2)
{
    AS3_SPtr_SetPtr_3(&apArg1->m58, apArg2->m78);
}
}   // namespace f4m_142255a10

// @f4 0x142255a10
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::SetLoaderInfo   as3_obj_display_displayobject.cpp:1197
namespace f4m_142255a20 {
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);
extern void AS3_SPtr_SetPtr_3(uint64_t);

void fl_display_DisplayObject_SetLoaderInfo_2(uint64_t argument1)
{
  if (argument1 != 0) {
    *(uint32_t *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_SPtr_SetPtr_3((uint64_t)(argument1 + 0x58));
  if (((argument1 == 0) || ((argument1 & 1) != 0)) || ((*(uint32_t *)(argument1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(argument1 + 0x20) = *(uint32_t *)(argument1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142255a20

// @f4 0x142256260
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::String2PixelSnapping   as3_obj_display_bitmap.cpp:254
namespace f4m_142256270 {
struct Local_142257e00;
struct RefCounted_142257e00;

struct Object_142256270 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint32_t refCount;    
};

struct LookupResult_142256270 {
    void* unk00;                      
    Object_142256270* ptr;  
};

struct ConfigNode_142256270 {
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
    void* unk80;     
};

struct Owner_142256270 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    ConfigNode_142256270* unk28;    
};
void* VM_Error_ctor(Local_142257e00*,int,void*);
void AS3_VM_ThrowArgumentError(void* table, void* value);
void GFx_ASStringNode_ReleaseNode(RefCounted_142257e00*);

int fl_display_Bitmap_String2PixelSnapping(Owner_142256270* owner, const char* value)
{
    if (strcmp(value, "never") == 0)
        return 0;
    if (strcmp(value, "always") == 0)
        return 1;
    if (strcmp(value, "auto") == 0)
        return 2;

    LookupResult_142256270 result;
    ConfigNode_142256270* node = owner->unk28;
    void* table = node->unk80;
    void* found = VM_Error_ctor((Local_142257e00*)&result, 0x7d8, table);
    AS3_VM_ThrowArgumentError(table, found);
    Object_142256270* object = result.ptr;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142257e00*)object);
    return 0;
}
}   // namespace f4m_142256270

// @f4 0x1422563a0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::VerifyAppDomain   as3_obj_display_loaderinfo.cpp:422
namespace f4m_1422563b0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class VMAppDomain
			{
			public:
				bool IsEmpty() const;
			};

			class VM
			{
			public:
				bool RemoveAppDomain(VMAppDomain& appDomain);
			};

			struct Traits
			{
				uint8_t unk00[0x80];
				VM* pVM;  // 80
			};

			namespace Instances
			{
				namespace fl_display
				{
					class LoaderInfo
					{
					public:
						void VerifyAppDomain();
						VM& GetVM() const { return *pTraits->pVM; }

						uint8_t unk00[0x28];
						Traits* pTraits;          // 28
						uint8_t unk30[0x40];
						VMAppDomain* pAppDomain;  // 70
					};

					// src: PC_PDB_2019 0x1422563b0
					void LoaderInfo::VerifyAppDomain()
					{
						if (pAppDomain->IsEmpty())
							GetVM().RemoveAppDomain(*pAppDomain);
					}
				}
			}
		}
	}
}
}   // namespace f4m_1422563b0

// @f4 0x1422563f0
// Scaleform::GFx::AS3::AS3ByteArray_DIPixelProvider::WriteNextPixel   as3_obj_display_bitmapdata.cpp:57
namespace f4m_142256400 {
extern uint64_t AS3_Value_GetUndefined(void);
extern void fl_utils_ByteArray_writeUnsignedInt(uint64_t, uint64_t, uint64_t);

void AS3_AS3ByteArray_DIPixelProvider_WriteNextPixel(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;
  uint64_t value2;

  value1 = *(uint64_t *)(argument1 + 8);
  value2 = AS3_Value_GetUndefined();
  fl_utils_ByteArray_writeUnsignedInt((uint64_t)(value1), (uint64_t)(value2), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142256400

// @f4 0x1422564a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::accessibilityPropertiesGet   as3_obj_display_displayobject.cpp:1088
namespace f4m_1422564b0 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_accessibility { class AccessibilityProperties; } }

struct StringConst { char d[8]; };
extern StringConst DAT_142edc640;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject {
public:
    SPtr<fl_accessibility::AccessibilityProperties> accessibilityPropertiesGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_accessibility::AccessibilityProperties> DisplayObject::accessibilityPropertiesGet()
{
    SPtr<fl_accessibility::AccessibilityProperties> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142edc640);
    return result;
}

}}

}}}
}   // namespace f4m_1422564b0

// @f4 0x1422564e0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::accessibilityPropertiesGet   as3_obj_display_displayobject.cpp:191
namespace f4m_1422564f0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_accessibility { class AccessibilityProperties; }
namespace fl_display {

class DisplayObject
{
public:
    void accessibilityPropertiesGet(SPtr<fl_accessibility::AccessibilityProperties>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::DisplayObject::accessibilityPropertiesGet() is not implemented"
void DisplayObject::accessibilityPropertiesGet(SPtr<fl_accessibility::AccessibilityProperties>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::DisplayObject::accessibilityPropertiesGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422564f0

// @f4 0x142256510
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::accessibilityPropertiesSet   as3_obj_display_displayobject.cpp:198
namespace f4m_142256520 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_accessibility { class AccessibilityProperties; }
namespace fl_display {

class DisplayObject
{
public:
    void accessibilityPropertiesSet(const Value& result, fl_accessibility::AccessibilityProperties* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::DisplayObject::accessibilityPropertiesSet() is not implemented"
void DisplayObject::accessibilityPropertiesSet(const Value&, fl_accessibility::AccessibilityProperties*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::DisplayObject::accessibilityPropertiesSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142256520

// @f4 0x142256550
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::addChild   as3_obj_display_displayobjectcontainer.cpp:456
namespace f4m_142256560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_addChild(void*, Object*);

void* fl_display_DisplayObjectContainer_addChild_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_addChild(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142256560

// @f4 0x142256570
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::addChild   as3_obj_display_displayobjectcontainer.cpp:167
namespace f4m_142256580 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    void* data;
    void* manager;
    void* lower;
    int refCount;
    void ReleaseNode();
    void Release()
    {
        if (--refCount == 0)
            ReleaseNode();
    }
};

class DisplayObjectBase {
public:
    char pad[0x6d];
    unsigned char avmIndex;
};

namespace AS3 {

class AvmBase {
public:
    virtual void slotA();
    char data[0x40];
};

class AvmSecondary {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
};

class AvmDisplayObjContainer : public AvmBase, public AvmSecondary {
public:
    void AddChild(DisplayObjectBase* child);
};

class AvmInterface {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual AvmSecondary* GetAvmSecondary();
};

class VM {
public:
    enum ErrorID { eNoError };
    class Error {
public:
        int id;
        ASStringNode* msg;
        Error(ErrorID errId, VM& vm) throw();
        ~Error()
        {
            msg->Release();
        }
    };
    void ThrowUninitializedError(const Error& err) throw();
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;
};

class Object {
public:
    virtual ~Object();
    char pad[0x20];
    Traits* pTraits;
};

template <class T>
struct SPtr {
    T* pObject;
};


namespace Instances {
namespace fl_display {

struct DisplayObject : Object {
    char pad2[0x28];
    void* pLoaderInfo;
    DisplayObjectBase* pDispObj;
    void* pReleaseProxy;
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void CreateStageObject();
};

struct InteractiveObject : DisplayObject {
};

struct DisplayObjectContainer : InteractiveObject {
    void addChild(SPtr<DisplayObject>& result, DisplayObject* child);
};

}  // namespace fl_display
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// Placeholders for callees the symbol map does not bind yet: VM::ThrowError and SPtr<DisplayObject>::SetPtr.
void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& err) throw();
void AS3_SPtr_SetPtr_2(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>* ptr,
                   Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* obj);

// src: PC_PDB_2019 0x142256580
void DisplayObjectContainer::addChild(SPtr<DisplayObject>& result, DisplayObject* child)
{
    if (!child) {
        VM* vm = pTraits->pVM;
        vm->ThrowUninitializedError(VM::Error(static_cast<VM::ErrorID>(2007), *vm));
        return;
    }
    if (child == this) {
        VM* vm = pTraits->pVM;
        AS3_VM_ThrowArgumentError(vm, VM::Error(static_cast<VM::ErrorID>(2024), *vm));
        return;
    }
    DisplayObjectBase* parent = pDispObj;
    if (!child->pDispObj)
        child->CreateStageObject();
    DisplayObjectBase* childObj = child->pDispObj;
    AvmDisplayObjContainer* avm = parent ? static_cast<AvmDisplayObjContainer*>(
        reinterpret_cast<AvmInterface*>(reinterpret_cast<unsigned*>(parent) + parent->avmIndex)->GetAvmSecondary()) : 0;
    avm->AddChild(childObj);
    AS3_SPtr_SetPtr_2(&result, child);
}
}   // namespace f4m_142256580

// @f4 0x142256670
// Scaleform::GFx::AS3::Instances::fl_display::Stage::addChild   as3_obj_display_stage.cpp:646
namespace f4m_142256680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_addChild(void*, Object*);

void* fl_display_Stage_addChild(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_addChild(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142256680

// @f4 0x142256690
// Scaleform::GFx::AS3::Instances::fl_display::Stage::addChild   as3_obj_display_stage.cpp:526
namespace f4m_1422566a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_display_DisplayObjectContainer_addChild();

void fl_display_Stage_addChild_2(void)
{
    fl_display_DisplayObjectContainer_addChild();
    return;
}
}   // namespace f4m_1422566a0

// @f4 0x1422566a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::addChildAt   as3_obj_display_displayobjectcontainer.cpp:462
namespace f4m_1422566b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_addChildAt(void*, Object*);

void* fl_display_DisplayObjectContainer_addChildAt_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_addChildAt(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422566b0

// @f4 0x142256840
// Scaleform::GFx::AS3::Instances::fl_display::Stage::addChildAt   as3_obj_display_stage.cpp:652
namespace f4m_142256850 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_addChildAt(void*, Object*);

void* fl_display_Stage_addChildAt(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_addChildAt(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142256850

// @f4 0x142256860
// Scaleform::GFx::AS3::Instances::fl_display::Stage::addChildAt   as3_obj_display_stage.cpp:532
namespace f4m_142256870 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_display_DisplayObjectContainer_addChildAt();

void fl_display_Stage_addChildAt_2(void)
{
    fl_display_DisplayObjectContainer_addChildAt();
    return;
}
}   // namespace f4m_142256870

// @f4 0x142256870
// Scaleform::GFx::AS3::Instances::fl_display::Stage::addEventListener   as3_obj_display_stage.cpp:538
namespace f4m_142256880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x30];
    Object6* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x128];
    int m128; // +0x128
};

void fl_events_EventDispatcher_addEventListener(void*, void*, void*, void*, unsigned char, int, unsigned char);

void fl_display_Stage_addEventListener(Object* apArg1, void* apArg2, Object5* apArg3, void* apArg4, unsigned char apArg5, int apArg6, unsigned char apArg7)
{
    fl_events_EventDispatcher_addEventListener(apArg1, apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    if (apArg3->m0 == apArg1->m28->m80->m2d0->m2d0)
    {
        ++apArg1->m60->m128;
    }
}
}   // namespace f4m_142256880

// @f4 0x142256e10
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::applicationDomainGet   as3_obj_display_loaderinfo.cpp:315
namespace f4m_142256e20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_LoaderInfo_applicationDomainGet(void*, Object*);

void* fl_display_LoaderInfo_applicationDomainGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_LoaderInfo_applicationDomainGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142256e20

// @f4 0x142256e30
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::applicationDomainGet   as3_obj_display_loaderinfo.cpp:112
namespace f4m_142256e40 {
struct Owner_142256e40 {
    uint64_t unk00[5];
    void* subObject;         
};

struct SubObject_142256e40 {
    uint64_t unk00[16];
    void* resolverInput;     
};

struct RefCounted_142256e40 {
    uint64_t unk00[4];
    uint32_t flags;          
    uint64_t unk24[30];
};

struct Slot_142256e40 {
    RefCounted_142256e40* object; 
};

void* AS3_VM_GetITraitsApplicationDomain(void* argument);
void* AS3_Traits_Alloc(void* object);
void* fl_system_ApplicationDomain_ctor(void* object, void* found);
void AS3_RefCountBaseGC_ReleaseInternal();
void fl_system_ApplicationDomain_SetAppDomain(void* object, void* value);

void fl_display_LoaderInfo_applicationDomainGet(Owner_142256e40* owner, Slot_142256e40* slot)
{
    SubObject_142256e40* sub = (SubObject_142256e40*)owner->subObject;
    void* input = sub->resolverInput;
    void* found = AS3_VM_GetITraitsApplicationDomain(input);
    RefCounted_142256e40* resolved = (RefCounted_142256e40*)AS3_Traits_Alloc(found);
    RefCounted_142256e40* replacement;
    if (resolved != 0) {
        replacement = (RefCounted_142256e40*)fl_system_ApplicationDomain_ctor(resolved, found);
    } else {
        replacement = 0;
    }

    RefCounted_142256e40* previous = slot->object;
    if (replacement != previous) {
        if (previous != 0) {
            if (((uintptr_t)previous & 1) != 0) {
                slot->object = (RefCounted_142256e40*)((uintptr_t)previous - 1);
            } else if ((previous->flags & 0x3fffff) != 0) {
                --previous->flags;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        slot->object = replacement;
    }
    fl_system_ApplicationDomain_SetAppDomain(slot->object, (void*)owner->unk00[14]);
}
}   // namespace f4m_142256e40

// @f4 0x142257190
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::areInaccessibleObjectsUnderPoint   as3_obj_display_displayobjectcontainer.cpp:217
namespace f4m_1422571a0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_geom { class Point; }
namespace fl_display {

class DisplayObjectContainer
{
public:
    void areInaccessibleObjectsUnderPoint(bool& result, fl_geom::Point*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method DisplayObjectContainer::areInaccessibleObjectsUnderPoint() is not implemented"
void DisplayObjectContainer::areInaccessibleObjectsUnderPoint(bool&, fl_geom::Point*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObjectContainer::areInaccessibleObjectsUnderPoint() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422571a0

// @f4 0x1422571c0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::assignFocus   as3_obj_display_stage.cpp:549
namespace f4m_1422571d0 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display { class InteractiveObject; }
namespace fl_display {

class Stage
{
public:
    void assignFocus(const Value& result, fl_display::InteractiveObject*, const ASString&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::assignFocus() is not implemented"
void Stage::assignFocus(const Value&, fl_display::InteractiveObject*, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::assignFocus() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422571d0

// @f4 0x1422571f0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::autoOrientsGet   as3_obj_display_stage.cpp:214
namespace f4m_142257200 {
namespace Scaleform {
namespace GFx {

// The running movie.
class MovieImpl
{
public:
    bool AutoOrients() const { return (movieFlags >> 14) & 1; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8;
    uint64_t unk1BC0, unk1BC8, unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8;
    uint64_t unk1C00, unk1C08, unk1C10, unk1C18, unk1C20, unk1C28, unk1C30, unk1C38;
    uint64_t unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68, unk1C70, unk1C78;
    uint64_t unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8;
    uint64_t unk1D00, unk1D08, unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38;
    uint64_t unk1D40, unk1D48, unk1D50, unk1D58, unk1D60, unk1D68, unk1D70, unk1D78;
    uint64_t unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8, unk1DB0, unk1DB8;
    uint64_t unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38;
    uint64_t unk1E40, unk1E48, unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78;
    uint64_t unk1E80, unk1E88, unk1E90, unk1E98, unk1EA0, unk1EA8, unk1EB0, unk1EB8;
    uint64_t unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8, unk1EF0, unk1EF8;
    uint64_t unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78;
    uint64_t unk1F80, unk1F88, unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8;
    uint64_t unk1FC0, unk1FC8, unk1FD0, unk1FD8, unk1FE0, unk1FE8, unk1FF0, unk1FF8;
    uint64_t unk2000, unk2008, unk2010, unk2018, unk2020, unk2028, unk2030, unk2038;
    uint64_t unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8;
    uint64_t unk20C0, unk20C8, unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8;
    uint64_t unk2100, unk2108, unk2110, unk2118, unk2120, unk2128, unk2130, unk2138;
    uint64_t unk2140, unk2148, unk2150, unk2158, unk2160, unk2168, unk2170, unk2178;
    uint64_t unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8;
    uint64_t unk2200, unk2208, unk2210, unk2218, unk2220, unk2228, unk2230, unk2238;
    uint64_t unk2240, unk2248, unk2250, unk2258, unk2260, unk2268, unk2270, unk2278;
    uint64_t unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8, unk22B0, unk22B8;
    uint64_t unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338;
    uint64_t unk2340, unk2348, unk2350, unk2358, unk2360, unk2368, unk2370, unk2378;
    uint64_t unk2380, unk2388, unk2390, unk2398, unk23A0, unk23A8, unk23B0, unk23B8;
    uint64_t unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8, unk23F0, unk23F8;
    uint64_t unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478;
    uint64_t unk2480, unk2488, unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8;
    uint64_t unk24C0, unk24C8, unk24D0, unk24D8, unk24E0, unk24E8, unk24F0, unk24F8;
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    uint64_t unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8;
    uint64_t unk25C0, unk25C8, unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8;
    uint64_t unk2600, unk2608, unk2610, unk2618, unk2620, unk2628, unk2630, unk2638;
    uint64_t unk2640, unk2648, unk2650, unk2658, unk2660, unk2668, unk2670, unk2678;
    uint64_t unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8;
    uint64_t unk2700, unk2708, unk2710, unk2718, unk2720, unk2728, unk2730, unk2738;
    uint64_t unk2740, unk2748, unk2750, unk2758, unk2760, unk2768, unk2770, unk2778;
    uint64_t unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8, unk27B0, unk27B8;
    uint64_t unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838;
    uint64_t unk2840, unk2848, unk2850, unk2858, unk2860, unk2868, unk2870, unk2878;
    uint64_t unk2880, unk2888, unk2890, unk2898, unk28A0, unk28A8, unk28B0, unk28B8;
    uint64_t unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8, unk28F0, unk28F8;
    uint64_t unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978;
    uint64_t unk2980, unk2988, unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8;
    uint64_t unk29C0, unk29C8, unk29D0, unk29D8, unk29E0, unk29E8, unk29F0, unk29F8;
    uint64_t unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28, unk2A30, unk2A38;
    uint64_t unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8;
    uint64_t unk2AC0, unk2AC8, unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8;
    uint64_t unk2B00, unk2B08, unk2B10, unk2B18, unk2B20, unk2B28, unk2B30, unk2B38;
    uint64_t unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68, unk2B70, unk2B78;
    uint64_t unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8;
    uint64_t unk2C00, unk2C08, unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38;
    uint64_t unk2C40, unk2C48, unk2C50, unk2C58, unk2C60, unk2C68, unk2C70, unk2C78;
    uint64_t unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8, unk2CB0, unk2CB8;
    uint64_t unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38;
    uint64_t unk2D40, unk2D48, unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78;
    uint64_t unk2D80, unk2D88, unk2D90, unk2D98, unk2DA0, unk2DA8, unk2DB0, unk2DB8;
    uint64_t unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8, unk2DF0, unk2DF8;
    uint64_t unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78;
    uint64_t unk2E80, unk2E88, unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8;
    uint64_t unk2EC0, unk2EC8, unk2ED0, unk2ED8, unk2EE0, unk2EE8, unk2EF0, unk2EF8;
    uint64_t unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28, unk2F30, unk2F38;
    uint64_t unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t movieFlags;
};

namespace AS3 {

class MovieRoot
{
public:
    uint64_t unk00, unk08;
    MovieImpl* pMovieImpl;
};

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8;
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void autoOrientsGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "autoOrients" (property getter of the ActionScript class flash.display.Stage)
void Stage::autoOrientsGet(bool& result)
{
    result = pTraits->pVM->pMovieRoot->pMovieImpl->AutoOrients();
}

}
}
}
}
}
}   // namespace f4m_142257200

// @f4 0x1422573f0
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::bitmapDataGet   as3_obj_display_bitmap.cpp:120
namespace f4m_142257400 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_Bitmap_bitmapDataGet(void*, Object*);

void* fl_display_Bitmap_bitmapDataGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_Bitmap_bitmapDataGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142257400

// @f4 0x142257410
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::bitmapDataGet   as3_obj_display_bitmap.cpp:60
namespace f4m_142257420 {
struct BitmapData
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint32_t RefCount;
};

struct SPtr
{
    BitmapData* pObject;
};

struct DisplayObject
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint64_t base20;
    uint64_t base28;
    uint64_t base30;
    uint64_t base38;
    uint64_t base40;
    uint64_t base48;
    uint64_t base50;
    uint64_t base58;
    uint64_t base60;
    uint64_t base68;
};

void AS3_RefCountBaseGC_ReleaseInternal(BitmapData*);

struct Bitmap
{
    DisplayObject base;
    SPtr pBitmapData;

    void fl_display_Bitmap_bitmapDataGet(SPtr& result);
};

void Bitmap::fl_display_Bitmap_bitmapDataGet(SPtr& result)
{
    SPtr* source = &pBitmapData;
    if (source == &result)
        return;

    BitmapData* sourceObject = source->pObject;
    if (sourceObject != 0)
        sourceObject->RefCount = (sourceObject->RefCount + 1) & 0x8fbfffffu;

    BitmapData* resultObject = result.pObject;
    if (resultObject != 0)
    {
        if (((uintptr_t)resultObject & 1) != 0)
            result.pObject = (BitmapData*)((uintptr_t)resultObject - 1);
        else if ((resultObject->RefCount & 0x3fffffu) != 0)
        {
            resultObject->RefCount = resultObject->RefCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(resultObject);
        }
    }

    result.pObject = source->pObject;
}
}   // namespace f4m_142257420

// @f4 0x142257490
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::bitmapDataSet   as3_obj_display_bitmap.cpp:67
namespace f4m_1422574a0 {
struct SubObject_1422574a0 {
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
    void* unk60;
    uint64_t unk68;
    void* unk70;
};

void AS3_SPtr_SetPtr_15(void* target, void* arg);
void AS3_AvmBitmap_SetResourceMovieDef(void* a, void* b);
void AS3_AvmBitmap_RecreateRenderNode(void* p);

void fl_display_Bitmap_bitmapDataSet(SubObject_1422574a0* obj, void* unused, void* arg)
{
    AS3_SPtr_SetPtr_15((char*)obj + 0x70, arg);

    void* p60 = obj->unk60;
    if (p60) {
        void* p70 = obj->unk70;
        if (p70)
            p70 = *(void**)((char*)p70 + 0x50);
        AS3_AvmBitmap_SetResourceMovieDef(p60, p70);
    }

    void* p60b = obj->unk60;
    if (p60b)
        AS3_AvmBitmap_RecreateRenderNode(p60b);
}
}   // namespace f4m_1422574a0

// @f4 0x1422574e0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::blendModeGet   as3_obj_display_displayobject.cpp:220
namespace f4m_1422574f0 {
namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef int              SInt32;

namespace GFx
{

struct ASStringNode;
class ASStringManager;

// One buffer of the interned string table: the node's own bookkeeping comes
// first, its reference count sits at 0x18.
struct ASStringNode
{
    char   Pad00[0x18];
    SInt32 RefCount;        // 18

    void ReleaseNode();
};

// The interned string table: hands out the node that holds a constant string's
// bytes, and keeps a reference on it.
class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt size, unsigned long flags);
};

class ASStringNodeHolder
{
public:
    ASStringNode* pNode;    // 00
};

// A counted string: the node it points at is released once its last user lets go.
class ASConstString : public ASStringNodeHolder
{
};

class ASString : public ASConstString
{
public:
    // Points str at the node of the constant bytes: the table's reference and the
    // string's own are taken before the previous node is let go.
    __forceinline static void SetConstString(ASString& str, ASStringManager* pmgr,
                                             const char* text, UPInt size)
    {
        ASStringNode* pnode = pmgr->CreateConstStringNode(text, size, 0);
        pnode->RefCount += 2;
        ASStringNode* pold = str.pNode;
        if (--pold->RefCount == 0)
            pold->ReleaseNode();
        str.pNode = pnode;
        if (--pnode->RefCount == 0)
            pnode->ReleaseNode();
    }
};

template<class T>
class Ptr
{
public:
    T* pObject;             // 00

    T* operator->() const { return pObject; }
};

// The display object a movie character draws: the virtual table is the one the
// AS side reads the mode through.
class DisplayObject
{
public:
    enum BlendModeType
    {
        Blend_None = 0,
        Blend_Normal,
        Blend_Layer,
        Blend_Multiply,
        Blend_Screen,
        Blend_Lighten,
        Blend_Darken,
        Blend_Difference,
        Blend_Add,
        Blend_Subtract,
        Blend_Invert,
        Blend_Alpha,
        Blend_Erase,
        Blend_Overlay,
        Blend_HardLight
    };

    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70();

    virtual BlendModeType GetBlendMode() const;     // 78
};

namespace AS3
{

class VM;

// The AS3 string manager of a movie: the interned string table hangs off it.
class StringManager
{
public:
    ASStringManager* GetASStringManager() const { return pASStringManager; }

    char             Pad00[0x208];
    ASStringManager* pASStringManager;      // 208
};

// The AS3 virtual machine: keeps the string manager the movie was made with.
class VM
{
public:
    char            Pad00[0x10];
    StringManager&  StringManagerRef;       // 10
};

// The AS3 runtime of one movie: owns the VM.
class ASVM
{
public:
    char Pad00[0x80];
    VM*  pVM;                               // 80
};

namespace Instances
{
namespace fl_events
{

// Base of every AS3 object that can dispatch an event: the movie's runtime comes
// first, then the class traits.
class EventDispatcher
{
public:
    char  Pad00[0x28];
    ASVM* pASVM;                            // 28
    char  Pad30[0x28];
};

} // namespace fl_events

namespace fl_display
{

class DisplayObject : public fl_events::EventDispatcher
{
public:
    char                     Pad58[0x08];   // pLoaderInfo
    Ptr<GFx::DisplayObject>  pDispObj;      // 60
    char                     Pad68[0x08];   // pReleaseProxy

    // The string manager of the movie this object lives in.
    ASStringManager* GetStringManager() const
    {
        return pASVM->pVM->StringManagerRef.GetASStringManager();
    }

    void blendModeGet(ASString& result);
};

// src: PC_PDB_2019 0x1422574f0
// The blend mode of the character as the AS3 name of that mode. A mode outside the
// enumerated set leaves the result untouched.
void DisplayObject::blendModeGet(ASString& result)
{
    const char* text;
    UPInt       size;

    switch (pDispObj->GetBlendMode())
    {
    case GFx::DisplayObject::Blend_None:
    case GFx::DisplayObject::Blend_Normal:
        size = 6;
        text = "normal";
        break;
    case GFx::DisplayObject::Blend_Layer:
        size = 5;
        text = "layer";
        break;
    case GFx::DisplayObject::Blend_Multiply:
        size = 8;
        text = "multiply";
        break;
    case GFx::DisplayObject::Blend_Screen:
        size = 6;
        text = "screen";
        break;
    case GFx::DisplayObject::Blend_Lighten:
        size = 7;
        text = "lighten";
        break;
    case GFx::DisplayObject::Blend_Darken:
        size = 6;
        text = "darken";
        break;
    case GFx::DisplayObject::Blend_Difference:
        size = 10;
        text = "difference";
        break;
    case GFx::DisplayObject::Blend_Add:
        size = 3;
        text = "add";
        break;
    case GFx::DisplayObject::Blend_Subtract:
        size = 8;
        text = "subtract";
        break;
    case GFx::DisplayObject::Blend_Invert:
        size = 6;
        text = "invert";
        break;
    case GFx::DisplayObject::Blend_Alpha:
        size = 5;
        text = "alpha";
        break;
    case GFx::DisplayObject::Blend_Erase:
        size = 5;
        text = "erase";
        break;
    case GFx::DisplayObject::Blend_Overlay:
        size = 7;
        text = "overlay";
        break;
    case GFx::DisplayObject::Blend_HardLight:
        size = 9;
        text = "hardlight";
        break;
    default:
        return;
    }

    ASString::SetConstString(result, GetStringManager(), text, size);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422574f0

// @f4 0x142257690
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::blendModeSet   as3_obj_display_displayobject.cpp:275
namespace f4m_1422576a0 {
struct Table_1422576a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void (*unk80)(void* inner, int value);
};

struct Inner_1422576a0
{
    Table_1422576a0* table;
};

struct Owner_1422576a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    Inner_1422576a0* inner;
};

uint32_t fl_display_BlendMode_GetBlendMode(void* arg);

void fl_display_DisplayObject_blendModeSet(Owner_1422576a0* owner, void* arg1, void* arg2)
{
    Inner_1422576a0* inner = owner->inner;
    Table_1422576a0* table = inner->table;

    uint32_t value = fl_display_BlendMode_GetBlendMode(arg2);
    table->unk80(inner, (int)value);
}
}   // namespace f4m_1422576a0

// @f4 0x1422576d0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::buttonModeGet   as3_obj_display_sprite.cpp:81
namespace f4m_1422576e0 {
namespace Scaleform {
namespace GFx {

// The ActionScript part of a sprite, stored behind the object on the stage.
class AvmSprite
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t buttonFlags;
};

// The object on the stage that belongs to the ActionScript object.
class DisplayObject
{
public:
    const AvmSprite* GetSprite() const { return reinterpret_cast<const AvmSprite*>(reinterpret_cast<const uint32_t*>(this) + avmObjectOffset); }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint32_t unk68;
    uint8_t unk6C;
    uint8_t avmObjectOffset;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Sprite
{
public:
    void buttonModeGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObject* pDispObj;
};

// src: STRING "buttonMode" (property getter of the ActionScript class flash.display.Sprite)
void Sprite::buttonModeGet(bool& result)
{
    if (!pDispObj)
    {
        result = false;
        return;
    }
    result = (pDispObj->GetSprite()->buttonFlags & 1) != 0;
}

}
}
}
}
}
}   // namespace f4m_1422576e0

// @f4 0x1422576f0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::buttonModeSet   as3_obj_display_sprite.cpp:91
namespace f4m_142257700 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142257700;
struct Object2_142257700;
struct Object3_142257700;

struct Object_142257700
{
    uint8_t pad0[0x60];
    Object2_142257700* m60; // +0x60
};

struct Object2_142257700
{
    uint8_t pad0[0x6d];
    unsigned char m6d; // +0x6d
};

struct Object3_142257700
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};


void* fl_display_Sprite_buttonModeSet(Object_142257700* apArg1, void* apArg2, unsigned char apArg3)
{
    Object3_142257700* value;
    if (apArg1->m60 == 0)
    {
        value = 0;
    }
    else
    {
        value = (Object3_142257700*)((uint8_t*)apArg1->m60 + ((unsigned __int64)(unsigned int)apArg1->m60->m6d) * 4);
    }
    if (apArg3 != 0)
    {
        value->m68 |= 1;
        return value;
    }
    value->m68 &= -2;
    return value;
}
}   // namespace f4m_142257700

// @f4 0x142257720
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::bytesGet   as3_obj_display_loaderinfo.cpp:321
namespace f4m_142257730 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_utils { class ByteArray; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142edd6e0;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class LoaderInfo {
public:
    SPtr<fl_utils::ByteArray> bytesGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_utils::ByteArray> LoaderInfo::bytesGet()
{
    SPtr<fl_utils::ByteArray> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142edd6e0);
    return result;
}

}}

}}}
}   // namespace f4m_142257730

// @f4 0x142257760
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::bytesGet   as3_obj_display_loaderinfo.cpp:121
namespace f4m_142257770 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_utils { class ByteArray; }
namespace fl_display {

class LoaderInfo
{
public:
    void bytesGet(SPtr<fl_utils::ByteArray>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::bytesGet() is not implemented"
void LoaderInfo::bytesGet(SPtr<fl_utils::ByteArray>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::bytesGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142257770

// @f4 0x142257790
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::bytesLoadedGet   as3_obj_display_loaderinfo.cpp:128
namespace f4m_1422577a0 {
struct SubObject_1422577a0
{
    uint8_t unk00[0xf4];
    uint32_t value;                  
};

struct Object_1422577a0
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
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual Object_1422577a0* unk210();

    uint8_t field08[0x30];
    SubObject_1422577a0* sub;       
};

struct Source_1422577a0
{
    uint8_t unk00[0x58];
    uint32_t value;                 
};

void *fl_display_LoaderInfo_GetContentDispObj(void *arg);

void fl_display_LoaderInfo_bytesLoadedGet(void *arg, uint32_t *out)
{
    if (fl_display_LoaderInfo_GetContentDispObj(arg) != 0)
    {
        Object_1422577a0 *obj = (Object_1422577a0 *)fl_display_LoaderInfo_GetContentDispObj(arg);
        Object_1422577a0 *result = obj->unk210();
        *out = result->sub->value;
    }
    else
    {
        *out = ((Source_1422577a0 *)arg)->value;
    }
}
}   // namespace f4m_1422577a0

// @f4 0x1422577f0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::bytesTotalGet   as3_obj_display_loaderinfo.cpp:138
namespace f4m_142257800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual Object2* vf66();
};

struct Object2
{
    uint8_t pad0[0x38];
    Object3* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    Object5* m40; // +0x40
};

struct Object5
{
    uint8_t pad0[0x50];
    int m50; // +0x50
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x5c];
    int m5c; // +0x5c
};

Object* fl_display_LoaderInfo_GetContentDispObj(void*);

void fl_display_LoaderInfo_bytesTotalGet(Object7* apArg1, Object6* apArg2)
{
    Object* result = (Object*)fl_display_LoaderInfo_GetContentDispObj(apArg1);
    if (result != 0)
    {
        Object* result2 = (Object*)fl_display_LoaderInfo_GetContentDispObj(apArg1);
        Object2* result3 = (Object2*)result2->vf66();
        apArg2->m0 = result3->m38->m18->m40->m50;
        return;
    }
    apArg2->m0 = apArg1->m5c;
}
}   // namespace f4m_142257800

// @f4 0x1422578a0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::childAllowsParentGet   as3_obj_display_loaderinfo.cpp:148
namespace f4m_1422578b0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void childAllowsParentGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::childAllowsParentGet() is not implemented"
void LoaderInfo::childAllowsParentGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::childAllowsParentGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422578b0

// @f4 0x1422578d0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::childSandboxBridgeGet   as3_obj_display_loaderinfo.cpp:155
namespace f4m_1422578e0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_display {

class LoaderInfo
{
public:
    void childSandboxBridgeGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::childSandboxBridgeGet() is not implemented"
void LoaderInfo::childSandboxBridgeGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::childSandboxBridgeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422578e0

// @f4 0x142257900
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::childSandboxBridgeSet   as3_obj_display_loaderinfo.cpp:162
namespace f4m_142257910 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void childSandboxBridgeSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::childSandboxBridgeSet() is not implemented"
void LoaderInfo::childSandboxBridgeSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::childSandboxBridgeSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142257910

// @f4 0x142257980
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::clone   as3_obj_display_bitmapdata.cpp:339
namespace f4m_142257990 {
// src: PC_PDB_2019 0x142257990 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142edb450[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void AS3_RefCountBaseGC_ReleaseInternal(uint8_t*);
void fl_Object_ctor_3(uint8_t*, uint8_t*);

void fl_display_BitmapData_clone(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    t0 = *(uint64_t*)(self + 0x28);
    r1 = AS3_Traits_Alloc((uint8_t*)t0);
    if (((uint64_t)r1 != (uint64_t)0)) {
        fl_Object_ctor_3(r1, (uint8_t*)t0);
        *(uint64_t*)(r1) = (uint64_t)DAT_142edb450;
        *(uint64_t*)(r1 + 0x40) = (uint64_t)0;
        *(uint64_t*)(r1 + 0x48) = (uint64_t)0;
        *(uint64_t*)(r1 + 0x50) = (uint64_t)0;
        *(uint64_t*)(r1 + 0x58) = (uint64_t)0;
        ((uint8_t*)(r1 + 0x60))[0] = (uint8_t)0x1;
        *(uint32_t*)(r1 + 0x64) = 0;
        v0 = 0;
        v1 = r1;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t2 = *(uint64_t*)(a1);
    if (((uint64_t)v1 != t2)) {
        if ((t2 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t2 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)(a1) = (t2 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) - 1);
                    AS3_RefCountBaseGC_ReleaseInternal((uint8_t*)t2);
                }
            }
        }
        *(uint64_t*)(a1) = (uint64_t)v1;
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x58) = *(uint32_t*)(self + 0x58);
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x5c) = *(uint32_t*)(self + 0x5c);
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x60) = (uint8_t)*(uint8_t*)(self + 0x60);
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x64) = *(uint32_t*)(self + 0x64);
}
}   // namespace f4m_142257990

// @f4 0x142257a50
// Scaleform::GFx::AS3::Instances::fl_display::Loader::close   as3_obj_display_loader.cpp:96
namespace f4m_142257a60 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142257a60;
struct Object2_142257a60;
struct Object3_142257a60;

struct Object_142257a60
{
    uint8_t pad0[0x28];
    Object2_142257a60* m28; // +0x28
};

struct Object2_142257a60
{
    uint8_t pad0[0x80];
    Object3_142257a60* m80; // +0x80
};

struct Object3_142257a60
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void AS3_MovieRoot_UnloadMovie(void*, Object_142257a60*, int, int);

void fl_display_Loader_close(Object_142257a60* apArg1)
{
    AS3_MovieRoot_UnloadMovie(apArg1->m28->m80->m2d0, apArg1, 0, 0);
}
}   // namespace f4m_142257a60

// @f4 0x142257df0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::contains   as3_obj_display_displayobjectcontainer.cpp:224
namespace f4m_142257e00 {
struct ContextHolder_142257e00
{
    uint8_t unk00[0x80];                  
    void* unk80;                          
};

struct Manager_142257e00
{
    uint8_t unk00[0x28];                  
    ContextHolder_142257e00* holder;      
    uint8_t unk30[0x30];                  
    void* unk60;                          
};

struct Source_142257e00
{
    uint8_t unk00[0x60];                  
    void* unk60;                          
};

struct RefCounted_142257e00
{
    uint8_t unk00[0x18];                  
    int32_t refCount;                     
};

struct Local_142257e00
{
    uint8_t unk00[8];                     
    RefCounted_142257e00* refCounted;     
};

void* VM_Error_ctor(Local_142257e00* local, int id, void* context);
void AS3_VM_ThrowTypeError(void* context, void* data);
void GFx_ASStringNode_ReleaseNode(RefCounted_142257e00* ref);
bool GFx_DisplayObjContainer_Contains(void* a, void* b);

void fl_display_DisplayObjectContainer_contains(Manager_142257e00* manager, bool* result, Source_142257e00* source)
{
    if (source == 0)
    {
        Local_142257e00 local;
        void* context = manager->holder->unk80;
        void* data = VM_Error_ctor(&local, 0x7d7, context);
        AS3_VM_ThrowTypeError(context, data);
        RefCounted_142257e00* ref = local.refCounted;
        if (--ref->refCount == 0)
            GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        *result = GFx_DisplayObjContainer_Contains(manager->unk60, source->unk60);
    }
}
}   // namespace f4m_142257e00

// @f4 0x142257e50
// Scaleform::GFx::AS3::Instances::fl_display::Loader::contentGet   as3_obj_display_loader.cpp:189
namespace f4m_142257e60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x60];
    Object3* m60; // +0x60
};

struct Object3
{
    uint8_t pad0[0xe0];
    unsigned int me0; // +0xe0
};

void fl_display_DisplayObjectContainer_getChildAt(Object2*, Object*, int);

Object* fl_display_Loader_contentGet(Object2* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    if (apArg1->m60->me0 > 0)
    {
        fl_display_DisplayObjectContainer_getChildAt(apArg1, apArg2, 0);
    }
    return apArg2;
}
}   // namespace f4m_142257e60

// @f4 0x142257e80
// Scaleform::GFx::AS3::Instances::fl_display::Loader::contentGet   as3_obj_display_loader.cpp:79
namespace f4m_142257e90 {
// src: PC_PDB_2019 0x142257e90

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned int N>
class RefCountBaseGC {
    unsigned char pad_[0x20];
    unsigned int refCount_;
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_display {

class DisplayObject;
class DisplayObjectContainer;
class Loader;

} // namespace fl_display
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;

    ~SPtr() {
        T* p = pObject;
        if (!p)
            return;
        if ((uintptr_t)p & 1) {
            pObject = (T*)((unsigned char*)p - 1);
            return;
        }
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }

    void Clear() {
        if (pObject) {
            this->~SPtr();
            pObject = 0;
        }
    }
};

namespace Instances {
namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {
};

struct CharObj {
    char pad_[0xe0];
    unsigned int numChildren;
};

class DisplayObjectContainer {
public:
    char pad_[0x60];
    CharObj* pDispObj;

    void getChildAt(SPtr<DisplayObject>& result, long index);
};

class Loader : public DisplayObjectContainer {
public:
    void contentGet(SPtr<DisplayObject>& result);
};

void Loader::contentGet(SPtr<DisplayObject>& result) {
    if (pDispObj->numChildren > 0) {
        getChildAt(result, 0);
    } else {
        result.Clear();
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142257e90

// @f4 0x142257ef0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::contentGet   as3_obj_display_loaderinfo.cpp:327
namespace f4m_142257f00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_LoaderInfo_contentGet(void*, Object*);

void* fl_display_LoaderInfo_contentGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_LoaderInfo_contentGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142257f00

// @f4 0x142257f10
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::contentGet   as3_obj_display_loaderinfo.cpp:169
namespace f4m_142257f20 {
struct RefCounted_142257f20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_142257f20
{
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
    RefCounted_142257f20* ptr;  
};

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_142257f20* object);

void fl_display_LoaderInfo_contentGet(Holder_142257f20* holder, RefCounted_142257f20** target)
{
    RefCounted_142257f20* const* slot = &holder->ptr;
    if (slot == target)
        return;

    RefCounted_142257f20* old = holder->ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    RefCounted_142257f20* incoming = *target;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *target = (RefCounted_142257f20*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal(incoming);
        }
    }

    *target = holder->ptr;
}
}   // namespace f4m_142257f20

// @f4 0x142257f90
// Scaleform::GFx::AS3::Instances::fl_display::Loader::contentLoaderInfoGet   as3_obj_display_loader.cpp:195
namespace f4m_142257fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_Loader_contentLoaderInfoGet(void*, Object*);

void* fl_display_Loader_contentLoaderInfoGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_Loader_contentLoaderInfoGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142257fa0

// @f4 0x142257fb0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::contentLoaderInfoGet   as3_obj_display_loader.cpp:89
namespace f4m_142257fc0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() throw()
    {
        RefCount++;
        RefCount &= 0x8fbfffff;
    }
private:
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
public:
    char pad00[0x20];
    uint32_t RefCount;       // 0x20
};
typedef RefCountBaseGC<328> RefObject;

template <class T>
class SPtr
{
public:
    void Release() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((char*)p - 1);
            else
            {
                uint32_t bits = p->RefCount;
                if (bits & 0x3fffff)
                {
                    p->RefCount = bits - 1;
                    p->ReleaseInternal();
                }
            }
        }
    }
    SPtr& operator=(const SPtr& other) throw()
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_display {

class LoaderInfo : public RefObject
{
};

class DisplayObjectContainer
{
public:
    char pad[0x78];
};

class Loader : public DisplayObjectContainer
{
public:
    void contentLoaderInfoGet(SPtr<LoaderInfo>& result);
    SPtr<LoaderInfo> pContentLoaderInfo;    // 0x78
};

// src: PC_PDB_2019 0x142257fc0
void Loader::contentLoaderInfoGet(SPtr<LoaderInfo>& result)
{
    result = pContentLoaderInfo;
}

} }

}}}
}   // namespace f4m_142257fc0

// @f4 0x142258100
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::contextMenuGet   as3_obj_display_interactiveobject.cpp:69
namespace f4m_142258110 {
struct RefCounted_142258110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_142258110
{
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
    RefCounted_142258110* ptr;  
};

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_142258110* object);

void fl_display_InteractiveObject_contextMenuGet(Holder_142258110* holder, RefCounted_142258110** target)
{
    RefCounted_142258110* const* slot = &holder->ptr;
    if (slot == target)
        return;

    RefCounted_142258110* old = holder->ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    RefCounted_142258110* incoming = *target;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *target = (RefCounted_142258110*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal(incoming);
        }
    }

    *target = holder->ptr;
}
}   // namespace f4m_142258110

// @f4 0x142258180
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::contextMenuSet   as3_obj_display_interactiveobject.cpp:76
namespace f4m_142258190 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Traits
{
public:
    char pad[0x70];
    uint8_t TraitsFlags;        // 0x70
};

class Value
{
public:
    uint32_t Flags;             // 0x00
    char pad04[0x0c];
    void* pObject;              // 0x10
    char pad18[8];
    bool IsObject() const { uint32_t kind = Flags & 0x1f; return kind >= 12 && kind <= 15; }
};

template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

class VM
{
public:
    enum ErrorID { eNullPointerError = 0x40a };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    Traits& GetValueTraits(const Value& value) const throw();
    void ThrowUninitializedError(const Error& err) throw();
};

struct VMHolder
{
    char pad[0x80];
    VM* vm;                         // 0x80
};

namespace Instances {
namespace fl {
class Object
{
public:
    char pad00[0x28];
    VMHolder* pTraits;              // 0x28
    VM& GetVM() { return *pTraits->vm; }
};
}

namespace fl_display {

class DisplayObject : public fl::Object
{
public:
    char pad30[0x70 - 0x30];
};

class InteractiveObject : public DisplayObject
{
public:
    void contextMenuSet(const Value& result, const Value& value);
    SPtr<fl::Object> pContextMenu;      // 0x70
};

// src: PC_PDB_2019 0x142258190
void InteractiveObject::contextMenuSet(const Value& result, const Value& value)
{
    if (value.IsObject())
    {
        Traits& traits = GetVM().GetValueTraits(value);
        if ((uint8_t)(~(traits.TraitsFlags >> 5) & 1))
        {
            pContextMenu.SetPtr((fl::Object*)value.pObject);
            return;
        }
    }
    VM& vm = GetVM();
    vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
}

}
}
}
}
}
}   // namespace f4m_142258190

// @f4 0x142258660
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::currentFrameGet   as3_obj_display_movieclip.cpp:117
namespace f4m_142258670 {
struct CounterSource_142258670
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
    virtual void unk1d8();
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
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual int unk358();
};

struct Holder_142258670
{
    char unk00[0x60];
    CounterSource_142258670* source;
};

void fl_display_MovieClip_currentFrameGet(Holder_142258670* holder, int* out)
{
    CounterSource_142258670* source = holder->source;
    if (source == 0)
    {
        *out = 0;
        return;
    }
    *out = source->unk358() + 1;
}
}   // namespace f4m_142258670

// @f4 0x142258690
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::currentFrameLabelGet   as3_obj_display_movieclip.cpp:131
namespace f4m_1422586a0 {
namespace Scaleform {
namespace GFx {

class ASStringManager;
class ASString;

// A reference-counted string node. The character data pointer carries flags in
// its low two bits; the text itself follows the string block header.
struct ASStringNode
{
    char* pData;                  // +0x00: character data (low 2 bits are flags)
    ASStringManager* pManager;    // +0x08: manager that owns this node
    uint8_t pad10[0x8];           // +0x10
    int RefCount;                 // +0x18

    void AddRef()
    {
        ++RefCount;
    }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* GetText() const
    {
        return (const char*)(((uintptr_t)pData & ~(uintptr_t)3) + 0xc);
    }
};

// The string manager keeps the shared empty string node inside itself.
class ASStringManager
{
public:
    uint8_t pad0[0x68];           // +0x00
    ASStringNode EmptyNode;       // +0x68: shared empty string node

    ASStringNode* CreateStringNode(const char* ptext);
};

// A counted string reference.
class ASString
{
public:
    ASStringNode* pNode;
};

// The AS3 instance's owner block; the AS3 state hangs off +0x80.
struct AS3OwnerBlock
{
    uint8_t pad0[0x80];
    void* pState;                 // +0x80
};

// AS3 state; the block holding the string manager is at +0x10.
struct AS3State
{
    uint8_t pad0[0x10];
    void* pStringBlock;           // +0x10
};

struct AS3StringBlock
{
    uint8_t pad0[0x208];
    ASStringManager* pStringManager;   // +0x208
};

// The display object whose current frame the label belongs to.
struct DisplayObject
{
    void** vtable;
    uint8_t pad8[0x108];
    void* pFrameState;            // +0x110
};

struct FrameState
{
    void** vtable;
};

namespace AS3 {
namespace Instances {
namespace fl_display {

class MovieClip
{
public:
    uint8_t pad0[0x28];
    AS3OwnerBlock* m28;           // +0x28
    uint8_t pad30[0x30];
    DisplayObject* m60;           // +0x60

    void currentFrameLabelGet(ASString& result);
};

// src: PC_PDB_2019 0x1422586a0
void MovieClip::currentFrameLabelGet(ASString& result)
{
    AS3OwnerBlock* pOwner = this->m28;
    DisplayObject* pDisplay = this->m60;
    void* pState = pOwner->pState;

    int frame = ((int (*)(DisplayObject*))pDisplay->vtable[0x358 / 8])(pDisplay);

    FrameState* pFrameState = (FrameState*)pDisplay->pFrameState;
    int exactFr;
    ASStringNode* pLabel = ((ASStringNode* (*)(FrameState*, int, int*))
        pFrameState->vtable[0x70 / 8])(pFrameState, frame, &exactFr);

    if (pLabel != 0 && frame == exactFr)
    {
        const char* pText = (const char*)(((uintptr_t)pLabel->pData & ~(uintptr_t)3) + 0xc);
        AS3State* pStateObj = (AS3State*)pState;
        void* pStringBlock = pStateObj->pStringBlock;
        ASStringManager* pManager = ((AS3StringBlock*)pStringBlock)->pStringManager;
        ASStringNode* pNew = pManager->CreateStringNode(pText);

        // References for the temporary string and for result; the temporary's
        // reference is dropped again below.
        pNew->RefCount += 2;

        ASStringNode* pOld = result.pNode;
        pOld->Release();

        result.pNode = pNew;

        pNew->Release();
    }
    else
    {
        ASStringNode* pOld = result.pNode;
        ASStringNode* pNew = (ASStringNode*)((char*)pOld->pManager + 0x68);
        pNew->AddRef();

        pOld = result.pNode;
        pOld->Release();

        result.pNode = pNew;
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422586a0

// @f4 0x142258760
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::currentLabelGet   as3_obj_display_movieclip.cpp:150
namespace f4m_142258770 {
struct ASStringNode {
    const char* pData;
    uint8_t* pBase;
    uint8_t pad10[0x8];
    int refCount;
};

struct ASString {
    ASStringNode* pNode;
};

struct ObjX {
    uint8_t pad0[0x10];
    void* m10;
};

struct ObjY {
    uint8_t pad0[0x208];
    void* m208;
};

struct Obj28 {
    uint8_t pad0[0x80];
    void* m80;
};

struct Obj60 {
    void** vtable;
    uint8_t pad8[0x108];
    void* m110;
};

struct Obj110 {
    void** vtable;
};

struct MovieClip {
    uint8_t pad0[0x28];
    Obj28* m28;
    uint8_t pad30[0x30];
    Obj60* m60;

    void currentLabelGet(ASString& result);
};

ASStringNode* GFx_ASStringManager_CreateStringNode(void* manager, const char* text);
void GFx_ASStringNode_ReleaseNode(ASStringNode* node);

// src: PC_PDB_2019 0x142258770
void MovieClip::currentLabelGet(ASString& result)
{
    Obj28* pdef = this->m28;
    Obj60* pmc = this->m60;
    void* pimpl = pdef->m80;

    int fr = ((int (*)(Obj60*))pmc->vtable[0x358 / 8])(pmc);

    Obj110* pframe = (Obj110*)pmc->m110;
    ASStringNode* pnode = ((ASStringNode* (*)(Obj110*, int, int*))pframe->vtable[0x70 / 8])(pframe, fr, &fr);

    if (pnode != nullptr)
    {
        const char* ptext = pnode->pData;
        ObjY* pholder = (ObjY*)((ObjX*)pimpl)->m10;
        void* mgr = pholder->m208;
        ASStringNode* pnew = GFx_ASStringManager_CreateStringNode(mgr, (const char*)(((uintptr_t)ptext) & ~3ULL) + 0xc);
        pnew->refCount += 2;

        ASStringNode* pold = result.pNode;
        if (--pold->refCount == 0)
            GFx_ASStringNode_ReleaseNode(pold);

        result.pNode = pnew;

        if (--pnew->refCount == 0)
            GFx_ASStringNode_ReleaseNode(pnew);
    }
    else
    {
        ASStringNode* pempty = (ASStringNode*)((uint8_t*)result.pNode->pBase + 0x68);
        pempty->refCount++;

        ASStringNode* pold = result.pNode;
        if (--pold->refCount == 0)
            GFx_ASStringNode_ReleaseNode(pold);

        result.pNode = pempty;
    }
}
}   // namespace f4m_142258770

// @f4 0x142258830
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::currentLabelsGet   as3_obj_display_movieclip.cpp:609
namespace f4m_142258840 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_MovieClip_currentLabelsGet(void*, Object*);

void* fl_display_MovieClip_currentLabelsGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_MovieClip_currentLabelsGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142258840

// @f4 0x142258850
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::currentLabelsGet   as3_obj_display_movieclip.cpp:169
namespace f4m_142258860 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void*);
extern "C" void fl_display_MovieClip_currentSceneGet(void*, void*);
extern "C" void fl_display_Scene_labelsGet(void*, void*);

void fl_display_MovieClip_currentLabelsGet(void* apArg1, Object* apArg2)
{
    Object3* scene = 0;
    fl_display_MovieClip_currentSceneGet(apArg1, &scene);
    if (scene != 0)
    {
        fl_display_Scene_labelsGet(scene, apArg2);
    }
    else
    {
        if (apArg2->m0 == 0)
        {
            return;
        }
        if ((((unsigned __int64)apArg2->m0) & 1) != 0)
        {
            apArg2->m0 = (Object2*)((uint8_t*)apArg2->m0 - 1);
        }
        else
        {
            if ((apArg2->m0->m20 & 0x3fffff) != 0)
            {
                void* value4 = apArg2->m0;
                auto t1 = apArg2->m0->m20;
                apArg2->m0->m20 = t1 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value4);
            }
        }
        apArg2->m0 = 0;
    }
    if (scene != 0 && (((unsigned __int64)scene) & 1) == 0 && (scene->m20 & 0x3fffff) != 0)
    {
        void* value8 = scene;
        scene->m20 = scene->m20 - 1;
        AS3_RefCountBaseGC_ReleaseInternal(value8);
    }
}
}   // namespace f4m_142258860

// @f4 0x1422588f0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::currentSceneGet   as3_obj_display_movieclip.cpp:615
namespace f4m_142258900 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_MovieClip_currentSceneGet(void*, Object*);

void* fl_display_MovieClip_currentSceneGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_MovieClip_currentSceneGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142258900

// @f4 0x142258910
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::currentSceneGet   as3_obj_display_movieclip.cpp:181
namespace f4m_142258920 {
struct SceneInfo;

extern const char DAT_142ede080[]; // "flash.display.Scene"
extern void* AS3_VM_GetClass(void* vm, const void* name, void* domain);
extern void AS3_RefCountBaseGC_ReleaseInternal(void* object);
extern void AS3_ASVM_constructInstance(void* vm, void* result, void* cls, unsigned int flags, const void* args);
extern void Scaleform_RefCountNTSImpl_Release(void* obj);
extern SceneInfo* MovieDataDef_LoadTaskData_GetScenes(void* loadData, unsigned __int64* cnt);

// src: PDB 1.10.155 Scaleform::GFx::AS3::SPtr
template <class T>
struct SPtr
{
    T* pObject;
};

struct DisplayObject;
struct ScrollRectInfo;

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject vtable slots used here
struct DisplayObjectVtbl
{
    char pad00[0x210];
    DisplayObject* (__fastcall* GetMovie)(DisplayObject* self); // +0x210
    char pad218[0x140];
    unsigned int (__fastcall* GetFrame)(DisplayObject* self);   // +0x358
};

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject::ScrollRectInfo
struct ScrollRectInfoVtbl
{
    char pad00[0x20];
    unsigned int (__fastcall* GetKind)(ScrollRectInfo* self); // +0x20
};
struct ScrollRectInfo
{
    ScrollRectInfoVtbl* vftable;
};

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject
struct DisplayObject
{
    DisplayObjectVtbl* vftable; // +0x00
    unsigned int RefCount;      // +0x08
    char pad0c[0x104];
    ScrollRectInfo* pScrollRect; // +0x110
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::SceneInfo
struct SceneInfo
{
    char pad00[0x10];
    unsigned int Offset;    // +0x10
    unsigned int NumFrames; // +0x14
    char pad18[0x20];
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl_display::Scene
struct Scene
{
    char pad00[0x20];
    unsigned int RefCount;         // +0x20
    char pad24[0x1c];
    SceneInfo* pSceneInfo;         // +0x40
    DisplayObject* pDisplayObject; // +0x48
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits
{
    char pad00[0x80];
    void* pVM; // +0x80
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM
{
    char pad00[0x1a0];
    void* CurrentDomain; // +0x1a0
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::LoadTaskData
struct LoadTaskData {};
struct LoadTaskHolder
{
    char pad00[0x40];
    LoadTaskData* pLoadTaskData; // +0x40
};
struct MovieDefHolder
{
    char pad00[0x18];
    LoadTaskHolder* pHolder; // +0x18
};
struct MovieRoot
{
    char pad00[0x38];
    MovieDefHolder* pDefHolder; // +0x38
};

// src: PDB 1.10.155 Scaleform::GFx::StringDataPtr
struct StringDataPtr
{
    const char* pStr;
    unsigned __int64 Size;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl_display::MovieClip
struct MovieClip
{
    char pad00[0x28];
    Traits* pTraits;      // +0x28
    char pad30[0x30];
    DisplayObject* pDispObj; // +0x60
};

// fl_display_MovieClip_currentSceneGet: MovieClip::currentSceneGet, reads the scene at the current frame.
// src: PC_PDB_2019 0x142258920
void fl_display_MovieClip_currentSceneGet(MovieClip* self, SPtr<Scene>& result)
{
    Scene* pObject = result.pObject;
    if (pObject != nullptr)
    {
        if ((reinterpret_cast<unsigned __int64>(pObject) & 1) != 0)
        {
            result.pObject = reinterpret_cast<Scene*>(reinterpret_cast<char*>(pObject) - 1);
        }
        else
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(pObject);
            }
        }
        result.pObject = nullptr;
    }

    unsigned __int64 cnt;
    DisplayObject* dispObj = self->pDispObj;
    Traits* traits = self->pTraits;
    VM* vm = (VM*)traits->pVM;
    ScrollRectInfo* scrollRect = dispObj->pScrollRect;

    if (scrollRect->vftable->GetKind(scrollRect) == 2)
    {
        unsigned int frame = dispObj->vftable->GetFrame(dispObj);
        DisplayObjectVtbl* movieVtbl = dispObj->vftable;
        cnt = 0;
        MovieRoot* movie = (MovieRoot*)movieVtbl->GetMovie(dispObj);
        void* loadData = movie->pDefHolder->pHolder->pLoadTaskData;
        SceneInfo* scenes = MovieDataDef_LoadTaskData_GetScenes(loadData, &cnt);
        unsigned __int64 index = 0;
        if (cnt != 0)
        {
            unsigned int* pOffset = &scenes->Offset;
            while (frame < pOffset[0] || frame >= pOffset[0] + pOffset[1])
            {
                ++index;
                pOffset += 14;
                if (index >= cnt)
                    goto after_search;
            }
            Traits* foundTraits = self->pTraits;
            StringDataPtr gname;
            gname.pStr = DAT_142ede080;
            gname.Size = 19;
            VM* vmForClass = (VM*)foundTraits->pVM;
            void* cls = AS3_VM_GetClass(vmForClass, &gname, vmForClass->CurrentDomain);
            AS3_ASVM_constructInstance(vm, &result, cls, 0, nullptr);
            result.pObject->pSceneInfo = &scenes[index];
        }
    }
after_search:

    if (result.pObject == nullptr)
    {
        StringDataPtr gname;
        gname.pStr = DAT_142ede080;
        gname.Size = 19;
        VM* vm2 = (VM*)self->pTraits->pVM;
        void* cls = AS3_VM_GetClass(vm2, &gname, vm2->CurrentDomain);
        SPtr<Scene>* tmp = reinterpret_cast<SPtr<Scene>*>(&cnt);
        tmp->pObject = nullptr;
        AS3_ASVM_constructInstance(vm2, tmp, cls, 0, nullptr);
        DisplayObject* newDisp = self->pDispObj;
        Scene* newScene = tmp->pObject;
        if (newDisp != nullptr)
            ++newDisp->RefCount;
        void* oldDisp = newScene->pDisplayObject;
        if (oldDisp != nullptr)
            Scaleform_RefCountNTSImpl_Release(oldDisp);
        newScene->pDisplayObject = newDisp;

        Scene* v25 = tmp->pObject;
        if (tmp != &result)
        {
            if (v25 != nullptr)
            {
                ++v25->RefCount;
                v25->RefCount &= 0x8FBFFFFF;
            }
            Scene* oldResult = result.pObject;
            if (oldResult != nullptr)
            {
                if ((reinterpret_cast<unsigned __int64>(oldResult) & 1) != 0)
                {
                    result.pObject = reinterpret_cast<Scene*>(reinterpret_cast<char*>(oldResult) - 1);
                }
                else
                {
                    unsigned int refCount = oldResult->RefCount;
                    if ((refCount & 0x3FFFFF) != 0)
                    {
                        oldResult->RefCount = refCount - 1;
                        AS3_RefCountBaseGC_ReleaseInternal(oldResult);
                    }
                }
            }
            v25 = tmp->pObject;
            result.pObject = v25;
        }
        Scene* finalScene = v25;
        if (finalScene != nullptr && (reinterpret_cast<unsigned __int64>(finalScene) & 1) == 0)
        {
            unsigned int refCount = finalScene->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                finalScene->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(finalScene);
            }
        }
    }
}
}   // namespace f4m_142258920

// @f4 0x142258bd0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::curveTo   as3_obj_display_graphics.h:194
namespace f4m_142258be0 {
extern const float DAT_142c5b754;

void AS3_Value_GetUndefined(void* self);
void GFx_DrawingContext_CurveTo(void* target, float x, float y, float z, float w);
void GFx_DisplayObjectBase_InvalidateHitResult(void* target);

struct Object_142258be0 {
    uint8_t unk00[0x40];
    void* field40;
    void* field48;
};

void fl_display_Graphics_curveTo(Object_142258be0* self, double x, double y, double z, double w)
{
    AS3_Value_GetUndefined(self);

    float scale = DAT_142c5b754;
    float fx = (float)x * scale;
    float fy = (float)y * scale;
    float fz = (float)z * scale;
    float fw = (float)w * scale;

    GFx_DrawingContext_CurveTo(self->field40, fx, fy, fz, fw);
    GFx_DisplayObjectBase_InvalidateHitResult(self->field48);
}
}   // namespace f4m_142258be0

// @f4 0x142258d90
// Scaleform::GFx::AS3::Instances::fl_display::Stage::dispatchEvent   as3_obj_display_stage.cpp:556
namespace f4m_142258da0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_events_EventDispatcher_dispatchEvent();

void fl_display_Stage_dispatchEvent(void)
{
    fl_events_EventDispatcher_dispatchEvent();
    return;
}
}   // namespace f4m_142258da0

// @f4 0x142258da0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::displayStateGet   as3_obj_display_stage.cpp:239
namespace f4m_142258db0 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void displayStateGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::displayStateGet() is not implemented"
void Stage::displayStateGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::displayStateGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142258db0

// @f4 0x142258dd0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::displayStateSet   as3_obj_display_stage.cpp:246
namespace f4m_142258de0 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void displayStateSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::displayStateSet() is not implemented"
void Stage::displayStateSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::displayStateSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142258de0

// @f4 0x142258e30
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::doubleClickEnabledGet   as3_obj_display_interactiveobject.cpp:91
namespace f4m_142258e40 {
namespace Scaleform { namespace GFx {
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
};
class DisplayObject {
public:
    bool IsInteractiveObject() const {
        return (*reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x6a) & 0x80) != 0;
    }
};
class InteractiveObject : public DisplayObject {
public:
    AvmInteractiveObjBase* GetAvmIntObj() {
        const size_t avmOffset = *(reinterpret_cast<const unsigned char*>(this) + 0x6d);
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + avmOffset * 4)->ToAvmInteractiveObjBase();
    }
};
namespace AS3 {
class VMAppDomain;
namespace Instances { namespace fl_display { class DisplayObject; }}
template<class T> class SPtr {
public:
    T* pointer;
};
class AvmDisplayObj : public AvmDisplayObjBase {
protected:
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
public:
    bool DoubleClickEnabled() const { return (*(reinterpret_cast<const unsigned char*>(this) + 0x41) & 2) != 0; }
};
namespace Instances { namespace fl_display {
class DisplayObject {
protected:
    GFx::DisplayObject* GetDisplayObject() const {
        return *reinterpret_cast<GFx::DisplayObject* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
class InteractiveObject : public DisplayObject {
public:
    void doubleClickEnabledGet(bool& result);
};

// src: PC_PDB_2019 0x142258e40
void InteractiveObject::doubleClickEnabledGet(bool& result)
{
    GFx::DisplayObject* display = GetDisplayObject();
    GFx::InteractiveObject* interactive = display->IsInteractiveObject() ? static_cast<GFx::InteractiveObject*>(display) : 0;
    AvmInteractiveObj* avm = interactive ? static_cast<AvmInteractiveObj*>(interactive->GetAvmIntObj()) : 0;
    result = avm->DoubleClickEnabled();
}
}}}}}
}   // namespace f4m_142258e40

// @f4 0x142258e90
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::doubleClickEnabledSet   as3_obj_display_interactiveobject.cpp:99
namespace f4m_142258ea0 {
// src: PC_PDB_2019 0x142258ea0 (declaration types; members are read and written at byte offsets)

struct Value142258ea0 { uint64_t Flags; void* Bonus; uint64_t v; };

struct AvmInteractiveObjBase142258ea0
{
    virtual void Unk0();
};

struct AvmDisplayObjBase142258ea0
{
    virtual void Unk0();
    virtual AvmInteractiveObjBase142258ea0* ToAvmInteractiveObjBase();
};

struct AvmDisplayObj142258ea0 : AvmDisplayObjBase142258ea0
{
    uint8_t pad08[0x30];
};

struct AvmInteractiveObj142258ea0 : AvmDisplayObj142258ea0, AvmInteractiveObjBase142258ea0
{
    uint8_t pad40;
    uint8_t Flags;
    void SetDoubleClickEnabled(bool v)
    {
        if (v) Flags |= 2;
        else Flags &= ~2;
    }
};

struct InteractiveObject142258ea0;

struct DisplayObjectBase142258ea0
{
    uint8_t pad00[0x6a];
    uint16_t Flags;
    uint8_t pad6c;
    uint8_t AvmObjOffset;

    bool IsInteractiveObject() const { return (Flags & 0x80) != 0; }
    InteractiveObject142258ea0* CharToInteractiveObject()
    {
        return IsInteractiveObject() ? (InteractiveObject142258ea0*)this : 0;
    }
    AvmDisplayObjBase142258ea0* GetAvmObjImpl() const
    {
        return (AvmDisplayObjBase142258ea0*)((size_t)this + (size_t)AvmObjOffset * 4);
    }
};

struct InteractiveObject142258ea0 : DisplayObjectBase142258ea0
{
    AvmInteractiveObjBase142258ea0* GetAvmIntObj() const
    {
        return GetAvmObjImpl()->ToAvmInteractiveObjBase();
    }
};

static inline AvmInteractiveObj142258ea0* ToAvmInteractiveObj(InteractiveObject142258ea0* po)
{
    return po ? static_cast<AvmInteractiveObj142258ea0*>(po->GetAvmIntObj()) : 0;
}

class AS3InteractiveObject142258ea0
{
public:
    uint8_t pad00[0x60];
    DisplayObjectBase142258ea0* pDispObj;

    InteractiveObject142258ea0* GetIntObj() const { return pDispObj->CharToInteractiveObject(); }
    AvmInteractiveObj142258ea0* GetAvmIntObj() const { return ToAvmInteractiveObj(GetIntObj()); }

    void fl_display_InteractiveObject_doubleClickEnabledSet(const Value142258ea0& result, bool value);
};

void AS3InteractiveObject142258ea0::fl_display_InteractiveObject_doubleClickEnabledSet(const Value142258ea0& result, bool value)
{
    (void)result;
    GetAvmIntObj()->SetDoubleClickEnabled(value);
}
}   // namespace f4m_142258ea0

// @f4 0x142258f00
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::downStateGet   as3_obj_display_simplebutton.cpp:205
namespace f4m_142258f10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_SimpleButton_downStateGet(void*, Object*);

void* fl_display_SimpleButton_downStateGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_SimpleButton_downStateGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142258f10

// @f4 0x142258f20
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::downStateGet   as3_obj_display_simplebutton.cpp:81
namespace f4m_142258f30 {
namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned N> class RefCountBaseGC
{
    void ReleaseInternal() const;
public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }
    void Release()
    {
        if (RefCount & 0x3FFFFF) {
            --RefCount;
            ReleaseInternal();
        }
    }
    char pad00[0x20];
    uint32_t RefCount;
};

namespace Instances { namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {};
class InteractiveObject { public: char pad00[0x78]; };

} }

template <class T> struct SPtr
{
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject) {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_display {

class SimpleButton : public InteractiveObject
{
public:
    void downStateGet(SPtr<DisplayObject>& result);

    SPtr<DisplayObject> OverStateObject;        // 0x78
    SPtr<DisplayObject> UpStateObject;          // 0x80
    SPtr<DisplayObject> DownStateObject;        // 0x88
    SPtr<DisplayObject> HitTestStateObject;     // 0x90
};

// src: PC_PDB_2019 0x142258f30
void SimpleButton::downStateGet(SPtr<DisplayObject>& result)
{
    result = DownStateObject;
}

} }

} } }
}   // namespace f4m_142258f30

// @f4 0x142258fa0
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::downStateSet   as3_obj_display_simplebutton.cpp:87
namespace f4m_142258fb0 {
// void Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::downStateSet(const Value& result, DisplayObject* value)
// src: PC_PDB_2019 0x142258fb0
namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {

class Value;

class AvmButton
{
public:
    void SetDownStateObject(GFx::DisplayObject* ch);
};

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad[0x60];
    GFx::DisplayObject* pDispObj;
    char pad2[8];
};

class SimpleButton : public DisplayObject
{
public:
    char pad3[8];
    SPtr<DisplayObject> OverStateObject;
    SPtr<DisplayObject> UpStateObject;
    SPtr<DisplayObject> DownStateObject;
    SPtr<DisplayObject> HitTestStateObject;

    AvmButton* GetAvmButton() const
    {
        GFx::DisplayObject* d = pDispObj;
        if (d == 0)
            return 0;
        return (AvmButton*)((unsigned int*)d + d->AvmObjOffset);
    }
    void downStateSet(const Value& result, DisplayObject* value);
};

// src: PC_PDB_2019 0x142258fb0
void SimpleButton::downStateSet(const Value& result, DisplayObject* value)
{
    GFx::DisplayObject* ch = value->pDispObj;
    GetAvmButton()->SetDownStateObject(ch);
    DownStateObject.SetPtr(value);
}

}}}}}
}   // namespace f4m_142258fb0

// @f4 0x142259400
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::drawCircle   as3_obj_display_graphics.cpp:196
namespace f4m_142259410 {
namespace Scaleform {
    template <class T>
    class Ptr {
    public:
        T* pObject;
    };

    namespace GFx {
        class DrawingContext {
        public:
            void MoveTo(float x, float y);
            void CurveTo(float cx, float cy, float ax, float ay);
        };

        class DisplayObjectBase {
        public:
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase {
        };

        namespace AS3 {
            class Value {
            public:
                unsigned long Flags;
                uint64_t Bonus;
                uint64_t ValueLo;
                uint64_t ValueHi;
            };

            namespace Instances {
                namespace fl {
                    class Object {
                    public:
                        uint64_t vtablePtr;
                        uint64_t refCountInfo;
                        uint64_t traitsPtr;
                        uint64_t dynamicAttrs;
                        uint64_t objectData4;
                        uint64_t objectData5;
                        uint64_t objectData6;
                        uint64_t objectData7;
                    };
                }

                namespace fl_display {
                    class Graphics : public fl::Object {
                    public:
                        void drawCircle(const Value& result, double x, double y, double radius);

                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };
                }
            }
        }
    }
}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

static inline float PixelsToTwips(float v) {
    return v * 20.0f;
}

// src: PC_PDB_2019 0x142259410
void Graphics::drawCircle(const Value&, double x, double y, double radius) {
    float fx = static_cast<float>(x);
    float fy = static_cast<float>(y);
    float fr = static_cast<float>(radius);

    pDrawing.pObject->MoveTo(PixelsToTwips(fx) + PixelsToTwips(fr), PixelsToTwips(fy));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy) + PixelsToTwips(fr),
        PixelsToTwips(fx),
        PixelsToTwips(fy) + PixelsToTwips(fr));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy) + PixelsToTwips(fr),
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy - fr),
        PixelsToTwips(fx),
        PixelsToTwips(fy - fr));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy - fr),
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy));

    pDispObj->InvalidateHitResult();
}
}   // namespace f4m_142259410

// @f4 0x1422596b0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::drawEllipse   as3_obj_display_graphics.cpp:244
namespace f4m_1422596c0 {
struct Graphics {
  char pad[64];
  void* pDrawing; // src: PDB 1.10.155
  void* pDispObj; // src: PDB 1.10.155
};

void GFx_DrawingContext_MoveTo(void* pDrawing, float x1, float y1);
void GFx_DrawingContext_CurveTo(void* pDrawing, float x1, float y1, float x2, float y2);
void GFx_DisplayObjectBase_InvalidateHitResult(void* pDispObj);

void fl_display_Graphics_drawEllipse(Graphics* thisPtr, const void* result, double x, double y, double width, double height)
{
  const float tanPIover8 = 0.41421356f, sinPIover4 = 0.70710678f;
  const float twips = 20.0f;
  float fxradius = (float)width * 0.5f;
  float fx = (float)x;
  float fyradius = (float)height * 0.5f;
  float fy = (float)y;

  fx = fx + fxradius;
  fy = fy + fyradius;
  GFx_DrawingContext_MoveTo(thisPtr->pDrawing, fxradius * twips + fx * twips, fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    fxradius * twips + fx * twips,
    tanPIover8 * fyradius * twips + fy * twips,
    sinPIover4 * fxradius * twips + fx * twips,
    sinPIover4 * fyradius * twips + fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    tanPIover8 * fxradius * twips + fx * twips,
    fyradius * twips + fy * twips,
    fx * twips,
    fyradius * twips + fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    fx * twips - tanPIover8 * fxradius * twips,
    fyradius * twips + fy * twips,
    fx * twips - sinPIover4 * fxradius * twips,
    sinPIover4 * fyradius * twips + fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    (fx - fxradius) * twips,
    tanPIover8 * fyradius * twips + fy * twips,
    (fx - fxradius) * twips,
    fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    (fx - fxradius) * twips,
    fy * twips - tanPIover8 * fyradius * twips,
    fx * twips - sinPIover4 * fxradius * twips,
    fy * twips - sinPIover4 * fyradius * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    fx * twips - tanPIover8 * fxradius * twips,
    (fy - fyradius) * twips,
    fx * twips,
    (fy - fyradius) * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    tanPIover8 * fxradius * twips + fx * twips,
    (fy - fyradius) * twips,
    sinPIover4 * fxradius * twips + fx * twips,
    fy * twips - sinPIover4 * fyradius * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    fx * twips + fxradius * twips,
    fy * twips - tanPIover8 * fyradius * twips,
    fx * twips + fxradius * twips,
    fy * twips);

  GFx_DisplayObjectBase_InvalidateHitResult(thisPtr->pDispObj);
}
}   // namespace f4m_1422596c0

// @f4 0x1422599c0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::drawGraphicsData   as3_obj_display_graphics.cpp:292
namespace f4m_1422599d0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_vec { class Vector_object; }
namespace fl_display {

class Graphics
{
public:
    void drawGraphicsData(const Value& result, fl_vec::Vector_object*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Graphics::drawGraphicsData() is not implemented"
void Graphics::drawGraphicsData(const Value&, fl_vec::Vector_object*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Graphics::drawGraphicsData() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422599d0

// @f4 0x14225af00
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::dropTargetGet   as3_obj_display_sprite.cpp:316
namespace f4m_14225af10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_Sprite_dropTargetGet(void*, Object*);

void* fl_display_Sprite_dropTargetGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_Sprite_dropTargetGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225af10

// @f4 0x14225af20
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::dropTargetGet   as3_obj_display_sprite.cpp:99
namespace f4m_14225af30 {
namespace Scaleform {
namespace Render {

template <class T>
class Point {
public:
    Point(T px, T py) : x(px), y(py) {}

    T x;
    T y;
};

}  // namespace Render

namespace GFx {

class InteractiveObject;

class MovieImpl {
public:
    InteractiveObject* GetTopMostEntity(const Render::Point<float>& pt, unsigned int flags, bool includeHidden,
                                        const InteractiveObject* exclude);
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr& SetPtr(T* p);
};

template <int N>
class RefCountBaseGC {
public:
    void Release() const {
        unsigned int& refCount = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(const_cast<RefCountBaseGC*>(this)) + 0x20);
        if (refCount & 0x3fffff) {
            refCount--;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

namespace Instances {
namespace fl_display {

class DisplayObject;

class DisplayObjectContainer {};

class Sprite : public DisplayObjectContainer {
public:
    void dropTargetGet(SPtr<DisplayObject>& result);
};

}  // namespace fl_display
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x14225af30
void Scaleform::GFx::AS3::Instances::fl_display::Sprite::dropTargetGet(SPtr<DisplayObject>& result)
{
    char* const self = reinterpret_cast<char*>(this);
    char* const renderObj = *reinterpret_cast<char**>(self + 0x60);
    char* const renderRoot = *reinterpret_cast<char**>(renderObj + 0x20);
    Scaleform::GFx::MovieImpl* const movie = *reinterpret_cast<Scaleform::GFx::MovieImpl**>(renderRoot + 0x10);

    Scaleform::Render::Point<float> mousePos(*reinterpret_cast<float*>(reinterpret_cast<char*>(movie) + 0x2208),
                                             *reinterpret_cast<float*>(reinterpret_cast<char*>(movie) + 0x220c));

    Scaleform::GFx::InteractiveObject* const top = movie->GetTopMostEntity(
        mousePos, 0, true, reinterpret_cast<const Scaleform::GFx::InteractiveObject*>(renderObj));
    if (top) {
        char* const topBytes = reinterpret_cast<char*>(top);
        char* sub = topBytes + static_cast<uintptr_t>(*reinterpret_cast<unsigned char*>(topBytes + 0x6d)) * 4;
        void** vtbl = *reinterpret_cast<void***>(sub);
        void* base = reinterpret_cast<void* (*)(void*)>(vtbl[1])(sub);
        DisplayObject* first = base ? reinterpret_cast<DisplayObject*>(reinterpret_cast<char*>(base) - 0x38) : nullptr;
        void** firstVtbl = *reinterpret_cast<void***>(first);
        reinterpret_cast<void (*)(void*, bool)>(firstVtbl[14])(first, true);

        sub = topBytes + static_cast<uintptr_t>(*reinterpret_cast<unsigned char*>(topBytes + 0x6d)) * 4;
        vtbl = *reinterpret_cast<void***>(sub);
        base = reinterpret_cast<void* (*)(void*)>(vtbl[1])(sub);
        DisplayObject* second = base ? reinterpret_cast<DisplayObject*>(reinterpret_cast<char*>(base) - 0x38) : nullptr;
        char* const secondBytes = reinterpret_cast<char*>(second);
        uintptr_t target = *reinterpret_cast<uintptr_t*>(secondBytes + 0x10);
        if (target == 0) {
            target = *reinterpret_cast<uintptr_t*>(secondBytes + 0x8);
        }
        if (target & 1) {
            target -= 1;
        }
        result.SetPtr(reinterpret_cast<DisplayObject*>(target));
    } else {
        DisplayObject* cur = result.pObject;
        if (cur != nullptr) {
            if (reinterpret_cast<uintptr_t>(cur) & 1) {
                result.pObject = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(cur) - 1);
            } else {
                reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(cur)->Release();
            }
            result.pObject = nullptr;
        }
    }
}
}   // namespace f4m_14225af30

// @f4 0x14225b020
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::enabledGet   as3_obj_display_movieclip.cpp:219
namespace f4m_14225b030 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_Enabled = 0x10 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class MovieClip
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "enabled" (property getter of the ActionScript class flash.display.MovieClip)
void MovieClip::enabledGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_Enabled) != 0;
}

}
}
}
}
}
}   // namespace f4m_14225b030

// @f4 0x14225b040
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::enabledGet   as3_obj_display_simplebutton.cpp:95
namespace f4m_14225b050 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_Enabled = 0x10 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class SimpleButton
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "enabled" (property getter of the ActionScript class flash.display.SimpleButton)
void SimpleButton::enabledGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_Enabled) != 0;
}

}
}
}
}
}
}   // namespace f4m_14225b050

// @f4 0x14225b060
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::enabledSet   as3_obj_display_movieclip.cpp:226
namespace f4m_14225b070 {
struct Flags_14225b070 { unsigned char unknown[0xb8]; unsigned bits; };
struct Owner_14225b070 { unsigned char unknown[0x60]; Flags_14225b070* flags; };

void fl_display_MovieClip_enabledSet(Owner_14225b070* self, void*, bool enabled)
{
    if (enabled)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace f4m_14225b070

// @f4 0x14225b080
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::enabledSet   as3_obj_display_simplebutton.cpp:102
namespace f4m_14225b090 {
struct Flags_14225b090 { unsigned char unknown[0xb8]; unsigned bits; };
struct Owner_14225b090 { unsigned char unknown[0x60]; Flags_14225b090* flags; };

void fl_display_SimpleButton_enabledSet(Owner_14225b090* self, void*, bool enabled)
{
    if (enabled)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace f4m_14225b090

// @f4 0x14225b200
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::filtersGet   as3_obj_display_displayobject.cpp:1094
namespace f4m_14225b210 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_filtersGet(void*, Object*);

void* fl_display_DisplayObject_filtersGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_filtersGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225b210

// @f4 0x14225b6a0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::floodFill   as3_obj_display_bitmapdata.cpp:544
namespace f4m_14225b6b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj28
{
    int m0;
    int m4;
    Object3* m8;
};

void* VM_Error_ctor(void*, int, void*);
void AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(void*);
void* fl_display_BitmapData_getDrawableImageFromBitmapData(void*, void*);
void Render_DrawableImage_FloodFill(void*, void*, void*);

void fl_display_BitmapData_floodFill(Object* apArg1, void* apArg2, int apArg3, int apArg4, int apArg5)
{
    StackObj28 tmp;
    unsigned int tmp2;
    void* result = fl_display_BitmapData_getDrawableImageFromBitmapData(apArg1, apArg1);
    if (result == 0)
    {
        void* value2 = (&apArg1->m28->m80)[0];
        void* result2 = VM_Error_ctor(&tmp, 0x7df, value2);
        AS3_VM_ThrowArgumentError(value2, result2);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    tmp.m0 = apArg3;
    tmp.m4 = apArg4;
    tmp2 = apArg5;
    Render_DrawableImage_FloodFill(result, &tmp, &tmp2);
}
}   // namespace f4m_14225b6b0

// @f4 0x14225b740
// Scaleform::GFx::AS3::Instances::fl_display::Stage::focusGet   as3_obj_display_stage.cpp:628
namespace f4m_14225b750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_Stage_focusGet(void*, Object*);

void* fl_display_Stage_focusGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_Stage_focusGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225b750

// @f4 0x14225b890
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::focusRectGet   as3_obj_display_interactiveobject.cpp:107
namespace f4m_14225b8a0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kObject = 12
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* V1;
            void* V2;
        } VS;

        VU(bool v) : VBool(v) {}
        VU(void* v) : VObj(v) {}
    };

    void ReleaseInternal();

private:
    void ReleaseWeakRef();

public:
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsWeakRef() const
    {
        return ((Flags >> 9) & 1) != 0;
    }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    void SetKind(KindType k)
    {
        Flags = (Flags & ~0x1Fu) | static_cast<unsigned long>(k);
    }

    void SetBool(bool v)
    {
        Release();
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNull()
    {
        Release();
        SetKind(kObject);
        value = VU(static_cast<void*>(nullptr));
    }

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

inline void Value::ReleaseInternal()
{
    AS3_Value_ReleaseInternal(this);
}

namespace Instances
{
namespace fl_display
{

struct InteractiveObjectImpl
{
    uint8_t aPad00[0xB8];
    uint32_t uiFlags;
};

class InteractiveObject
{
public:
    uint8_t aPad00[0x60];
    InteractiveObjectImpl* pDispObj;

    void focusRectGet(Value& result);
};

// src: PC_PDB_2019 0x14225b8a0
void InteractiveObject::focusRectGet(Value& result)
{
    if ((pDispObj->uiFlags & 0x60) != 0)
    {
        result.SetBool((pDispObj->uiFlags & 0x60) == 0x60);
    }
    else
    {
        result.SetNull();
    }
}

}
}
}
}
}
}   // namespace f4m_14225b8a0

// @f4 0x14225b940
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::focusRectSet   as3_obj_display_interactiveobject.cpp:118
namespace f4m_14225b950 {
struct Target_14225b950
{
    uint8_t unk00[0xb8];
    uint32_t flags;   
};

struct Owner_14225b950
{
    uint8_t unk00[0x60];
    Target_14225b950* target;   
};

bool AS3_Value_Convert2Boolean(void* source);

void fl_display_InteractiveObject_focusRectSet(Owner_14225b950* owner, void* unused, uint8_t* source)
{
    if ((*source & 0x1f) != 0)
    {
        Target_14225b950* target = owner->target;
        if (AS3_Value_Convert2Boolean(source))
        {
            target->flags |= 0x180;
        }
        else
        {
            target->flags &= 0xffffff7f;
            target->flags |= 0x100;
        }
    }
    else
    {
        owner->target->flags &= 0xffffff9f;
    }
}
}   // namespace f4m_14225b950

// @f4 0x14225b9b0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::focusSet   as3_obj_display_stage.cpp:272
namespace f4m_14225b9c0 {
// Scaleform::GFx::AS3::Instances::fl_display::Stage::focusSet
// src: PC_PDB_2019 0x14225b9c0

class MemoryManager_14225b9c0 {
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
    virtual void unk60(void* block);
};

struct RefObject_14225b9c0 {
    uint64_t unk00;
    int32_t refCount;
    uint32_t unk0c;
};

struct RefBase_14225b9c0 {
    uint64_t unk00;
    int32_t refCount;
};

struct RefCounted_14225b9c0 {
    uint64_t unk00;
    int32_t refCount;
    uint32_t unk0c;
};

struct Handle_14225b9c0 {
    int32_t refCount;
    uint32_t unk04;
    union {
        RefObject_14225b9c0* object;
        RefObject_14225b9c0* target;
    };
};

struct FocusSlot_14225b9c0 {
    Handle_14225b9c0* handle;
    uint8_t pad[0x58];
};

struct Table_14225b9c0 {
    uint8_t pad0[0x2978];
    FocusSlot_14225b9c0 slots[15];
    uint8_t pad1[0x3c];
    uint8_t index;
};

struct ObjectC_14225b9c0 {
    uint8_t unk00[0x10];
    Table_14225b9c0* table;
};

struct ObjectB_14225b9c0 {
    uint8_t unk00[0x2d0];
    ObjectC_14225b9c0* ptr2d0;
};

struct ObjectA_14225b9c0 {
    uint8_t unk00[0x80];
    ObjectB_14225b9c0* ptr80;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
};

namespace Instances {
namespace fl_display {

class InteractiveObject {
public:
    uint8_t unk00[0x60];
    RefObject_14225b9c0* focusObject;
};

class Stage {
public:
    void focusSet(const Value& result, InteractiveObject* value);

private:
    uint8_t unk00[0x28];
    ObjectA_14225b9c0* objectA;
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern MemoryManager_14225b9c0* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountNTSImpl_Release(RefObject_14225b9c0* object);
void GFx_MovieImpl_SetKeyboardFocusTo(Table_14225b9c0* table, RefObject_14225b9c0* object, int arg, int flags);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

void Stage::focusSet(const Value& result, InteractiveObject* value)
{
    RefObject_14225b9c0* newObject = 0;
    ObjectB_14225b9c0* holder = objectA->ptr80;

    if (value != 0) {
        newObject = value->focusObject;
        if (newObject != 0)
            ++newObject->refCount;
    }

    Table_14225b9c0* table = holder->ptr2d0->table;
    RefObject_14225b9c0* oldObject = 0;

    uint64_t index = table->index;
    FocusSlot_14225b9c0* slot = &table->slots[index];
    Handle_14225b9c0* handle = slot->handle;

    if (handle != 0) {
        RefObject_14225b9c0* current = handle->object;
        if (current != 0) {
            oldObject = handle->target;
            int32_t count = current->refCount;
            if (count == 0) {
                oldObject = 0;
            } else {
                oldObject->refCount = ++count;
                int32_t* pBaseCount = &((RefBase_14225b9c0*)oldObject)->refCount;
                ++*pBaseCount;
                Scaleform_RefCountNTSImpl_Release(oldObject);
            }
        } else {
            if (--handle->refCount == 0)
                Scaleform_Memory_pGlobalHeap->unk60(handle);
            slot->handle = 0;
        }
    }

    if (oldObject != newObject)
        GFx_MovieImpl_SetKeyboardFocusTo(holder->ptr2d0->table, newObject, 0, 3);

    if (oldObject != 0)
        Scaleform_RefCountNTSImpl_Release(oldObject);
    if (newObject != 0)
        Scaleform_RefCountNTSImpl_Release(newObject);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14225b9c0

// @f4 0x14225bb30
// Scaleform::GFx::AS3::Instances::fl_display::Stage::frameRateGet   as3_obj_display_stage.cpp:286
namespace f4m_14225bb40 {
struct InterfaceB_14225bb40 {
    virtual void unk00();   
    virtual void unk08();   
    virtual void unk10();   
    virtual void unk18();   
    virtual void unk20();   
    virtual void unk28();   
    virtual void unk30();   
    virtual void unk38();   
    virtual void unk40();   
    virtual float unk48();  
};

struct InterfaceA_14225bb40 {
    virtual void unk00();                    
    virtual InterfaceB_14225bb40* unk08();   
};

struct HolderD_14225bb40 {
    uint8_t unk00[0x10];                     
    InterfaceA_14225bb40* unk10;             
};

struct HolderC_14225bb40 {
    uint8_t unk00[0x2d0];                    
    HolderD_14225bb40* unk2d0;               
};

struct HolderB_14225bb40 {
    uint8_t unk00[0x80];                     
    HolderC_14225bb40* unk80;                
};

struct HolderA_14225bb40 {
    uint8_t unk00[0x28];                     
    HolderB_14225bb40* unk28;                
};

void fl_display_Stage_frameRateGet(HolderA_14225bb40* source, double* result)
{
    HolderB_14225bb40* b = source->unk28;
    HolderC_14225bb40* c = b->unk80;
    HolderD_14225bb40* d = c->unk2d0;
    InterfaceA_14225bb40* a = d->unk10;
    InterfaceB_14225bb40* iface = a->unk08();
    *result = (double)iface->unk48();
}
}   // namespace f4m_14225bb40

// @f4 0x14225bb70
// Scaleform::GFx::AS3::Instances::fl_display::Stage::frameRateSet   as3_obj_display_stage.cpp:295
namespace f4m_14225bb80 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void frameRateSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::frameRateSet() is not implemented"
void Stage::frameRateSet(const Value&, double)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::frameRateSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bb80

// @f4 0x14225bba0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::framesLoadedGet   as3_obj_display_movieclip.cpp:236
namespace f4m_14225bbb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    Object3* m60; // +0x60
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual int vf111(Object2*);
};


void fl_display_MovieClip_framesLoadedGet(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m60 == 0)
    {
        apArg2->m0 = 1;
        return;
    }
    apArg2->m0 = apArg1->m60->vf111(apArg2);
}
}   // namespace f4m_14225bbb0

// @f4 0x14225bbd0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::fullScreenHeightGet   as3_obj_display_stage.cpp:303
namespace f4m_14225bbe0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void fullScreenHeightGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenHeightGet() is not implemented"
void Stage::fullScreenHeightGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenHeightGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bbe0

// @f4 0x14225bc00
// Scaleform::GFx::AS3::Instances::fl_display::Stage::fullScreenSourceRectGet   as3_obj_display_stage.cpp:634
namespace f4m_14225bc10 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_geom { class Rectangle; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142ede910;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class Stage {
public:
    SPtr<fl_geom::Rectangle> fullScreenSourceRectGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_geom::Rectangle> Stage::fullScreenSourceRectGet()
{
    SPtr<fl_geom::Rectangle> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142ede910);
    return result;
}

}}

}}}
}   // namespace f4m_14225bc10

// @f4 0x14225bc40
// Scaleform::GFx::AS3::Instances::fl_display::Stage::fullScreenSourceRectGet   as3_obj_display_stage.cpp:310
namespace f4m_14225bc50 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_geom { class Rectangle; }
namespace fl_display {

class Stage
{
public:
    void fullScreenSourceRectGet(SPtr<fl_geom::Rectangle>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenSourceRectGet() is not implemented"
void Stage::fullScreenSourceRectGet(SPtr<fl_geom::Rectangle>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenSourceRectGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bc50

// @f4 0x14225bc70
// Scaleform::GFx::AS3::Instances::fl_display::Stage::fullScreenSourceRectSet   as3_obj_display_stage.cpp:317
namespace f4m_14225bc80 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_geom { class Rectangle; }
namespace fl_display {

class Stage
{
public:
    void fullScreenSourceRectSet(const Value& result, fl_geom::Rectangle* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenSourceRectSet() is not implemented"
void Stage::fullScreenSourceRectSet(const Value&, fl_geom::Rectangle*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenSourceRectSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bc80

// @f4 0x14225bca0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::fullScreenWidthGet   as3_obj_display_stage.cpp:324
namespace f4m_14225bcb0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void fullScreenWidthGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenWidthGet() is not implemented"
void Stage::fullScreenWidthGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenWidthGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225bcb0

// @f4 0x14225bcd0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::generateFilterRect   as3_obj_display_bitmapdata.cpp:1097
namespace f4m_14225bce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_BitmapData_generateFilterRect(void*, Object*);

void* fl_display_BitmapData_generateFilterRect_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_BitmapData_generateFilterRect(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225bce0

// @f4 0x14225c010
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::getBounds   as3_obj_display_displayobject.cpp:1136
namespace f4m_14225c020 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_getBounds(void*, Object*);

void* fl_display_DisplayObject_getBounds_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_getBounds(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225c020

// @f4 0x14225c360
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildAt   as3_obj_display_displayobjectcontainer.cpp:468
namespace f4m_14225c370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_getChildAt(void*, Object*);

void* fl_display_DisplayObjectContainer_getChildAt_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_getChildAt(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225c370

// @f4 0x14225c380
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildAt   as3_obj_display_displayobjectcontainer.cpp:237
namespace f4m_14225c390 {
// The display object's AVM view keeps its container object one level down:
// a virtual call on the view returns an interior pointer 0x48 bytes into it.
namespace Scaleform { namespace GFx {

struct ASStringNode;
struct RefCountedObject;
struct DisplayObjContainer;
struct HostObject;

extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RefCountedObject* object);
extern "C" void* VM_Error_ctor(void* error, int id, void* vm);
extern "C" void AS3_VM_ThrowRangeError(void* vm, const void* error);

struct ASStringNode {
    unsigned char reserved[0x18];
    int refCount;
    void ReleaseNode() { GFx_ASStringNode_ReleaseNode(this); }
};

struct VMError {
    unsigned char reserved[8];
    ASStringNode* node;
};

struct RefCountedObject {
    unsigned char reserved[0x20];
    uint32_t refCount;
};

struct ViewBase {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void* GetContainerObject();
};

struct DisplayObjContainer {
    uint32_t slots[0x1b];
    uint8_t reserved;
    uint8_t kind;
};

struct HostObject {
    unsigned char reserved[0x80];
    void* vm;
};

namespace AS3 {

template <class T> class SPtr {
public:
    T* pObject;
    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            RefCountedObject* incoming = (RefCountedObject*)other.pObject;
            incoming->refCount++;
            incoming->refCount &= 0x8fbfffffu;
            RefCountedObject* held = (RefCountedObject*)pObject;
            if (held) {
                if ((uintptr_t)held & 1)
                    pObject = (T*)((uintptr_t)held - 1);
                else if (held->refCount & 0x3fffffu) {
                    held->refCount--;
                    AS3_RefCountBaseGC_ReleaseInternal(held);
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }
};

namespace Instances { namespace fl_display {

class DisplayObject;
class InteractiveObject {};

class DisplayObjectContainer : public InteractiveObject {
public:
    void getChildAt(SPtr<DisplayObject>& result, long index);

private:
    unsigned char reserved0[0x28];
    HostObject* host;
    unsigned char reserved1[0x30];
    DisplayObjContainer* displayContainer;
};

}} // namespace Instances::fl_display

class AvmDisplayObjContainer {};
extern "C" void AS3_AvmDisplayObjContainer_GetAS3ChildAt(AvmDisplayObjContainer* self,
    SPtr<Instances::fl_display::DisplayObject>& result, uint32_t index);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

static Scaleform::GFx::AS3::AvmDisplayObjContainer* GetContainer(
    Scaleform::GFx::DisplayObjContainer* display)
{
    using namespace Scaleform::GFx;
    if (!display)
        return nullptr;
    ViewBase* view = (ViewBase*)(void*)&display->slots[display->kind];
    void* inner = view->GetContainerObject();
    return inner ? (AS3::AvmDisplayObjContainer*)((unsigned char*)inner - 0x48) : nullptr;
}

// src: PC_PDB_2019 0x14225c390
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildAt(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>& result,
    long index)
{
    using namespace Scaleform::GFx;
    uint32_t childIndex = (uint32_t)index;
    AS3::SPtr<DisplayObject> child;
    VMError error;
    AS3_AvmDisplayObjContainer_GetAS3ChildAt(GetContainer(this->displayContainer), child, childIndex);

    RefCountedObject* incoming = (RefCountedObject*)child.pObject;
    if (!incoming) {
        HostObject* host = this->host;
        void* vm = host->vm;
        void* thrown = VM_Error_ctor(&error, 0x7d6, vm);
        AS3_VM_ThrowRangeError(vm, thrown);
        ASStringNode* n = error.node;
        if (--n->refCount == 0)
            n->ReleaseNode();
    } else {
        result = child;
    }

    RefCountedObject* dying = (RefCountedObject*)child.pObject;
    if (dying && !((uintptr_t)dying & 1)) {
        if (dying->refCount & 0x3fffffu) {
            dying->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(dying);
        }
    }
}
}   // namespace f4m_14225c390

// @f4 0x14225c490
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildByName   as3_obj_display_displayobjectcontainer.cpp:474
namespace f4m_14225c4a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_getChildByName(void*, Object*);

void* fl_display_DisplayObjectContainer_getChildByName_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_getChildByName(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225c4a0

// @f4 0x14225c5b0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildIndex   as3_obj_display_displayobjectcontainer.cpp:263
namespace f4m_14225c5c0 {
namespace Scaleform {
namespace GFx {

class DisplayObjectBase;

class DisplayList {
public:
    intptr_t FindDisplayIndex(const DisplayObjectBase* ch) const throw();
};

class DisplayObject {
public:
    uint8_t pad0[0xd8];
    DisplayList mDisplayList;
};

class ASStringNode {
public:
    uint8_t pad0[0x18];
    uint32_t RefCount;

    void ReleaseNode() throw();
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullPointerError = 2007,
        eParamMustBeChildError = 2025
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() {
            ASStringNode* node = pNode;
            if (--node->RefCount == 0) {
                node->ReleaseNode();
            }
        }
        uint64_t pad0;
        ASStringNode* pNode;
    };

    void ThrowUninitializedError(const Error& e) throw();
};

struct Traits {
    uint8_t pad0[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class DisplayObject {
public:
    uint8_t pad0[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    Scaleform::GFx::DisplayObject* pDispObj;
};

class DisplayObjectContainer : public DisplayObject {
public:
    void getChildIndex(long& result, DisplayObject* child);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& e) throw();

// src: PC_PDB_2019 0x14225c5c0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildIndex(
    long& result, DisplayObject* child) {
    if (!child) {
        VM* vm = pTraits->pVM;
        vm->ThrowUninitializedError(VM::Error(VM::eNullPointerError, *vm));
        return;
    }

    intptr_t idx = pDispObj->mDisplayList.FindDisplayIndex(
        reinterpret_cast<const Scaleform::GFx::DisplayObjectBase*>(child->pDispObj));
    if (idx < 0) {
        VM* vm = pTraits->pVM;
        AS3_VM_ThrowArgumentError(vm, VM::Error(VM::eParamMustBeChildError, *vm));
        return;
    }

    result = static_cast<long>(idx);
}
}   // namespace f4m_14225c5c0

// @f4 0x14225c660
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::getColorBoundsRect   as3_obj_display_bitmapdata.cpp:1103
namespace f4m_14225c670 {
// src: PC_PDB_2019 0x14225c670
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances {
namespace fl_geom {
class Rectangle {
public:
    float x;
    float y;
    float width;
    float height;
};
}
namespace fl {
class Object {};
}
}

template<class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {}
    ~SPtr() {}
};

namespace Instances {
namespace fl_display {

class BitmapData : public fl::Object {
public:
    SPtr<fl_geom::Rectangle> getColorBoundsRect(unsigned long mask, unsigned long color, bool findColor);
    void getColorBoundsRect(SPtr<fl_geom::Rectangle>& result, unsigned long mask, unsigned long color, bool findColor);
};

SPtr<fl_geom::Rectangle> BitmapData::getColorBoundsRect(unsigned long mask, unsigned long color, bool findColor)
{
    SPtr<fl_geom::Rectangle> result;
    getColorBoundsRect(result, mask, color, findColor);
    return result;
}

}
}

}}}
}   // namespace f4m_14225c670

// @f4 0x14225c990
// Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo::getLoaderInfoByDefinition   as3_obj_display_loaderinfo.cpp:524
namespace f4m_14225c9a0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;
template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display { class LoaderInfo; }
}

namespace Classes {
namespace fl_display {

class LoaderInfo
{
public:
    void getLoaderInfoByDefinition(SPtr<Instances::fl_display::LoaderInfo>& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::LoaderInfo::getLoaderInfoByDefinition() is not implemented"
void LoaderInfo::getLoaderInfoByDefinition(SPtr<Instances::fl_display::LoaderInfo>&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::LoaderInfo::getLoaderInfoByDefinition() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225c9a0

// @f4 0x14225c9c0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getObjectsUnderPoint   as3_obj_display_displayobjectcontainer.cpp:480
namespace f4m_14225c9d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_getObjectsUnderPoint(void*, Object*);

void* fl_display_DisplayObjectContainer_getObjectsUnderPoint_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_getObjectsUnderPoint(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225c9d0

// @f4 0x14225cd60
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::getPixel32   as3_obj_display_bitmapdata.cpp:606
namespace f4m_14225cd70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct StackObj28
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* VM_Error_ctor(void*, int, void*);
void AS3_VM_ThrowArgumentError(void*, void*);
void GFx_ASStringNode_ReleaseNode(void*);
void* fl_display_BitmapData_getDrawableImageFromBitmapData(void*, void*);
Object4* Render_DrawableImage_GetPixel32(void*, void*, int, int);

void fl_display_BitmapData_getPixel32(Object* apArg1, Object5* apArg2, int apArg3, int apArg4)
{
    StackObj28 tmp;
    unsigned char tmp2[8];
    void* result = fl_display_BitmapData_getDrawableImageFromBitmapData(apArg1, apArg1);
    if (result == 0)
    {
        void* value2 = (&apArg1->m28->m80)[0];
        void* result2 = VM_Error_ctor(&tmp, 0x7df, value2);
        AS3_VM_ThrowArgumentError(value2, result2);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
    }
    else
    {
        Object4* result5 = (Object4*)(Render_DrawableImage_GetPixel32(result, tmp2, apArg3, apArg4));
        apArg2->m0 = result5->m0;
    }
}
}   // namespace f4m_14225cd70

// @f4 0x14225cea0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::getPixels   as3_obj_display_bitmapdata.cpp:1109
namespace f4m_14225ceb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_BitmapData_getPixels(void*, Object*);

void* fl_display_BitmapData_getPixels_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_BitmapData_getPixels(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225ceb0

// @f4 0x14225d0a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::getRect   as3_obj_display_displayobject.cpp:1142
namespace f4m_14225d0b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_getRect(void*, Object*);

void* fl_display_DisplayObject_getRect_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_getRect(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225d0b0

// @f4 0x14225d3f0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::getVector   as3_obj_display_bitmapdata.cpp:1115
namespace f4m_14225d400 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_BitmapData_getVector(void*, Object*);

void* fl_display_BitmapData_getVector_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_BitmapData_getVector(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225d400

// @f4 0x14225d610
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::globalToLocal3D   as3_obj_display_displayobject.cpp:1154
namespace f4m_14225d620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_globalToLocal3D(void*, Object*);

void* fl_display_DisplayObject_globalToLocal3D_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_globalToLocal3D(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225d620

// @f4 0x14225d7e0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::globalToLocal   as3_obj_display_displayobject.cpp:1148
namespace f4m_14225d7f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_globalToLocal(void*, Object*);

void* fl_display_DisplayObject_globalToLocal_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_globalToLocal(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225d7f0

// @f4 0x14225d960
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::gotoAndPlay   as3_obj_display_movieclip.cpp:358
namespace f4m_14225d970 {
typedef uint64_t code_t(...);

uint64_t VM_Error_ctor(uint64_t, int, uint64_t);
uint64_t AS3_Value_Convert2UInt32(uint64_t, uint64_t, uint64_t);
void AS3_MovieRoot_ExecuteActionQueue(int64_t a1,int a2);
void AS3_MovieRoot_QueueFrameActions(int64_t a1);
void AS3_MovieRoot_RemoveActionQueueEntriesFor(int64_t a1,int a2,int64_t a3);
uint64_t AS3_VM_ThrowArgumentError(uint64_t, uint64_t);
void GFx_ASStringNode_ReleaseNode(void*);
uint64_t
fl_display_MovieClip_GetLabeledFrame(int64_t a1,int64_t *a2,int64_t a3,uint32_t *a4,uint32_t *a5);
int64_t fl_display_MovieClip_GetSceneInfo(int64_t a1,uint32_t a2);

void fl_display_MovieClip_gotoAndPlay(int64_t a1,uint64_t a2,uint32_t *a3,uint64_t a4)
{
  uint8_t *pb2;
  int64_t *pl3;
  uint64_t u4;
  int64_t l5;
  char c6;
  uint32_t u7;
  int i8;
  uint64_t u9;
  char *pc10;
  uint8_t h8 [4];
  int h18 [2];
  int s28 [2];
  struct { uint8_t m0[8]; int64_t m8; } s20;

  pl3 = *(int64_t **)(a1 + 0x60);
  if ((*a3 & 0x1f) == 10) {
    c6 = (char)(fl_display_MovieClip_GetLabeledFrame(a1,pl3,(int64_t)(a3),(uint32_t *)(a4),(uint32_t *)(h18)));
    if (c6 == '\0') {
      u7 = (uint32_t)((**(code_t **)(*pl3 + 0x358))(pl3));
      fl_display_MovieClip_GetSceneInfo(a1,u7);
      u4 = *(uint64_t *)(*(int64_t *)(a1 + 0x28) + 0x80);
      u9 = VM_Error_ctor((uint64_t)(s20.m0),0x83d,u4);
      AS3_VM_ThrowArgumentError(u4,u9);
      uint8_t* node = (uint8_t*)s20.m8;
      if (--*(int*)(node + 0x18) == 0) {
        GFx_ASStringNode_ReleaseNode(node);
      }
      return;
    }
  }
  else {
    pc10 = (char *)AS3_Value_Convert2UInt32((uint64_t)(a3),(uint64_t)(h8),(uint64_t)(s28));
    if (*pc10 == '\0') {
      return;
    }
    h18[0] = s28[0] + -1;
  }
  l5 = *(int64_t *)(*(int64_t *)(a1 + 0x28) + 0x80);
  i8 = (int)((**(code_t **)(*pl3 + 0x358))(pl3));
  if (h18[0] != i8) {
    AS3_MovieRoot_RemoveActionQueueEntriesFor(*(uint64_t *)(l5 + 0x2d0),3,*(uint64_t *)(a1 + 0x60));
    (**(code_t **)(*pl3 + 0x370))(pl3,h18[0]);
  }
  (**(code_t **)(*pl3 + 0x390))(pl3,0);
  AS3_MovieRoot_QueueFrameActions(*(uint64_t *)(l5 + 0x2d0));
  if ((*(uint8_t *)(*(int64_t *)(l5 + 0x2d0) + 0x470) & 1) == 0) {
    pb2 = (uint8_t *)(*(int64_t *)(l5 + 0x2d0) + 0x470);
    *pb2 = *pb2 | 1;
    AS3_MovieRoot_ExecuteActionQueue(*(uint64_t *)(l5 + 0x2d0),0);
    AS3_MovieRoot_ExecuteActionQueue(*(uint64_t *)(l5 + 0x2d0),1);
    AS3_MovieRoot_ExecuteActionQueue(*(uint64_t *)(l5 + 0x2d0),3);
    pb2 = (uint8_t *)(*(int64_t *)(l5 + 0x2d0) + 0x470);
    *pb2 = *pb2 & 0xfe;
  }
  return;
}
}   // namespace f4m_14225d970

// @f4 0x14225dc70
// Scaleform::GFx::AS3::Instances::fl_display::Shape::graphicsGet   as3_obj_display_shape.cpp:68
namespace f4m_14225dc80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_Shape_graphicsGet(void*, Object*);

void* fl_display_Shape_graphicsGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_Shape_graphicsGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225dc80

// @f4 0x14225dc90
// Scaleform::GFx::AS3::Instances::fl_display::Shape::graphicsGet   as3_obj_display_shape.cpp:50
namespace f4m_14225dca0 {
// src: PC_PDB_2019 0x14225dca0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, destructor)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (base)
    template <class Type, int StatId>
    class RefCountBaseNTS : public RefCountNTSImpl
    {
    };

    // src: PDB 1.10.155 (member, operator->, conversion, assignment); the library declares the assignment forced inline (SF_INLINE)
    template <class Type>
    class Ptr
    {
    public:
        __forceinline Type* operator->() const { return pObject; }
        __forceinline operator Type*() const { return pObject; }

        __forceinline const Ptr& operator=(Type* object)
        {
            if (object)
            {
                object->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = object;
            return *this;
        }

        Type* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base)
        class DrawingContext : public RefCountBaseNTS<DrawingContext, 322>
        {
        };

        // src: PDB 1.10.155 (virtual slot 83; the rest are unnamed placeholders)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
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
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual DrawingContext* GetDrawingContext();
        };

        namespace AS3
        {
            class Value;
            template <int Id> class RefCountCollector;

            // src: PDB 1.10.155 (members, AddRef, Release, ReleaseInternal)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>* collector,
                                             void (*visit)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) == 0)
                    {
                        return;
                    }
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            protected:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, AddRef, Release, Set, operator=, operator->, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(const SPtr& source) { return Set(source); }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Traits;
            class VM;
            class Class;

            // src: PDB 1.10.155 (members, GetVM, virtual slots 3-19)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknownSlot018();
                virtual void unknownSlot020();
                virtual void unknownSlot028();
                virtual void unknownSlot030();
                virtual void unknownSlot038();
                virtual void unknownSlot040();
                virtual void unknownSlot048();
                virtual void unknownSlot050();
                virtual void unknownSlot058();
                virtual void unknownSlot060();
                virtual void unknownSlot068();
                virtual void unknownSlot070();
                virtual void unknownSlot078();
                virtual void unknownSlot080();
                virtual void unknownSlot088();
                virtual void unknownSlot090();
                virtual void unknownSlot098();

                VM& GetVM() const;

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            inline VM& Object::GetVM() const { return pTraits.GetPtr()->GetVM(); }

            class VM
            {
            };

            // src: PDB 1.10.155 (member, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& object, Object* classObject, unsigned int argCount = 0,
                                       const Value* args = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(object), classObject, argCount, args);
                }

                uint8_t unknown000[0x2d8];
                SPtr<Class> GraphicsClass;

            private:
                bool _constructInstance(SPtr<Object>& object, Object* classObject, unsigned int argCount,
                                        const Value* args);
            };

            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (size)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    class LoaderInfo;

                    // src: PDB 1.10.155 (base, members, virtual slot 20)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        SPtr<LoaderInfo> pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };

                    // src: PDB 1.10.155 (base, members)
                    class Graphics : public fl::Object
                    {
                    public:
                        Ptr<GFx::DrawingContext> pDrawing;
                        GFx::DisplayObject* pDispObj;
                    };

                    // src: PDB 1.10.155 (base, member, graphicsGet)
                    class Shape : public DisplayObject
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        void graphicsGet(SPtr<Graphics>& result);

                        SPtr<Graphics> pGraphics;
                    };

                    // the drawing object is made on first use and tied to the stage object's drawing context
                    void Shape::graphicsGet(SPtr<Graphics>& result)
                    {
                        if (!pDispObj)
                        {
                            CreateStageObject();
                        }
                        if (!pGraphics)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            if (vm.ConstructInstance(pGraphics, vm.GraphicsClass))
                            {
                                pGraphics->pDrawing = pDispObj->GetDrawingContext();
                                pGraphics->pDispObj = pDispObj;
                            }
                        }
                        result = pGraphics;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225dca0

// @f4 0x14225dda0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::graphicsGet   as3_obj_display_sprite.cpp:322
namespace f4m_14225ddb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_Sprite_graphicsGet(void*, Object*);

void* fl_display_Sprite_graphicsGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_Sprite_graphicsGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225ddb0

// @f4 0x14225ddc0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::graphicsGet   as3_obj_display_sprite.cpp:123
namespace f4m_14225ddd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x30];
    Object4* m60;
    uint8_t pad68[0x10];
    void* m78;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x2d8];
    void* m2d8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual Object6* vf83();
};

struct Object5
{
    Object7* m0;
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x1c];
    void* m40;
    void* m48;
};

struct Object8
{
    Object9* m0;
};

struct Object9
{
    uint8_t pad0[0x20];
    int m20;
};

void AS3_RefCountBaseGC_ReleaseInternal(void*);
unsigned char AS3_ASVM_constructInstance(void*, void*, void*, int, __int64);
void Scaleform_RefCountNTSImpl_Release(void*);

void fl_display_Sprite_graphicsGet(Object* apArg1, Object8* apArg2)
{
    Object5* value7 = (Object5*)&apArg1->m78;
    if (apArg1->m78 == 0)
    {
        unsigned char result = AS3_ASVM_constructInstance(apArg1->m28->m80, &apArg1->m78, apArg1->m28->m80->m2d8, 0, 0);
        if (result != 0)
        {
            Object5* sub = (Object5*)&apArg1->m78;
            Object7* value3 = sub->m0;
            Object6* result2 = (Object6*)apArg1->m60->vf83();
            if (result2 != 0)
            {
                ++result2->m8;
            }
            if (value3->m40 != 0)
            {
                Scaleform_RefCountNTSImpl_Release(value3->m40);
            }
            (&value3->m40)[0] = result2;
            (&((Object5*)&apArg1->m78)->m0->m48)[0] = apArg1->m60;
        }
    }
    if ((void*)value7 != (void*)apArg2)
    {
        if (value7->m0 != 0)
        {
            value7->m0->m20 = (value7->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg2->m0 != 0)
        {
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                apArg2->m0 = (Object9*)((uint8_t*)apArg2->m0 - 1);
                apArg2->m0 = (Object9*)value7->m0;
                return;
            }
            if ((apArg2->m0->m20 & 0x3fffff) != 0)
            {
                void* value10 = apArg2->m0;
                apArg2->m0->m20 = apArg2->m0->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value10);
            }
        }
        apArg2->m0 = (Object9*)value7->m0;
    }
}
}   // namespace f4m_14225ddd0

// @f4 0x14225dec0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::hasEventListener   as3_obj_display_stage.cpp:562
namespace f4m_14225ded0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_events_EventDispatcher_hasEventListener();

void fl_display_Stage_hasEventListener(void)
{
    fl_events_EventDispatcher_hasEventListener();
    return;
}
}   // namespace f4m_14225ded0

// @f4 0x14225df60
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::heightGet   as3_obj_display_loaderinfo.cpp:205
namespace f4m_14225df70 {
void Scaleform_RefCountNTSImpl_Release(void*);

struct ZeroSlot
{
    volatile int value;
};

void fl_display_LoaderInfo_heightGet(void* owner, int* result)
{
    void* content = *(void**)((uint8_t*)owner + 0x60);
    ZeroSlot slot;
    slot.value = 0;
    int* out = result;
    if (content != 0)
    {
        void* loader = *(void**)((uint8_t*)content + 0x60);
        if (loader != 0)
        {
            *(int*)((uint8_t*)loader + 8) = *(int*)((uint8_t*)loader + 8) + 1;
        }
        content = *(void**)((uint8_t*)content + 0x60);
        if (content != 0)
        {
            Scaleform_RefCountNTSImpl_Release(content);
        }
        void* vtable = *(void**)content;
        void* obj = ((void*(*)(void*))(*(void**)((uint8_t*)vtable + 0x210)))(content);
        *out = (int)(((float(*)(void*))(*(void**)((uint8_t*)(*(void**)obj) + 0x38)))(obj));
        return;
    }
    *result = 0;
}
}   // namespace f4m_14225df70

// @f4 0x14225e070
// Scaleform::GFx::AS3::Instances::fl_display::Stage::heightSet   as3_obj_display_stage.cpp:339
namespace f4m_14225e080 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void heightSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::heightSet() is not implemented"
void Stage::heightSet(const Value&, double)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::heightSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225e080

// @f4 0x14225e6c0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::hitAreaGet   as3_obj_display_sprite.cpp:140
namespace f4m_14225e6d0 {
// src: PC_PDB_2019 0x14225e6d0
namespace Scaleform { namespace GFx {

namespace AS3 {
template <int Stat> class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    char pad[0x20];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    void SetNull()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
    T* pObject;
};

class Traits_14225e6d0 { public: char pad[0x78]; int TraitsType; };
namespace Instances { namespace fl_display {
class DisplayObject : public RefCountBaseGC<328>
{
public:
    char pad24[4];
    Traits_14225e6d0* pTraits; // +0x28
    int GetTraitsType() const { return pTraits->TraitsType; }
};
class Sprite;
} }

class AvmDisplayObj
{
public:
    void* vtbl;
    Instances::fl_display::DisplayObject* pAS3Obj;     // +0x08 (SPtr)
    Instances::fl_display::DisplayObject* pAS3RawPtr;  // +0x10
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        Instances::fl_display::DisplayObject* p = pAS3RawPtr;
        if (!p)
            p = pAS3Obj;
        if ((unsigned __int64)p & 1)
            p = (Instances::fl_display::DisplayObject*)((unsigned __int64)p - 1);
        return p;
    }
};
}

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset; // +0x6d
    AS3::AvmDisplayObj* GetAvmObj() { return (AS3::AvmDisplayObj*)((char*)this + (unsigned __int64)AvmObjOffset * 4); }
};

class Sprite
{
public:
    virtual void V0();
    DisplayObject* GetHitArea() const;
};

struct SpriteVT_14225e6d0 { void* slots[120]; DisplayObject* (*GetHitArea)(void* self); }; // +0x3c0

namespace AS3 { namespace Instances { namespace fl_display {

class Sprite : public DisplayObject
{
public:
    char pad30[0x30];
    void* pDispObj; // +0x60
    void hitAreaGet(SPtr<Sprite>& result);
};

void Sprite::hitAreaGet(SPtr<Sprite>& result)
{
    void* sprite = pDispObj;
    if (sprite)
    {
        GFx::DisplayObject* hitArea = (*(SpriteVT_14225e6d0**)sprite)->GetHitArea(sprite);
        if (hitArea)
        {
            DisplayObject* obj = hitArea->GetAvmObj()->GetAS3Obj();
            if (obj)
            {
                switch (obj->GetTraitsType())
                {
                case 25:
                case 26:
                    result.SetPtr((Sprite*)obj);
                    return;
                default:
                    break;
                }
            }
        }
    }
    result.SetNull();
}

} } }

} }
}   // namespace f4m_14225e6d0

// @f4 0x14225e760
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::hitAreaSet   as3_obj_display_sprite.cpp:162
namespace f4m_14225e770 {
struct Object_14225e770 {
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

    uint8_t field08[0x58];
    void* field60;
};

void GFx_Sprite_SetHitArea(void* a, void* b);

void fl_display_Sprite_hitAreaSet(Object_14225e770* self, void* unused, Object_14225e770* other)
{
    if (other != 0)
    {
        if (other->field60 == 0)
            other->unka0();
        GFx_Sprite_SetHitArea(self->field60, other->field60);
    }
    else
    {
        GFx_Sprite_SetHitArea(self->field60, 0);
    }
}
}   // namespace f4m_14225e770

// @f4 0x14225f190
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::hitTestStateGet   as3_obj_display_simplebutton.cpp:211
namespace f4m_14225f1a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_SimpleButton_hitTestStateGet(void*, Object*);

void* fl_display_SimpleButton_hitTestStateGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_SimpleButton_hitTestStateGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225f1a0

// @f4 0x14225f1b0
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::hitTestStateGet   as3_obj_display_simplebutton.cpp:111
namespace f4m_14225f1c0 {
namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned N> class RefCountBaseGC
{
    void ReleaseInternal() const;
public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }
    void Release()
    {
        if (RefCount & 0x3FFFFF) {
            --RefCount;
            ReleaseInternal();
        }
    }
    char pad00[0x20];
    uint32_t RefCount;
};

namespace Instances { namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {};
class InteractiveObject { public: char pad00[0x78]; };

} }

template <class T> struct SPtr
{
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject) {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_display {

class SimpleButton : public InteractiveObject
{
public:
    void hitTestStateGet(SPtr<DisplayObject>& result);

    SPtr<DisplayObject> OverStateObject;        // 0x78
    SPtr<DisplayObject> UpStateObject;          // 0x80
    SPtr<DisplayObject> DownStateObject;        // 0x88
    SPtr<DisplayObject> HitTestStateObject;     // 0x90
};

// src: PC_PDB_2019 0x14225f1c0
void SimpleButton::hitTestStateGet(SPtr<DisplayObject>& result)
{
    result = HitTestStateObject;
}

} }

} } }
}   // namespace f4m_14225f1c0

// @f4 0x14225f230
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::hitTestStateSet   as3_obj_display_simplebutton.cpp:117
namespace f4m_14225f240 {
// void Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::hitTestStateSet(const Value& result, DisplayObject* value)
// src: PC_PDB_2019 0x14225f240
namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {

class Value;

class AvmButton
{
public:
    void SetHitStateObject(GFx::DisplayObject* ch);
};

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad[0x60];
    GFx::DisplayObject* pDispObj;
    char pad2[8];
};

class SimpleButton : public DisplayObject
{
public:
    char pad3[8];
    SPtr<DisplayObject> OverStateObject;
    SPtr<DisplayObject> UpStateObject;
    SPtr<DisplayObject> DownStateObject;
    SPtr<DisplayObject> HitTestStateObject;

    AvmButton* GetAvmButton() const
    {
        GFx::DisplayObject* d = pDispObj;
        if (d == 0)
            return 0;
        return (AvmButton*)((unsigned int*)d + d->AvmObjOffset);
    }
    void hitTestStateSet(const Value& result, DisplayObject* value);
};

// src: PC_PDB_2019 0x14225f240
void SimpleButton::hitTestStateSet(const Value& result, DisplayObject* value)
{
    GFx::DisplayObject* ch = value->pDispObj;
    GetAvmButton()->SetHitStateObject(ch);
    HitTestStateObject.SetPtr(value);
}

}}}}}
}   // namespace f4m_14225f240

// @f4 0x14225f280
// Scaleform::GFx::AS3::Instances::fl_display::Stage::invalidate   as3_obj_display_stage.cpp:568
namespace f4m_14225f290 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_14225f290;
struct Object2_14225f290;
struct Object3_14225f290;
struct Object4_14225f290;

struct Object_14225f290
{
    uint8_t pad0[0x28];
    Object2_14225f290* m28; // +0x28
};

struct Object2_14225f290
{
    uint8_t pad0[0x80];
    Object3_14225f290* m80; // +0x80
};

struct Object3_14225f290
{
    uint8_t pad0[0x2d0];
    Object4_14225f290* m2d0; // +0x2d0
};

struct Object4_14225f290
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};


void* fl_display_Stage_invalidate(Object_14225f290* apArg1)
{
    void* value = apArg1->m28->m80->m2d0;
    apArg1->m28->m80->m2d0->m460 = 1;
    return value;
}
}   // namespace f4m_14225f290

// @f4 0x14225f2a0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::isFocusInaccessible   as3_obj_display_stage.cpp:576
namespace f4m_14225f2b0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void isFocusInaccessible(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::isFocusInaccessible() is not implemented"
void Stage::isFocusInaccessible(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::isFocusInaccessible() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225f2b0

// @f4 0x14225f2d0
// Scaleform::GFx::AS3::Instances::fl_display::Scene::labelsGet   as3_obj_display_scene.cpp:133
namespace f4m_14225f2e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_Scene_labelsGet(void*, Object*);

void* fl_display_Scene_labelsGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_Scene_labelsGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225f2e0

// @f4 0x14225fc00
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::lineTo   as3_obj_display_graphics.h:226
namespace f4m_14225fc10 {
namespace Scaleform { namespace GFx {
class DrawingContext { public: void LineTo(float x, float y); };
class DisplayObjectBase { public: void InvalidateHitResult() const; };
namespace AS3 {
class Value { public: static const Value& GetUndefined(); };
namespace Instances { namespace fl_display {
class Graphics {
public:
    void lineTo(double x, double y);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    DrawingContext* pDrawing;      // 40
    DisplayObjectBase* pDispObj;   // 48
};
}}
}
}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14225fc10
void Instances::fl_display::Graphics::lineTo(double x, double y) {
    const Value& result = Value::GetUndefined();
    (void)result;
    pDrawing->LineTo(static_cast<float>(x * 20.0), static_cast<float>(y * 20.0));
    pDispObj->InvalidateHitResult();
}
}   // namespace f4m_14225fc10

// @f4 0x14225ffc0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::loaderGet   as3_obj_display_loaderinfo.cpp:333
namespace f4m_14225ffd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_LoaderInfo_loaderGet(void*, Object*);

void* fl_display_LoaderInfo_loaderGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_LoaderInfo_loaderGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225ffd0

// @f4 0x14225ffe0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::loaderGet   as3_obj_display_loaderinfo.cpp:217
namespace f4m_14225fff0 {
struct RefCounted_14225fff0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_14225fff0
{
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
    RefCounted_14225fff0* ptr;  
};

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_14225fff0* object);

void fl_display_LoaderInfo_loaderGet(Holder_14225fff0* holder, RefCounted_14225fff0** target)
{
    RefCounted_14225fff0* const* slot = &holder->ptr;
    if (slot == target)
        return;

    RefCounted_14225fff0* old = holder->ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    RefCounted_14225fff0* incoming = *target;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *target = (RefCounted_14225fff0*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal(incoming);
        }
    }

    *target = holder->ptr;
}
}   // namespace f4m_14225fff0

// @f4 0x142260060
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::loaderInfoGet   as3_obj_display_displayobject.cpp:1100
namespace f4m_142260070 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_loaderInfoGet(void*, Object*);

void* fl_display_DisplayObject_loaderInfoGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_loaderInfoGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142260070

// @f4 0x142260080
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::loaderInfoGet   as3_obj_display_displayobject.cpp:411
namespace f4m_142260090 {
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* obj);
extern "C" void* AS3_AvmDisplayObj_GetRoot(void* obj);
extern "C" void AS3_SPtr_op_assign(void* self, const void* src);

namespace Scaleform {
namespace GFx {
struct DisplayObject;
namespace AS3 {

template <class T> class SPtr { public: T* pObject; };

namespace Instances {
namespace fl_display {

class LoaderInfo;
class DisplayObject
{
public:
    char m_pad58[0x58];
    SPtr<LoaderInfo> pLoaderInfo;
    void* pDispObj;
    char m_pad70[8];

    void loaderInfoGet(SPtr<LoaderInfo>& result);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

struct Node
{
    char m_pad6d[0x6d];
    unsigned char m_6d;
};

// src: PC_PDB_2019 0x142260090
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::loaderInfoGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>& result)
{
    void* ptr = result.pObject;
    if (ptr)
    {
        if ((unsigned __int64)ptr & 1)
        {
            result.pObject = (LoaderInfo*)((char*)ptr - 1);
        }
        else
        {
            unsigned int* refs = (unsigned int*)((char*)ptr + 0x20);
            if ((*refs & 0x3fffff) != 0)
            {
                --*refs;
                AS3_RefCountBaseGC_ReleaseInternal(ptr);
            }
        }
        result.pObject = 0;
    }

    void* src;
    if (pLoaderInfo.pObject)
    {
        src = &pLoaderInfo;
    }
    else
    {
        void* owner = pDispObj;
        void* basis = 0;
        if (owner)
        {
            unsigned __int64 shift = ((Node*)owner)->m_6d;
            basis = (char*)owner + shift * 4;
        }
        void* root = AS3_AvmDisplayObj_GetRoot(basis);
        if (!root)
            return;
        unsigned __int64 shift2 = ((Node*)root)->m_6d;
        void* node = (char*)root + shift2 * 4;
        if (!node)
            return;
        src = *(void**)((char*)node + 0x10);
        if (!src)
            src = *(void**)((char*)node + 8);
        if ((unsigned __int64)src & 1)
            src = (void*)((unsigned __int64)src - 1);
        if (!src)
            return;
        src = (char*)src + 0x58;
    }
    AS3_SPtr_op_assign(&result, src);
}
}   // namespace f4m_142260090

// @f4 0x1422601d0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::local3DToGlobal   as3_obj_display_displayobject.cpp:1166
namespace f4m_1422601e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_local3DToGlobal(void*, Object*);

void* fl_display_DisplayObject_local3DToGlobal_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_local3DToGlobal(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422601e0

// @f4 0x142260370
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::localToGlobal   as3_obj_display_displayobject.cpp:1160
namespace f4m_142260380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_localToGlobal(void*, Object*);

void* fl_display_DisplayObject_localToGlobal_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_localToGlobal(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142260380

// @f4 0x142260510
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::maskGet   as3_obj_display_displayobject.cpp:434
namespace f4m_142260520 {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};
namespace GFx {
namespace AS3 {
template<int Stat> class RefCountBaseGC {
    unsigned char gcHeader[32];
    mutable unsigned RefCount;
    void ReleaseInternal() const;
public:
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};
template<class T> class SPtr {
    T* pObject;
public:
    SPtr& SetPtr(T* object);
    void Clear() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
    T* GetRawPtr() const { return pObject; }
    static T* Untag(T* object) {
        return reinterpret_cast<uintptr_t>(object) & 1
            ? reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(object) - 1) : object;
    }
};
template<int Stat> class PtrReleaseProxy;
namespace Instances { namespace fl_display { class DisplayObject; } }
class AvmDisplayObj {
    void* avmInterface;
    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const {
        Instances::fl_display::DisplayObject* object = pAS3CollectiblePtr.GetRawPtr();
        if (!object)
            object = pAS3Obj.GetRawPtr();
        return SPtr<Instances::fl_display::DisplayObject>::Untag(object);
    }
};
}
class DisplayObject {
    unsigned char displayState[109];
    unsigned char AvmObjOffset;
public:
    // src: PC_PDB_2019 0x1421e5df0 (GetMaskOwner)
    DisplayObject* GFx_DisplayObject_GetMask() const;
    AS3::AvmDisplayObj* GetAvmObj() {
        return reinterpret_cast<AS3::AvmDisplayObj*>(reinterpret_cast<unsigned*>(this) + AvmObjOffset);
    }
    static AS3::AvmDisplayObj* ToAvm(DisplayObject* owner) {
        if (!owner)
            return 0;
        return owner->GetAvmObj();
    }
};
namespace AS3 { namespace Instances {
namespace fl_events {
class EventDispatcher : public RefCountBaseGC<328> { unsigned char eventState[52]; };
}
namespace fl_display {
class LoaderInfo;
class DisplayObject : public fl_events::EventDispatcher {
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;
public:
    void maskGet(SPtr<DisplayObject>& result);
};
// src: PC_PDB_2019 0x142260520
void DisplayObject::maskGet(SPtr<DisplayObject>& result) {
    result.Clear();
    if (pDispObj && pDispObj->GFx_DisplayObject_GetMask()) {
        GFx::DisplayObject* owner = pDispObj->GFx_DisplayObject_GetMask();
        AvmDisplayObj* avm = GFx::DisplayObject::ToAvm(owner);
        result.SetPtr(avm->GetAS3Obj());
    }
}
}
} }
}
}
}   // namespace f4m_142260520

// @f4 0x1422607c0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::mouseChildrenGet   as3_obj_display_displayobjectcontainer.cpp:105
namespace f4m_1422607d0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_NoMouseChildren = 0x2000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class DisplayObjectContainer
{
public:
    void mouseChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "mouseChildren" (property getter of the ActionScript class flash.display.DisplayObjectContainer)
void DisplayObjectContainer::mouseChildrenGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_NoMouseChildren) == 0;
}

}
}
}
}
}
}   // namespace f4m_1422607d0

// @f4 0x1422607e0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::mouseChildrenGet   as3_obj_display_stage.cpp:346
namespace f4m_1422607f0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_NoMouseChildren = 0x2000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void mouseChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "mouseChildren" (property getter of the ActionScript class flash.display.Stage)
void Stage::mouseChildrenGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_NoMouseChildren) == 0;
}

}
}
}
}
}
}   // namespace f4m_1422607f0

// @f4 0x142260800
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::mouseChildrenSet   as3_obj_display_displayobjectcontainer.cpp:112
namespace f4m_142260810 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142260810;
struct Object2_142260810;

struct Object_142260810
{
    uint8_t pad0[0x60];
    Object2_142260810* m60; // +0x60
};

struct Object2_142260810
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* fl_display_DisplayObjectContainer_mouseChildrenSet(Object_142260810* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 == 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x2000;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x2001;
    return value2;
}
}   // namespace f4m_142260810

// @f4 0x142260820
// Scaleform::GFx::AS3::Instances::fl_display::Stage::mouseChildrenSet   as3_obj_display_stage.cpp:352
namespace f4m_142260830 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142260830;
struct Object2_142260830;

struct Object_142260830
{
    uint8_t pad0[0x60];
    Object2_142260830* m60; // +0x60
};

struct Object2_142260830
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* fl_display_Stage_mouseChildrenSet(Object_142260830* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 == 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x2000;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x2001;
    return value2;
}
}   // namespace f4m_142260830

// @f4 0x142260840
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::mouseEnabledGet   as3_obj_display_interactiveobject.cpp:132
namespace f4m_142260850 {
namespace Scaleform {
namespace GFx {

class InteractiveObject;

// The object on the stage that belongs to the ActionScript object.
class DisplayObject
{
public:
    bool IsInteractiveObject() const { return (objectFlags >> 7) & 1; }
    InteractiveObject* ToInteractiveObject();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t objectFlags;
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObject
{
public:
    enum { Flag_MouseDisabled = 0x1000 };

    bool IsMouseDisabled() const { return (interactiveFlags >> 12) & 1; }
    void SetMouseDisabled(bool disabled)
    {
        if (disabled)
            interactiveFlags |= Flag_MouseDisabled;
        else
            interactiveFlags &= ~Flag_MouseDisabled;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8;
    uint64_t unkB0;
    uint32_t interactiveFlags;
};

inline InteractiveObject* DisplayObject::ToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}

namespace AS3 {

namespace Instances {
namespace fl_display {

class InteractiveObject
{
public:
    void mouseEnabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObject* pDispObj;
};

// src: STRING "mouseEnabled" (property getter of the ActionScript class flash.display.InteractiveObject)
void InteractiveObject::mouseEnabledGet(bool& result)
{
    result = !pDispObj->ToInteractiveObject()->IsMouseDisabled();
}

}
}
}
}
}
}   // namespace f4m_142260850

// @f4 0x142260870
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::mouseEnabledSet   as3_obj_display_interactiveobject.cpp:138
namespace f4m_142260880 {
template <class Enum, class Storage>
class EnumFlags
{
public:
    bool IsSet(Enum mask) const { return (Bits & mask) != 0; }

private:
    Storage Bits;
};

namespace Scaleform { namespace GFx {
class InteractiveObject;

class DisplayObjectBase
{
public:
    enum TypeMask { Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return TypeFlags.IsSet(Mask_InteractiveObject); }
    InteractiveObject* CharToInteractiveObject() { return IsInteractiveObject() ? reinterpret_cast<InteractiveObject*>(this) : 0; }

protected:
    unsigned char gap_00[0x6a];
    EnumFlags<TypeMask, unsigned short> TypeFlags;   // 0x6a
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Mask_MouseDisabled = 0x1000 };
    void SetMouseEnabled(bool enabled)
    {
        if (!enabled)
            Flags |= Mask_MouseDisabled;
        else
            Flags &= ~Mask_MouseDisabled;
    }

private:
    unsigned char gap_6c[0x4c];
    unsigned int Flags;   // 0xb8
};

namespace AS3 {
class Value;
namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    void mouseEnabledSet(const Value& result, bool value);

private:
    unsigned char gap_00[0x60];
    GFx::DisplayObjectBase* pDispObj;   // 0x60
};

// src: reasoned name, the setter of InteractiveObject.mouseEnabled
void InteractiveObject::mouseEnabledSet(const Value&, bool value)
{
    pDispObj->CharToInteractiveObject()->SetMouseEnabled(value);
}
}} // namespace Instances::fl_display
}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_142260880

// @f4 0x142260a80
// Scaleform::GFx::AS3::Instances::fl_display::FrameLabel::nameGet   as3_obj_display_framelabel.cpp:57
namespace f4m_142260a90 {
struct RefCounted_142264f20;

struct RefCounted_142260a90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_142260a90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    RefCounted_142260a90* target;   
};
void GFx_ASStringNode_ReleaseNode(RefCounted_142264f20*);

void fl_display_FrameLabel_nameGet(Owner_142260a90* owner, RefCounted_142260a90** slot)
{
    RefCounted_142260a90* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_142260a90* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142264f20*)previous);

    *slot = incoming;
}
}   // namespace f4m_142260a90

// @f4 0x142260b30
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::nameSet   as3_obj_display_displayobject.cpp:492
namespace f4m_142260b40 {
struct RefCounted_142264f20;

struct FlagObject_142260b40 {
    uint8_t unk00[0x88];                 
    uint16_t flags;                      
};

struct HolderObject_142260b40 {
    uint8_t unk00[0x80];                 
    void* item;                          
};

struct RefCounted_142260b40 {
    uint8_t unk00[0x18];                 
    uint32_t refCount;                   
};

struct LocalResult_142260b40 {
    uint64_t unk00;                      
    RefCounted_142260b40* refObj;        
};

struct Self_142260b40 {
    uint8_t unk00[0x28];                 
    HolderObject_142260b40* holder;      
    uint8_t unk30[0x30];                 
    FlagObject_142260b40* flagObj;       
};

void* VM_Error_ctor(LocalResult_142260b40* out, uint32_t code, void* item);
void AS3_VM_ThrowTypeError(void* item, void* result);
void GFx_ASStringNode_ReleaseNode(RefCounted_142264f20*);
void GFx_DisplayObject_SetName(FlagObject_142260b40* flagObj, void* arg);

void fl_display_DisplayObject_nameSet(Self_142260b40* self, void* arg2, void* arg3)
{
    FlagObject_142260b40* flagObj = self->flagObj;
    if ((flagObj->flags & 1) != 0)
    {
        HolderObject_142260b40* holder = self->holder;
        LocalResult_142260b40 local;
        void* item = holder->item;
        void* result = VM_Error_ctor(&local, 0x432, item);
        AS3_VM_ThrowTypeError(item, result);
        RefCounted_142260b40* refObj = local.refObj;
        if (--refObj->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_142264f20*)refObj);
    }
    else
    {
        GFx_DisplayObject_SetName(flagObj, arg3);
        self->flagObj->flags &= 0xfffd;
    }
}
}   // namespace f4m_142260b40

// @f4 0x142260bb0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::nativeWindowGet   as3_obj_display_stage.cpp:358
namespace f4m_142260bc0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;
template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display { class NativeWindow; }
namespace fl_display {

class Stage
{
public:
    void nativeWindowGet(SPtr<fl_display::NativeWindow>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Stage::nativeWindowGet() is not implemented"
void Stage::nativeWindowGet(SPtr<fl_display::NativeWindow>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Stage::nativeWindowGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142260bc0

// @f4 0x142260be0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::nextFrame   as3_obj_display_movieclip.cpp:486
namespace f4m_142260bf0 {
struct State_142260bf0
{
    virtual int unk00();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual int unk28();
    virtual int unk30();
    virtual int unk38();
    virtual int unk40();
    virtual int unk48();
    virtual int unk50();
    virtual int unk58();
    virtual int unk60();
    virtual int unk68();
    virtual int unk70();
    virtual int unk78();
    virtual int unk80();
    virtual int unk88();
    virtual int unk90();
    virtual int unk98();
    virtual int unka0();
    virtual int unka8();
    virtual int unkb0();
    virtual int unkb8();
    virtual int unkc0();
    virtual int unkc8();
    virtual int unkd0();
    virtual int unkd8();
    virtual int unke0();
    virtual int unke8();
    virtual int unkf0();
    virtual int unkf8();
    virtual int unk100();
    virtual int unk108();
    virtual int unk110();
    virtual int unk118();
    virtual int unk120();
    virtual int unk128();
    virtual int unk130();
    virtual int unk138();
    virtual int unk140();
    virtual int unk148();
    virtual int unk150();
    virtual int unk158();
    virtual int unk160();
    virtual int unk168();
    virtual int unk170();
    virtual int unk178();
    virtual int unk180();
    virtual int unk188();
    virtual int unk190();
    virtual int unk198();
    virtual int unk1a0();
    virtual int unk1a8();
    virtual int unk1b0();
    virtual int unk1b8();
    virtual int unk1c0();
    virtual int unk1c8();
    virtual int unk1d0();
    virtual int unk1d8();
    virtual int unk1e0();
    virtual int unk1e8();
    virtual int unk1f0();
    virtual int unk1f8();
    virtual int unk200();
    virtual int unk208();
    virtual int unk210();
    virtual int unk218();
    virtual int unk220();
    virtual int unk228();
    virtual int unk230();
    virtual int unk238();
    virtual int unk240();
    virtual int unk248();
    virtual int unk250();
    virtual int unk258();
    virtual int unk260();
    virtual int unk268();
    virtual int unk270();
    virtual int unk278();
    virtual int unk280();
    virtual int unk288();
    virtual int unk290();
    virtual int unk298();
    virtual int unk2a0();
    virtual int unk2a8();
    virtual int unk2b0();
    virtual int unk2b8();
    virtual int unk2c0();
    virtual int unk2c8();
    virtual int unk2d0();
    virtual int unk2d8();
    virtual int unk2e0();
    virtual int unk2e8();
    virtual int unk2f0();
    virtual int unk2f8();
    virtual int unk300();
    virtual int unk308();
    virtual int unk310();
    virtual int unk318();
    virtual int unk320();
    virtual int unk328();
    virtual int unk330();
    virtual int unk338();
    virtual int unk340();
    virtual int unk348();
    virtual int unk350();
    virtual int unk358();
    virtual int unk360();
    virtual int unk368();
    virtual void unk370(int value);
    virtual int unk378();
    virtual int unk380();
    virtual int unk388();
    virtual int unk390(int value);
};

struct Owner_142260bf0
{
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
    State_142260bf0* state;
};

void fl_display_MovieClip_nextFrame(Owner_142260bf0* owner)
{
    State_142260bf0* state = owner->state;

    const int limit = state->unk378();
    const int current = state->unk358();
    if (current < limit)
        state->unk370(current + 1);

    state->unk390(1);
}
}   // namespace f4m_142260bf0

// @f4 0x142260c40
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::nextScene   as3_obj_display_movieclip.cpp:501
namespace f4m_142260c50 {
namespace Scaleform {
typedef size_t UPInt;

// Scaleform's reference-counting smart pointer.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace GFx {
    // A scene of a movie: name, then its first frame and frame count (0x38 bytes).  src: PC_PDB_2019 (class name)
    struct SceneInfo {
        uint8_t unk00[0x10];
        unsigned Offset;
        unsigned NumFrames;
        uint8_t unk18[0x38 - 0x18];
    };

    // src: PC_PDB_2019 (class and member names)
    class MovieDataDef {
    public:
        class LoadTaskData;
    };

    // MovieDataDef::LoadTaskData::GetScenes (bound in the shared symbol map)
    const SceneInfo* MovieDataDef_LoadTaskData_GetScenes(const MovieDataDef::LoadTaskData* data, UPInt* pcount);

    // The movie definition data chain a sprite reaches its scenes through.  Reasoned layout.
    struct MovieDataDefData {
        uint8_t unk00[0x40];
        Ptr<MovieDataDef::LoadTaskData> pData;
    };
    struct MovieDefImpl {
        MovieDataDefData* GetDataDef() const { return pDataDef.GetPtr(); }

        uint8_t unk00[0x18];
        Ptr<MovieDataDefData> pDataDef;
    };
    struct DefImpl {
        uint8_t unk00[0x38];
        MovieDefImpl* pDefImpl;
    };

    // The movie root's ActionScript side.  src: PC_PDB_2019 (class name)
    class ASMovieRootBase {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual int GetAVMVersion() const;
    };

    // src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
    class Sprite {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual void vf020();
        virtual void vf028();
        virtual void vf030();
        virtual void vf038();
        virtual void vf040();
        virtual void vf048();
        virtual void vf050();
        virtual void vf058();
        virtual void vf060();
        virtual void vf068();
        virtual void vf070();
        virtual void vf078();
        virtual void vf080();
        virtual void vf088();
        virtual void vf090();
        virtual void vf098();
        virtual void vf0A0();
        virtual void vf0A8();
        virtual void vf0B0();
        virtual void vf0B8();
        virtual void vf0C0();
        virtual void vf0C8();
        virtual void vf0D0();
        virtual void vf0D8();
        virtual void vf0E0();
        virtual void vf0E8();
        virtual void vf0F0();
        virtual void vf0F8();
        virtual void vf100();
        virtual void vf108();
        virtual void vf110();
        virtual void vf118();
        virtual void vf120();
        virtual void vf128();
        virtual void vf130();
        virtual void vf138();
        virtual void vf140();
        virtual void vf148();
        virtual void vf150();
        virtual void vf158();
        virtual void vf160();
        virtual void vf168();
        virtual void vf170();
        virtual void vf178();
        virtual void vf180();
        virtual void vf188();
        virtual void vf190();
        virtual void vf198();
        virtual void vf1A0();
        virtual void vf1A8();
        virtual void vf1B0();
        virtual void vf1B8();
        virtual void vf1C0();
        virtual void vf1C8();
        virtual void vf1D0();
        virtual void vf1D8();
        virtual void vf1E0();
        virtual void vf1E8();
        virtual void vf1F0();
        virtual void vf1F8();
        virtual void vf200();
        virtual void vf208();
        virtual DefImpl* GetResourceMovieDef() const;
        virtual void vf218();
        virtual void vf220();
        virtual void vf228();
        virtual void vf230();
        virtual void vf238();
        virtual void vf240();
        virtual void vf248();
        virtual void vf250();
        virtual void vf258();
        virtual void vf260();
        virtual void vf268();
        virtual void vf270();
        virtual void vf278();
        virtual void vf280();
        virtual void vf288();
        virtual void vf290();
        virtual void vf298();
        virtual void vf2A0();
        virtual void vf2A8();
        virtual void vf2B0();
        virtual void vf2B8();
        virtual void vf2C0();
        virtual void vf2C8();
        virtual void vf2D0();
        virtual void vf2D8();
        virtual void vf2E0();
        virtual void vf2E8();
        virtual void vf2F0();
        virtual void vf2F8();
        virtual void vf300();
        virtual void vf308();
        virtual void vf310();
        virtual void vf318();
        virtual void vf320();
        virtual void vf328();
        virtual void vf330();
        virtual void vf338();
        virtual void vf340();
        virtual void vf348();
        virtual void vf350();
        virtual unsigned GetCurrentFrame() const;
        virtual void vf360();
        virtual void vf368();
        virtual void GotoFrame(unsigned targetFrameNumber);
        virtual unsigned GetFrameCount() const;
        virtual void vf380();
        virtual void vf388();
        virtual void SetPlayState(int s);

        uint8_t unk008[0x110 - 0x08];
        ASMovieRootBase* pASRoot;
    };

    namespace AS3 {
        class Value;

        namespace Instances {
            namespace fl_display {
                // src: PC_PDB_2019 (class name and member)
                class MovieClip {
                public:
                    void nextScene(const Value& result);

                    uint8_t unk00[0x60];
                    Sprite* pDispObj;
                };
            }
        }
    }
}
}

// src: PC_PDB_2019 0x142260c50
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::nextScene(const Value& result)
{
    Sprite* sprite = pDispObj;
    if (sprite->pASRoot->GetAVMVersion() == 2) {
        UPInt cnt = 0;
        const SceneInfo* scenes = MovieDataDef_LoadTaskData_GetScenes(sprite->GetResourceMovieDef()->pDefImpl->GetDataDef()->pData.GetPtr(), &cnt);
        const unsigned curFrame = sprite->GetCurrentFrame();
        for (UPInt i = 0; i < cnt; ++i) {
            if (curFrame >= scenes[i].Offset && curFrame < scenes[i].Offset + scenes[i].NumFrames && i + 1 < cnt) {
                const unsigned frameCount = sprite->GetFrameCount();
                if (scenes[i + 1].Offset < frameCount) {
                    sprite->GotoFrame(scenes[i + 1].Offset);
                    sprite->SetPlayState(0);
                }
            }
        }
    }
}
}   // namespace f4m_142260c50

// @f4 0x142260de0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::numChildrenGet   as3_obj_display_displayobjectcontainer.cpp:119
namespace f4m_142260df0 {
struct Data_142260df0 { unsigned char unknown[0xe0]; unsigned value; };
struct Owner_142260df0 { unsigned char unknown[0x60]; Data_142260df0* data; };

void fl_display_DisplayObjectContainer_numChildrenGet(const Owner_142260df0* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_142260df0

// @f4 0x142260df0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::numChildrenGet   as3_obj_display_stage.cpp:365
namespace f4m_142260e00 {
struct Data_142260e00 { unsigned char unknown[0xe0]; unsigned value; };
struct Owner_142260e00 { unsigned char unknown[0x60]; Data_142260e00* data; };

void fl_display_Stage_numChildrenGet(const Owner_142260e00* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_142260e00

// @f4 0x142260e40
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::opaqueBackgroundGet   as3_obj_display_displayobject.cpp:509
namespace f4m_142260e50 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_display {

class DisplayObject
{
public:
    void opaqueBackgroundGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method DisplayObject::opaqueBackgroundGet() is not implemented"
void DisplayObject::opaqueBackgroundGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObject::opaqueBackgroundGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142260e50

// @f4 0x142260e70
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::opaqueBackgroundSet   as3_obj_display_displayobject.cpp:516
namespace f4m_142260e80 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

class Value
{
public:
    enum { Kind_Mask = 0x1F, Kind_Undefined = 0, Kind_Null = 10, Kind_FirstObject = 12, Kind_LastObject = 15 };

    uint32_t GetKind() const { return flags & Kind_Mask; }
    bool IsObject() const { return GetKind() >= Kind_FirstObject && GetKind() <= Kind_LastObject; }
    bool IsUndefined() const { return GetKind() == Kind_Undefined; }
    bool IsNull() const { return (IsObject() || GetKind() == Kind_Null) && !pObject; }
    bool IsNullOrUndefined() const { return IsNull() || IsUndefined(); }

    uint32_t flags;
    uint64_t unk08;
    void* pObject;          // 0x10
    uint64_t unk18;
};

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void opaqueBackgroundSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "opaqueBackground" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::opaqueBackgroundSet(const Value&, const Value& value)
{
    if (!value.IsNullOrUndefined())
        pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObject::opaqueBackgroundSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142260e80

// @f4 0x142260ec0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::orientationGet   as3_obj_display_stage.cpp:371
namespace f4m_142260ed0 {
struct RefCounted_142260ed0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;          
};

struct Owner_142260ed0
{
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
    void* unk60;
};

struct Context_142260ed0
{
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
    RefCounted_142260ed0* unk120;
};

void GFx_ASStringNode_ReleaseNode(RefCounted_142260ed0* object);

void fl_display_Stage_orientationGet(Owner_142260ed0* owner, RefCounted_142260ed0** slot)
{
    Context_142260ed0* context = (Context_142260ed0*)owner->unk60;
    RefCounted_142260ed0* incoming = context->unk120;
    ++incoming->refCount;

    RefCounted_142260ed0* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace f4m_142260ed0

// @f4 0x142260f10
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::overStateGet   as3_obj_display_simplebutton.cpp:217
namespace f4m_142260f20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_SimpleButton_overStateGet(void*, Object*);

void* fl_display_SimpleButton_overStateGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_SimpleButton_overStateGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142260f20

// @f4 0x142260f30
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::overStateGet   as3_obj_display_simplebutton.cpp:125
namespace f4m_142260f40 {
struct RefCounted_142264a20;

struct RefObject_142260f40
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint32_t counter; 
};

struct Owner_142260f40
{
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
    uintptr_t boundObject; 
};
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_142264a20*);

void fl_display_SimpleButton_overStateGet(Owner_142260f40* owner, uintptr_t* slot)
{
    uintptr_t* p = slot;
    uintptr_t* dest = &owner->boundObject;
    if (dest == p)
        return;

    RefObject_142260f40* current = (RefObject_142260f40*)*dest;
    if (current)
        current->counter = (current->counter + 1) & 0x8fbfffff;

    uintptr_t incoming = *p;
    if (incoming) {
        if (incoming & 1) {
            *p = incoming - 1;
        } else {
            RefObject_142260f40* old = (RefObject_142260f40*)incoming;
            uint32_t count = old->counter;
            if (count & 0x3fffff) {
                old->counter = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal((RefCounted_142264a20*)old);
            }
        }
    }
    *slot = *dest;
}
}   // namespace f4m_142260f40

// @f4 0x142260fb0
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::overStateSet   as3_obj_display_simplebutton.cpp:132
namespace f4m_142260fc0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
class DisplayObject
{
public:
    uint8_t pad0[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {
class Value;
class AvmButton;

namespace Instances {
namespace fl_display {
class DisplayObject
{
public:
    uint8_t pad0[0x58];
    void* pLoaderInfo;
    GFx::DisplayObject* pDispObj;
    void* pReleaseProxy;
};

class InteractiveObject : public DisplayObject
{
public:
    void* pad70;
};

class SimpleButton : public InteractiveObject
{
public:
    void overStateSet(const Value& result, DisplayObject* value);
    void* OverStateObject;
};
}
}
}
}
}

void AS3_AvmButton_SetOverStateObject(Scaleform::GFx::AS3::AvmButton*, Scaleform::GFx::DisplayObject*, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*);
void AS3_SPtr_SetPtr_2(void*, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {
// src: PC_PDB_2019 0x142260fc0
void SimpleButton::overStateSet(const Value& result, DisplayObject* value)
{
    AvmButton* avm;
    if (pDispObj == 0)
    {
        avm = 0;
    }
    else
    {
        avm = (AvmButton*)((uint8_t*)pDispObj + ((unsigned __int64)(unsigned int)pDispObj->AvmObjOffset) * 4);
    }
    AS3_AvmButton_SetOverStateObject(avm, value->pDispObj, value);
    AS3_SPtr_SetPtr_2(&OverStateObject, value);
}
}
}
}
}
}
}   // namespace f4m_142260fc0

// @f4 0x142261290
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::parametersGet   as3_obj_display_loaderinfo.cpp:235
namespace f4m_1422612a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x28];
    Object2* __restrict m28; // +0x28
    void fl_display_LoaderInfo_parametersGet(Object3* apArg2);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object6* m80; // +0x80
};

struct Object3
{
    Object5* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6
{
    uint8_t pad0[0x20];
    Object7* m20; // +0x20
};

struct Object7
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};

Object4* AS3_VM_MakeObject(void*, void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);

void Object::fl_display_LoaderInfo_parametersGet(Object3* apArg2)
{
    Object4* __restrict result;
    {
        __int64 tmp;
        auto t2 = this->m28->m80;
        result = (Object4*)(AS3_VM_MakeObject(t2, &tmp));
    }
    void* __restrict value10 = result->m0;
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value9 = (&result->m0)[0];
        if (apArg2->m0)
        {
            void* value8;
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                void* value3 = result->m0;
                (&apArg2->m0)[0] = (Object5*)((uint8_t*)apArg2->m0 - 1);
                value8 = value3;
            }
            else
            {
                void* value7;
                value7 = result->m0;
                if (0 != (apArg2->m0->m20 & 0x3fffffu))
                {
                    void* __restrict value4 = apArg2->m0;
                    void* value5 = result->m0;
                    auto t1 = apArg2->m0->m20;
                    apArg2->m0->m20 = t1 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value4);
                    value7 = value5;
                }
                value8 = value7;
            }
            value9 = value8;
        }
        apArg2->m0 = (Object5*)value9;
        value10 = value9;
    }
    this->m28->m80->m20->vf1(2, "The method LoaderInfo::parametersGet() is not implemented\012");
}
}   // namespace f4m_1422612a0

// @f4 0x142261320
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::parentAllowsChildGet   as3_obj_display_loaderinfo.cpp:242
namespace f4m_142261330 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void parentAllowsChildGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::parentAllowsChildGet() is not implemented"
void LoaderInfo::parentAllowsChildGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::parentAllowsChildGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261330

// @f4 0x142261350
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::parentGet   as3_obj_display_displayobject.cpp:1106
namespace f4m_142261360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_parentGet(void*, Object*);

void* fl_display_DisplayObject_parentGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_parentGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142261360

// @f4 0x142261370
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::parentGet   as3_obj_display_displayobject.cpp:524
namespace f4m_142261380 {
namespace Scaleform
{
template <typename T>
class Ptr
{
public:
    T* pObject;
};

namespace GFx
{
class DisplayObject;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmDisplayObjBase* ToAvmDispObj();
};

class DisplayObjectBase
{
public:
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    DisplayObjectBase* pParent;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;

    const AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<const AvmDisplayObjBase*>(
            reinterpret_cast<const char*>(this) + static_cast<size_t>(AvmObjOffset) * 4);
    }
};

class DisplayObject : public DisplayObjectBase
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;

    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <typename T>
class SPtr
{
public:
    T* pObject;

    T* GetPtr() const
    {
        return ((uintptr_t)pObject & 1) ? (T*)((uintptr_t)pObject - 1) : pObject;
    }

    SPtr<T>& SetPtr(T* p);

    void Release()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
            {
                pObject = (T*)((uintptr_t)pObject - 1);
            }
            else
            {
                pObject->Release();
            }
            pObject = 0;
        }
    }
};

class PtrReleaseProxyBase
{
public:
    uint64_t unk00;
};

template <int Stat>
class PtrReleaseProxy : public PtrReleaseProxyBase
{
};

class Traits
{
public:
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
    int32_t TraitsType;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher : public RefCountBaseGC<328>
{
public:
    Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};
}  // namespace fl_events

namespace fl_display
{
class LoaderInfo;
class DisplayObjectContainer;

class DisplayObject : public fl_events::EventDispatcher
{
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;

    void parentGet(SPtr<DisplayObjectContainer>& result);
};

class DisplayObjectContainer : public DisplayObject
{
};
}  // namespace fl_display
}  // namespace Instances

class AvmDisplayObjBasePad
{
public:
    virtual ~AvmDisplayObjBasePad();
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class AvmDisplayObj : public AvmDisplayObjBasePad, public GFx::AvmDisplayObjBase
{
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        if (pAS3CollectiblePtr.pObject)
        {
            return pAS3CollectiblePtr.GetPtr();
        }
        return ((uintptr_t)pAS3RawPtr & 1) ? (Instances::fl_display::DisplayObject*)((uintptr_t)pAS3RawPtr - 1) : pAS3RawPtr;
    }
};
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142261380
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::parentGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>& result)
{
    GFx::DisplayObjectBase* parent = pDispObj.pObject->pParent;
    if (parent)
    {
        AS3::AvmDisplayObj* avmParent = static_cast<AS3::AvmDisplayObj*>(
            const_cast<GFx::AvmDisplayObjBase*>(parent->GetAvmObjImpl())->ToAvmDispObj());
        Instances::fl_display::DisplayObject* as3Parent = avmParent->GetAS3Obj();
        if (as3Parent && as3Parent->pTraits->TraitsType >= 0x18)
        {
            result.SetPtr(static_cast<DisplayObjectContainer*>(as3Parent));
            return;
        }
    }
    result.Release();
}
}   // namespace f4m_142261380

// @f4 0x142261410
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::parentSandboxBridgeGet   as3_obj_display_loaderinfo.cpp:249
namespace f4m_142261420 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_display {

class LoaderInfo
{
public:
    void parentSandboxBridgeGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::parentSandboxBridgeGet() is not implemented"
void LoaderInfo::parentSandboxBridgeGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::parentSandboxBridgeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261420

// @f4 0x142261440
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::parentSandboxBridgeSet   as3_obj_display_loaderinfo.cpp:256
namespace f4m_142261450 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void parentSandboxBridgeSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::parentSandboxBridgeSet() is not implemented"
void LoaderInfo::parentSandboxBridgeSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::parentSandboxBridgeSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261450

// @f4 0x142261b40
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::pixelSnappingSet   as3_obj_display_bitmap.cpp:96
namespace f4m_142261b50 {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
        const char* ToCStr() const { return pNode->pData; }
    };
} }

namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        operator bool() const { return pObject != 0; }

        C* pObject;
    };

    namespace Render
    {
        class TreeNode;
    }

    namespace GFx
    {
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
        };

        namespace AS3
        {
            class Value;

            template<class T>
            class SPtr
            {
            public:
                T* pObject;
            };

            class AvmBitmap : public GFx::DisplayObject
            {
            public:
                Render::TreeNode* RecreateRenderNode() const;
            };

            namespace Instances { namespace fl_display
            {
                class BitmapData;

                class DisplayObject
                {
                public:
                    virtual ~DisplayObject();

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
                    Ptr<GFx::DisplayObject> pDispObj;
                    uint64_t                unk68;
                };

                class Bitmap : public DisplayObject
                {
                public:
                    enum PixelSnappingType
                    {
                        PixelSnapping_Never,
                        PixelSnapping_Always,
                        PixelSnapping_Auto
                    };

                    void pixelSnappingSet(const Value& result, const ASString& value);

                protected:
                    PixelSnappingType String2PixelSnapping(const char* str);

                    SPtr<BitmapData>  pBitmapData;
                    PixelSnappingType PixelSnapping;
                    bool              Smoothing;
                };

                // src: PC_PDB_2019 0x142261b50
                void Bitmap::pixelSnappingSet(const Value& result, const ASString& value)
                {
                    PixelSnapping = String2PixelSnapping(value.ToCStr());
                    if (pDispObj)
                    {
                        AvmBitmap* avmBmp = static_cast<AvmBitmap*>(pDispObj.GetPtr());
                        avmBmp->RecreateRenderNode();
                    }
                }
            } }
        }
    }
}
}   // namespace f4m_142261b50

// @f4 0x142261b70
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::play   as3_obj_display_movieclip.cpp:539
namespace f4m_142261b80 {
struct Target_142261b80;
struct Operations_142261b80 { void* preceding[114]; void (*set)(Target_142261b80*, unsigned); };
struct Target_142261b80 { Operations_142261b80* operations; };
struct Binding_142261b80 { unsigned char unknown[0x60]; Target_142261b80* target; };

void fl_display_MovieClip_play(Binding_142261b80* self)
{
    self->target->operations->set(self->target, 0);
}
}   // namespace f4m_142261b80

// @f4 0x142261b80
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::prevFrame   as3_obj_display_movieclip.cpp:550
namespace f4m_142261b90 {
struct SubObject_142261b90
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
    virtual void unk100() = 0;   
    virtual void unk108() = 0;   
    virtual void unk110() = 0;   
    virtual void unk118() = 0;   
    virtual void unk120() = 0;   
    virtual void unk128() = 0;   
    virtual void unk130() = 0;   
    virtual void unk138() = 0;   
    virtual void unk140() = 0;   
    virtual void unk148() = 0;   
    virtual void unk150() = 0;   
    virtual void unk158() = 0;   
    virtual void unk160() = 0;   
    virtual void unk168() = 0;   
    virtual void unk170() = 0;   
    virtual void unk178() = 0;   
    virtual void unk180() = 0;   
    virtual void unk188() = 0;   
    virtual void unk190() = 0;   
    virtual void unk198() = 0;   
    virtual void unk1a0() = 0;   
    virtual void unk1a8() = 0;   
    virtual void unk1b0() = 0;   
    virtual void unk1b8() = 0;   
    virtual void unk1c0() = 0;   
    virtual void unk1c8() = 0;   
    virtual void unk1d0() = 0;   
    virtual void unk1d8() = 0;   
    virtual void unk1e0() = 0;   
    virtual void unk1e8() = 0;   
    virtual void unk1f0() = 0;   
    virtual void unk1f8() = 0;   
    virtual void unk200() = 0;   
    virtual void unk208() = 0;   
    virtual void unk210() = 0;   
    virtual void unk218() = 0;   
    virtual void unk220() = 0;   
    virtual void unk228() = 0;   
    virtual void unk230() = 0;   
    virtual void unk238() = 0;   
    virtual void unk240() = 0;   
    virtual void unk248() = 0;   
    virtual void unk250() = 0;   
    virtual void unk258() = 0;   
    virtual void unk260() = 0;   
    virtual void unk268() = 0;   
    virtual void unk270() = 0;   
    virtual void unk278() = 0;   
    virtual void unk280() = 0;   
    virtual void unk288() = 0;   
    virtual void unk290() = 0;   
    virtual void unk298() = 0;   
    virtual void unk2a0() = 0;   
    virtual void unk2a8() = 0;   
    virtual void unk2b0() = 0;   
    virtual void unk2b8() = 0;   
    virtual void unk2c0() = 0;   
    virtual void unk2c8() = 0;   
    virtual void unk2d0() = 0;   
    virtual void unk2d8() = 0;   
    virtual void unk2e0() = 0;   
    virtual void unk2e8() = 0;   
    virtual void unk2f0() = 0;   
    virtual void unk2f8() = 0;   
    virtual void unk300() = 0;   
    virtual void unk308() = 0;   
    virtual void unk310() = 0;   
    virtual void unk318() = 0;   
    virtual void unk320() = 0;   
    virtual void unk328() = 0;   
    virtual void unk330() = 0;   
    virtual void unk338() = 0;   
    virtual void unk340() = 0;   
    virtual void unk348() = 0;   
    virtual void unk350() = 0;   
    virtual int unk358() = 0;    
    virtual void unk360() = 0;   
    virtual void unk368() = 0;   
    virtual void unk370(uint32_t index) = 0;  
    virtual void unk378() = 0;   
    virtual void unk380() = 0;   
    virtual void unk388() = 0;   
    virtual void unk390(uint32_t count) = 0;  
};

struct Outer_142261b90
{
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
    SubObject_142261b90* subObject;  
};

void fl_display_MovieClip_prevFrame(Outer_142261b90* self)
{
    SubObject_142261b90* sub = self->subObject;
    int count = sub->unk358();
    if (count > 0)
        sub->unk370((uint32_t)(count - 1));
    sub->unk390(1);
}
}   // namespace f4m_142261b90

// @f4 0x142261bd0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::prevScene   as3_obj_display_movieclip.cpp:564
namespace f4m_142261be0 {
namespace Scaleform {
typedef size_t UPInt;

// Scaleform's reference-counting smart pointer.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace GFx {
    // A scene of a movie: name, then its first frame and frame count (0x38 bytes).  src: PC_PDB_2019 (class name)
    struct SceneInfo {
        uint8_t unk00[0x10];
        unsigned Offset;
        unsigned NumFrames;
        uint8_t unk18[0x38 - 0x18];
    };

    // src: PC_PDB_2019 (class and member names)
    class MovieDataDef {
    public:
        class LoadTaskData;
    };

    // MovieDataDef::LoadTaskData::GetScenes (bound in the shared symbol map)
    const SceneInfo* MovieDataDef_LoadTaskData_GetScenes(const MovieDataDef::LoadTaskData* data, UPInt* pcount);

    // The movie definition data chain a sprite reaches its scenes through.  Reasoned layout.
    struct MovieDataDefData {
        uint8_t unk00[0x40];
        Ptr<MovieDataDef::LoadTaskData> pData;
    };
    struct MovieDefImpl {
        MovieDataDefData* GetDataDef() const { return pDataDef.GetPtr(); }

        uint8_t unk00[0x18];
        Ptr<MovieDataDefData> pDataDef;
    };
    struct DefImpl {
        uint8_t unk00[0x38];
        MovieDefImpl* pDefImpl;
    };

    // The movie root's ActionScript side.  src: PC_PDB_2019 (class name)
    class ASMovieRootBase {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual int GetAVMVersion() const;
    };

    // src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
    class Sprite {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual void vf020();
        virtual void vf028();
        virtual void vf030();
        virtual void vf038();
        virtual void vf040();
        virtual void vf048();
        virtual void vf050();
        virtual void vf058();
        virtual void vf060();
        virtual void vf068();
        virtual void vf070();
        virtual void vf078();
        virtual void vf080();
        virtual void vf088();
        virtual void vf090();
        virtual void vf098();
        virtual void vf0A0();
        virtual void vf0A8();
        virtual void vf0B0();
        virtual void vf0B8();
        virtual void vf0C0();
        virtual void vf0C8();
        virtual void vf0D0();
        virtual void vf0D8();
        virtual void vf0E0();
        virtual void vf0E8();
        virtual void vf0F0();
        virtual void vf0F8();
        virtual void vf100();
        virtual void vf108();
        virtual void vf110();
        virtual void vf118();
        virtual void vf120();
        virtual void vf128();
        virtual void vf130();
        virtual void vf138();
        virtual void vf140();
        virtual void vf148();
        virtual void vf150();
        virtual void vf158();
        virtual void vf160();
        virtual void vf168();
        virtual void vf170();
        virtual void vf178();
        virtual void vf180();
        virtual void vf188();
        virtual void vf190();
        virtual void vf198();
        virtual void vf1A0();
        virtual void vf1A8();
        virtual void vf1B0();
        virtual void vf1B8();
        virtual void vf1C0();
        virtual void vf1C8();
        virtual void vf1D0();
        virtual void vf1D8();
        virtual void vf1E0();
        virtual void vf1E8();
        virtual void vf1F0();
        virtual void vf1F8();
        virtual void vf200();
        virtual void vf208();
        virtual DefImpl* GetResourceMovieDef() const;
        virtual void vf218();
        virtual void vf220();
        virtual void vf228();
        virtual void vf230();
        virtual void vf238();
        virtual void vf240();
        virtual void vf248();
        virtual void vf250();
        virtual void vf258();
        virtual void vf260();
        virtual void vf268();
        virtual void vf270();
        virtual void vf278();
        virtual void vf280();
        virtual void vf288();
        virtual void vf290();
        virtual void vf298();
        virtual void vf2A0();
        virtual void vf2A8();
        virtual void vf2B0();
        virtual void vf2B8();
        virtual void vf2C0();
        virtual void vf2C8();
        virtual void vf2D0();
        virtual void vf2D8();
        virtual void vf2E0();
        virtual void vf2E8();
        virtual void vf2F0();
        virtual void vf2F8();
        virtual void vf300();
        virtual void vf308();
        virtual void vf310();
        virtual void vf318();
        virtual void vf320();
        virtual void vf328();
        virtual void vf330();
        virtual void vf338();
        virtual void vf340();
        virtual void vf348();
        virtual void vf350();
        virtual unsigned GetCurrentFrame() const;
        virtual void vf360();
        virtual void vf368();
        virtual void GotoFrame(unsigned targetFrameNumber);
        virtual void vf378();
        virtual void vf380();
        virtual void vf388();
        virtual void SetPlayState(int s);

        uint8_t unk008[0x110 - 0x08];
        ASMovieRootBase* pASRoot;
    };

    namespace AS3 {
        class Value;

        namespace Instances {
            namespace fl_display {
                // src: PC_PDB_2019 (class name and member)
                class MovieClip {
                public:
                    void prevScene(const Value& result);

                    uint8_t unk00[0x60];
                    Sprite* pDispObj;
                };
            }
        }
    }
}
}

// src: PC_PDB_2019 0x142261be0
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::prevScene(const Value& result)
{
    Sprite* sprite = pDispObj;
    if (sprite->pASRoot->GetAVMVersion() == 2) {
        UPInt cnt = 0;
        const SceneInfo* scenes = MovieDataDef_LoadTaskData_GetScenes(sprite->GetResourceMovieDef()->pDefImpl->GetDataDef()->pData.GetPtr(), &cnt);
        const unsigned curFrame = sprite->GetCurrentFrame();
        for (UPInt i = 0; i < cnt; ++i) {
            if (curFrame >= scenes[i].Offset && curFrame < scenes[i].Offset + scenes[i].NumFrames && i > 0) {
                sprite->GotoFrame(scenes[i - 1].Offset);
                sprite->SetPlayState(0);
            }
        }
    }
}
}   // namespace f4m_142261be0

// @f4 0x142261ca0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::qualityGet   as3_obj_display_stage.cpp:379
namespace f4m_142261cb0 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void qualityGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::qualityGet() is not implemented"
void Stage::qualityGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::qualityGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261cb0

// @f4 0x142261cd0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::qualitySet   as3_obj_display_stage.cpp:386
namespace f4m_142261ce0 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void qualitySet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::qualitySet() is not implemented"
void Stage::qualitySet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::qualitySet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261ce0

// @f4 0x142261d20
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::rectGet   as3_obj_display_bitmapdata.cpp:1091
namespace f4m_142261d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_BitmapData_rectGet(void*, Object*);

void* fl_display_BitmapData_rectGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_BitmapData_rectGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142261d30

// @f4 0x142261fd0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::removeChildAt   as3_obj_display_displayobjectcontainer.cpp:486
namespace f4m_142261fe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_removeChildAt(void*, Object*);

void* fl_display_DisplayObjectContainer_removeChildAt_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_removeChildAt(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142261fe0

// @f4 0x142262120
// Scaleform::GFx::AS3::Instances::fl_display::Stage::removeChildAt   as3_obj_display_stage.cpp:658
namespace f4m_142262130 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_removeChildAt(void*, Object*);

void* fl_display_Stage_removeChildAt(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_removeChildAt(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142262130

// @f4 0x142262140
// Scaleform::GFx::AS3::Instances::fl_display::Stage::removeChildAt   as3_obj_display_stage.cpp:583
namespace f4m_142262150 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_display_DisplayObjectContainer_removeChildAt();

void fl_display_Stage_removeChildAt_2(void)
{
    fl_display_DisplayObjectContainer_removeChildAt();
    return;
}
}   // namespace f4m_142262150

// @f4 0x142262150
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::removeChildren   as3_obj_display_displayobjectcontainer.cpp:372
namespace f4m_142262160 {
struct Provider_142262160 {
    virtual void unk00() = 0;                  
    virtual void unk08() = 0;                  
    virtual void unk10() = 0;                  
    virtual void unk18() = 0;                  
    virtual void unk20() = 0;                  
    virtual void* unk28() = 0;                 
};

struct Worker_142262160 {
    virtual void unk00() = 0;                  
    virtual void unk08(int code, void* data) = 0; 
};

struct Table_142262160 {
    uint32_t slots[0x1b];                      
    uint8_t unk6c;                             
    uint8_t index;                             
    uint16_t unk6e;                            
    uint64_t unk70;                            
    uint64_t unk78;                            
    uint64_t unk80;                            
    uint64_t unk88;                            
    uint64_t unk90;                            
    uint64_t unk98;                            
    uint64_t unka0;                            
    uint64_t unka8;                            
    uint64_t unkb0;                            
    uint64_t unkb8;                            
    uint64_t unkc0;                            
    uint64_t unkc8;                            
    uint64_t unkd0;                            
    uint64_t unkd8;                            
    int32_t count;                             
};

struct ManagerChild_142262160 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    Worker_142262160* worker;                  
};

struct Manager_142262160 {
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
    ManagerChild_142262160* child;             
};

struct Context_142262160 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    Manager_142262160* manager;                
    uint64_t unk30;                            
    uint64_t unk38;                            
    uint64_t unk40;                            
    uint64_t unk48;                            
    uint64_t unk50;                            
    uint64_t unk58;                            
    Table_142262160* table;                    
};

struct AllocatedItem_142262160 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    uint64_t unk28;                            
    uint64_t unk30;                            
    uint64_t unk38;                            
    uint64_t unk40;                            
};

struct ErrorRef_142262160 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint32_t refCount;                         
};

struct ErrorHolder_142262160 {
    void* unk00;                               
    ErrorRef_142262160* ref;                   
};

extern "C" {
extern char DAT_142edc950;
void AS3_AvmDisplayObjContainer_RemoveChildAt(void* handler, int position);
void* VM_Error_ctor(ErrorHolder_142262160* holder, int code, ManagerChild_142262160* child);
void AS3_VM_ThrowRangeError(ManagerChild_142262160* child, void* error);
void GFx_ASStringNode_ReleaseNode(ErrorRef_142262160* ref);
}

void fl_display_DisplayObjectContainer_removeChildren(Context_142262160* self, void* unused, int start, int end)
{
    Table_142262160* table = self->table;
    int count = table->count;

    if (start >= 0 && start < count && end >= 0) {
        Provider_142262160* provider = (Provider_142262160*)&table->slots[table->index];
        void* allocated = provider->unk28();
        AllocatedItem_142262160* item = (AllocatedItem_142262160*)allocated;
        void* handler = allocated ? (void*)(item - 1) : 0;

        for (int i = start; i < end && i < count; ++i)
            AS3_AvmDisplayObjContainer_RemoveChildAt(handler, start);

        self->manager->child->worker->unk08(2, &DAT_142edc950);
    } else {
        ManagerChild_142262160* child = self->manager->child;
        ErrorHolder_142262160 holder;
        void* error = VM_Error_ctor(&holder, 0x7d6, child);
        AS3_VM_ThrowRangeError(child, error);
        ErrorRef_142262160* ref = holder.ref;
        if (--ref->refCount == 0)
            GFx_ASStringNode_ReleaseNode(ref);
    }
}
}   // namespace f4m_142262160

// @f4 0x142262240
// Scaleform::GFx::AS3::Instances::fl_display::Stage::removeEventListener   as3_obj_display_stage.cpp:589
namespace f4m_142262250 {
struct WatchedValue_142262250 {
    uint8_t unk00[0x2d0];     
    uint64_t value;           
};

struct Link_142262250 {
    uint8_t unk00[0x2d0];     
    WatchedValue_142262250* watched;  
};

struct Holder_142262250 {
    uint8_t unk00[0x80];      
    Link_142262250* link;     
};

struct CounterOwner_142262250 {
    uint8_t unk00[0x128];     
    uint32_t counter;         
};

struct Context_142262250 {
    uint8_t unk00[0x28];      
    Holder_142262250* holder; 
    uint8_t unk30[0x30];      
    CounterOwner_142262250* counterOwner; 
};

void fl_events_EventDispatcher_removeEventListener(Context_142262250* context, void* data, uint64_t* observed, void* userData, bool flag);

void fl_display_Stage_removeEventListener(Context_142262250* context, void* data, uint64_t* observed, void* userData, bool flag)
{
    fl_events_EventDispatcher_removeEventListener(context, data, observed, userData, flag);

    if (*observed == context->holder->link->watched->value)
        --context->counterOwner->counter;
}
}   // namespace f4m_142262250

// @f4 0x1422622a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rootGet   as3_obj_display_displayobject.cpp:549
namespace f4m_1422622b0 {
namespace Scaleform {
namespace GFx {

class DisplayObject;

namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr<T>& SetPtr(T* p);

    void Clear() {
        if (pObject) {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            } else {
                pObject->Release();
            }
            pObject = 0;
        }
    }
};

namespace Instances {
namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {};

}
}

class AvmDisplayObj {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual void CreateASInstance(bool b); // +0x70 = 0xE * 8

    Instances::fl_display::DisplayObject* f08;
    Instances::fl_display::DisplayObject* f10;

    GFx::DisplayObject* GetRoot();
};

}

class DisplayObject {
public:
    char pad00[0x6D];
    unsigned char AvmObjOffset;

    AS3::AvmDisplayObj* GetAvmObj() {
        return reinterpret_cast<AS3::AvmDisplayObj*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
    }
};

namespace AS3 {

struct DisplayObjInstance {
    char pad00[0x60];
    GFx::DisplayObject* pDispObj;

    void rootGet(SPtr<Instances::fl_display::DisplayObject>& result);
};

void DisplayObjInstance::rootGet(SPtr<Instances::fl_display::DisplayObject>& result) {
    AvmDisplayObj* avm = !pDispObj ? 0 : pDispObj->GetAvmObj();
    GFx::DisplayObject* root = avm->GetRoot();
    if (root) {
        AvmDisplayObj* rootAvm = root->GetAvmObj();
        if (rootAvm) {
            rootAvm->CreateASInstance(true);
            Instances::fl_display::DisplayObject* obj = rootAvm->f10;
            if (!obj)
                obj = rootAvm->f08;
            if (reinterpret_cast<unsigned __int64>(obj) & 1)
                obj = reinterpret_cast<Instances::fl_display::DisplayObject*>(reinterpret_cast<unsigned __int64>(obj) - 1);
            result.SetPtr(obj);
            return;
        }
    }
    result.Clear();
}

}
}
}
}   // namespace f4m_1422622b0

// @f4 0x142262460
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::sameDomainGet   as3_obj_display_loaderinfo.cpp:263
namespace f4m_142262470 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void sameDomainGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::sameDomainGet() is not implemented"
void LoaderInfo::sameDomainGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::sameDomainGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142262470

// @f4 0x142262490
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scale9GridGet   as3_obj_display_displayobject.cpp:1112
namespace f4m_1422624a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_scale9GridGet(void*, Object*);

void* fl_display_DisplayObject_scale9GridGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_scale9GridGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422624a0

// @f4 0x142262740
// Scaleform::GFx::AS3::Instances::fl_display::Stage::scaleModeGet   as3_obj_display_stage.cpp:393
namespace f4m_142262750 {
struct RefCounted_142264f20;

struct CreatedObject_142262750 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint32_t refCount; 
};

struct ScaleInterface_142262750 {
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
    virtual int unk78(); 
};

struct LinkedObject_142262750 {
    uint64_t unk00; 
    uint64_t unk08; 
    ScaleInterface_142262750* interface; 
};

struct EObject_142262750 {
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
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1A0; 
    uint64_t unk1A8; 
    uint64_t unk1B0; 
    uint64_t unk1B8; 
    uint64_t unk1C0; 
    uint64_t unk1C8; 
    uint64_t unk1D0; 
    uint64_t unk1D8; 
    uint64_t unk1E0; 
    uint64_t unk1E8; 
    uint64_t unk1F0; 
    uint64_t unk1F8; 
    uint64_t unk200; 
    void* factory; 
};

struct Resource_142262750 {
    uint64_t unk00; 
    uint64_t unk08; 
    EObject_142262750* loader; 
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
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1A0; 
    uint64_t unk1A8; 
    uint64_t unk1B0; 
    uint64_t unk1B8; 
    uint64_t unk1C0; 
    uint64_t unk1C8; 
    uint64_t unk1D0; 
    uint64_t unk1D8; 
    uint64_t unk1E0; 
    uint64_t unk1E8; 
    uint64_t unk1F0; 
    uint64_t unk1F8; 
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
    uint64_t unk2A0; 
    uint64_t unk2A8; 
    uint64_t unk2B0; 
    uint64_t unk2B8; 
    uint64_t unk2C0; 
    uint64_t unk2C8; 
    LinkedObject_142262750* linked; 
};

struct Container_142262750 {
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
    Resource_142262750* resource; 
};

struct MainObject_142262750 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    Container_142262750* container; 
};

CreatedObject_142262750* GFx_ASStringManager_CreateConstStringNode(void* factory, const char* name, size_t length, int flags);
void GFx_ASString_Append(void* target, CreatedObject_142262750** object);
void GFx_ASStringNode_ReleaseNode(RefCounted_142264f20*);

static inline void ReleaseIfUnused_142262750(CreatedObject_142262750* object)
{
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142264f20*)object);
}

void fl_display_Stage_scaleModeGet(MainObject_142262750* obj, void* target)
{
    int mode = obj->container->resource->linked->interface->unk78();
    const char* name;
    switch (mode) {
    case 0:
        name = "noScale";
        break;
    case 2:
        name = "exactFit";
        break;
    case 3:
        name = "noBorder";
        break;
    default:
        name = "showAll";
        break;
    }

    void* factory = obj->container->resource->loader->factory;
    size_t length = strlen(name);
    CreatedObject_142262750* created = GFx_ASStringManager_CreateConstStringNode(factory, name, length, 0);
    created->refCount++;
    GFx_ASString_Append(target, &created);
    ReleaseIfUnused_142262750(created);
}
}   // namespace f4m_142262750

// @f4 0x142262800
// Scaleform::GFx::AS3::Instances::fl_display::Stage::scaleModeSet   as3_obj_display_stage.cpp:409
namespace f4m_142262810 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x2d0];
    Object6* m2d0; // +0x2d0
};

struct Object6
{
    uint8_t pad0[0x10];
    Object7* m10; // +0x10
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(int);
};

int Scaleform_String_CompareNoCase(void*, const char*);
void GFx_ASStringNode_ReleaseNode(void*);

void fl_display_Stage_scaleModeSet(Object3* apArg1, void* apArg2, Object* apArg3)
{
    Object2* value = apArg3->m0;
    ++apArg3->m0->m18;
    Object7* value2 = apArg1->m28->m80->m2d0->m10;
    int result = Scaleform_String_CompareNoCase(value->m0, "noScale");
    int value9;
    if (result == 0)
    {
        value9 = 0;
    }
    else
    {
        int result2 = Scaleform_String_CompareNoCase(value->m0, "exactFit");
        int value6;
        int value7;
        if (result2 == 0)
        {
            value6 = result2;
            value7 = result2 + 2;
        }
        else
        {
            int result3 = Scaleform_String_CompareNoCase(value->m0, "noBorder");
            value6 = result3;
            value7 = (result3 == 0 ? 3 : 1);
        }
        value9 = value7;
    }
    if (value2 != 0)
    {
        value2->vf14(value9);
    }
    if (--value->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value);
    }
}
}   // namespace f4m_142262810

// @f4 0x142262990
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::scenesGet   as3_obj_display_movieclip.cpp:621
namespace f4m_1422629a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_MovieClip_scenesGet(void*, Object*);

void* fl_display_MovieClip_scenesGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_MovieClip_scenesGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422629a0

// @f4 0x142262cd0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scrollRectGet   as3_obj_display_displayobject.cpp:1118
namespace f4m_142262ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_scrollRectGet(void*, Object*);

void* fl_display_DisplayObject_scrollRectGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_scrollRectGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142262ce0

// @f4 0x142262fa0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::setChildIndex   as3_obj_display_displayobjectcontainer.cpp:393
namespace f4m_142262fb0 {
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class DisplayObjectBase
{
public:
    char pad00[0x60];
};

class DisplayObject : public DisplayObjectBase
{
};

class DisplayObjContainer : public DisplayObject
{
public:
    char pad60[0xd];                    // 0x60
    unsigned char AvmOffset;            // 0x6d
    char pad6e[0xe0 - 0x6e];
    int NumChildren;                    // 0xe0
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eRangeError = 2006, eNullError = 2007 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
    void ThrowUninitializedError(const Error& err) throw();
};

class AvmDisplayObjBase
{
public:
    virtual void v0();
    char pad08[0x40];
};

class AvmInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual AvmInterface* GetAvmObj();     // 0x28
};

class AvmDisplayObjContainer : public AvmDisplayObjBase, public AvmInterface
{
public:
    bool SetChildIndex(DisplayObjectBase* child, unsigned int index) throw();
};

class Value;

struct Traits_
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad00[0x60];
    GFx::DisplayObject* pDispObj;   // 0x60
};

class DisplayObjectContainer
{
public:
    void setChildIndex(const Value& result, DisplayObject* child, long index);

    char pad00[0x28];
    Traits_* pTraits;                   // 0x28
    char pad30[0x30];
    GFx::DisplayObjContainer* pDispObj; // 0x60
};

// src: PC_PDB_2019 0x142262fb0
void DisplayObjectContainer::setChildIndex(const Value& result, DisplayObject* child, long index)
{
    if (!child)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eNullError, vm));
    }
    else
    {
        GFx::DisplayObjContainer* container = pDispObj;
        if (index < 0 || index >= container->NumChildren)
        {
            VM& vm = *pTraits->pVM;
            vm.ThrowSecurityError(VM::Error(VM::eRangeError, vm));
        }
        else if (child->pDispObj)
        {
            AvmInterface* iface = reinterpret_cast<AvmInterface*>(reinterpret_cast<char*>(container) + (size_t)container->AvmOffset * 4)->GetAvmObj();
            AvmDisplayObjContainer* avm = static_cast<AvmDisplayObjContainer*>(iface);
            avm->SetChildIndex(child->pDispObj, index);
        }
    }
}

}}

} } }
}   // namespace f4m_142262fb0

// @f4 0x142263090
// Scaleform::GFx::AS3::Instances::fl_display::Stage::setChildIndex   as3_obj_display_stage.cpp:601
namespace f4m_1422630a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void fl_display_DisplayObjectContainer_setChildIndex();

void fl_display_Stage_setChildIndex(void)
{
    fl_display_DisplayObjectContainer_setChildIndex();
    return;
}
}   // namespace f4m_1422630a0

// @f4 0x1422630a0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::setOrientation   as3_obj_display_stage.cpp:607
namespace f4m_1422630b0 {
namespace Scaleform { namespace GFx { class ASString; namespace AS3 {
class Stage { public: void SetOrientation(const ASString&); };
}}}
struct StageBinding { unsigned char unknown[0x60]; Scaleform::GFx::AS3::Stage* stage; };

void fl_display_Stage_setOrientation(StageBinding* self, void*, const Scaleform::GFx::ASString& orientation)
{
    self->stage->SetOrientation(orientation);
}
}   // namespace f4m_1422630b0

// @f4 0x1422630b0
// Scaleform::GFx::AS3::Instances::fl_display::BitmapData::setPixel32   as3_obj_display_bitmapdata.cpp:977
namespace f4m_1422630c0 {
struct RefCounted_142260a90 {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Temp_1422630c0 {
    uint64_t unk00;
    RefCounted_142260a90* object;
    uint64_t unk10;
};

struct Provider_1422630c0 {
    uint8_t unk00[0x80];
    void* creator;
};

struct Container_1422630c0 {
    uint8_t unk00[0x28];
    Provider_1422630c0* provider;
};

struct Found_1422630c0 {
    uint64_t unk00;
};

extern Found_1422630c0* fl_display_BitmapData_getDrawableImageFromBitmapData(Container_1422630c0* container, void* context);
extern void Render_DrawableImage_SetPixel32(Found_1422630c0* found, uint32_t first, uint32_t second, uint32_t* value);
extern void* VM_Error_ctor(Temp_1422630c0* temp, uint32_t code, void* creator);
extern void AS3_VM_ThrowArgumentError(void* creator, void* result);
extern void GFx_ASStringNode_ReleaseNode(RefCounted_142260a90* object);

// src: PC_PDB_2019 0x1422630c0
void fl_display_BitmapData_setPixel32(Container_1422630c0* container, void* context, uint32_t first, uint32_t second, uint32_t value)
{
    Found_1422630c0* found = fl_display_BitmapData_getDrawableImageFromBitmapData(container, container);
    if (found == 0) {
        void* creator = container->provider->creator;
        Temp_1422630c0 temp;
        void* result = VM_Error_ctor(&temp, 0x7df, creator);
        AS3_VM_ThrowArgumentError(creator, result);
        RefCounted_142260a90* object = temp.object;
        if (--object->refCount == 0)
            GFx_ASStringNode_ReleaseNode(object);
        return;
    }
    uint32_t localValue = value;
    Render_DrawableImage_SetPixel32(found, first, second, &localValue);
}
}   // namespace f4m_1422630c0

// @f4 0x142263480
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::sharedEventsGet   as3_obj_display_loaderinfo.cpp:339
namespace f4m_142263490 {
namespace Scaleform { namespace GFx { namespace AS3 {

// Where the VM reports messages; Output is the second virtual function.
class FlashUI {
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning, Output_Action };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* msg);
};

class VM {
public:
    FlashUI& GetUI() const { return *UI; }

    uint8_t unk00[0x20];
    FlashUI* UI;   // 20
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;   // 80
};

// A strong reference to a collected object.
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

namespace Instances {

namespace fl {
class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;   // 28
};
}

namespace fl_events {
class EventDispatcher : public fl::Object {
public:
    uint8_t unk30[0x28];
};
}

namespace fl_display {

class DisplayObject;
class Loader;

// src: PC_PDB_2019
class LoaderInfo : public fl_events::EventDispatcher {
public:
    SPtr<fl_events::EventDispatcher> sharedEventsGet();

    unsigned long BytesLoaded;   // 58
    unsigned long BytesTotal;    // 5C
    void* Content;               // 60
    void* pLoader;               // 68
    void* AppDomain;             // 70
};

} }   // namespace Instances::fl_display

} } }   // namespace Scaleform::GFx::AS3

extern const char DAT_142edd998[];   // the "not implemented" warning for this getter

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

// src: PC_PDB_2019 0x142263490
SPtr<fl_events::EventDispatcher> LoaderInfo::sharedEventsGet()
{
    SPtr<fl_events::EventDispatcher> result;
    GetVM().GetUI().Output(FlashUI::Output_Warning, DAT_142edd998);
    return result;
}

} } } } }
}   // namespace f4m_142263490

// @f4 0x1422634c0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::sharedEventsGet   as3_obj_display_loaderinfo.cpp:270
namespace f4m_1422634d0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events { class EventDispatcher; }
namespace fl_display {

class LoaderInfo
{
public:
    void sharedEventsGet(SPtr<fl_events::EventDispatcher>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::sharedEventsGet() is not implemented"
void LoaderInfo::sharedEventsGet(SPtr<fl_events::EventDispatcher>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::sharedEventsGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422634d0

// @f4 0x1422634f0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::showDefaultContextMenuGet   as3_obj_display_stage.cpp:432
namespace f4m_142263500 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void showDefaultContextMenuGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::showDefaultContextMenuGet() is not implemented"
void Stage::showDefaultContextMenuGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::showDefaultContextMenuGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263500

// @f4 0x142263520
// Scaleform::GFx::AS3::Instances::fl_display::Stage::showDefaultContextMenuSet   as3_obj_display_stage.cpp:439
namespace f4m_142263530 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void showDefaultContextMenuSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::showDefaultContextMenuSet() is not implemented"
void Stage::showDefaultContextMenuSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::showDefaultContextMenuSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263530

// @f4 0x142263560
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::smoothingSet   as3_obj_display_bitmap.cpp:111
namespace f4m_142263570 {
namespace Scaleform { namespace Render { class TreeNode; } namespace GFx { namespace AS3 {
class AvmBitmap { public: Render::TreeNode* RecreateRenderNode() const; };
}}}
struct BitmapBinding { unsigned char unknown[0x60]; Scaleform::GFx::AS3::AvmBitmap* bitmap; unsigned char gap[0x14]; bool enabled; };

void fl_display_Bitmap_smoothingSet(BitmapBinding* self, void*, bool enabled)
{
    self->enabled = enabled;
    if (self->bitmap)
        self->bitmap->RecreateRenderNode();
}
}   // namespace f4m_142263570

// @f4 0x142263580
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::soundTransformGet   as3_obj_display_simplebutton.cpp:223
namespace f4m_142263590 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_media { class SoundTransform; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142ede510;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class SimpleButton {
public:
    SPtr<fl_media::SoundTransform> soundTransformGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_media::SoundTransform> SimpleButton::soundTransformGet()
{
    SPtr<fl_media::SoundTransform> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142ede510);
    return result;
}

}}

}}}
}   // namespace f4m_142263590

// @f4 0x1422635c0
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::soundTransformGet   as3_obj_display_simplebutton.cpp:140
namespace f4m_1422635d0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_media { class SoundTransform; }
namespace fl_display {

class SimpleButton
{
public:
    void soundTransformGet(SPtr<fl_media::SoundTransform>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method SimpleButton::soundTransformGet() is not implemented"
void SimpleButton::soundTransformGet(SPtr<fl_media::SoundTransform>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method SimpleButton::soundTransformGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422635d0

// @f4 0x1422635f0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::soundTransformGet   as3_obj_display_sprite.cpp:328
namespace f4m_142263600 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_media { class SoundTransform; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142ede6d8;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class Sprite {
public:
    SPtr<fl_media::SoundTransform> soundTransformGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_media::SoundTransform> Sprite::soundTransformGet()
{
    SPtr<fl_media::SoundTransform> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142ede6d8);
    return result;
}

}}

}}}
}   // namespace f4m_142263600

// @f4 0x142263630
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::soundTransformGet   as3_obj_display_sprite.cpp:180
namespace f4m_142263640 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_media { class SoundTransform; }
namespace fl_display {

class Sprite
{
public:
    void soundTransformGet(SPtr<fl_media::SoundTransform>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::soundTransformGet() is not implemented"
void Sprite::soundTransformGet(SPtr<fl_media::SoundTransform>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::soundTransformGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263640

// @f4 0x142263660
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::soundTransformSet   as3_obj_display_simplebutton.cpp:147
namespace f4m_142263670 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_media { class SoundTransform; }
namespace fl_display {

class SimpleButton
{
public:
    void soundTransformSet(const Value& result, fl_media::SoundTransform* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method SimpleButton::soundTransformSet() is not implemented"
void SimpleButton::soundTransformSet(const Value&, fl_media::SoundTransform*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method SimpleButton::soundTransformSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263670

// @f4 0x142263690
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::soundTransformSet   as3_obj_display_sprite.cpp:187
namespace f4m_1422636a0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_media { class SoundTransform; }
namespace fl_display {

class Sprite
{
public:
    void soundTransformSet(const Value& result, fl_media::SoundTransform* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::soundTransformSet() is not implemented"
void Sprite::soundTransformSet(const Value&, fl_media::SoundTransform*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::soundTransformSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422636a0

// @f4 0x1422636c0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::stageFocusRectGet   as3_obj_display_stage.cpp:446
namespace f4m_1422636d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual unsigned char vf88(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void fl_display_Stage_stageFocusRectGet(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m60->vf88(apArg2);
}
}   // namespace f4m_1422636d0

// @f4 0x1422636e0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::stageFocusRectSet   as3_obj_display_stage.cpp:454
namespace f4m_1422636f0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1422636f0;
struct Object2_1422636f0;

struct Object_1422636f0
{
    uint8_t pad0[0x60];
    Object2_1422636f0* m60; // +0x60
};

struct Object2_1422636f0
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* fl_display_Stage_stageFocusRectSet(Object_1422636f0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x180;
        return value;
    }
    Object2_1422636f0* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x81;
    value2->mb8 |= 0x100;
    return value2;
}
}   // namespace f4m_1422636f0

// @f4 0x142263710
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::stageGet   as3_obj_display_displayobject.cpp:1124
namespace f4m_142263720 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_stageGet(void*, Object*);

void* fl_display_DisplayObject_stageGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_stageGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142263720

// @f4 0x142263730
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::stageGet   as3_obj_display_displayobject.cpp:757
namespace f4m_142263740 {
// src: PC_PDB_2019 0x142263740 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        class AvmInteractiveObjBase;
        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;

        // src: PDB 1.10.155 (class, the destructor and the To... slots)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        // src: PDB 1.10.155 (class, the destructor and the first five slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
        };

        // src: PDB 1.10.155 (class, member AvmObjOffset, GetAvmObjImpl): the Avm part of a display object lies that many
        // 4-byte units from its start; the members before it are one gap
        class DisplayObject
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            unsigned char unknown000[0x6d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (classes, bases)
        class InteractiveObject : public DisplayObject
        {
        };

        class DisplayObjContainer : public InteractiveObject
        {
        };

        // src: PDB 1.10.155 (class template, member pObject, the conversion to a pointer)
        template <class T>
        class Ptr
        {
        public:
            operator T*() const { return pObject; }

            T* pObject;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, the conversion to a pointer, AddRef, Release); a pointer with its
            // low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object)
                {
                    if (object != pObject)
                    {
                        if (object)
                            object->AddRef();
                        Release();

                        pObject = object;
                    }
                    return *this;
                }

                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base): the stage display object
            class Stage : public DisplayObjContainer
            {
            };

            // src: PDB 1.10.155 (class, base)
            class Object : public GASRefCountBase
            {
            public:
                unsigned char unknown028[0x8];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    public:
                        unsigned char unknown030[0x10];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, a gap for VMRef and pImpl)
                    class EventDispatcher : public fl::Object
                    {
                    private:
                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    class Stage;

                    // src: PDB 1.10.155 (class, base, members pDispObj, stageGet)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        void stageGet(SPtr<Stage>& result);

                    private:
                        unsigned char unknown058[0x8];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[0x8];
                    };

                    // src: PDB 1.10.155 (class, base)
                    class Stage : public DisplayObject
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, the virtual slots up to
            // CreateASInstance, IsStageAccessible, GetStage (called as AS3_AvmDisplayObj_GetStage), GetAS3Obj); a pointer with its
            // low bit set is read without it
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                virtual ~AvmDisplayObj();
                virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
                virtual AvmSpriteBase* ToAvmSpriteBase();
                virtual AvmButtonBase* ToAvmButttonBase();
                virtual AvmTextFieldBase* ToAvmTextFieldBase();
                virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
                virtual const char* GetAbsolutePath(void*) const;
                virtual bool HasEventHandler(const void*) const;
                virtual bool OnEvent(const void*);
                virtual void OnEventLoad();
                virtual void OnEventUnload();
                virtual bool OnUnloading(bool);
                virtual void Bind(DisplayObject*);
                virtual void OnRemoved(bool);
                virtual unsigned int CreateASInstance(bool execute);

                bool IsStageAccessible() const;
                Stage* AS3_AvmDisplayObj_GetStage();

                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    union
                    {
                        unsigned __int64 v;
                        Instances::fl_display::DisplayObject* p;
                    } u;
                    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (u.v & 1)
                        u.v -= 1;
                    return u.p;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (classes, bases and sizes)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            private:
                unsigned char unknown038[0x10];
            };

            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            };

            // an Avm part of a display object, or nothing for no display object
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // written after the Scaleform GFx 4.3 source: the stage is handed out only when this display object
                    // can reach it; its ActionScript instance is made first
                    void DisplayObject::stageGet(SPtr<Stage>& result)
                    {
                        if (ToAvmDisplayObj(pDispObj)->IsStageAccessible())
                        {
                            AvmDisplayObjContainer* pcontObj = ToAvmDisplayObjContainer(ToAvmDisplayObj(pDispObj)->AS3_AvmDisplayObj_GetStage());

                            pcontObj->CreateASInstance(true);
                            result = static_cast<Stage*>(pcontObj->GetAS3Obj());
                        }
                        else
                        {
                            result = 0;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142263740

// @f4 0x142263890
// Scaleform::GFx::AS3::Instances::fl_display::Stage::stageHeightSet   as3_obj_display_stage.cpp:469
namespace f4m_1422638a0 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void stageHeightSet(const Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::stageHeightSet() is not implemented"
void Stage::stageHeightSet(const Value&, SInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::stageHeightSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422638a0

// @f4 0x142263920
// Scaleform::GFx::AS3::Instances::fl_display::Stage::stageWidthSet   as3_obj_display_stage.cpp:483
namespace f4m_142263930 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void stageWidthSet(const Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::stageWidthSet() is not implemented"
void Stage::stageWidthSet(const Value&, SInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::stageWidthSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263930

// @f4 0x142263950
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::startDrag   as3_obj_display_sprite.cpp:210
namespace f4m_142263960 {
namespace Scaleform
{
namespace GFx
{
struct InteractiveObject;
struct MovieImpl;

struct ASMovieRootBase
{
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl; // +0x10
};

struct InteractiveObject
{
    virtual void v00();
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
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual int CheckAdvanceStatus(bool playingNow); // +0x338

    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot; // +0x20
    uint8_t pad28[0x90];
    uint32_t Flags;           // +0xb8

    void GFx_InteractiveObject_AddToOptimizedPlayList(); // AddToOptimizedPlayList

    bool IsOptAdvListFlagSet() const { return (static_cast<uint8_t>(Flags >> 21) & 1) != 0; }
    bool IsNoAdvanceLocalFlagSet() const { return (static_cast<uint8_t>(Flags >> 22) & 1) != 0; }

    void ModifyOptimizedPlayListLocal()
    {
        bool playingNow = IsOptAdvListFlagSet() && !IsNoAdvanceLocalFlagSet();
        int res = CheckAdvanceStatus(playingNow);
        if (res == -1)
            Flags |= 0x400000u;
        else if (res == 1)
            GFx_InteractiveObject_AddToOptimizedPlayList();
    }
};

struct MovieImpl
{
    struct DragState
    {
        InteractiveObject* pCharacter; // +0x00
        void* pUnk08;                  // +0x08
        bool LockCenter;               // +0x10
        bool Bound;                    // +0x11
        float BoundLT_x;               // +0x14
        float BoundLT_y;               // +0x18
        float BoundRB_x;               // +0x1c
        float BoundRB_y;               // +0x20
        float CenterDelta_x;           // +0x24
        float CenterDelta_y;           // +0x28
        uint32_t MouseIndex;           // +0x2c

        DragState()
            : pUnk08(0)
            , LockCenter(false)
            , Bound(false)
            , BoundLT_x(0.0f)
            , BoundLT_y(0.0f)
            , BoundRB_x(0.0f)
            , BoundRB_y(0.0f)
            , CenterDelta_x(0.0f)
            , CenterDelta_y(0.0f)
            , MouseIndex(~0u)
        {
        }

        void MovieImpl_DragState_InitCenterDelta(bool lockCenter, uint32_t mouseIndex); // InitCenterDelta
    };

    bool GFx_MovieImpl_IsDragging(uint32_t mouseIndex) const; // IsDragging
    void GFx_MovieImpl_SetDragState(const DragState& st);       // SetDragState
};

namespace AS3
{
class Value;

namespace Instances
{
namespace fl_geom
{
struct Rectangle
{
    uint8_t pad00[0x40];
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
};
} // namespace fl_geom

namespace fl_display
{
struct Sprite
{
    uint8_t pad00[0x60];
    InteractiveObject* pDispObj; // +0x60

    void startDrag(const Value& result, bool lockCenter, fl_geom::Rectangle* bounds);
};

// src: PC_PDB_2019 0x142263960
void Sprite::startDrag(const Value&, bool lockCenter, fl_geom::Rectangle* bounds)
{
    MovieImpl* pmovie = pDispObj->pASRoot->pMovieImpl;
    if (!pmovie->GFx_MovieImpl_IsDragging(0))
    {
        MovieImpl::DragState st;
        if (bounds)
        {
            float x = static_cast<float>(bounds->x);
            float y = static_cast<float>(bounds->y);
            st.Bound = true;
            st.BoundLT_x = x * 20.0f;
            st.BoundLT_y = y * 20.0f;
            st.BoundRB_x = static_cast<float>(x + bounds->width) * 20.0f;
            st.BoundRB_y = static_cast<float>(y + bounds->height) * 20.0f;
        }
        st.pCharacter = pDispObj;
        st.MovieImpl_DragState_InitCenterDelta(lockCenter, 0);
        pmovie->GFx_MovieImpl_SetDragState(st);
        InteractiveObject* obj = pDispObj;
        int res = obj->CheckAdvanceStatus(obj->IsOptAdvListFlagSet() && !obj->IsNoAdvanceLocalFlagSet());
        switch (res)
        {
        case -1:
            obj->Flags |= 0x400000u;
            break;
        case 1:
            obj->GFx_InteractiveObject_AddToOptimizedPlayList();
            break;
        }
    }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142263960

// @f4 0x142263ab0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::startTouchDrag   as3_obj_display_sprite.cpp:254
namespace f4m_142263ac0 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_geom { class Rectangle; }
namespace fl_display {

class Sprite
{
public:
    void startTouchDrag(const Value& result, SInt32, bool, fl_geom::Rectangle*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::startTouchDrag() - multitouch support is OFF is not implemented"
void Sprite::startTouchDrag(const Value&, SInt32, bool, fl_geom::Rectangle*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::startTouchDrag() - multitouch support is OFF is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263ac0

// @f4 0x142263ae0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::stop   as3_obj_display_movieclip.cpp:597
namespace f4m_142263af0 {
struct Target_142263af0;
struct Operations_142263af0 { void* preceding[114]; void (*set)(Target_142263af0*, unsigned); };
struct Target_142263af0 { Operations_142263af0* operations; };
struct Binding_142263af0 { unsigned char unknown[0x60]; Target_142263af0* target; };

void fl_display_MovieClip_stop(Binding_142263af0* self)
{
    self->target->operations->set(self->target, 1);
}
}   // namespace f4m_142263af0

// @f4 0x142263b70
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::stopTouchDrag   as3_obj_display_sprite.cpp:294
namespace f4m_142263b80 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Sprite
{
public:
    void stopTouchDrag(const Value& result, SInt32);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::stopTouchDrag() - multitouch support is OFF is not implemented"
void Sprite::stopTouchDrag(const Value&, SInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::stopTouchDrag() - multitouch support is OFF is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263b80

// @f4 0x142263bb0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::swapChildren   as3_obj_display_displayobjectcontainer.cpp:415
namespace f4m_142263bc0 {
struct ASStringNode_142263bc0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint32_t refCount;                    
};

struct Error_142263bc0
{
    uint64_t unk00;                       
    ASStringNode_142263bc0* stringNode;   
};

struct VMHolder_142263bc0
{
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
    void* vm;                             
};

struct Slot_142263bc0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* getObject();
};

struct Thing_142263bc0
{
    uint32_t entries[0x1b];               
    uint8_t unk6c;                        
    uint8_t index;                        
};

struct AvmContainer_142263bc0;

struct Child_142263bc0
{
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
    void* displayObject;                  
};

struct Container_142263bc0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    VMHolder_142263bc0* vmHolder;         
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    uint64_t unk58;                       
    Thing_142263bc0* thing;               
};

extern Error_142263bc0* VM_Error_ctor(Error_142263bc0* error, uint32_t id, void* vm);
extern void AS3_VM_ThrowTypeError(void* vm, Error_142263bc0* error);
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_142263bc0* node);
extern bool AS3_AvmDisplayObjContainer_SwapChildren(AvmContainer_142263bc0* container, void* child1, void* child2);

static inline void throwUninitialized_142263bc0(Container_142263bc0* container)
{
    VMHolder_142263bc0* holder = container->vmHolder;
    void* vm = holder->vm;
    Error_142263bc0 error;
    Error_142263bc0* errorPtr = VM_Error_ctor(&error, 0x7d7, vm);
    AS3_VM_ThrowTypeError(vm, errorPtr);
    ASStringNode_142263bc0* node = error.stringNode;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}

// src: PC_PDB_2019 0x142263bc0
void fl_display_DisplayObjectContainer_swapChildren(Container_142263bc0* container, uint32_t result, Child_142263bc0* child1, Child_142263bc0* child2)
{
    Thing_142263bc0* thing = container->thing;

    if (child1 == 0)
    {
        throwUninitialized_142263bc0(container);
        return;
    }

    if (child2 == 0)
    {
        throwUninitialized_142263bc0(container);
        return;
    }

    if (child1->displayObject == 0 || child2->displayObject == 0)
        return;

    AvmContainer_142263bc0* avm;
    if (thing != 0)
    {
        uint8_t index = thing->index;
        Slot_142263bc0* slot = reinterpret_cast<Slot_142263bc0*>(&thing->entries[index]);
        void* obj = slot->getObject();
        if (obj != 0)
            avm = reinterpret_cast<AvmContainer_142263bc0*>(reinterpret_cast<char*>(obj) - 0x48);
        else
            avm = 0;
    }
    else
        avm = 0;

    AS3_AvmDisplayObjContainer_SwapChildren(avm, child1->displayObject, child2->displayObject);
}
}   // namespace f4m_142263bc0

// @f4 0x142263c60
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::swapChildrenAt   as3_obj_display_displayobjectcontainer.cpp:434
namespace f4m_142263c70 {
// src: PC_PDB_2019 0x142263c70

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode() throw();
    void Release() throw() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM {
public:
    enum ErrorID {
        eParamRangeError = 2006
    };

    class Error {
    public:
        uint64_t ID;
        ASStringNode* pNode;

        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() {
            pNode->Release();
        }
    };

    void ThrowSecurityError(const Error& err) throw();
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

class AvmDispContainerBase {
public:
    virtual ~AvmDispContainerBase();
};

class AvmDisplayObjBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual AvmDispContainerBase* ToAvmDispContainerBase() throw();
};

class AvmDisplayObjContainer {
public:
    uint8_t pad00[0x48];
    AvmDispContainerBase base;

    bool SwapChildrenAt(unsigned int index1, unsigned int index2) throw();
};

class DisplayObjectContainerImpl {
public:
    uint8_t pad00[0x6D];
    uint8_t AvmObjOffset;
    uint8_t pad6E[0x72];
    int32_t NumChildren;
};

namespace Instances {
namespace fl_display {

class DisplayObjectContainer {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    DisplayObjectContainerImpl* pDispObj;

    void swapChildrenAt(const Value& result, long index1, long index2);
};

void DisplayObjectContainer::swapChildrenAt(const Value& result, long index1, long index2) {
    (void)result;
    DisplayObjectContainerImpl* pObj = pDispObj;
    if (index1 < 0 || index1 >= pObj->NumChildren || index2 < 0 || index2 >= pObj->NumChildren) {
        VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(VM::Error(VM::eParamRangeError, *vm));
        return;
    }

    AvmDisplayObjBase* pAvm = reinterpret_cast<AvmDisplayObjBase*>(
        reinterpret_cast<uint8_t*>(pObj) + static_cast<size_t>(pObj->AvmObjOffset) * 4);
    AvmDispContainerBase* pContBase = pAvm->ToAvmDispContainerBase();
    AvmDisplayObjContainer* pCont = pContBase
        ? reinterpret_cast<AvmDisplayObjContainer*>(reinterpret_cast<uint8_t*>(pContBase) - 0x48)
        : 0;
    pCont->SwapChildrenAt(static_cast<unsigned int>(index1), static_cast<unsigned int>(index2));
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142263c70

// @f4 0x142263d90
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::tabChildrenGet   as3_obj_display_displayobjectcontainer.cpp:128
namespace f4m_142263da0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_NoTabChildren = 0x8000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class DisplayObjectContainer
{
public:
    void tabChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "tabChildren" (property getter of the ActionScript class flash.display.DisplayObjectContainer)
void DisplayObjectContainer::tabChildrenGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_NoTabChildren) == 0;
}

}
}
}
}
}
}   // namespace f4m_142263da0

// @f4 0x142263db0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::tabChildrenGet   as3_obj_display_stage.cpp:490
namespace f4m_142263dc0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void tabChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::tabChildrenGet() is not implemented"
void Stage::tabChildrenGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::tabChildrenGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263dc0

// @f4 0x142263de0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::tabChildrenSet   as3_obj_display_displayobjectcontainer.cpp:135
namespace f4m_142263df0 {
namespace Scaleform
{
namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    unsigned char pad0[0x18];
    int RefCount;
};

extern "C" ASStringNode* GFx_ASStringManager_CreateConstStringNode(ASStringManager* manager, const char* text, uint64_t length, uint64_t flags);
extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* node;
};

struct StringManagerHolder
{
    unsigned char pad0[0x208];
    ASStringManager* manager;
};

struct VM
{
    unsigned char pad0[0x10];
    StringManagerHolder* holder;
};

struct ClassTraits
{
    unsigned char pad0[0x80];
    VM* vm;
};

struct DisplayObject_263df0
{
    unsigned char pad0[0xb8];
    unsigned int Flags;
};

namespace AS3
{

struct Value;

template <class T>
struct SPtr
{
    T* object;
};

struct RefCountBaseGC
{
    unsigned char pad0[0x20];
    unsigned int RefCount;
};

namespace Instances
{
namespace fl_events
{
struct Event;
}
namespace fl_display
{

class DisplayObjectContainer
{
public:
    unsigned char pad0[0x28];
    SPtr<ClassTraits> traits;
    unsigned char pad1[0x30];
    SPtr<DisplayObject_263df0> displayObject;

    void tabChildrenSet(const Value& result, bool value);
};

}
}
}
}
}

extern "C" void* fl_events_EventDispatcher_CreateEventObject(void* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>* event,
                               const Scaleform::GFx::ASString* name, bool suspend, bool bubbles);
extern "C" bool fl_events_EventDispatcher_Dispatch(void* self, Scaleform::GFx::AS3::Instances::fl_events::Event* event, Scaleform::GFx::DisplayObject_263df0* target);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(const Scaleform::GFx::AS3::RefCountBaseGC* object);

extern const char DAT_142ed1ad8[];

// src: PC_PDB_2019 0x142263df0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::tabChildrenSet(const Scaleform::GFx::AS3::Value& result, bool value)
{
    Scaleform::GFx::DisplayObject_263df0* display = displayObject.object;
    if (!value)
        display->Flags |= 0x8000u;
    else
        display->Flags &= ~0x8000u;

    Scaleform::GFx::ASString name;
    Scaleform::GFx::ASStringManager* manager = traits.object->vm->holder->manager;
    name.node = GFx_ASStringManager_CreateConstStringNode(manager, DAT_142ed1ad8, 0x11, 0);
    ++name.node->RefCount;

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> event;
    fl_events_EventDispatcher_CreateEventObject(this, &event, &name, true, false);

    Scaleform::GFx::ASStringNode* e = name.node;
    if (--e->RefCount == 0)
        GFx_ASStringNode_ReleaseNode(e);

    fl_events_EventDispatcher_Dispatch(this, event.object, displayObject.object);

    Scaleform::GFx::AS3::RefCountBaseGC* eventObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC*>(event.object);
    if (eventObject != 0 && (reinterpret_cast<uintptr_t>(eventObject) & 1) == 0)
    {
        unsigned int count = eventObject->RefCount;
        if ((count & 0x3fffff) != 0)
        {
            eventObject->RefCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(eventObject);
        }
    }
}
}   // namespace f4m_142263df0

// @f4 0x142263ea0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::tabChildrenSet   as3_obj_display_stage.cpp:497
namespace f4m_142263eb0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void tabChildrenSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::tabChildrenSet() is not implemented"
void Stage::tabChildrenSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::tabChildrenSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142263eb0

// @f4 0x142263ed0
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::tabEnabledGet   as3_obj_display_interactiveobject.cpp:147
namespace f4m_142263ee0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_TabEnabled = 0x20,
        Flag_TabEnabledDefined = 0x40   // the property was set by the program
    };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class InteractiveObject
{
public:
    void tabEnabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "tabEnabled" (property getter of the ActionScript class flash.display.InteractiveObject)
void InteractiveObject::tabEnabledGet(bool& result)
{
    const unsigned int definedAndTrue = DisplayObjectBase::Flag_TabEnabled | DisplayObjectBase::Flag_TabEnabledDefined;
    result = (pDispObj->flags & definedAndTrue) == definedAndTrue;
}

}
}
}
}
}
}   // namespace f4m_142263ee0

// @f4 0x142263fb0
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::tabIndexGet   as3_obj_display_interactiveobject.cpp:169
namespace f4m_142263fc0 {
struct FieldData_142263fc0 { unsigned char unknown[0xbc]; short value; };
struct Record_142263fc0 { unsigned char unknown[0x60]; FieldData_142263fc0* data; };

void fl_display_InteractiveObject_tabIndexGet(const Record_142263fc0* self, int* result)
{
    *result = self->data->value;
}
}   // namespace f4m_142263fc0

// @f4 0x142264070
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::textSnapshotGet   as3_obj_display_displayobjectcontainer.cpp:450
namespace f4m_142264080 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObjectContainer_textSnapshotGet(void*, Object*);

void* fl_display_DisplayObjectContainer_textSnapshotGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObjectContainer_textSnapshotGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142264080

// @f4 0x1422641e0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::textSnapshotGet   as3_obj_display_stage.cpp:640
namespace f4m_1422641f0 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_text { class TextSnapshot; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142edec78;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class Stage {
public:
    SPtr<fl_text::TextSnapshot> textSnapshotGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_text::TextSnapshot> Stage::textSnapshotGet()
{
    SPtr<fl_text::TextSnapshot> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142edec78);
    return result;
}

}}

}}}
}   // namespace f4m_1422641f0

// @f4 0x142264220
// Scaleform::GFx::AS3::Instances::fl_display::Stage::textSnapshotGet   as3_obj_display_stage.cpp:504
namespace f4m_142264230 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_text { class TextSnapshot; }
namespace fl_display {

class Stage
{
public:
    void textSnapshotGet(SPtr<fl_text::TextSnapshot>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::textSnapshotGet() is not implemented"
void Stage::textSnapshotGet(SPtr<fl_text::TextSnapshot>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::textSnapshotGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142264230

// @f4 0x1422645f0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::totalFramesGet   as3_obj_display_movieclip.cpp:292
namespace f4m_142264600 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x110];
    Object3* m110; // +0x110
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual int vf10(void*);
};

struct Object4
{
    int m0; // +0x0
};


void fl_display_MovieClip_totalFramesGet(Object* apArg1, Object4* apArg2)
{
    apArg2->m0 = apArg1->m60->m110->vf10(apArg2);
}
}   // namespace f4m_142264600

// @f4 0x142264620
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::trackAsMenuGet   as3_obj_display_movieclip.cpp:301
namespace f4m_142264630 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_TrackAsMenu = 0x4000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class MovieClip
{
public:
    void trackAsMenuGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "trackAsMenu" (property getter of the ActionScript class flash.display.MovieClip)
void MovieClip::trackAsMenuGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_TrackAsMenu) != 0;
}

}
}
}
}
}
}   // namespace f4m_142264630

// @f4 0x142264640
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::trackAsMenuGet   as3_obj_display_simplebutton.cpp:154
namespace f4m_142264650 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_TrackAsMenu = 0x4000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class SimpleButton
{
public:
    void trackAsMenuGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "trackAsMenu" (property getter of the ActionScript class flash.display.SimpleButton)
void SimpleButton::trackAsMenuGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_TrackAsMenu) != 0;
}

}
}
}
}
}
}   // namespace f4m_142264650

// @f4 0x142264660
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::trackAsMenuSet   as3_obj_display_movieclip.cpp:310
namespace f4m_142264670 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142264670;
struct Object2_142264670;

struct Object_142264670
{
    uint8_t pad0[0x60];
    Object2_142264670* m60; // +0x60
};

struct Object2_142264670
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* fl_display_MovieClip_trackAsMenuSet(Object_142264670* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x4000;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x4001;
    return value2;
}
}   // namespace f4m_142264670

// @f4 0x142264680
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::trackAsMenuSet   as3_obj_display_simplebutton.cpp:164
namespace f4m_142264690 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142264690;
struct Object2_142264690;

struct Object_142264690
{
    uint8_t pad0[0x60];
    Object2_142264690* m60; // +0x60
};

struct Object2_142264690
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* fl_display_SimpleButton_trackAsMenuSet(Object_142264690* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x4000;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x4001;
    return value2;
}
}   // namespace f4m_142264690

// @f4 0x1422646a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::transformGet   as3_obj_display_displayobject.cpp:1130
namespace f4m_1422646b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_DisplayObject_transformGet(void*, Object*);

void* fl_display_DisplayObject_transformGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_DisplayObject_transformGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1422646b0

// @f4 0x142264990
// Scaleform::GFx::AS3::Instances::fl_display::Loader::unload   as3_obj_display_loader.cpp:158
namespace f4m_1422649a0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances { namespace fl_display { class Loader; } }
class MovieRoot
{
public:
    void UnloadMovie(Instances::fl_display::Loader* loader, bool stop, bool collectGarbage);
};

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8;
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Loader
{
public:
    void unload(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "unload" (method of the ActionScript class flash.display.Loader)
void Loader::unload(const Value&)
{
    pTraits->pVM->pMovieRoot->UnloadMovie(this, false, false);
}

}
}
}
}
}
}   // namespace f4m_1422649a0

// @f4 0x1422649b0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::unloadAndStop   as3_obj_display_loader.cpp:168
namespace f4m_1422649c0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances { namespace fl_display { class Loader; } }
class MovieRoot
{
public:
    void UnloadMovie(Instances::fl_display::Loader* loader, bool stop, bool collectGarbage);
};

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8;
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Loader
{
public:
    void unloadAndStop(const Value& result, bool collectGarbage);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "unloadAndStop" (method of the ActionScript class flash.display.Loader)
void Loader::unloadAndStop(const Value&, bool collectGarbage)
{
    pTraits->pVM->pMovieRoot->UnloadMovie(this, true, collectGarbage);
}

}
}
}
}
}
}   // namespace f4m_1422649c0

// @f4 0x1422649f0
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::upStateGet   as3_obj_display_simplebutton.cpp:229
namespace f4m_142264a00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void fl_display_SimpleButton_upStateGet(void*, Object*);

void* fl_display_SimpleButton_upStateGet_2(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    fl_display_SimpleButton_upStateGet(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142264a00

// @f4 0x142264a10
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::upStateGet   as3_obj_display_simplebutton.cpp:174
namespace f4m_142264a20 {
struct RefCounted_142264a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_142264a20
{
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
    RefCounted_142264a20* target;  
};

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_142264a20* object);

void fl_display_SimpleButton_upStateGet(Holder_142264a20* holder, RefCounted_142264a20** source)
{
    RefCounted_142264a20** slot = &holder->target;
    if (slot != source)
    {
        RefCounted_142264a20* previous = *slot;
        if (previous != 0)
        {
            uint32_t flags = previous->flags + 1;
            previous->flags = flags & 0x8fbfffff;
        }

        RefCounted_142264a20* incoming = *source;
        if (incoming != 0)
        {
            if (((uintptr_t)incoming) & 1)
            {
                *source = (RefCounted_142264a20*)((uintptr_t)incoming - 1);
            }
            else
            {
                uint32_t flags = incoming->flags;
                if ((flags & 0x3fffff) != 0)
                {
                    incoming->flags = flags - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(incoming);
                }
            }
        }

        *source = *slot;
    }
}
}   // namespace f4m_142264a20

// @f4 0x142264a90
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::upStateSet   as3_obj_display_simplebutton.cpp:180
namespace f4m_142264aa0 {
// void Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::upStateSet(const Value& result, DisplayObject* value)
// src: PC_PDB_2019 0x142264aa0
namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {

class Value;

class AvmButton
{
public:
    void SetUpStateObject(GFx::DisplayObject* ch);
};

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad[0x60];
    GFx::DisplayObject* pDispObj;
    char pad2[8];
};

class SimpleButton : public DisplayObject
{
public:
    char pad3[8];
    SPtr<DisplayObject> OverStateObject;
    SPtr<DisplayObject> UpStateObject;
    SPtr<DisplayObject> DownStateObject;
    SPtr<DisplayObject> HitTestStateObject;

    AvmButton* GetAvmButton() const
    {
        GFx::DisplayObject* d = pDispObj;
        if (d == 0)
            return 0;
        return (AvmButton*)((unsigned int*)d + d->AvmObjOffset);
    }
    void upStateSet(const Value& result, DisplayObject* value);
};

// src: PC_PDB_2019 0x142264aa0
void SimpleButton::upStateSet(const Value& result, DisplayObject* value)
{
    GFx::DisplayObject* ch = value->pDispObj;
    GetAvmButton()->SetUpStateObject(ch);
    UpStateObject.SetPtr(value);
}

}}}}}
}   // namespace f4m_142264aa0

// @f4 0x142264bb0
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::useHandCursorGet   as3_obj_display_simplebutton.cpp:188
namespace f4m_142264bc0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_UseHandCursor = 0x200,
        Flag_UseHandCursorDefined = 0x400   // the property was set by the program
    };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class SimpleButton
{
public:
    void useHandCursorGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "useHandCursor" (property getter of the ActionScript class flash.display.SimpleButton)
void SimpleButton::useHandCursorGet(bool& result)
{
    const unsigned int definedAndTrue = DisplayObjectBase::Flag_UseHandCursor | DisplayObjectBase::Flag_UseHandCursorDefined;
    result = (pDispObj->flags & definedAndTrue) == definedAndTrue;
}

}
}
}
}
}
}   // namespace f4m_142264bc0

// @f4 0x142264bd0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::useHandCursorGet   as3_obj_display_sprite.cpp:194
namespace f4m_142264be0 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_UseHandCursor = 0x200,
        Flag_UseHandCursorDefined = 0x400   // the property was set by the program
    };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Sprite
{
public:
    void useHandCursorGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "useHandCursor" (property getter of the ActionScript class flash.display.Sprite)
void Sprite::useHandCursorGet(bool& result)
{
    const unsigned int definedAndTrue = DisplayObjectBase::Flag_UseHandCursor | DisplayObjectBase::Flag_UseHandCursorDefined;
    result = (pDispObj->flags & definedAndTrue) == definedAndTrue;
}

}
}
}
}
}
}   // namespace f4m_142264be0

// @f4 0x142264bf0
// Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::useHandCursorSet   as3_obj_display_simplebutton.cpp:196
namespace f4m_142264c00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142264c00;
struct Object2_142264c00;

struct Object_142264c00
{
    uint8_t pad0[0x60];
    Object2_142264c00* m60; // +0x60
};

struct Object2_142264c00
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* fl_display_SimpleButton_useHandCursorSet(Object_142264c00* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x600;
        return value;
    }
    Object2_142264c00* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x201;
    value2->mb8 |= 0x400;
    return value2;
}
}   // namespace f4m_142264c00

// @f4 0x142264c20
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::useHandCursorSet   as3_obj_display_sprite.cpp:202
namespace f4m_142264c30 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142264c30;
struct Object2_142264c30;

struct Object_142264c30
{
    uint8_t pad0[0x60];
    Object2_142264c30* m60; // +0x60
};

struct Object2_142264c30
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* fl_display_Sprite_useHandCursorSet(Object_142264c30* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mb8 |= 0x600;
        return value;
    }
    Object2_142264c30* value2 = apArg1->m60;
    apArg1->m60->mb8 &= -0x201;
    value2->mb8 |= 0x400;
    return value2;
}
}   // namespace f4m_142264c30

// @f4 0x142264dc0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::widthGet   as3_obj_display_loaderinfo.cpp:302
namespace f4m_142264dd0 {
void Scaleform_RefCountNTSImpl_Release(void*);

struct ZeroSlot
{
    volatile int value; // +0x0
};

void fl_display_LoaderInfo_widthGet(void* owner, int* result)
{
    void* content = *(void**)((uint8_t*)owner + 0x60);
    ZeroSlot slot;
    slot.value = 0;
    int* out = result;
    if (content != 0)
    {
        void* loader = *(void**)((uint8_t*)content + 0x60);
        if (loader != 0)
        {
            *(int*)((uint8_t*)loader + 8) = *(int*)((uint8_t*)loader + 8) + 1;
        }
        content = *(void**)((uint8_t*)content + 0x60);
        if (content != 0)
        {
            Scaleform_RefCountNTSImpl_Release(content);
        }
        void* vtable = *(void**)content;
        void* obj = ((void*(*)(void*))(*(void**)((uint8_t*)vtable + 0x210)))(content);
        *out = (int)(((float(*)(void*))(*(void**)((uint8_t*)(*(void**)obj) + 0x30)))(obj));
        return;
    }
    *result = 0;
}
}   // namespace f4m_142264dd0

// @f4 0x142264ed0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::widthSet   as3_obj_display_stage.cpp:519
namespace f4m_142264ee0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void widthSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::widthSet() is not implemented"
void Stage::widthSet(const Value&, double)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::widthSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142264ee0

// @f4 0x142264f10
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::windingGet   as3_obj_display_graphicspath.cpp:63
namespace f4m_142264f20 {
struct RefCounted_142260a90;

struct RefCounted_142264f20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;          
};

struct Owner_142264f20
{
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
    RefCounted_142264f20* target;  
};
void GFx_ASStringNode_ReleaseNode(RefCounted_142260a90*);

void fl_display_GraphicsPath_windingGet(Owner_142264f20* owner, RefCounted_142264f20** slot)
{
    RefCounted_142264f20* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_142264f20* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142260a90*)previous);

    *slot = incoming;
}
}   // namespace f4m_142264f20

// @f4 0x142264f50
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::windingSet   as3_obj_display_graphicspath.cpp:69
namespace f4m_142264f60 {
struct RefCounted_142264f20;

struct RefCountedName_142264f60
{
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct ObjectHolder_142264f60
{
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
    void* unk80;
};

struct Manager_142264f60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ObjectHolder_142264f60* holder;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    RefCountedName_142264f60* current;
};

struct LookupResult_142264f60
{
    void* unk00;
    RefCountedName_142264f60* result;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_142264f20*);
struct ErrorHolder_142262160;
struct ManagerChild_142262160;
void* VM_Error_ctor(ErrorHolder_142262160*, int, ManagerChild_142262160*);
void AS3_VM_ThrowArgumentError(void* arg, void* value);

void fl_display_GraphicsPath_windingSet(Manager_142264f60* manager, void* unused, RefCountedName_142264f60** objectOut)
{
    RefCountedName_142264f60* object = *objectOut;
    const char* name = object->name;

    if (strcmp(name, "evenOdd") == 0 || strcmp(name, "nonZero") == 0)
    {
        ++object->refCount;
        RefCountedName_142264f60* previous = manager->current;
        if (--previous->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_142264f20*)previous);
        manager->current = object;
        return;
    }

    LookupResult_142264f60 result;
    void* arg = manager->holder->unk80;
    void* value = VM_Error_ctor(reinterpret_cast<ErrorHolder_142262160*>(&result), 0x7df, reinterpret_cast<ManagerChild_142262160*>(arg));
    AS3_VM_ThrowArgumentError(arg, value);
    RefCountedName_142264f60* released = result.result;
    if (--released->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142264f20*)released);
}
}   // namespace f4m_142264f60

// @f4 0x142b1d990
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b1d9a0 {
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
}   // namespace f4m_142b1d9a0

// @f4 0x142b1d9d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Bitmap,2,Scaleform::GFx::ASString>::Method''   as3_obj_display_bitmap.cpp:41
namespace f4m_142b1d9e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_Bitmap_pixelSnappingGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_18)();

void init_Method()
{
    AS3_ThunkFunc0_Method_18 = &Handler::fl_display_Bitmap_pixelSnappingGet;
}
}   // namespace f4m_142b1d9e0

// @f4 0x142b1da00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Bitmap,4,bool>::Method''   as3_obj_display_bitmap.cpp:43
namespace f4m_142b1da10 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_Bitmap_smoothingGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_19)();

void init_Method_2()
{
    AS3_ThunkFunc0_Method_19 = &Handler::fl_display_Bitmap_smoothingGet;
}
}   // namespace f4m_142b1da10

// @f4 0x142b1da30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Bitmap,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> >::Meth   as3_obj_display_bitmap.cpp:39
namespace f4m_142b1da40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Bitmap_bitmapDataGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_20)();

// stores a pointer to member
void init_Method_3()
{
    AS3_ThunkFunc0_Method_20 = &PmfOwner::fl_display_Bitmap_bitmapDataGet;
}
}   // namespace f4m_142b1da40

// @f4 0x142b1da60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Meth   as3_obj_display_bitmapdata.cpp:177
namespace f4m_142b1da70 {
struct Value_DAT_14657f948 {
    Value_DAT_14657f948() : value(0) {}
    uint32_t value;
    uint32_t unk04;
};

struct Entry_DAT_14657f940 {
    Entry_DAT_14657f940(void* fn) : fn(fn) {}
    void* fn;
    Value_DAT_14657f948 v;
};

void fl_display_BitmapData_rectGet();
extern Entry_DAT_14657f940 AS3_ThunkFunc0_Method_21;

void init_Method_4()
{
    AS3_ThunkFunc0_Method_21 = Entry_DAT_14657f940((void*)&fl_display_BitmapData_rectGet);
}
}   // namespace f4m_142b1da70

// @f4 0x142b1da90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,2,bool>::Method''   as3_obj_display_bitmapdata.cpp:178
namespace f4m_142b1daa0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_BitmapData_transparentGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_22)();

// stores a pointer to member
void init_Method_5()
{
    AS3_ThunkFunc0_Method_22 = &PmfOwner::fl_display_BitmapData_transparentGet;
}
}   // namespace f4m_142b1daa0

// @f4 0x142b1dac0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,3,long>::Method''   as3_obj_display_bitmapdata.cpp:179
namespace f4m_142b1dad0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_BitmapData_widthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_23)();

// stores a pointer to member
void init_Method_6()
{
    AS3_ThunkFunc0_Method_23 = &PmfOwner::fl_display_BitmapData_widthGet;
}
}   // namespace f4m_142b1dad0

// @f4 0x142b1daf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> >::   as3_obj_display_bitmapdata.cpp:181
namespace f4m_142b1db00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_BitmapData_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_24)();

// stores a pointer to member
void init_Method_7()
{
    AS3_ThunkFunc0_Method_24 = &PmfOwner::fl_display_BitmapData_clone;
}
}   // namespace f4m_142b1db00

// @f4 0x142b1db20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,10,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_bitmapdata.cpp:186
namespace f4m_142b1db30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_BitmapData_dispose();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_5)();

// stores a pointer to member
void init_Method_8()
{
    AS3_ThunkFunc0_Method_5 = &PmfOwner::fl_display_BitmapData_dispose;
}
}   // namespace f4m_142b1db30

// @f4 0x142b1db50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,0,long>::Method''   as3_obj_display_bitmapdata.cpp:176
namespace f4m_142b1db60 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_BitmapData_heightGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_25)();

// stores a pointer to member
void init_Method_9()
{
    AS3_ThunkFunc0_Method_25 = &PmfOwner::fl_display_BitmapData_heightGet;
}
}   // namespace f4m_142b1db60

// @f4 0x142b1db80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,22,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_bitmapdata.cpp:198
namespace f4m_142b1db90 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_BitmapData_lock();
};

extern void (Handler::*AS3_ThunkFunc0_Method_8)();

void init_Method_10()
{
    AS3_ThunkFunc0_Method_8 = &Handler::fl_display_BitmapData_lock;
}
}   // namespace f4m_142b1db90

// @f4 0x142b1dbb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,2,double>::Method''   as3_obj_display_displayobject.cpp:116
namespace f4m_142b1dbc0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_alphaGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_26)();

// stores a pointer to member
void init_Method_11()
{
    AS3_ThunkFunc0_Method_26 = &PmfOwner::fl_display_DisplayObject_alphaGet;
}
}   // namespace f4m_142b1dbc0

// @f4 0x142b1dbe0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,4,Scaleform::GFx::ASString>::Method''   as3_obj_display_displayobject.cpp:118
namespace f4m_142b1dbf0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_blendModeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_27)();

// stores a pointer to member
void init_Method_12()
{
    AS3_ThunkFunc0_Method_27 = &PmfOwner::fl_display_DisplayObject_blendModeGet;
}
}   // namespace f4m_142b1dbf0

// @f4 0x142b1dc10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,6,bool>::Method''   as3_obj_display_displayobject.cpp:120
namespace f4m_142b1dc20 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_cacheAsBitmapGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_3)();

// stores a pointer to member
void init_Method_13()
{
    AS3_ThunkFunc0_Method_3 = &PmfOwner::fl_display_DisplayObject_cacheAsBitmapGet;
}
}   // namespace f4m_142b1dc20

// @f4 0x142b1dc40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method''   as3_obj_display_displayobject.cpp:122
namespace f4m_142b1dc50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_filtersGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_28)();

// stores a pointer to member
void init_Method_14()
{
    AS3_ThunkFunc0_Method_28 = &PmfOwner::fl_display_DisplayObject_filtersGet;
}
}   // namespace f4m_142b1dc50

// @f4 0x142b1dc70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,10,double>::Method''   as3_obj_display_displayobject.cpp:124
namespace f4m_142b1dc80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_heightGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_29)();

// stores a pointer to member
void init_Method_15()
{
    AS3_ThunkFunc0_Method_29 = &PmfOwner::fl_display_DisplayObject_heightGet;
}
}   // namespace f4m_142b1dc80

// @f4 0x142b1dca0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_accessibility::Access   as3_obj_display_displayobject.cpp:114
namespace f4m_142b1dcb0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_DisplayObject_accessibilityPropertiesGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_30)();

void init_Method_16()
{
    AS3_ThunkFunc0_Method_30 = &Handler::fl_display_DisplayObject_accessibilityPropertiesGet;
}
}   // namespace f4m_142b1dcb0

// @f4 0x142b1dcd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,16,double>::Method''   as3_obj_display_displayobject.cpp:130
namespace f4m_142b1dce0 {
struct HandlerBaseA
{
    virtual ~HandlerBaseA();
};

struct HandlerBaseB
{
    virtual ~HandlerBaseB();
};

// Handler class with two bases, so its member-function pointers carry a this adjustment.
struct DualBaseHandler : HandlerBaseA, HandlerBaseB
{
    void fl_display_DisplayObject_mouseYGet();
};

typedef void (DualBaseHandler::*HandlerMethod)();

extern HandlerMethod AS3_ThunkFunc0_Method_31;

// Dynamic initializer: points the handler method at its implementation.
void init_Method_17()
{
    AS3_ThunkFunc0_Method_31 = &DualBaseHandler::fl_display_DisplayObject_mouseYGet;
}
}   // namespace f4m_142b1dce0

// @f4 0x142b1dd00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,17,Scaleform::GFx::ASString>::Method''   as3_obj_display_displayobject.cpp:131
namespace f4m_142b1dd10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_nameGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_32)();

// stores a pointer to member
void init_Method_18()
{
    AS3_ThunkFunc0_Method_32 = &PmfOwner::fl_display_DisplayObject_nameGet;
}
}   // namespace f4m_142b1dd10

// @f4 0x142b1dd30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_display_displayobject.cpp:133
namespace f4m_142b1dd40 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_DisplayObject_opaqueBackgroundGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_33)();

void init_Method_19()
{
    AS3_ThunkFunc0_Method_33 = &Handler::fl_display_DisplayObject_opaqueBackgroundGet;
}
}   // namespace f4m_142b1dd40

// @f4 0x142b1dd60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,21,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObje   as3_obj_display_displayobject.cpp:135
namespace f4m_142b1dd70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_parentGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_34)();

// stores a pointer to member
void init_Method_20()
{
    AS3_ThunkFunc0_Method_34 = &PmfOwner::fl_display_DisplayObject_parentGet;
}
}   // namespace f4m_142b1dd70

// @f4 0x142b1dd90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,22,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObje   as3_obj_display_displayobject.cpp:136
namespace f4m_142b1dda0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_rootGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_35)();

// stores a pointer to member
void init_Method_21()
{
    AS3_ThunkFunc0_Method_35 = &PmfOwner::fl_display_DisplayObject_rootGet;
}
}   // namespace f4m_142b1dda0

// @f4 0x142b1ddc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,23,double>::Method''   as3_obj_display_displayobject.cpp:137
namespace f4m_142b1ddd0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_rotationGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_36)();

// stores a pointer to member
void init_Method_22()
{
    AS3_ThunkFunc0_Method_36 = &PmfOwner::fl_display_DisplayObject_rotationGet;
}
}   // namespace f4m_142b1ddd0

// @f4 0x142b1ddf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,25,double>::Method''   as3_obj_display_displayobject.cpp:139
namespace f4m_142b1de00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_rotationXGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_37)();

// stores a pointer to member
void init_Method_23()
{
    AS3_ThunkFunc0_Method_37 = &PmfOwner::fl_display_DisplayObject_rotationXGet;
}
}   // namespace f4m_142b1de00

// @f4 0x142b1de20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,27,double>::Method''   as3_obj_display_displayobject.cpp:141
namespace f4m_142b1de30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_rotationYGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_38)();

// stores a pointer to member
void init_Method_24()
{
    AS3_ThunkFunc0_Method_38 = &PmfOwner::fl_display_DisplayObject_rotationYGet;
}
}   // namespace f4m_142b1de30

// @f4 0x142b1de50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,29,double>::Method''   as3_obj_display_displayobject.cpp:143
namespace f4m_142b1de60 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_rotationZGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_39)();

// stores a pointer to member
void init_Method_25()
{
    AS3_ThunkFunc0_Method_39 = &PmfOwner::fl_display_DisplayObject_rotationZGet;
}
}   // namespace f4m_142b1de60

// @f4 0x142b1de80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,31,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::   as3_obj_display_displayobject.cpp:145
namespace f4m_142b1de90 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_scale9GridGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_40)();

// stores a pointer to member
void init_Method_26()
{
    AS3_ThunkFunc0_Method_40 = &PmfOwner::fl_display_DisplayObject_scale9GridGet;
}
}   // namespace f4m_142b1de90

// @f4 0x142b1deb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,33,double>::Method''   as3_obj_display_displayobject.cpp:147
namespace f4m_142b1dec0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_scaleXGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_41)();

// stores a pointer to member
void init_Method_27()
{
    AS3_ThunkFunc0_Method_41 = &PmfOwner::fl_display_DisplayObject_scaleXGet;
}
}   // namespace f4m_142b1dec0

// @f4 0x142b1dee0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,35,double>::Method''   as3_obj_display_displayobject.cpp:149
namespace f4m_142b1def0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_scaleYGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_42)();

// stores a pointer to member
void init_Method_28()
{
    AS3_ThunkFunc0_Method_42 = &PmfOwner::fl_display_DisplayObject_scaleYGet;
}
}   // namespace f4m_142b1def0

// @f4 0x142b1df10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,37,double>::Method''   as3_obj_display_displayobject.cpp:151
namespace f4m_142b1df20 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_scaleZGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_43)();

// stores a pointer to member
void init_Method_29()
{
    AS3_ThunkFunc0_Method_43 = &PmfOwner::fl_display_DisplayObject_scaleZGet;
}
}   // namespace f4m_142b1df20

// @f4 0x142b1df40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,39,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::   as3_obj_display_displayobject.cpp:153
namespace f4m_142b1df50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_scrollRectGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_44)();

// stores a pointer to member
void init_Method_30()
{
    AS3_ThunkFunc0_Method_44 = &PmfOwner::fl_display_DisplayObject_scrollRectGet;
}
}   // namespace f4m_142b1df50

// @f4 0x142b1df70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,41,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Stage> >::M   as3_obj_display_displayobject.cpp:155
namespace f4m_142b1df80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_stageGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_45)();

// stores a pointer to member
void init_Method_31()
{
    AS3_ThunkFunc0_Method_45 = &PmfOwner::fl_display_DisplayObject_stageGet;
}
}   // namespace f4m_142b1df80

// @f4 0x142b1dfa0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,42,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform> >::   as3_obj_display_displayobject.cpp:156
namespace f4m_142b1dfb0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_transformGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_46)();

// stores a pointer to member
void init_Method_32()
{
    AS3_ThunkFunc0_Method_46 = &PmfOwner::fl_display_DisplayObject_transformGet;
}
}   // namespace f4m_142b1dfb0

// @f4 0x142b1dfd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,44,bool>::Method''   as3_obj_display_displayobject.cpp:158
namespace f4m_142b1dfe0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_visibleGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_47)();

// stores a pointer to member
void init_Method_33()
{
    AS3_ThunkFunc0_Method_47 = &PmfOwner::fl_display_DisplayObject_visibleGet;
}
}   // namespace f4m_142b1dfe0

// @f4 0x142b1e000
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,46,double>::Method''   as3_obj_display_displayobject.cpp:160
namespace f4m_142b1e010 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_widthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_48)();

// stores a pointer to member
void init_Method_34()
{
    AS3_ThunkFunc0_Method_48 = &PmfOwner::fl_display_DisplayObject_widthGet;
}
}   // namespace f4m_142b1e010

// @f4 0x142b1e030
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,48,double>::Method''   as3_obj_display_displayobject.cpp:162
namespace f4m_142b1e040 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_xGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_4)();

// stores a pointer to member
void init_Method_35()
{
    AS3_ThunkFunc0_Method_4 = &PmfOwner::fl_display_DisplayObject_xGet;
}
}   // namespace f4m_142b1e040

// @f4 0x142b1e060
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,50,double>::Method''   as3_obj_display_displayobject.cpp:164
namespace f4m_142b1e070 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_yGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_49)();

// stores a pointer to member
void init_Method_36()
{
    AS3_ThunkFunc0_Method_49 = &PmfOwner::fl_display_DisplayObject_yGet;
}
}   // namespace f4m_142b1e070

// @f4 0x142b1e090
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,52,double>::Method''   as3_obj_display_displayobject.cpp:166
namespace f4m_142b1e0a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_zGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_50)();

// stores a pointer to member
void init_Method_37()
{
    AS3_ThunkFunc0_Method_50 = &PmfOwner::fl_display_DisplayObject_zGet;
}
}   // namespace f4m_142b1e0a0

// @f4 0x142b1e0c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,12,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>   as3_obj_display_displayobject.cpp:126
namespace f4m_142b1e0d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_loaderInfoGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_51)();

// stores a pointer to member
void init_Method_38()
{
    AS3_ThunkFunc0_Method_51 = &PmfOwner::fl_display_DisplayObject_loaderInfoGet;
}
}   // namespace f4m_142b1e0d0

// @f4 0x142b1e0f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,13,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObje   as3_obj_display_displayobject.cpp:127
namespace f4m_142b1e100 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_maskGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_52)();

// stores a pointer to member
void init_Method_39()
{
    AS3_ThunkFunc0_Method_52 = &PmfOwner::fl_display_DisplayObject_maskGet;
}
}   // namespace f4m_142b1e100

// @f4 0x142b1e120
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,15,double>::Method''   as3_obj_display_displayobject.cpp:129
namespace f4m_142b1e130 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_mouseXGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_53)();

// stores a pointer to member
void init_Method_40()
{
    AS3_ThunkFunc0_Method_53 = &PmfOwner::fl_display_DisplayObject_mouseXGet;
}
}   // namespace f4m_142b1e130

// @f4 0x142b1e150
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,2,long>::Method''   as3_obj_display_displayobjectcontainer.cpp:74
namespace f4m_142b1e160 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_DisplayObjectContainer_numChildrenGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_54)();

void init_Method_41()
{
    AS3_ThunkFunc0_Method_54 = &Handler::fl_display_DisplayObjectContainer_numChildrenGet;
}
}   // namespace f4m_142b1e160

// @f4 0x142b1e180
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,3,bool>::Method''   as3_obj_display_displayobjectcontainer.cpp:75
namespace f4m_142b1e190 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_DisplayObjectContainer_tabChildrenGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_55)();

void init_Method_42()
{
    AS3_ThunkFunc0_Method_55 = &Handler::fl_display_DisplayObjectContainer_tabChildrenGet;
}
}   // namespace f4m_142b1e190

// @f4 0x142b1e1b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSn   as3_obj_display_displayobjectcontainer.cpp:77
namespace f4m_142b1e1c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObjectContainer_textSnapshotGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_56)();

// stores a pointer to member
void init_Method_43()
{
    AS3_ThunkFunc0_Method_56 = &PmfOwner::fl_display_DisplayObjectContainer_textSnapshotGet;
}
}   // namespace f4m_142b1e1c0

// @f4 0x142b1e1e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,0,bool>::Method''   as3_obj_display_displayobjectcontainer.cpp:72
namespace f4m_142b1e1f0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_DisplayObjectContainer_mouseChildrenGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_57)();

void init_Method_44()
{
    AS3_ThunkFunc0_Method_57 = &Handler::fl_display_DisplayObjectContainer_mouseChildrenGet;
}
}   // namespace f4m_142b1e1f0

// @f4 0x142b1e210
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::FrameLabel,1,Scaleform::GFx::ASString>::Method''   as3_obj_display_framelabel.cpp:34
namespace f4m_142b1e220 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_FrameLabel_nameGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_58)();

// stores a pointer to member
void init_Method_45()
{
    AS3_ThunkFunc0_Method_58 = &PmfOwner::fl_display_FrameLabel_nameGet;
}
}   // namespace f4m_142b1e220

// @f4 0x142b1e240
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::FrameLabel,0,long>::Method''   as3_obj_display_framelabel.cpp:33
namespace f4m_142b1e250 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_FrameLabel_frameGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_59)();

void init_Method_46()
{
    AS3_ThunkFunc0_Method_59 = &Handler::fl_display_FrameLabel_frameGet;
}
}   // namespace f4m_142b1e250

// @f4 0x142b1e270
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Graphics,3,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_graphics.cpp:87
namespace f4m_142b1e280 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Graphics_clear();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_7)();

// stores a pointer to member
void init_Method_47()
{
    AS3_ThunkFunc0_Method_7 = &PmfOwner::fl_display_Graphics_clear;
}
}   // namespace f4m_142b1e280

// @f4 0x142b1e2a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Graphics,12,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_graphics.cpp:96
namespace f4m_142b1e2b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Graphics_endFill();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_10)();

// stores a pointer to member
void init_Method_48()
{
    AS3_ThunkFunc0_Method_10 = &PmfOwner::fl_display_Graphics_endFill;
}
}   // namespace f4m_142b1e2b0

// @f4 0x142b1e2d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,0,Scaleform::GFx::ASString>::Method''   as3_obj_display_graphicspath.cpp:39
namespace f4m_142b1e2e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_GraphicsPath_windingGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_60)();

// stores a pointer to member
void init_Method_49()
{
    AS3_ThunkFunc0_Method_60 = &PmfOwner::fl_display_GraphicsPath_windingGet;
}
}   // namespace f4m_142b1e2e0

// @f4 0x142b1e300
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,2,bool>::Method''   as3_obj_display_interactiveobject.cpp:46
namespace f4m_142b1e310 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_InteractiveObject_doubleClickEnabledGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_61)();

// stores a pointer to member
void init_Method_50()
{
    AS3_ThunkFunc0_Method_61 = &PmfOwner::fl_display_InteractiveObject_doubleClickEnabledGet;
}
}   // namespace f4m_142b1e310

// @f4 0x142b1e330
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,4,Scaleform::GFx::AS3::Value>::Method''   as3_obj_display_interactiveobject.cpp:48
namespace f4m_142b1e340 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_InteractiveObject_focusRectGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_2)();

// stores a pointer to member
void init_Method_51()
{
    AS3_ThunkFunc0_Method_2 = &PmfOwner::fl_display_InteractiveObject_focusRectGet;
}
}   // namespace f4m_142b1e340

// @f4 0x142b1e360
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,6,bool>::Method''   as3_obj_display_interactiveobject.cpp:50
namespace f4m_142b1e370 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_InteractiveObject_mouseEnabledGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_62)();

void init_Method_52()
{
    AS3_ThunkFunc0_Method_62 = &Handler::fl_display_InteractiveObject_mouseEnabledGet;
}
}   // namespace f4m_142b1e370

// @f4 0x142b1e390
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,8,bool>::Method''   as3_obj_display_interactiveobject.cpp:52
namespace f4m_142b1e3a0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_InteractiveObject_tabEnabledGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_63)();

void init_Method_53()
{
    AS3_ThunkFunc0_Method_63 = &Handler::fl_display_InteractiveObject_tabEnabledGet;
}
}   // namespace f4m_142b1e3a0

// @f4 0x142b1e3c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,10,long>::Method''   as3_obj_display_interactiveobject.cpp:54
namespace f4m_142b1e3d0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_InteractiveObject_tabIndexGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_64)();

void init_Method_54()
{
    AS3_ThunkFunc0_Method_64 = &Handler::fl_display_InteractiveObject_tabIndexGet;
}
}   // namespace f4m_142b1e3d0

// @f4 0x142b1e3f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Metho   as3_obj_display_interactiveobject.cpp:44
namespace f4m_142b1e400 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_InteractiveObject_contextMenuGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_65)();

// stores a pointer to member
void init_Method_55()
{
    AS3_ThunkFunc0_Method_65 = &PmfOwner::fl_display_InteractiveObject_contextMenuGet;
}
}   // namespace f4m_142b1e400

// @f4 0x142b1e420
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Loader,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> >::Meth   as3_obj_display_loader.cpp:60
namespace f4m_142b1e430 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Loader_contentLoaderInfoGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_66)();

// stores a pointer to member
void init_Method_56()
{
    AS3_ThunkFunc0_Method_66 = &PmfOwner::fl_display_Loader_contentLoaderInfoGet;
}
}   // namespace f4m_142b1e430

// @f4 0x142b1e450
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Loader,2,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_loader.cpp:61
namespace f4m_142b1e460 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_Loader_close();
};

extern void (Handler::*AS3_ThunkFunc0_Method_9)();

void init_Method_57()
{
    AS3_ThunkFunc0_Method_9 = &Handler::fl_display_Loader_close;
}
}   // namespace f4m_142b1e460

// @f4 0x142b1e480
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Loader,5,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_loader.cpp:64
namespace f4m_142b1e490 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_Loader_unload();
};

extern void (Handler::*AS3_ThunkFunc0_Method_11)();

void init_Method_58()
{
    AS3_ThunkFunc0_Method_11 = &Handler::fl_display_Loader_unload;
}
}   // namespace f4m_142b1e490

// @f4 0x142b1e4b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Loader,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::M   as3_obj_display_loader.cpp:59
namespace f4m_142b1e4c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Loader_contentGet_2();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_67)();

// stores a pointer to member
void init_Method_59()
{
    AS3_ThunkFunc0_Method_67 = &PmfOwner::fl_display_Loader_contentGet_2;
}
}   // namespace f4m_142b1e4c0

// @f4 0x142b1e4e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomai   as3_obj_display_loaderinfo.cpp:67
namespace f4m_142b1e4f0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_applicationDomainGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_68)();

// stores a pointer to member
void init_Method_60()
{
    AS3_ThunkFunc0_Method_68 = &PmfOwner::fl_display_LoaderInfo_applicationDomainGet;
}
}   // namespace f4m_142b1e4f0

// @f4 0x142b1e510
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> >::Met   as3_obj_display_loaderinfo.cpp:68
namespace f4m_142b1e520 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_LoaderInfo_bytesGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_69)();

void init_Method_61()
{
    AS3_ThunkFunc0_Method_69 = &Handler::fl_display_LoaderInfo_bytesGet;
}
}   // namespace f4m_142b1e520

// @f4 0x142b1e540
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,3,unsigned long>::Method''   as3_obj_display_loaderinfo.cpp:69
namespace f4m_142b1e550 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_bytesLoadedGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_70)();

// stores a pointer to member
void init_Method_62()
{
    AS3_ThunkFunc0_Method_70 = &PmfOwner::fl_display_LoaderInfo_bytesLoadedGet;
}
}   // namespace f4m_142b1e550

// @f4 0x142b1e570
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,4,unsigned long>::Method''   as3_obj_display_loaderinfo.cpp:70
namespace f4m_142b1e580 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_bytesTotalGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_71)();

// stores a pointer to member
void init_Method_63()
{
    AS3_ThunkFunc0_Method_71 = &PmfOwner::fl_display_LoaderInfo_bytesTotalGet;
}
}   // namespace f4m_142b1e580

// @f4 0x142b1e5a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,5,bool>::Method''   as3_obj_display_loaderinfo.cpp:71
namespace f4m_142b1e5b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_LoaderInfo_childAllowsParentGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_72)();

void init_Method_64()
{
    AS3_ThunkFunc0_Method_72 = &Handler::fl_display_LoaderInfo_childAllowsParentGet;
}
}   // namespace f4m_142b1e5b0

// @f4 0x142b1e5d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_display_loaderinfo.cpp:72
namespace f4m_142b1e5e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_LoaderInfo_childSandboxBridgeGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_73)();

void init_Method_65()
{
    AS3_ThunkFunc0_Method_73 = &Handler::fl_display_LoaderInfo_childSandboxBridgeGet;
}
}   // namespace f4m_142b1e5e0

// @f4 0x142b1e600
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>    as3_obj_display_loaderinfo.cpp:74
namespace f4m_142b1e610 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_contentGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_74)();

// stores a pointer to member
void init_Method_66()
{
    AS3_ThunkFunc0_Method_74 = &PmfOwner::fl_display_LoaderInfo_contentGet;
}
}   // namespace f4m_142b1e610

// @f4 0x142b1e630
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,9,Scaleform::GFx::ASString>::Method''   as3_obj_display_loaderinfo.cpp:75
namespace f4m_142b1e640 {
struct CallbackReceiver
{
    virtual void OnEvent();
};

struct EventSource
{
    virtual void RegisterEvents();
};

struct EventArguments;

struct EventHandler : CallbackReceiver, EventSource
{
    void fl_display_LoaderInfo_contentTypeGet(EventArguments& arguments);
};

typedef void (EventHandler::*EventCallback)(EventArguments&);
extern EventCallback AS3_ThunkFunc0_Method_75;

void init_Method_67()
{
    AS3_ThunkFunc0_Method_75 = &EventHandler::fl_display_LoaderInfo_contentTypeGet;
}
}   // namespace f4m_142b1e640

// @f4 0x142b1e660
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,10,double>::Method''   as3_obj_display_loaderinfo.cpp:76
namespace f4m_142b1e670 {
struct HandlerBase
{
    uint64_t baseData;
};

struct HandlerInterface
{
    uint64_t interfaceData;
};

// An event handler with two bases, so its member-function pointers carry a this-adjustment.
struct EventHandler : HandlerBase, HandlerInterface
{
    void fl_display_LoaderInfo_frameRateGet();
};

// The registered handler entry point.
extern void (EventHandler::*AS3_ThunkFunc0_Method_76)();

// Static initializer: binds the handler entry point.
void init_Method_68()
{
    AS3_ThunkFunc0_Method_76 = &EventHandler::fl_display_LoaderInfo_frameRateGet;
}
}   // namespace f4m_142b1e670

// @f4 0x142b1e690
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,0,unsigned long>::Method''   as3_obj_display_loaderinfo.cpp:66
namespace f4m_142b1e6a0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_LoaderInfo_actionScriptVersionGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_77)();

void init_Method_69()
{
    AS3_ThunkFunc0_Method_77 = &Handler::fl_display_LoaderInfo_actionScriptVersionGet;
}
}   // namespace f4m_142b1e6a0

// @f4 0x142b1e6c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_display_loaderinfo.cpp:82
namespace f4m_142b1e6d0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_LoaderInfo_parentSandboxBridgeGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_78)();

void init_Method_70()
{
    AS3_ThunkFunc0_Method_78 = &Handler::fl_display_LoaderInfo_parentSandboxBridgeGet;
}
}   // namespace f4m_142b1e6d0

// @f4 0x142b1e6f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,18,bool>::Method''   as3_obj_display_loaderinfo.cpp:84
namespace f4m_142b1e700 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_LoaderInfo_sameDomainGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_79)();

void init_Method_71()
{
    AS3_ThunkFunc0_Method_79 = &Handler::fl_display_LoaderInfo_sameDomainGet;
}
}   // namespace f4m_142b1e700

// @f4 0x142b1e720
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher   as3_obj_display_loaderinfo.cpp:85
namespace f4m_142b1e730 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_LoaderInfo_sharedEventsGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_80)();

void init_Method_72()
{
    AS3_ThunkFunc0_Method_80 = &Handler::fl_display_LoaderInfo_sharedEventsGet;
}
}   // namespace f4m_142b1e730

// @f4 0x142b1e750
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,20,unsigned long>::Method''   as3_obj_display_loaderinfo.cpp:86
namespace f4m_142b1e760 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_swfVersionGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_81)();

// stores a pointer to member
void init_Method_73()
{
    AS3_ThunkFunc0_Method_81 = &PmfOwner::fl_display_LoaderInfo_swfVersionGet;
}
}   // namespace f4m_142b1e760

// @f4 0x142b1e780
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,21,Scaleform::GFx::ASString>::Method''   as3_obj_display_loaderinfo.cpp:87
namespace f4m_142b1e790 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_urlGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_82)();

// stores a pointer to member
void init_Method_74()
{
    AS3_ThunkFunc0_Method_82 = &PmfOwner::fl_display_LoaderInfo_urlGet;
}
}   // namespace f4m_142b1e790

// @f4 0x142b1e7b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,22,long>::Method''   as3_obj_display_loaderinfo.cpp:88
namespace f4m_142b1e7c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_widthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_83)();

// stores a pointer to member
void init_Method_75()
{
    AS3_ThunkFunc0_Method_83 = &PmfOwner::fl_display_LoaderInfo_widthGet;
}
}   // namespace f4m_142b1e7c0

// @f4 0x142b1e7e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,11,long>::Method''   as3_obj_display_loaderinfo.cpp:77
namespace f4m_142b1e7f0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_heightGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_84)();

// stores a pointer to member
void init_Method_76()
{
    AS3_ThunkFunc0_Method_84 = &PmfOwner::fl_display_LoaderInfo_heightGet;
}
}   // namespace f4m_142b1e7f0

// @f4 0x142b1e810
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,12,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> >::Met   as3_obj_display_loaderinfo.cpp:78
namespace f4m_142b1e820 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_loaderGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_85)();

// stores a pointer to member
void init_Method_77()
{
    AS3_ThunkFunc0_Method_85 = &PmfOwner::fl_display_LoaderInfo_loaderGet;
}
}   // namespace f4m_142b1e820

// @f4 0x142b1e840
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,13,Scaleform::GFx::ASString>::Method''   as3_obj_display_loaderinfo.cpp:79
namespace f4m_142b1e850 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_loaderURLGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_86)();

// stores a pointer to member
void init_Method_78()
{
    AS3_ThunkFunc0_Method_86 = &PmfOwner::fl_display_LoaderInfo_loaderURLGet;
}
}   // namespace f4m_142b1e850

// @f4 0x142b1e870
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Method''   as3_obj_display_loaderinfo.cpp:80
namespace f4m_142b1e880 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_LoaderInfo_parametersGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_87)();

// stores a pointer to member
void init_Method_79()
{
    AS3_ThunkFunc0_Method_87 = &PmfOwner::fl_display_LoaderInfo_parametersGet;
}
}   // namespace f4m_142b1e880

// @f4 0x142b1e8a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,15,bool>::Method''   as3_obj_display_loaderinfo.cpp:81
namespace f4m_142b1e8b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_LoaderInfo_parentAllowsChildGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_88)();

void init_Method_80()
{
    AS3_ThunkFunc0_Method_88 = &Handler::fl_display_LoaderInfo_parentAllowsChildGet;
}
}   // namespace f4m_142b1e8b0

// @f4 0x142b1e8d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,1,Scaleform::GFx::ASString>::Method''   as3_obj_display_movieclip.cpp:83
namespace f4m_142b1e8e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_currentFrameLabelGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_89)();

// stores a pointer to member
void init_Method_81()
{
    AS3_ThunkFunc0_Method_89 = &PmfOwner::fl_display_MovieClip_currentFrameLabelGet;
}
}   // namespace f4m_142b1e8e0

// @f4 0x142b1e900
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,2,Scaleform::GFx::ASString>::Method''   as3_obj_display_movieclip.cpp:84
namespace f4m_142b1e910 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_currentLabelGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_90)();

// stores a pointer to member
void init_Method_82()
{
    AS3_ThunkFunc0_Method_90 = &PmfOwner::fl_display_MovieClip_currentLabelGet;
}
}   // namespace f4m_142b1e910

// @f4 0x142b1e930
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method''   as3_obj_display_movieclip.cpp:85
namespace f4m_142b1e940 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_currentLabelsGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_91)();

// stores a pointer to member
void init_Method_83()
{
    AS3_ThunkFunc0_Method_91 = &PmfOwner::fl_display_MovieClip_currentLabelsGet;
}
}   // namespace f4m_142b1e940

// @f4 0x142b1e960
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> >::Method   as3_obj_display_movieclip.cpp:86
namespace f4m_142b1e970 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_currentSceneGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_92)();

// stores a pointer to member
void init_Method_84()
{
    AS3_ThunkFunc0_Method_92 = &PmfOwner::fl_display_MovieClip_currentSceneGet;
}
}   // namespace f4m_142b1e970

// @f4 0x142b1e990
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,5,bool>::Method''   as3_obj_display_movieclip.cpp:87
namespace f4m_142b1e9a0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_MovieClip_enabledGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_93)();

void init_Method_85()
{
    AS3_ThunkFunc0_Method_93 = &Handler::fl_display_MovieClip_enabledGet;
}
}   // namespace f4m_142b1e9a0

// @f4 0x142b1e9c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,7,long>::Method''   as3_obj_display_movieclip.cpp:89
namespace f4m_142b1e9d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_framesLoadedGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_94)();

// stores a pointer to member
void init_Method_86()
{
    AS3_ThunkFunc0_Method_94 = &PmfOwner::fl_display_MovieClip_framesLoadedGet;
}
}   // namespace f4m_142b1e9d0

// @f4 0x142b1e9f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method''   as3_obj_display_movieclip.cpp:90
namespace f4m_142b1ea00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_scenesGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_95)();

// stores a pointer to member
void init_Method_87()
{
    AS3_ThunkFunc0_Method_95 = &PmfOwner::fl_display_MovieClip_scenesGet;
}
}   // namespace f4m_142b1ea00

// @f4 0x142b1ea20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,9,long>::Method''   as3_obj_display_movieclip.cpp:91
namespace f4m_142b1ea30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_totalFramesGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_96)();

// stores a pointer to member
void init_Method_88()
{
    AS3_ThunkFunc0_Method_96 = &PmfOwner::fl_display_MovieClip_totalFramesGet;
}
}   // namespace f4m_142b1ea30

// @f4 0x142b1ea50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,10,bool>::Method''   as3_obj_display_movieclip.cpp:92
namespace f4m_142b1ea60 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_MovieClip_trackAsMenuGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_97)();

void init_Method_89()
{
    AS3_ThunkFunc0_Method_97 = &Handler::fl_display_MovieClip_trackAsMenuGet;
}
}   // namespace f4m_142b1ea60

// @f4 0x142b1ea80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,0,long>::Method''   as3_obj_display_movieclip.cpp:82
namespace f4m_142b1ea90 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_currentFrameGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_98)();

// stores a pointer to member
void init_Method_90()
{
    AS3_ThunkFunc0_Method_98 = &PmfOwner::fl_display_MovieClip_currentFrameGet;
}
}   // namespace f4m_142b1ea90

// @f4 0x142b1eab0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,16,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_movieclip.cpp:98
namespace f4m_142b1eac0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_nextScene();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_13)();

// stores a pointer to member
void init_Method_91()
{
    AS3_ThunkFunc0_Method_13 = &PmfOwner::fl_display_MovieClip_nextScene;
}
}   // namespace f4m_142b1eac0

// @f4 0x142b1eae0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,17,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_movieclip.cpp:99
namespace f4m_142b1eaf0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_MovieClip_play();
};

extern void (Handler::*AS3_ThunkFunc0_Method_14)();

void init_Method_92()
{
    AS3_ThunkFunc0_Method_14 = &Handler::fl_display_MovieClip_play;
}
}   // namespace f4m_142b1eaf0

// @f4 0x142b1eb10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,18,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_movieclip.cpp:100
namespace f4m_142b1eb20 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_prevFrame();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_15)();

// stores a pointer to member
void init_Method_93()
{
    AS3_ThunkFunc0_Method_15 = &PmfOwner::fl_display_MovieClip_prevFrame;
}
}   // namespace f4m_142b1eb20

// @f4 0x142b1eb40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,19,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_movieclip.cpp:101
namespace f4m_142b1eb50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_prevScene();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_16)();

// stores a pointer to member
void init_Method_94()
{
    AS3_ThunkFunc0_Method_16 = &PmfOwner::fl_display_MovieClip_prevScene;
}
}   // namespace f4m_142b1eb50

// @f4 0x142b1eb70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,20,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_movieclip.cpp:102
namespace f4m_142b1eb80 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_MovieClip_stop();
};

extern void (Handler::*AS3_ThunkFunc0_Method_17)();

void init_Method_95()
{
    AS3_ThunkFunc0_Method_17 = &Handler::fl_display_MovieClip_stop;
}
}   // namespace f4m_142b1eb80

// @f4 0x142b1eba0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,15,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_movieclip.cpp:97
namespace f4m_142b1ebb0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_MovieClip_nextFrame();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_12)();

// stores a pointer to member
void init_Method_96()
{
    AS3_ThunkFunc0_Method_12 = &PmfOwner::fl_display_MovieClip_nextFrame;
}
}   // namespace f4m_142b1ebb0

// @f4 0x142b1ebd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Scene,1,Scaleform::GFx::ASString>::Method''   as3_obj_display_scene.cpp:38
namespace f4m_142b1ebe0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Scene_nameGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_99)();

// stores a pointer to member
void init_Method_97()
{
    AS3_ThunkFunc0_Method_99 = &PmfOwner::fl_display_Scene_nameGet;
}
}   // namespace f4m_142b1ebe0

// @f4 0x142b1ec00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Scene,2,long>::Method''   as3_obj_display_scene.cpp:39
namespace f4m_142b1ec10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Scene_numFramesGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_100)();

// stores a pointer to member
void init_Method_98()
{
    AS3_ThunkFunc0_Method_100 = &PmfOwner::fl_display_Scene_numFramesGet;
}
}   // namespace f4m_142b1ec10

// @f4 0x142b1ec30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Scene,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method''   as3_obj_display_scene.cpp:37
namespace f4m_142b1ec40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Scene_labelsGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_101)();

// stores a pointer to member
void init_Method_99()
{
    AS3_ThunkFunc0_Method_101 = &PmfOwner::fl_display_Scene_labelsGet;
}
}   // namespace f4m_142b1ec40

// @f4 0x142b1ec60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Shape,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> >::Method'   as3_obj_display_shape.cpp:36
namespace f4m_142b1ec70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Shape_graphicsGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_102)();

// stores a pointer to member
void init_Method_100()
{
    AS3_ThunkFunc0_Method_102 = &PmfOwner::fl_display_Shape_graphicsGet;
}
}   // namespace f4m_142b1ec70

// @f4 0x142b1ec90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,2,bool>::Method''   as3_obj_display_simplebutton.cpp:54
namespace f4m_142b1eca0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_SimpleButton_enabledGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_103)();

void init_Method_101()
{
    AS3_ThunkFunc0_Method_103 = &Handler::fl_display_SimpleButton_enabledGet;
}
}   // namespace f4m_142b1eca0

// @f4 0x142b1ecc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject   as3_obj_display_simplebutton.cpp:56
namespace f4m_142b1ecd0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_SimpleButton_hitTestStateGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_104)();

// stores a pointer to member
void init_Method_102()
{
    AS3_ThunkFunc0_Method_104 = &PmfOwner::fl_display_SimpleButton_hitTestStateGet;
}
}   // namespace f4m_142b1ecd0

// @f4 0x142b1ecf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject   as3_obj_display_simplebutton.cpp:58
namespace f4m_142b1ed00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_SimpleButton_overStateGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_105)();

// stores a pointer to member
void init_Method_103()
{
    AS3_ThunkFunc0_Method_105 = &PmfOwner::fl_display_SimpleButton_overStateGet;
}
}   // namespace f4m_142b1ed00

// @f4 0x142b1ed20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform>   as3_obj_display_simplebutton.cpp:60
namespace f4m_142b1ed30 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_SimpleButton_soundTransformGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_106)();

void init_Method_104()
{
    AS3_ThunkFunc0_Method_106 = &Handler::fl_display_SimpleButton_soundTransformGet;
}
}   // namespace f4m_142b1ed30

// @f4 0x142b1ed50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,10,bool>::Method''   as3_obj_display_simplebutton.cpp:62
namespace f4m_142b1ed60 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_SimpleButton_trackAsMenuGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_107)();

void init_Method_105()
{
    AS3_ThunkFunc0_Method_107 = &Handler::fl_display_SimpleButton_trackAsMenuGet;
}
}   // namespace f4m_142b1ed60

// @f4 0x142b1ed80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject   as3_obj_display_simplebutton.cpp:52
namespace f4m_142b1ed90 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_SimpleButton_downStateGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_108)();

// stores a pointer to member
void init_Method_106()
{
    AS3_ThunkFunc0_Method_108 = &PmfOwner::fl_display_SimpleButton_downStateGet;
}
}   // namespace f4m_142b1ed90

// @f4 0x142b1edb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,12,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjec   as3_obj_display_simplebutton.cpp:64
namespace f4m_142b1edc0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_SimpleButton_upStateGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_109)();

// stores a pointer to member
void init_Method_107()
{
    AS3_ThunkFunc0_Method_109 = &PmfOwner::fl_display_SimpleButton_upStateGet;
}
}   // namespace f4m_142b1edc0

// @f4 0x142b1ede0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,14,bool>::Method''   as3_obj_display_simplebutton.cpp:66
namespace f4m_142b1edf0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_SimpleButton_useHandCursorGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_110)();

void init_Method_108()
{
    AS3_ThunkFunc0_Method_110 = &Handler::fl_display_SimpleButton_useHandCursorGet;
}
}   // namespace f4m_142b1edf0

// @f4 0x142b1ee10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::M   as3_obj_display_sprite.cpp:56
namespace f4m_142b1ee20 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Sprite_dropTargetGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_111)();

// stores a pointer to member
void init_Method_109()
{
    AS3_ThunkFunc0_Method_111 = &PmfOwner::fl_display_Sprite_dropTargetGet;
}
}   // namespace f4m_142b1ee20

// @f4 0x142b1ee40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> >::Method   as3_obj_display_sprite.cpp:57
namespace f4m_142b1ee50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Sprite_graphicsGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_112)();

// stores a pointer to member
void init_Method_110()
{
    AS3_ThunkFunc0_Method_112 = &PmfOwner::fl_display_Sprite_graphicsGet;
}
}   // namespace f4m_142b1ee50

// @f4 0x142b1ee70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite> >::Method''   as3_obj_display_sprite.cpp:58
namespace f4m_142b1ee80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Sprite_hitAreaGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_113)();

// stores a pointer to member
void init_Method_111()
{
    AS3_ThunkFunc0_Method_113 = &PmfOwner::fl_display_Sprite_hitAreaGet;
}
}   // namespace f4m_142b1ee80

// @f4 0x142b1eea0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> >::Me   as3_obj_display_sprite.cpp:60
namespace f4m_142b1eeb0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_Sprite_soundTransformGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_114)();

void init_Method_112()
{
    AS3_ThunkFunc0_Method_114 = &Handler::fl_display_Sprite_soundTransformGet;
}
}   // namespace f4m_142b1eeb0

// @f4 0x142b1eed0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,8,bool>::Method''   as3_obj_display_sprite.cpp:62
namespace f4m_142b1eee0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_Sprite_useHandCursorGet();
};

extern void (Handler::*AS3_ThunkFunc0_Method_115)();

void init_Method_113()
{
    AS3_ThunkFunc0_Method_115 = &Handler::fl_display_Sprite_useHandCursorGet;
}
}   // namespace f4m_142b1eee0

// @f4 0x142b1ef00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,0,bool>::Method''   as3_obj_display_sprite.cpp:54
namespace f4m_142b1ef10 {
struct StaticDispatchReceiver_142b1ef10State {};
struct StaticDispatchReceiver_142b1ef10Target {};
class StaticDispatchReceiver_142b1ef10 : public StaticDispatchReceiver_142b1ef10State, public StaticDispatchReceiver_142b1ef10Target {
public:
    void fl_display_Sprite_buttonModeGet(void* event);
};

extern void (StaticDispatchReceiver_142b1ef10::*AS3_ThunkFunc0_Method_116)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_114() {
    AS3_ThunkFunc0_Method_116 = &StaticDispatchReceiver_142b1ef10::fl_display_Sprite_buttonModeGet;
}
}   // namespace f4m_142b1ef10

// @f4 0x142b1ef30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,11,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_sprite.cpp:65
namespace f4m_142b1ef40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Sprite_stopDrag();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_6)();

// stores a pointer to member
void init_Method_115()
{
    AS3_ThunkFunc0_Method_6 = &PmfOwner::fl_display_Sprite_stopDrag;
}
}   // namespace f4m_142b1ef40

// @f4 0x142b1ef60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_display::Stage,0,bool>::Method''   as3_obj_display_stage.cpp:831
namespace f4m_142b1ef70 {
struct StaticDispatchReceiver_142b1ef70State {};
struct StaticDispatchReceiver_142b1ef70Target {};
class StaticDispatchReceiver_142b1ef70 : public StaticDispatchReceiver_142b1ef70State, public StaticDispatchReceiver_142b1ef70Target {
public:
    void fl_display_Stage_supportsOrientationChangeGet(void* event);
};

extern void (StaticDispatchReceiver_142b1ef70::*AS3_ThunkFunc0_Method_117)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_116() {
    AS3_ThunkFunc0_Method_117 = &StaticDispatchReceiver_142b1ef70::fl_display_Stage_supportsOrientationChangeGet;
}
}   // namespace f4m_142b1ef70

// @f4 0x142b1ef90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,2,bool>::Method''   as3_obj_display_stage.cpp:94
namespace f4m_142b1efa0 {
struct StaticDispatchReceiver_142b1efa0State {};
struct StaticDispatchReceiver_142b1efa0Target {};
class StaticDispatchReceiver_142b1efa0 : public StaticDispatchReceiver_142b1efa0State, public StaticDispatchReceiver_142b1efa0Target {
public:
    void fl_display_Stage_autoOrientsGet(void* event);
};

extern void (StaticDispatchReceiver_142b1efa0::*AS3_ThunkFunc0_Method_118)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_117() {
    AS3_ThunkFunc0_Method_118 = &StaticDispatchReceiver_142b1efa0::fl_display_Stage_autoOrientsGet;
}
}   // namespace f4m_142b1efa0

// @f4 0x142b1efc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,3,Scaleform::GFx::ASString>::Method''   as3_obj_display_stage.cpp:95
namespace f4m_142b1efd0 {
void fl_display_Stage_deviceOrientationGet();

// One entry of the startup handler table: a function and its argument.
struct HandlerEntry {
    void (*function)();
    uint32_t argument;
};

extern HandlerEntry AS3_ThunkFunc0_Method_119;

void init_Method_118()
{
    HandlerEntry entry;
    entry.argument = 0;
    entry.function = &fl_display_Stage_deviceOrientationGet;
    AS3_ThunkFunc0_Method_119 = entry;
}
}   // namespace f4m_142b1efd0

// @f4 0x142b1eff0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,4,Scaleform::GFx::ASString>::Method''   as3_obj_display_stage.cpp:96
namespace f4m_142b1f000 {
struct StaticDispatchReceiver_142b1f000State {};
struct StaticDispatchReceiver_142b1f000Target {};
class StaticDispatchReceiver_142b1f000 : public StaticDispatchReceiver_142b1f000State, public StaticDispatchReceiver_142b1f000Target {
public:
    void fl_display_Stage_displayStateGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f000::*AS3_ThunkFunc0_Method_120)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_119() {
    AS3_ThunkFunc0_Method_120 = &StaticDispatchReceiver_142b1f000::fl_display_Stage_displayStateGet;
}
}   // namespace f4m_142b1f000

// @f4 0x142b1f020
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject> >   as3_obj_display_stage.cpp:98
namespace f4m_142b1f030 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_focusGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_121)();

// stores a pointer to member
void init_Method_120()
{
    AS3_ThunkFunc0_Method_121 = &PmfOwner::fl_display_Stage_focusGet;
}
}   // namespace f4m_142b1f030

// @f4 0x142b1f050
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,8,double>::Method''   as3_obj_display_stage.cpp:100
namespace f4m_142b1f060 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_frameRateGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_122)();

// stores a pointer to member
void init_Method_121()
{
    AS3_ThunkFunc0_Method_122 = &PmfOwner::fl_display_Stage_frameRateGet;
}
}   // namespace f4m_142b1f060

// @f4 0x142b1f080
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,10,unsigned long>::Method''   as3_obj_display_stage.cpp:102
namespace f4m_142b1f090 {
struct StaticDispatchReceiver_142b1f090State {};
struct StaticDispatchReceiver_142b1f090Target {};
class StaticDispatchReceiver_142b1f090 : public StaticDispatchReceiver_142b1f090State, public StaticDispatchReceiver_142b1f090Target {
public:
    void fl_display_Stage_fullScreenHeightGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f090::*AS3_ThunkFunc0_Method_123)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_122() {
    AS3_ThunkFunc0_Method_123 = &StaticDispatchReceiver_142b1f090::fl_display_Stage_fullScreenHeightGet;
}
}   // namespace f4m_142b1f090

// @f4 0x142b1f0b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,0,Scaleform::GFx::ASString>::Method''   as3_obj_display_stage.cpp:92
namespace f4m_142b1f0c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_alignGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_124)();

// stores a pointer to member
void init_Method_123()
{
    AS3_ThunkFunc0_Method_124 = &PmfOwner::fl_display_Stage_alignGet;
}
}   // namespace f4m_142b1f0c0

// @f4 0x142b1f0e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,16,bool>::Method''   as3_obj_display_stage.cpp:108
namespace f4m_142b1f0f0 {
struct StaticDispatchReceiver_142b1f0f0State {};
struct StaticDispatchReceiver_142b1f0f0Target {};
class StaticDispatchReceiver_142b1f0f0 : public StaticDispatchReceiver_142b1f0f0State, public StaticDispatchReceiver_142b1f0f0Target {
public:
    void fl_display_Stage_mouseChildrenGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f0f0::*AS3_ThunkFunc0_Method_125)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_124() {
    AS3_ThunkFunc0_Method_125 = &StaticDispatchReceiver_142b1f0f0::fl_display_Stage_mouseChildrenGet;
}
}   // namespace f4m_142b1f0f0

// @f4 0x142b1f110
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,18,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::NativeWindow> >::Me   as3_obj_display_stage.cpp:110
namespace f4m_142b1f120 {
struct StaticDispatchReceiver_142b1f120State {};
struct StaticDispatchReceiver_142b1f120Target {};
class StaticDispatchReceiver_142b1f120 : public StaticDispatchReceiver_142b1f120State, public StaticDispatchReceiver_142b1f120Target {
public:
    void fl_display_Stage_nativeWindowGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f120::*AS3_ThunkFunc0_Method_126)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_125() {
    AS3_ThunkFunc0_Method_126 = &StaticDispatchReceiver_142b1f120::fl_display_Stage_nativeWindowGet;
}
}   // namespace f4m_142b1f120

// @f4 0x142b1f140
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,19,long>::Method''   as3_obj_display_stage.cpp:111
namespace f4m_142b1f150 {
struct StaticDispatchReceiver_142b1f150State {};
struct StaticDispatchReceiver_142b1f150Target {};
class StaticDispatchReceiver_142b1f150 : public StaticDispatchReceiver_142b1f150State, public StaticDispatchReceiver_142b1f150Target {
public:
    void fl_display_Stage_numChildrenGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f150::*AS3_ThunkFunc0_Method_127)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_126() {
    AS3_ThunkFunc0_Method_127 = &StaticDispatchReceiver_142b1f150::fl_display_Stage_numChildrenGet;
}
}   // namespace f4m_142b1f150

// @f4 0x142b1f170
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,20,Scaleform::GFx::ASString>::Method''   as3_obj_display_stage.cpp:112
namespace f4m_142b1f180 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_orientationGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_128)();

// stores a pointer to member
void init_Method_127()
{
    AS3_ThunkFunc0_Method_128 = &PmfOwner::fl_display_Stage_orientationGet;
}
}   // namespace f4m_142b1f180

// @f4 0x142b1f1a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,21,Scaleform::GFx::ASString>::Method''   as3_obj_display_stage.cpp:113
namespace f4m_142b1f1b0 {
struct StaticDispatchReceiver_142b1f1b0State {};
struct StaticDispatchReceiver_142b1f1b0Target {};
class StaticDispatchReceiver_142b1f1b0 : public StaticDispatchReceiver_142b1f1b0State, public StaticDispatchReceiver_142b1f1b0Target {
public:
    void fl_display_Stage_qualityGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f1b0::*AS3_ThunkFunc0_Method_129)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_128() {
    AS3_ThunkFunc0_Method_129 = &StaticDispatchReceiver_142b1f1b0::fl_display_Stage_qualityGet;
}
}   // namespace f4m_142b1f1b0

// @f4 0x142b1f1d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,23,Scaleform::GFx::ASString>::Method''   as3_obj_display_stage.cpp:115
namespace f4m_142b1f1e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_scaleModeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_130)();

// stores a pointer to member
void init_Method_129()
{
    AS3_ThunkFunc0_Method_130 = &PmfOwner::fl_display_Stage_scaleModeGet;
}
}   // namespace f4m_142b1f1e0

// @f4 0x142b1f200
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,25,bool>::Method''   as3_obj_display_stage.cpp:117
namespace f4m_142b1f210 {
struct StaticDispatchReceiver_142b1f210State {};
struct StaticDispatchReceiver_142b1f210Target {};
class StaticDispatchReceiver_142b1f210 : public StaticDispatchReceiver_142b1f210State, public StaticDispatchReceiver_142b1f210Target {
public:
    void fl_display_Stage_showDefaultContextMenuGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f210::*AS3_ThunkFunc0_Method_131)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_130() {
    AS3_ThunkFunc0_Method_131 = &StaticDispatchReceiver_142b1f210::fl_display_Stage_showDefaultContextMenuGet;
}
}   // namespace f4m_142b1f210

// @f4 0x142b1f230
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,27,bool>::Method''   as3_obj_display_stage.cpp:119
namespace f4m_142b1f240 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_stageFocusRectGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_132)();

// stores a pointer to member
void init_Method_131()
{
    AS3_ThunkFunc0_Method_132 = &PmfOwner::fl_display_Stage_stageFocusRectGet;
}
}   // namespace f4m_142b1f240

// @f4 0x142b1f260
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,29,long>::Method''   as3_obj_display_stage.cpp:121
namespace f4m_142b1f270 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_stageHeightGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_133)();

// stores a pointer to member
void init_Method_132()
{
    AS3_ThunkFunc0_Method_133 = &PmfOwner::fl_display_Stage_stageHeightGet;
}
}   // namespace f4m_142b1f270

// @f4 0x142b1f290
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,31,long>::Method''   as3_obj_display_stage.cpp:123
namespace f4m_142b1f2a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_stageWidthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_134)();

// stores a pointer to member
void init_Method_133()
{
    AS3_ThunkFunc0_Method_134 = &PmfOwner::fl_display_Stage_stageWidthGet;
}
}   // namespace f4m_142b1f2a0

// @f4 0x142b1f2c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,33,bool>::Method''   as3_obj_display_stage.cpp:125
namespace f4m_142b1f2d0 {
struct StaticDispatchReceiver_142b1f2d0State {};
struct StaticDispatchReceiver_142b1f2d0Target {};
class StaticDispatchReceiver_142b1f2d0 : public StaticDispatchReceiver_142b1f2d0State, public StaticDispatchReceiver_142b1f2d0Target {
public:
    void fl_display_Stage_tabChildrenGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f2d0::*AS3_ThunkFunc0_Method_135)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_134() {
    AS3_ThunkFunc0_Method_135 = &StaticDispatchReceiver_142b1f2d0::fl_display_Stage_tabChildrenGet;
}
}   // namespace f4m_142b1f2d0

// @f4 0x142b1f2f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,35,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> >::Metho   as3_obj_display_stage.cpp:127
namespace f4m_142b1f300 {
struct StaticDispatchReceiver_142b1f300State {};
struct StaticDispatchReceiver_142b1f300Target {};
class StaticDispatchReceiver_142b1f300 : public StaticDispatchReceiver_142b1f300State, public StaticDispatchReceiver_142b1f300Target {
public:
    void fl_display_Stage_textSnapshotGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f300::*AS3_ThunkFunc0_Method_136)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_135() {
    AS3_ThunkFunc0_Method_136 = &StaticDispatchReceiver_142b1f300::fl_display_Stage_textSnapshotGet;
}
}   // namespace f4m_142b1f300

// @f4 0x142b1f320
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,36,double>::Method''   as3_obj_display_stage.cpp:128
namespace f4m_142b1f330 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_widthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_137)();

// stores a pointer to member
void init_Method_136()
{
    AS3_ThunkFunc0_Method_137 = &PmfOwner::fl_display_Stage_widthGet;
}
}   // namespace f4m_142b1f330

// @f4 0x142b1f350
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,44,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_display_stage.cpp:136
namespace f4m_142b1f360 {
struct StaticDispatchReceiver_142b1f360State {};
struct StaticDispatchReceiver_142b1f360Target {};
class StaticDispatchReceiver_142b1f360 : public StaticDispatchReceiver_142b1f360State, public StaticDispatchReceiver_142b1f360Target {
public:
    void fl_display_Stage_invalidate(void* event);
};

extern void (StaticDispatchReceiver_142b1f360::*AS3_ThunkFunc0_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_137() {
    AS3_ThunkFunc0_Method = &StaticDispatchReceiver_142b1f360::fl_display_Stage_invalidate;
}
}   // namespace f4m_142b1f360

// @f4 0x142b1f380
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,45,bool>::Method''   as3_obj_display_stage.cpp:137
namespace f4m_142b1f390 {
struct StaticDispatchReceiver_142b1f390State {};
struct StaticDispatchReceiver_142b1f390Target {};
class StaticDispatchReceiver_142b1f390 : public StaticDispatchReceiver_142b1f390State, public StaticDispatchReceiver_142b1f390Target {
public:
    void fl_display_Stage_isFocusInaccessible(void* event);
};

extern void (StaticDispatchReceiver_142b1f390::*AS3_ThunkFunc0_Method_138)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_138() {
    AS3_ThunkFunc0_Method_138 = &StaticDispatchReceiver_142b1f390::fl_display_Stage_isFocusInaccessible;
}
}   // namespace f4m_142b1f390

// @f4 0x142b1f3b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Method''   as3_obj_display_stage.cpp:103
namespace f4m_142b1f3c0 {
struct StaticDispatchReceiver_142b1f3c0State {};
struct StaticDispatchReceiver_142b1f3c0Target {};
class StaticDispatchReceiver_142b1f3c0 : public StaticDispatchReceiver_142b1f3c0State, public StaticDispatchReceiver_142b1f3c0Target {
public:
    void fl_display_Stage_fullScreenSourceRectGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f3c0::*AS3_ThunkFunc0_Method_139)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_139() {
    AS3_ThunkFunc0_Method_139 = &StaticDispatchReceiver_142b1f3c0::fl_display_Stage_fullScreenSourceRectGet;
}
}   // namespace f4m_142b1f3c0

// @f4 0x142b1f3e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,13,unsigned long>::Method''   as3_obj_display_stage.cpp:105
namespace f4m_142b1f3f0 {
struct StaticDispatchReceiver_142b1f3f0State {};
struct StaticDispatchReceiver_142b1f3f0Target {};
class StaticDispatchReceiver_142b1f3f0 : public StaticDispatchReceiver_142b1f3f0State, public StaticDispatchReceiver_142b1f3f0Target {
public:
    void fl_display_Stage_fullScreenWidthGet(void* event);
};

extern void (StaticDispatchReceiver_142b1f3f0::*AS3_ThunkFunc0_Method_140)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_140() {
    AS3_ThunkFunc0_Method_140 = &StaticDispatchReceiver_142b1f3f0::fl_display_Stage_fullScreenWidthGet;
}
}   // namespace f4m_142b1f3f0

// @f4 0x142b1f410
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,14,double>::Method''   as3_obj_display_stage.cpp:106
namespace f4m_142b1f420 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_heightGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_141)();

// stores a pointer to member
void init_Method_141()
{
    AS3_ThunkFunc0_Method_141 = &PmfOwner::fl_display_Stage_heightGet;
}
}   // namespace f4m_142b1f420

// @f4 0x142b1f440
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Bitmap,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData    as3_obj_display_bitmap.cpp:40
namespace f4m_142b1f450 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Bitmap_bitmapDataSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_46)();

// stores a pointer to member
void init_Method_142()
{
    AS3_ThunkFunc1_Method_46 = &PmfOwner::fl_display_Bitmap_bitmapDataSet;
}
}   // namespace f4m_142b1f450

// @f4 0x142b1f470
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Bitmap,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_bitmap.cpp:42
namespace f4m_142b1f480 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Bitmap_pixelSnappingSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_47)();

// stores a pointer to member
void init_Method_143()
{
    AS3_ThunkFunc1_Method_47 = &PmfOwner::fl_display_Bitmap_pixelSnappingSet;
}
}   // namespace f4m_142b1f480

// @f4 0x142b1f4a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Bitmap,5,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_bitmap.cpp:44
namespace f4m_142b1f4b0 {
struct StaticDispatchReceiver_142b1f4b0State {};
struct StaticDispatchReceiver_142b1f4b0Target {};
class StaticDispatchReceiver_142b1f4b0 : public StaticDispatchReceiver_142b1f4b0State, public StaticDispatchReceiver_142b1f4b0Target {
public:
    void fl_display_Bitmap_smoothingSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f4b0::*AS3_ThunkFunc1_Method_40)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_144() {
    AS3_ThunkFunc1_Method_40 = &StaticDispatchReceiver_142b1f4b0::fl_display_Bitmap_smoothingSet;
}
}   // namespace f4m_142b1f4b0

// @f4 0x142b1f4d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,7,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>:   as3_obj_display_bitmapdata.cpp:183
namespace f4m_142b1f4e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_BitmapData_compare();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_13)();

// stores a pointer to member
void init_Method_145()
{
    AS3_ThunkFunc1_Method_13 = &PmfOwner::fl_display_BitmapData_compare;
}
}   // namespace f4m_142b1f4e0

// @f4 0x142b1f500
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,18,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>,Scale   as3_obj_display_bitmapdata.cpp:194
namespace f4m_142b1f510 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_BitmapData_getPixels();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_48)();

// stores a pointer to member
void init_Method_146()
{
    AS3_ThunkFunc1_Method_48 = &PmfOwner::fl_display_BitmapData_getPixels;
}
}   // namespace f4m_142b1f510

// @f4 0x142b1f530
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scale   as3_obj_display_bitmapdata.cpp:195
namespace f4m_142b1f540 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_BitmapData_getVector();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_49)();

// stores a pointer to member
void init_Method_147()
{
    AS3_ThunkFunc1_Method_49 = &PmfOwner::fl_display_BitmapData_getVector;
}
}   // namespace f4m_142b1f540

// @f4 0x142b1f560
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,21,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,Scaleform::GFx   as3_obj_display_bitmapdata.cpp:197
namespace f4m_142b1f570 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_BitmapData_histogram();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_50)();

// stores a pointer to member
void init_Method_148()
{
    AS3_ThunkFunc1_Method_50 = &PmfOwner::fl_display_BitmapData_histogram;
}
}   // namespace f4m_142b1f570

// @f4 0x142b1f590
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,34,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle   as3_obj_display_bitmapdata.cpp:210
namespace f4m_142b1f5a0 {
struct StaticDispatchReceiver_142b1f5a0State {};
struct StaticDispatchReceiver_142b1f5a0Target {};
class StaticDispatchReceiver_142b1f5a0 : public StaticDispatchReceiver_142b1f5a0State, public StaticDispatchReceiver_142b1f5a0Target {
public:
    void fl_display_BitmapData_unlock(void* event);
};

extern void (StaticDispatchReceiver_142b1f5a0::*AS3_ThunkFunc1_Method_51)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_149() {
    AS3_ThunkFunc1_Method_51 = &StaticDispatchReceiver_142b1f5a0::fl_display_BitmapData_unlock;
}
}   // namespace f4m_142b1f5a0

// @f4 0x142b1f5c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_accessibility   as3_obj_display_displayobject.cpp:115
namespace f4m_142b1f5d0 {
struct StaticDispatchReceiver_142b1f5d0State {};
struct StaticDispatchReceiver_142b1f5d0Target {};
class StaticDispatchReceiver_142b1f5d0 : public StaticDispatchReceiver_142b1f5d0State, public StaticDispatchReceiver_142b1f5d0Target {
public:
    void fl_display_DisplayObject_accessibilityPropertiesSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f5d0::*AS3_ThunkFunc1_Method_52)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_150() {
    AS3_ThunkFunc1_Method_52 = &StaticDispatchReceiver_142b1f5d0::fl_display_DisplayObject_accessibilityPropertiesSet;
}
}   // namespace f4m_142b1f5d0

// @f4 0x142b1f5f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:117
namespace f4m_142b1f600 {
struct StaticDispatchReceiver_142b1f600State {};
struct StaticDispatchReceiver_142b1f600Target {};
class StaticDispatchReceiver_142b1f600 : public StaticDispatchReceiver_142b1f600State, public StaticDispatchReceiver_142b1f600Target {
public:
    void fl_display_DisplayObject_alphaSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f600::*AS3_ThunkFunc1_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_151() {
    AS3_ThunkFunc1_Method_2 = &StaticDispatchReceiver_142b1f600::fl_display_DisplayObject_alphaSet;
}
}   // namespace f4m_142b1f600

// @f4 0x142b1f620
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_displayobject.cpp:119
namespace f4m_142b1f630 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_blendModeSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_53)();

// stores a pointer to member
void init_Method_152()
{
    AS3_ThunkFunc1_Method_53 = &PmfOwner::fl_display_DisplayObject_blendModeSet;
}
}   // namespace f4m_142b1f630

// @f4 0x142b1f650
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,7,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_displayobject.cpp:121
namespace f4m_142b1f660 {
struct StaticDispatchReceiver_142b1f660State {};
struct StaticDispatchReceiver_142b1f660Target {};
class StaticDispatchReceiver_142b1f660 : public StaticDispatchReceiver_142b1f660State, public StaticDispatchReceiver_142b1f660Target {
public:
    void fl_display_DisplayObject_cacheAsBitmapSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f660::*AS3_ThunkFunc1_Method_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_153() {
    AS3_ThunkFunc1_Method_10 = &StaticDispatchReceiver_142b1f660::fl_display_DisplayObject_cacheAsBitmapSet;
}
}   // namespace f4m_142b1f660

// @f4 0x142b1f680
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Array *>::Me   as3_obj_display_displayobject.cpp:123
namespace f4m_142b1f690 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_filtersSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_54)();

// stores a pointer to member
void init_Method_154()
{
    AS3_ThunkFunc1_Method_54 = &PmfOwner::fl_display_DisplayObject_filtersSet;
}
}   // namespace f4m_142b1f690

// @f4 0x142b1f6b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,18,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_displayobject.cpp:132
namespace f4m_142b1f6c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_nameSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_55)();

// stores a pointer to member
void init_Method_155()
{
    AS3_ThunkFunc1_Method_55 = &PmfOwner::fl_display_DisplayObject_nameSet;
}
}   // namespace f4m_142b1f6c0

// @f4 0x142b1f6e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,20,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_display_displayobject.cpp:134
namespace f4m_142b1f6f0 {
struct StaticDispatchReceiver_142b1f6f0State {};
struct StaticDispatchReceiver_142b1f6f0Target {};
class StaticDispatchReceiver_142b1f6f0 : public StaticDispatchReceiver_142b1f6f0State, public StaticDispatchReceiver_142b1f6f0Target {
public:
    void fl_display_DisplayObject_opaqueBackgroundSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f6f0::*AS3_ThunkFunc1_Method_56)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_156() {
    AS3_ThunkFunc1_Method_56 = &StaticDispatchReceiver_142b1f6f0::fl_display_DisplayObject_opaqueBackgroundSet;
}
}   // namespace f4m_142b1f6f0

// @f4 0x142b1f710
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,24,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:138
namespace f4m_142b1f720 {
struct StaticDispatchReceiver_142b1f720State {};
struct StaticDispatchReceiver_142b1f720Target {};
class StaticDispatchReceiver_142b1f720 : public StaticDispatchReceiver_142b1f720State, public StaticDispatchReceiver_142b1f720Target {
public:
    void fl_display_DisplayObject_rotationSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f720::*AS3_ThunkFunc1_Method_28)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_157() {
    AS3_ThunkFunc1_Method_28 = &StaticDispatchReceiver_142b1f720::fl_display_DisplayObject_rotationSet;
}
}   // namespace f4m_142b1f720

// @f4 0x142b1f740
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,26,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:140
namespace f4m_142b1f750 {
struct StaticDispatchReceiver_142b1f750State {};
struct StaticDispatchReceiver_142b1f750Target {};
class StaticDispatchReceiver_142b1f750 : public StaticDispatchReceiver_142b1f750State, public StaticDispatchReceiver_142b1f750Target {
public:
    void fl_display_DisplayObject_rotationXSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f750::*AS3_ThunkFunc1_Method_31)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_158() {
    AS3_ThunkFunc1_Method_31 = &StaticDispatchReceiver_142b1f750::fl_display_DisplayObject_rotationXSet;
}
}   // namespace f4m_142b1f750

// @f4 0x142b1f770
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,28,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:142
namespace f4m_142b1f780 {
struct StaticDispatchReceiver_142b1f780State {};
struct StaticDispatchReceiver_142b1f780Target {};
class StaticDispatchReceiver_142b1f780 : public StaticDispatchReceiver_142b1f780State, public StaticDispatchReceiver_142b1f780Target {
public:
    void fl_display_DisplayObject_rotationYSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f780::*AS3_ThunkFunc1_Method_34)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_159() {
    AS3_ThunkFunc1_Method_34 = &StaticDispatchReceiver_142b1f780::fl_display_DisplayObject_rotationYSet;
}
}   // namespace f4m_142b1f780

// @f4 0x142b1f7a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,30,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:144
namespace f4m_142b1f7b0 {
struct StaticDispatchReceiver_142b1f7b0State {};
struct StaticDispatchReceiver_142b1f7b0Target {};
class StaticDispatchReceiver_142b1f7b0 : public StaticDispatchReceiver_142b1f7b0State, public StaticDispatchReceiver_142b1f7b0Target {
public:
    void fl_display_DisplayObject_rotationZSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f7b0::*AS3_ThunkFunc1_Method_36)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_160() {
    AS3_ThunkFunc1_Method_36 = &StaticDispatchReceiver_142b1f7b0::fl_display_DisplayObject_rotationZSet;
}
}   // namespace f4m_142b1f7b0

// @f4 0x142b1f7d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,32,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectan   as3_obj_display_displayobject.cpp:146
namespace f4m_142b1f7e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_scale9GridSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_57)();

// stores a pointer to member
void init_Method_161()
{
    AS3_ThunkFunc1_Method_57 = &PmfOwner::fl_display_DisplayObject_scale9GridSet;
}
}   // namespace f4m_142b1f7e0

// @f4 0x142b1f800
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,34,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:148
namespace f4m_142b1f810 {
struct StaticDispatchReceiver_142b1f810State {};
struct StaticDispatchReceiver_142b1f810Target {};
class StaticDispatchReceiver_142b1f810 : public StaticDispatchReceiver_142b1f810State, public StaticDispatchReceiver_142b1f810Target {
public:
    void fl_display_DisplayObject_scaleXSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f810::*AS3_ThunkFunc1_Method_41)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_162() {
    AS3_ThunkFunc1_Method_41 = &StaticDispatchReceiver_142b1f810::fl_display_DisplayObject_scaleXSet;
}
}   // namespace f4m_142b1f810

// @f4 0x142b1f830
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,36,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:150
namespace f4m_142b1f840 {
struct StaticDispatchReceiver_142b1f840State {};
struct StaticDispatchReceiver_142b1f840Target {};
class StaticDispatchReceiver_142b1f840 : public StaticDispatchReceiver_142b1f840State, public StaticDispatchReceiver_142b1f840Target {
public:
    void fl_display_DisplayObject_scaleYSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f840::*AS3_ThunkFunc1_Method_44)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_163() {
    AS3_ThunkFunc1_Method_44 = &StaticDispatchReceiver_142b1f840::fl_display_DisplayObject_scaleYSet;
}
}   // namespace f4m_142b1f840

// @f4 0x142b1f860
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,38,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:152
namespace f4m_142b1f870 {
struct StaticDispatchReceiver_142b1f870State {};
struct StaticDispatchReceiver_142b1f870Target {};
class StaticDispatchReceiver_142b1f870 : public StaticDispatchReceiver_142b1f870State, public StaticDispatchReceiver_142b1f870Target {
public:
    void fl_display_DisplayObject_scaleZSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f870::*AS3_ThunkFunc1_Method_45)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_164() {
    AS3_ThunkFunc1_Method_45 = &StaticDispatchReceiver_142b1f870::fl_display_DisplayObject_scaleZSet;
}
}   // namespace f4m_142b1f870

// @f4 0x142b1f890
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,40,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectan   as3_obj_display_displayobject.cpp:154
namespace f4m_142b1f8a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_scrollRectSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_58)();

// stores a pointer to member
void init_Method_165()
{
    AS3_ThunkFunc1_Method_58 = &PmfOwner::fl_display_DisplayObject_scrollRectSet;
}
}   // namespace f4m_142b1f8a0

// @f4 0x142b1f8c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,43,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Transf   as3_obj_display_displayobject.cpp:157
namespace f4m_142b1f8d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_transformSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_59)();

// stores a pointer to member
void init_Method_166()
{
    AS3_ThunkFunc1_Method_59 = &PmfOwner::fl_display_DisplayObject_transformSet;
}
}   // namespace f4m_142b1f8d0

// @f4 0x142b1f8f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,45,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_displayobject.cpp:159
namespace f4m_142b1f900 {
struct StaticDispatchReceiver_142b1f900State {};
struct StaticDispatchReceiver_142b1f900Target {};
class StaticDispatchReceiver_142b1f900 : public StaticDispatchReceiver_142b1f900State, public StaticDispatchReceiver_142b1f900Target {
public:
    void fl_display_DisplayObject_visibleSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f900::*AS3_ThunkFunc1_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_167() {
    AS3_ThunkFunc1_Method_4 = &StaticDispatchReceiver_142b1f900::fl_display_DisplayObject_visibleSet;
}
}   // namespace f4m_142b1f900

// @f4 0x142b1f920
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,47,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:161
namespace f4m_142b1f930 {
struct StaticDispatchReceiver_142b1f930State {};
struct StaticDispatchReceiver_142b1f930Target {};
class StaticDispatchReceiver_142b1f930 : public StaticDispatchReceiver_142b1f930State, public StaticDispatchReceiver_142b1f930Target {
public:
    void fl_display_DisplayObject_widthSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f930::*AS3_ThunkFunc1_Method_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_168() {
    AS3_ThunkFunc1_Method_7 = &StaticDispatchReceiver_142b1f930::fl_display_DisplayObject_widthSet;
}
}   // namespace f4m_142b1f930

// @f4 0x142b1f950
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,49,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:163
namespace f4m_142b1f960 {
struct StaticDispatchReceiver_142b1f960State {};
struct StaticDispatchReceiver_142b1f960Target {};
class StaticDispatchReceiver_142b1f960 : public StaticDispatchReceiver_142b1f960State, public StaticDispatchReceiver_142b1f960Target {
public:
    void fl_display_DisplayObject_xSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f960::*AS3_ThunkFunc1_Method_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_169() {
    AS3_ThunkFunc1_Method_12 = &StaticDispatchReceiver_142b1f960::fl_display_DisplayObject_xSet;
}
}   // namespace f4m_142b1f960

// @f4 0x142b1f980
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,51,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:165
namespace f4m_142b1f990 {
struct StaticDispatchReceiver_142b1f990State {};
struct StaticDispatchReceiver_142b1f990Target {};
class StaticDispatchReceiver_142b1f990 : public StaticDispatchReceiver_142b1f990State, public StaticDispatchReceiver_142b1f990Target {
public:
    void fl_display_DisplayObject_ySet(void* event);
};

extern void (StaticDispatchReceiver_142b1f990::*AS3_ThunkFunc1_Method_15)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_170() {
    AS3_ThunkFunc1_Method_15 = &StaticDispatchReceiver_142b1f990::fl_display_DisplayObject_ySet;
}
}   // namespace f4m_142b1f990

// @f4 0x142b1f9b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,53,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:167
namespace f4m_142b1f9c0 {
struct StaticDispatchReceiver_142b1f9c0State {};
struct StaticDispatchReceiver_142b1f9c0Target {};
class StaticDispatchReceiver_142b1f9c0 : public StaticDispatchReceiver_142b1f9c0State, public StaticDispatchReceiver_142b1f9c0Target {
public:
    void fl_display_DisplayObject_zSet(void* event);
};

extern void (StaticDispatchReceiver_142b1f9c0::*AS3_ThunkFunc1_Method_18)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_171() {
    AS3_ThunkFunc1_Method_18 = &StaticDispatchReceiver_142b1f9c0::fl_display_DisplayObject_zSet;
}
}   // namespace f4m_142b1f9c0

// @f4 0x142b1f9e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,54,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Sca   as3_obj_display_displayobject.cpp:168
namespace f4m_142b1f9f0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_getBounds();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_60)();

// stores a pointer to member
void init_Method_172()
{
    AS3_ThunkFunc1_Method_60 = &PmfOwner::fl_display_DisplayObject_getBounds;
}
}   // namespace f4m_142b1f9f0

// @f4 0x142b1fa10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,55,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Sca   as3_obj_display_displayobject.cpp:169
namespace f4m_142b1fa20 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_getRect();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_61)();

// stores a pointer to member
void init_Method_173()
{
    AS3_ThunkFunc1_Method_61 = &PmfOwner::fl_display_DisplayObject_getRect;
}
}   // namespace f4m_142b1fa20

// @f4 0x142b1fa40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,56,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scalefo   as3_obj_display_displayobject.cpp:170
namespace f4m_142b1fa50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_globalToLocal();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_62)();

// stores a pointer to member
void init_Method_174()
{
    AS3_ThunkFunc1_Method_62 = &PmfOwner::fl_display_DisplayObject_globalToLocal;
}
}   // namespace f4m_142b1fa50

// @f4 0x142b1fa70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,57,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scal   as3_obj_display_displayobject.cpp:171
namespace f4m_142b1fa80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_globalToLocal3D();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_63)();

// stores a pointer to member
void init_Method_175()
{
    AS3_ThunkFunc1_Method_63 = &PmfOwner::fl_display_DisplayObject_globalToLocal3D;
}
}   // namespace f4m_142b1fa80

// @f4 0x142b1faa0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,58,bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Method''   as3_obj_display_displayobject.cpp:172
namespace f4m_142b1fab0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_hitTestObject();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_25)();

// stores a pointer to member
void init_Method_176()
{
    AS3_ThunkFunc1_Method_25 = &PmfOwner::fl_display_DisplayObject_hitTestObject;
}
}   // namespace f4m_142b1fab0

// @f4 0x142b1fad0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,60,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scalefo   as3_obj_display_displayobject.cpp:174
namespace f4m_142b1fae0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_localToGlobal();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_64)();

// stores a pointer to member
void init_Method_177()
{
    AS3_ThunkFunc1_Method_64 = &PmfOwner::fl_display_DisplayObject_localToGlobal;
}
}   // namespace f4m_142b1fae0

// @f4 0x142b1fb00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,61,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scalefo   as3_obj_display_displayobject.cpp:175
namespace f4m_142b1fb10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_local3DToGlobal();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_65)();

// stores a pointer to member
void init_Method_178()
{
    AS3_ThunkFunc1_Method_65 = &PmfOwner::fl_display_DisplayObject_local3DToGlobal;
}
}   // namespace f4m_142b1fb10

// @f4 0x142b1fb30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,11,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_displayobject.cpp:125
namespace f4m_142b1fb40 {
struct StaticDispatchReceiver_142b1fb40State {};
struct StaticDispatchReceiver_142b1fb40Target {};
class StaticDispatchReceiver_142b1fb40 : public StaticDispatchReceiver_142b1fb40State, public StaticDispatchReceiver_142b1fb40Target {
public:
    void fl_display_DisplayObject_heightSet(void* event);
};

extern void (StaticDispatchReceiver_142b1fb40::*AS3_ThunkFunc1_Method_17)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_179() {
    AS3_ThunkFunc1_Method_17 = &StaticDispatchReceiver_142b1fb40::fl_display_DisplayObject_heightSet;
}
}   // namespace f4m_142b1fb40

// @f4 0x142b1fb60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,14,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Dis   as3_obj_display_displayobject.cpp:128
namespace f4m_142b1fb70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObject_maskSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_66)();

// stores a pointer to member
void init_Method_180()
{
    AS3_ThunkFunc1_Method_66 = &PmfOwner::fl_display_DisplayObject_maskSet;
}
}   // namespace f4m_142b1fb70

// @f4 0x142b1fb90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,1,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_displayobjectcontainer.cpp:73
namespace f4m_142b1fba0 {
struct StaticDispatchReceiver_142b1fba0State {};
struct StaticDispatchReceiver_142b1fba0Target {};
class StaticDispatchReceiver_142b1fba0 : public StaticDispatchReceiver_142b1fba0State, public StaticDispatchReceiver_142b1fba0Target {
public:
    void fl_display_DisplayObjectContainer_mouseChildrenSet(void* event);
};

extern void (StaticDispatchReceiver_142b1fba0::*AS3_ThunkFunc1_Method_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_181() {
    AS3_ThunkFunc1_Method_5 = &StaticDispatchReceiver_142b1fba0::fl_display_DisplayObjectContainer_mouseChildrenSet;
}
}   // namespace f4m_142b1fba0

// @f4 0x142b1fbc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,4,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_displayobjectcontainer.cpp:76
namespace f4m_142b1fbd0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObjectContainer_tabChildrenSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_9)();

// stores a pointer to member
void init_Method_182()
{
    AS3_ThunkFunc1_Method_9 = &PmfOwner::fl_display_DisplayObjectContainer_tabChildrenSet;
}
}   // namespace f4m_142b1fbd0

// @f4 0x142b1fbf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Dis   as3_obj_display_displayobjectcontainer.cpp:78
namespace f4m_142b1fc00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObjectContainer_addChild();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_67)();

// stores a pointer to member
void init_Method_183()
{
    AS3_ThunkFunc1_Method_67 = &PmfOwner::fl_display_DisplayObjectContainer_addChild;
}
}   // namespace f4m_142b1fc00

// @f4 0x142b1fc20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,8,bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Method''   as3_obj_display_displayobjectcontainer.cpp:80
namespace f4m_142b1fc30 {
struct StaticDispatchReceiver_142b1fc30State {};
struct StaticDispatchReceiver_142b1fc30Target {};
class StaticDispatchReceiver_142b1fc30 : public StaticDispatchReceiver_142b1fc30State, public StaticDispatchReceiver_142b1fc30Target {
public:
    void fl_display_DisplayObjectContainer_areInaccessibleObjectsUnderPoint(void* event);
};

extern void (StaticDispatchReceiver_142b1fc30::*AS3_ThunkFunc1_Method_68)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_184() {
    AS3_ThunkFunc1_Method_68 = &StaticDispatchReceiver_142b1fc30::fl_display_DisplayObjectContainer_areInaccessibleObjectsUnderPoint;
}
}   // namespace f4m_142b1fc30

// @f4 0x142b1fc50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,9,bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Method   as3_obj_display_displayobjectcontainer.cpp:81
namespace f4m_142b1fc60 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObjectContainer_contains();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_69)();

// stores a pointer to member
void init_Method_185()
{
    AS3_ThunkFunc1_Method_69 = &PmfOwner::fl_display_DisplayObjectContainer_contains;
}
}   // namespace f4m_142b1fc60

// @f4 0x142b1fc80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Di   as3_obj_display_displayobjectcontainer.cpp:82
namespace f4m_142b1fc90 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObjectContainer_getChildAt();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_19)();

// stores a pointer to member
void init_Method_186()
{
    AS3_ThunkFunc1_Method_19 = &PmfOwner::fl_display_DisplayObjectContainer_getChildAt;
}
}   // namespace f4m_142b1fc90

// @f4 0x142b1fcb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Di   as3_obj_display_displayobjectcontainer.cpp:83
namespace f4m_142b1fcc0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObjectContainer_getChildByName();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_22)();

// stores a pointer to member
void init_Method_187()
{
    AS3_ThunkFunc1_Method_22 = &PmfOwner::fl_display_DisplayObjectContainer_getChildByName;
}
}   // namespace f4m_142b1fcc0

// @f4 0x142b1fce0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,12,long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::Metho   as3_obj_display_displayobjectcontainer.cpp:84
namespace f4m_142b1fcf0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObjectContainer_getChildIndex();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_70)();

// stores a pointer to member
void init_Method_188()
{
    AS3_ThunkFunc1_Method_70 = &PmfOwner::fl_display_DisplayObjectContainer_getChildIndex;
}
}   // namespace f4m_142b1fcf0

// @f4 0x142b1fd10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,13,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,Sca   as3_obj_display_displayobjectcontainer.cpp:85
namespace f4m_142b1fd20 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObjectContainer_getObjectsUnderPoint();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_71)();

// stores a pointer to member
void init_Method_189()
{
    AS3_ThunkFunc1_Method_71 = &PmfOwner::fl_display_DisplayObjectContainer_getObjectsUnderPoint;
}
}   // namespace f4m_142b1fd20

// @f4 0x142b1fd40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,15,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Di   as3_obj_display_displayobjectcontainer.cpp:87
namespace f4m_142b1fd50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_DisplayObjectContainer_removeChildAt();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_72)();

// stores a pointer to member
void init_Method_190()
{
    AS3_ThunkFunc1_Method_72 = &PmfOwner::fl_display_DisplayObjectContainer_removeChildAt;
}
}   // namespace f4m_142b1fd50

// @f4 0x142b1fd70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Graphics,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object   as3_obj_display_graphics.cpp:91
namespace f4m_142b1fd80 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_Graphics_drawGraphicsData();
};

extern void (Handler::*AS3_ThunkFunc1_Method_73)();

void init_Method_191()
{
    AS3_ThunkFunc1_Method_73 = &Handler::fl_display_Graphics_drawGraphicsData;
}
}   // namespace f4m_142b1fd80

// @f4 0x142b1fda0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_graphicspath.cpp:40
namespace f4m_142b1fdb0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_GraphicsPath_windingSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_74)();

// stores a pointer to member
void init_Method_192()
{
    AS3_ThunkFunc1_Method_74 = &PmfOwner::fl_display_GraphicsPath_windingSet;
}
}   // namespace f4m_142b1fdb0

// @f4 0x142b1fdd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method'   as3_obj_display_interactiveobject.cpp:45
namespace f4m_142b1fde0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_InteractiveObject_contextMenuSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_75)();

// stores a pointer to member
void init_Method_193()
{
    AS3_ThunkFunc1_Method_75 = &PmfOwner::fl_display_InteractiveObject_contextMenuSet;
}
}   // namespace f4m_142b1fde0

// @f4 0x142b1fe00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,3,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_interactiveobject.cpp:47
namespace f4m_142b1fe10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_InteractiveObject_doubleClickEnabledSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method)();

// stores a pointer to member
void init_Method_194()
{
    AS3_ThunkFunc1_Method = &PmfOwner::fl_display_InteractiveObject_doubleClickEnabledSet;
}
}   // namespace f4m_142b1fe10

// @f4 0x142b1fe30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method'   as3_obj_display_interactiveobject.cpp:49
namespace f4m_142b1fe40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_InteractiveObject_focusRectSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_76)();

// stores a pointer to member
void init_Method_195()
{
    AS3_ThunkFunc1_Method_76 = &PmfOwner::fl_display_InteractiveObject_focusRectSet;
}
}   // namespace f4m_142b1fe40

// @f4 0x142b1fe60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,7,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_interactiveobject.cpp:51
namespace f4m_142b1fe70 {
struct StaticDispatchReceiver_142b1fe70State {};
struct StaticDispatchReceiver_142b1fe70Target {};
class StaticDispatchReceiver_142b1fe70 : public StaticDispatchReceiver_142b1fe70State, public StaticDispatchReceiver_142b1fe70Target {
public:
    void fl_display_InteractiveObject_mouseEnabledSet(void* event);
};

extern void (StaticDispatchReceiver_142b1fe70::*AS3_ThunkFunc1_Method_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_196() {
    AS3_ThunkFunc1_Method_8 = &StaticDispatchReceiver_142b1fe70::fl_display_InteractiveObject_mouseEnabledSet;
}
}   // namespace f4m_142b1fe70

// @f4 0x142b1fe90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,9,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_interactiveobject.cpp:53
namespace f4m_142b1fea0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_InteractiveObject_tabEnabledSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_14)();

// stores a pointer to member
void init_Method_197()
{
    AS3_ThunkFunc1_Method_14 = &PmfOwner::fl_display_InteractiveObject_tabEnabledSet;
}
}   // namespace f4m_142b1fea0

// @f4 0x142b1fec0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,11,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_display_interactiveobject.cpp:55
namespace f4m_142b1fed0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_InteractiveObject_tabIndexSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_16)();

// stores a pointer to member
void init_Method_198()
{
    AS3_ThunkFunc1_Method_16 = &PmfOwner::fl_display_InteractiveObject_tabIndexSet;
}
}   // namespace f4m_142b1fed0

// @f4 0x142b1fef0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Loader,6,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_loader.cpp:65
namespace f4m_142b1ff00 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void fl_display_Loader_unloadAndStop();
};

extern void (Handler::*AS3_ThunkFunc1_Method_42)();

void init_Method_199()
{
    AS3_ThunkFunc1_Method_42 = &Handler::fl_display_Loader_unloadAndStop;
}
}   // namespace f4m_142b1ff00

// @f4 0x142b1ff20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>,Scale   as3_obj_display_loaderinfo.cpp:537
namespace f4m_142b1ff30 {
struct StaticDispatchReceiver_142b1ff30State {};
struct StaticDispatchReceiver_142b1ff30Target {};
class StaticDispatchReceiver_142b1ff30 : public StaticDispatchReceiver_142b1ff30State, public StaticDispatchReceiver_142b1ff30Target {
public:
    void fl_display_LoaderInfo_getLoaderInfoByDefinition(void* event);
};

extern void (StaticDispatchReceiver_142b1ff30::*AS3_ThunkFunc1_Method_77)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_200() {
    AS3_ThunkFunc1_Method_77 = &StaticDispatchReceiver_142b1ff30::fl_display_LoaderInfo_getLoaderInfoByDefinition;
}
}   // namespace f4m_142b1ff30

// @f4 0x142b1ff50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_display_loaderinfo.cpp:73
namespace f4m_142b1ff60 {
struct StaticDispatchReceiver_142b1ff60State {};
struct StaticDispatchReceiver_142b1ff60Target {};
class StaticDispatchReceiver_142b1ff60 : public StaticDispatchReceiver_142b1ff60State, public StaticDispatchReceiver_142b1ff60Target {
public:
    void fl_display_LoaderInfo_childSandboxBridgeSet(void* event);
};

extern void (StaticDispatchReceiver_142b1ff60::*AS3_ThunkFunc1_Method_78)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_201() {
    AS3_ThunkFunc1_Method_78 = &StaticDispatchReceiver_142b1ff60::fl_display_LoaderInfo_childSandboxBridgeSet;
}
}   // namespace f4m_142b1ff60

// @f4 0x142b1ff80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,17,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_display_loaderinfo.cpp:83
namespace f4m_142b1ff90 {
struct StaticDispatchReceiver_142b1ff90State {};
struct StaticDispatchReceiver_142b1ff90Target {};
class StaticDispatchReceiver_142b1ff90 : public StaticDispatchReceiver_142b1ff90State, public StaticDispatchReceiver_142b1ff90Target {
public:
    void fl_display_LoaderInfo_parentSandboxBridgeSet(void* event);
};

extern void (StaticDispatchReceiver_142b1ff90::*AS3_ThunkFunc1_Method_79)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_202() {
    AS3_ThunkFunc1_Method_79 = &StaticDispatchReceiver_142b1ff90::fl_display_LoaderInfo_parentSandboxBridgeSet;
}
}   // namespace f4m_142b1ff90

// @f4 0x142b1ffb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,6,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_movieclip.cpp:88
namespace f4m_142b1ffc0 {
struct StaticDispatchReceiver_142b1ffc0State {};
struct StaticDispatchReceiver_142b1ffc0Target {};
class StaticDispatchReceiver_142b1ffc0 : public StaticDispatchReceiver_142b1ffc0State, public StaticDispatchReceiver_142b1ffc0Target {
public:
    void fl_display_MovieClip_enabledSet(void* event);
};

extern void (StaticDispatchReceiver_142b1ffc0::*AS3_ThunkFunc1_Method_30)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_203() {
    AS3_ThunkFunc1_Method_30 = &StaticDispatchReceiver_142b1ffc0::fl_display_MovieClip_enabledSet;
}
}   // namespace f4m_142b1ffc0

// @f4 0x142b1ffe0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,11,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_movieclip.cpp:93
namespace f4m_142b1fff0 {
struct StaticDispatchReceiver_142b1fff0State {};
struct StaticDispatchReceiver_142b1fff0Target {};
class StaticDispatchReceiver_142b1fff0 : public StaticDispatchReceiver_142b1fff0State, public StaticDispatchReceiver_142b1fff0Target {
public:
    void fl_display_MovieClip_trackAsMenuSet(void* event);
};

extern void (StaticDispatchReceiver_142b1fff0::*AS3_ThunkFunc1_Method_38)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_204() {
    AS3_ThunkFunc1_Method_38 = &StaticDispatchReceiver_142b1fff0::fl_display_MovieClip_trackAsMenuSet;
}
}   // namespace f4m_142b1fff0

// @f4 0x142b20010
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Displ   as3_obj_display_simplebutton.cpp:53
namespace f4m_142b20020 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_SimpleButton_downStateSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_80)();

// stores a pointer to member
void init_Method_205()
{
    AS3_ThunkFunc1_Method_80 = &PmfOwner::fl_display_SimpleButton_downStateSet;
}
}   // namespace f4m_142b20020

// @f4 0x142b20040
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,3,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_simplebutton.cpp:55
namespace f4m_142b20050 {
struct CallbackBaseFirst142b20050 { int firstBase; };
struct CallbackBaseSecond142b20050 { int secondBase; };
class CallbackOwner142b20050 : public CallbackBaseFirst142b20050, public CallbackBaseSecond142b20050 {
public:
    void fl_display_SimpleButton_enabledSet();
};
extern void (CallbackOwner142b20050::*AS3_ThunkFunc1_Method_23)();

void init_Method_206()
{
    AS3_ThunkFunc1_Method_23 = &CallbackOwner142b20050::fl_display_SimpleButton_enabledSet;
}
}   // namespace f4m_142b20050

// @f4 0x142b20070
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Displ   as3_obj_display_simplebutton.cpp:57
namespace f4m_142b20080 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_SimpleButton_hitTestStateSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_81)();

// stores a pointer to member
void init_Method_207()
{
    AS3_ThunkFunc1_Method_81 = &PmfOwner::fl_display_SimpleButton_hitTestStateSet;
}
}   // namespace f4m_142b20080

// @f4 0x142b200a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Displ   as3_obj_display_simplebutton.cpp:59
namespace f4m_142b200b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_SimpleButton_overStateSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_82)();

// stores a pointer to member
void init_Method_208()
{
    AS3_ThunkFunc1_Method_82 = &PmfOwner::fl_display_SimpleButton_overStateSet;
}
}   // namespace f4m_142b200b0

// @f4 0x142b200d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_media::SoundTr   as3_obj_display_simplebutton.cpp:61
namespace f4m_142b200e0 {
struct CallbackBaseFirst142b200e0 { int firstBase; };
struct CallbackBaseSecond142b200e0 { int secondBase; };
class CallbackOwner142b200e0 : public CallbackBaseFirst142b200e0, public CallbackBaseSecond142b200e0 {
public:
    void fl_display_SimpleButton_soundTransformSet();
};
extern void (CallbackOwner142b200e0::*AS3_ThunkFunc1_Method_83)();

void init_Method_209()
{
    AS3_ThunkFunc1_Method_83 = &CallbackOwner142b200e0::fl_display_SimpleButton_soundTransformSet;
}
}   // namespace f4m_142b200e0

// @f4 0x142b20100
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,11,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_simplebutton.cpp:63
namespace f4m_142b20110 {
struct CallbackBaseFirst142b20110 { int firstBase; };
struct CallbackBaseSecond142b20110 { int secondBase; };
class CallbackOwner142b20110 : public CallbackBaseFirst142b20110, public CallbackBaseSecond142b20110 {
public:
    void fl_display_SimpleButton_trackAsMenuSet();
};
extern void (CallbackOwner142b20110::*AS3_ThunkFunc1_Method_27)();

void init_Method_210()
{
    AS3_ThunkFunc1_Method_27 = &CallbackOwner142b20110::fl_display_SimpleButton_trackAsMenuSet;
}
}   // namespace f4m_142b20110

// @f4 0x142b20130
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,13,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Disp   as3_obj_display_simplebutton.cpp:65
namespace f4m_142b20140 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_SimpleButton_upStateSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_84)();

// stores a pointer to member
void init_Method_211()
{
    AS3_ThunkFunc1_Method_84 = &PmfOwner::fl_display_SimpleButton_upStateSet;
}
}   // namespace f4m_142b20140

// @f4 0x142b20160
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,15,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_simplebutton.cpp:67
namespace f4m_142b20170 {
struct CallbackBaseFirst142b20170 { int firstBase; };
struct CallbackBaseSecond142b20170 { int secondBase; };
class CallbackOwner142b20170 : public CallbackBaseFirst142b20170, public CallbackBaseSecond142b20170 {
public:
    void fl_display_SimpleButton_useHandCursorSet();
};
extern void (CallbackOwner142b20170::*AS3_ThunkFunc1_Method_33)();

void init_Method_212()
{
    AS3_ThunkFunc1_Method_33 = &CallbackOwner142b20170::fl_display_SimpleButton_useHandCursorSet;
}
}   // namespace f4m_142b20170

// @f4 0x142b20190
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,1,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_sprite.cpp:55
namespace f4m_142b201a0 {
struct CallbackBaseFirst142b201a0 { int firstBase; };
struct CallbackBaseSecond142b201a0 { int secondBase; };
class CallbackOwner142b201a0 : public CallbackBaseFirst142b201a0, public CallbackBaseSecond142b201a0 {
public:
    void fl_display_Sprite_buttonModeSet();
};
extern void (CallbackOwner142b201a0::*AS3_ThunkFunc1_Method_6)();

void init_Method_213()
{
    AS3_ThunkFunc1_Method_6 = &CallbackOwner142b201a0::fl_display_Sprite_buttonModeSet;
}
}   // namespace f4m_142b201a0

// @f4 0x142b201c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *>::   as3_obj_display_sprite.cpp:59
namespace f4m_142b201d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Sprite_hitAreaSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_85)();

// stores a pointer to member
void init_Method_214()
{
    AS3_ThunkFunc1_Method_85 = &PmfOwner::fl_display_Sprite_hitAreaSet;
}
}   // namespace f4m_142b201d0

// @f4 0x142b201f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_media::SoundTransfor   as3_obj_display_sprite.cpp:61
namespace f4m_142b20200 {
struct CallbackBaseFirst142b20200 { int firstBase; };
struct CallbackBaseSecond142b20200 { int secondBase; };
class CallbackOwner142b20200 : public CallbackBaseFirst142b20200, public CallbackBaseSecond142b20200 {
public:
    void fl_display_Sprite_soundTransformSet();
};
extern void (CallbackOwner142b20200::*AS3_ThunkFunc1_Method_86)();

void init_Method_215()
{
    AS3_ThunkFunc1_Method_86 = &CallbackOwner142b20200::fl_display_Sprite_soundTransformSet;
}
}   // namespace f4m_142b20200

// @f4 0x142b20220
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,9,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_sprite.cpp:63
namespace f4m_142b20230 {
struct CallbackBaseFirst142b20230 { int firstBase; };
struct CallbackBaseSecond142b20230 { int secondBase; };
class CallbackOwner142b20230 : public CallbackBaseFirst142b20230, public CallbackBaseSecond142b20230 {
public:
    void fl_display_Sprite_useHandCursorSet();
};
extern void (CallbackOwner142b20230::*AS3_ThunkFunc1_Method_20)();

void init_Method_216()
{
    AS3_ThunkFunc1_Method_20 = &CallbackOwner142b20230::fl_display_Sprite_useHandCursorSet;
}
}   // namespace f4m_142b20230

// @f4 0x142b20250
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,13,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_display_sprite.cpp:67
namespace f4m_142b20260 {
struct CallbackBaseFirst142b20260 { int firstBase; };
struct CallbackBaseSecond142b20260 { int secondBase; };
class CallbackOwner142b20260 : public CallbackBaseFirst142b20260, public CallbackBaseSecond142b20260 {
public:
    void fl_display_Sprite_stopTouchDrag();
};
extern void (CallbackOwner142b20260::*AS3_ThunkFunc1_Method_26)();

void init_Method_217()
{
    AS3_ThunkFunc1_Method_26 = &CallbackOwner142b20260::fl_display_Sprite_stopTouchDrag;
}
}   // namespace f4m_142b20260

// @f4 0x142b20280
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_stage.cpp:93
namespace f4m_142b20290 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_alignSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_87)();

// stores a pointer to member
void init_Method_218()
{
    AS3_ThunkFunc1_Method_87 = &PmfOwner::fl_display_Stage_alignSet;
}
}   // namespace f4m_142b20290

// @f4 0x142b202b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_stage.cpp:97
namespace f4m_142b202c0 {
struct CallbackBaseFirst142b202c0 { int firstBase; };
struct CallbackBaseSecond142b202c0 { int secondBase; };
class CallbackOwner142b202c0 : public CallbackBaseFirst142b202c0, public CallbackBaseSecond142b202c0 {
public:
    void fl_display_Stage_displayStateSet();
};
extern void (CallbackOwner142b202c0::*AS3_ThunkFunc1_Method_88)();

void init_Method_219()
{
    AS3_ThunkFunc1_Method_88 = &CallbackOwner142b202c0::fl_display_Stage_displayStateSet;
}
}   // namespace f4m_142b202c0

// @f4 0x142b202e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::InteractiveO   as3_obj_display_stage.cpp:99
namespace f4m_142b202f0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_focusSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_89)();

// stores a pointer to member
void init_Method_220()
{
    AS3_ThunkFunc1_Method_89 = &PmfOwner::fl_display_Stage_focusSet;
}
}   // namespace f4m_142b202f0

// @f4 0x142b20310
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,9,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_stage.cpp:101
namespace f4m_142b20320 {
struct CallbackBaseFirst142b20320 { int firstBase; };
struct CallbackBaseSecond142b20320 { int secondBase; };
class CallbackOwner142b20320 : public CallbackBaseFirst142b20320, public CallbackBaseSecond142b20320 {
public:
    void fl_display_Stage_frameRateSet();
};
extern void (CallbackOwner142b20320::*AS3_ThunkFunc1_Method_11)();

void init_Method_221()
{
    AS3_ThunkFunc1_Method_11 = &CallbackOwner142b20320::fl_display_Stage_frameRateSet;
}
}   // namespace f4m_142b20320

// @f4 0x142b20340
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,17,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_stage.cpp:109
namespace f4m_142b20350 {
struct CallbackBaseFirst142b20350 { int firstBase; };
struct CallbackBaseSecond142b20350 { int secondBase; };
class CallbackOwner142b20350 : public CallbackBaseFirst142b20350, public CallbackBaseSecond142b20350 {
public:
    void fl_display_Stage_mouseChildrenSet();
};
extern void (CallbackOwner142b20350::*AS3_ThunkFunc1_Method_24)();

void init_Method_222()
{
    AS3_ThunkFunc1_Method_24 = &CallbackOwner142b20350::fl_display_Stage_mouseChildrenSet;
}
}   // namespace f4m_142b20350

// @f4 0x142b20370
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,22,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_stage.cpp:114
namespace f4m_142b20380 {
struct CallbackBaseFirst142b20380 { int firstBase; };
struct CallbackBaseSecond142b20380 { int secondBase; };
class CallbackOwner142b20380 : public CallbackBaseFirst142b20380, public CallbackBaseSecond142b20380 {
public:
    void fl_display_Stage_qualitySet();
};
extern void (CallbackOwner142b20380::*AS3_ThunkFunc1_Method_90)();

void init_Method_223()
{
    AS3_ThunkFunc1_Method_90 = &CallbackOwner142b20380::fl_display_Stage_qualitySet;
}
}   // namespace f4m_142b20380

// @f4 0x142b203a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,24,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_stage.cpp:116
namespace f4m_142b203b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_display_Stage_scaleModeSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_91)();

// stores a pointer to member
void init_Method_224()
{
    AS3_ThunkFunc1_Method_91 = &PmfOwner::fl_display_Stage_scaleModeSet;
}
}   // namespace f4m_142b203b0

// @f4 0x142b203d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,26,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_stage.cpp:118
namespace f4m_142b203e0 {
struct CallbackBaseFirst142b203e0 { int firstBase; };
struct CallbackBaseSecond142b203e0 { int secondBase; };
class CallbackOwner142b203e0 : public CallbackBaseFirst142b203e0, public CallbackBaseSecond142b203e0 {
public:
    void fl_display_Stage_showDefaultContextMenuSet();
};
extern void (CallbackOwner142b203e0::*AS3_ThunkFunc1_Method_29)();

void init_Method_225()
{
    AS3_ThunkFunc1_Method_29 = &CallbackOwner142b203e0::fl_display_Stage_showDefaultContextMenuSet;
}
}   // namespace f4m_142b203e0

// @f4 0x142b20400
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,28,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_stage.cpp:120
namespace f4m_142b20410 {
struct CallbackBaseFirst142b20410 { int firstBase; };
struct CallbackBaseSecond142b20410 { int secondBase; };
class CallbackOwner142b20410 : public CallbackBaseFirst142b20410, public CallbackBaseSecond142b20410 {
public:
    void fl_display_Stage_stageFocusRectSet();
};
extern void (CallbackOwner142b20410::*AS3_ThunkFunc1_Method_32)();

void init_Method_226()
{
    AS3_ThunkFunc1_Method_32 = &CallbackOwner142b20410::fl_display_Stage_stageFocusRectSet;
}
}   // namespace f4m_142b20410

// @f4 0x142b20430
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,30,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_display_stage.cpp:122
namespace f4m_142b20440 {
struct CallbackBaseFirst142b20440 { int firstBase; };
struct CallbackBaseSecond142b20440 { int secondBase; };
class CallbackOwner142b20440 : public CallbackBaseFirst142b20440, public CallbackBaseSecond142b20440 {
public:
    void fl_display_Stage_stageHeightSet();
};
extern void (CallbackOwner142b20440::*AS3_ThunkFunc1_Method_35)();

void init_Method_227()
{
    AS3_ThunkFunc1_Method_35 = &CallbackOwner142b20440::fl_display_Stage_stageHeightSet;
}
}   // namespace f4m_142b20440

// @f4 0x142b20460
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,32,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_display_stage.cpp:124
namespace f4m_142b20470 {
struct CallbackBaseFirst142b20470 { int firstBase; };
struct CallbackBaseSecond142b20470 { int secondBase; };
class CallbackOwner142b20470 : public CallbackBaseFirst142b20470, public CallbackBaseSecond142b20470 {
public:
    void fl_display_Stage_stageWidthSet();
};
extern void (CallbackOwner142b20470::*AS3_ThunkFunc1_Method_37)();

void init_Method_228()
{
    AS3_ThunkFunc1_Method_37 = &CallbackOwner142b20470::fl_display_Stage_stageWidthSet;
}
}   // namespace f4m_142b20470

// @f4 0x142b20490
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,34,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_display_stage.cpp:126
namespace f4m_142b204a0 {
struct CallbackBaseFirst142b204a0 { int firstBase; };
struct CallbackBaseSecond142b204a0 { int secondBase; };
class CallbackOwner142b204a0 : public CallbackBaseFirst142b204a0, public CallbackBaseSecond142b204a0 {
public:
    void fl_display_Stage_tabChildrenSet();
};
extern void (CallbackOwner142b204a0::*AS3_ThunkFunc1_Method_39)();

void init_Method_229()
{
    AS3_ThunkFunc1_Method_39 = &CallbackOwner142b204a0::fl_display_Stage_tabChildrenSet;
}
}   // namespace f4m_142b204a0

// @f4 0x142b204c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,37,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_stage.cpp:129
namespace f4m_142b204d0 {
struct CallbackBaseFirst142b204d0 { int firstBase; };
struct CallbackBaseSecond142b204d0 { int secondBase; };
class CallbackOwner142b204d0 : public CallbackBaseFirst142b204d0, public CallbackBaseSecond142b204d0 {
public:
    void fl_display_Stage_widthSet();
};
extern void (CallbackOwner142b204d0::*AS3_ThunkFunc1_Method_43)();

void init_Method_230()
{
    AS3_ThunkFunc1_Method_43 = &CallbackOwner142b204d0::fl_display_Stage_widthSet;
}
}   // namespace f4m_142b204d0

// @f4 0x142b204f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,38,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scal   as3_obj_display_stage.cpp:130
namespace f4m_142b20500 {
struct CallbackBaseFirst142b20500 { int firstBase; };
struct CallbackBaseSecond142b20500 { int secondBase; };
class CallbackOwner142b20500 : public CallbackBaseFirst142b20500, public CallbackBaseSecond142b20500 {
public:
    void fl_display_Stage_addChild_2();
};
extern void (CallbackOwner142b20500::*AS3_ThunkFunc1_Method_92)();

void init_Method_231()
{
    AS3_ThunkFunc1_Method_92 = &CallbackOwner142b20500::fl_display_Stage_addChild_2;
}
}   // namespace f4m_142b20500

// @f4 0x142b20520
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,42,bool,Scaleform::GFx::AS3::Instances::fl_events::Event *>::Method''   as3_obj_display_stage.cpp:134
namespace f4m_142b20530 {
struct CallbackBaseFirst142b20530 { int firstBase; };
struct CallbackBaseSecond142b20530 { int secondBase; };
class CallbackOwner142b20530 : public CallbackBaseFirst142b20530, public CallbackBaseSecond142b20530 {
public:
    void fl_display_Stage_dispatchEvent();
};
extern void (CallbackOwner142b20530::*AS3_ThunkFunc1_Method_93)();

void init_Method_232()
{
    AS3_ThunkFunc1_Method_93 = &CallbackOwner142b20530::fl_display_Stage_dispatchEvent;
}
}   // namespace f4m_142b20530

// @f4 0x142b20550
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,43,bool,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_stage.cpp:135
namespace f4m_142b20560 {
struct CallbackBaseFirst142b20560 { int firstBase; };
struct CallbackBaseSecond142b20560 { int secondBase; };
class CallbackOwner142b20560 : public CallbackBaseFirst142b20560, public CallbackBaseSecond142b20560 {
public:
    void fl_display_Stage_hasEventListener();
};
extern void (CallbackOwner142b20560::*AS3_ThunkFunc1_Method_94)();

void init_Method_233()
{
    AS3_ThunkFunc1_Method_94 = &CallbackOwner142b20560::fl_display_Stage_hasEventListener;
}
}   // namespace f4m_142b20560

// @f4 0x142b20580
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,46,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,long   as3_obj_display_stage.cpp:138
namespace f4m_142b20590 {
struct CallbackBaseFirst142b20590 { int firstBase; };
struct CallbackBaseSecond142b20590 { int secondBase; };
class CallbackOwner142b20590 : public CallbackBaseFirst142b20590, public CallbackBaseSecond142b20590 {
public:
    void fl_display_Stage_removeChildAt_2();
};
extern void (CallbackOwner142b20590::*AS3_ThunkFunc1_Method_3)();

void init_Method_234()
{
    AS3_ThunkFunc1_Method_3 = &CallbackOwner142b20590::fl_display_Stage_removeChildAt_2;
}
}   // namespace f4m_142b20590

// @f4 0x142b205b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,49,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_stage.cpp:141
namespace f4m_142b205c0 {
struct CallbackBaseFirst142b205c0 { int firstBase; };
struct CallbackBaseSecond142b205c0 { int secondBase; };
class CallbackOwner142b205c0 : public CallbackBaseFirst142b205c0, public CallbackBaseSecond142b205c0 {
public:
    void fl_display_Stage_setOrientation();
};
extern void (CallbackOwner142b205c0::*AS3_ThunkFunc1_Method_95)();

void init_Method_235()
{
    AS3_ThunkFunc1_Method_95 = &CallbackOwner142b205c0::fl_display_Stage_setOrientation;
}
}   // namespace f4m_142b205c0

// @f4 0x142b205e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,51,bool,Scaleform::GFx::ASString const &>::Method''   as3_obj_display_stage.cpp:143
namespace f4m_142b205f0 {
struct CallbackBaseFirst142b205f0 { int firstBase; };
struct CallbackBaseSecond142b205f0 { int secondBase; };
class CallbackOwner142b205f0 : public CallbackBaseFirst142b205f0, public CallbackBaseSecond142b205f0 {
public:
    void fl_display_Stage_willTrigger();
};
extern void (CallbackOwner142b205f0::*AS3_ThunkFunc1_Method_96)();

void init_Method_236()
{
    AS3_ThunkFunc1_Method_96 = &CallbackOwner142b205f0::fl_display_Stage_willTrigger;
}
}   // namespace f4m_142b205f0

// @f4 0x142b20610
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,12,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::   as3_obj_display_stage.cpp:104
namespace f4m_142b20620 {
struct CallbackBaseFirst142b20620 { int firstBase; };
struct CallbackBaseSecond142b20620 { int secondBase; };
class CallbackOwner142b20620 : public CallbackBaseFirst142b20620, public CallbackBaseSecond142b20620 {
public:
    void fl_display_Stage_fullScreenSourceRectSet();
};
extern void (CallbackOwner142b20620::*AS3_ThunkFunc1_Method_97)();

void init_Method_237()
{
    AS3_ThunkFunc1_Method_97 = &CallbackOwner142b20620::fl_display_Stage_fullScreenSourceRectSet;
}
}   // namespace f4m_142b20620

// @f4 0x142b20640
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,15,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_display_stage.cpp:107
namespace f4m_142b20650 {
struct CallbackBaseFirst142b20650 { int firstBase; };
struct CallbackBaseSecond142b20650 { int secondBase; };
class CallbackOwner142b20650 : public CallbackBaseFirst142b20650, public CallbackBaseSecond142b20650 {
public:
    void fl_display_Stage_heightSet();
};
extern void (CallbackOwner142b20650::*AS3_ThunkFunc1_Method_21)();

void init_Method_238()
{
    AS3_ThunkFunc1_Method_21 = &CallbackOwner142b20650::fl_display_Stage_heightSet;
}
}   // namespace f4m_142b20650

// @f4 0x142b20670
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,6,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle    as3_obj_display_bitmapdata.cpp:182
namespace f4m_142b20680 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_colorTransform();
};

extern void (Handler::*AS3_ThunkFunc2_Method_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_239()
{
    AS3_ThunkFunc2_Method_2 = &Handler::fl_display_BitmapData_colorTransform;
}
}   // namespace f4m_142b20680

// @f4 0x142b206a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,16,unsigned long,long,long>::Method''   as3_obj_display_bitmapdata.cpp:192
namespace f4m_142b206b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_getPixel();
};

extern void (Handler::*AS3_ThunkFunc2_Method_30)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_240()
{
    AS3_ThunkFunc2_Method_30 = &Handler::fl_display_BitmapData_getPixel;
}
}   // namespace f4m_142b206b0

// @f4 0x142b206d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,17,unsigned long,long,long>::Method''   as3_obj_display_bitmapdata.cpp:193
namespace f4m_142b206e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_getPixel32();
};

extern void (Handler::*AS3_ThunkFunc2_Method_31)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_241()
{
    AS3_ThunkFunc2_Method_31 = &Handler::fl_display_BitmapData_getPixel32;
}
}   // namespace f4m_142b206e0

// @f4 0x142b20700
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,23,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method'   as3_obj_display_bitmapdata.cpp:199
namespace f4m_142b20710 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_merge();
};

extern void (Handler::*AS3_ThunkFunc2_Method_10)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_242()
{
    AS3_ThunkFunc2_Method_10 = &Handler::fl_display_BitmapData_merge;
}
}   // namespace f4m_142b20710

// @f4 0x142b20730
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,25,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method'   as3_obj_display_bitmapdata.cpp:201
namespace f4m_142b20740 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_paletteMap();
};

extern void (Handler::*AS3_ThunkFunc2_Method_13)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_243()
{
    AS3_ThunkFunc2_Method_13 = &Handler::fl_display_BitmapData_paletteMap;
}
}   // namespace f4m_142b20740

// @f4 0x142b20760
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,26,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method'   as3_obj_display_bitmapdata.cpp:202
namespace f4m_142b20770 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_perlinNoise();
};

extern void (Handler::*AS3_ThunkFunc2_Method_15)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_244()
{
    AS3_ThunkFunc2_Method_15 = &Handler::fl_display_BitmapData_perlinNoise;
}
}   // namespace f4m_142b20770

// @f4 0x142b20790
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,28,Scaleform::GFx::AS3::Value const ,long,long>::Method''   as3_obj_display_bitmapdata.cpp:204
namespace f4m_142b207a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_scroll();
};

extern void (Handler::*AS3_ThunkFunc2_Method_21)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_245()
{
    AS3_ThunkFunc2_Method_21 = &Handler::fl_display_BitmapData_scroll;
}
}   // namespace f4m_142b207a0

// @f4 0x142b207c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,31,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle   as3_obj_display_bitmapdata.cpp:207
namespace f4m_142b207d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_setPixels();
};

extern void (Handler::*AS3_ThunkFunc2_Method_24)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_246()
{
    AS3_ThunkFunc2_Method_24 = &Handler::fl_display_BitmapData_setPixels;
}
}   // namespace f4m_142b207d0

// @f4 0x142b207f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,32,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle   as3_obj_display_bitmapdata.cpp:208
namespace f4m_142b20800 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_setVector();
};

extern void (Handler::*AS3_ThunkFunc2_Method_26)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_247()
{
    AS3_ThunkFunc2_Method_26 = &Handler::fl_display_BitmapData_setVector;
}
}   // namespace f4m_142b20800

// @f4 0x142b20820
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,33,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method'   as3_obj_display_bitmapdata.cpp:209
namespace f4m_142b20830 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_threshold();
};

extern void (Handler::*AS3_ThunkFunc2_Method_28)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_248()
{
    AS3_ThunkFunc2_Method_28 = &Handler::fl_display_BitmapData_threshold;
}
}   // namespace f4m_142b20830

// @f4 0x142b20850
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,12,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle   as3_obj_display_bitmapdata.cpp:188
namespace f4m_142b20860 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_fillRect();
};

extern void (Handler::*AS3_ThunkFunc2_Method_32)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_249()
{
    AS3_ThunkFunc2_Method_32 = &Handler::fl_display_BitmapData_fillRect;
}
}   // namespace f4m_142b20860

// @f4 0x142b20880
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scalef   as3_obj_display_bitmapdata.cpp:190
namespace f4m_142b20890 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_generateFilterRect();
};

extern void (Handler::*AS3_ThunkFunc2_Method_33)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_250()
{
    AS3_ThunkFunc2_Method_33 = &Handler::fl_display_BitmapData_generateFilterRect;
}
}   // namespace f4m_142b20890

// @f4 0x142b208b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,7,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Dis   as3_obj_display_displayobjectcontainer.cpp:79
namespace f4m_142b208c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_DisplayObjectContainer_addChildAt();
};

extern void (Handler::*AS3_ThunkFunc2_Method_34)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_251()
{
    AS3_ThunkFunc2_Method_34 = &Handler::fl_display_DisplayObjectContainer_addChildAt;
}
}   // namespace f4m_142b208c0

// @f4 0x142b208e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,16,Scaleform::GFx::AS3::Value const ,long,long>::Method''   as3_obj_display_displayobjectcontainer.cpp:88
namespace f4m_142b208f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_DisplayObjectContainer_removeChildren();
};

extern void (Handler::*AS3_ThunkFunc2_Method_5)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_252()
{
    AS3_ThunkFunc2_Method_5 = &Handler::fl_display_DisplayObjectContainer_removeChildren;
}
}   // namespace f4m_142b208f0

// @f4 0x142b20910
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,17,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_dis   as3_obj_display_displayobjectcontainer.cpp:89
namespace f4m_142b20920 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_DisplayObjectContainer_setChildIndex();
};

extern void (Handler::*AS3_ThunkFunc2_Method_35)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_253()
{
    AS3_ThunkFunc2_Method_35 = &Handler::fl_display_DisplayObjectContainer_setChildIndex;
}
}   // namespace f4m_142b20920

// @f4 0x142b20940
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,18,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_dis   as3_obj_display_displayobjectcontainer.cpp:90
namespace f4m_142b20950 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_DisplayObjectContainer_swapChildren();
};

extern void (Handler::*AS3_ThunkFunc2_Method_7)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_254()
{
    AS3_ThunkFunc2_Method_7 = &Handler::fl_display_DisplayObjectContainer_swapChildren;
}
}   // namespace f4m_142b20950

// @f4 0x142b20970
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,19,Scaleform::GFx::AS3::Value const ,long,long>::Method''   as3_obj_display_displayobjectcontainer.cpp:91
namespace f4m_142b20980 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_DisplayObjectContainer_swapChildrenAt();
};

extern void (Handler::*AS3_ThunkFunc2_Method_9)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_255()
{
    AS3_ThunkFunc2_Method_9 = &Handler::fl_display_DisplayObjectContainer_swapChildrenAt;
}
}   // namespace f4m_142b20980

// @f4 0x142b209a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,14,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const   as3_obj_display_displayobjectcontainer.cpp:86
namespace f4m_142b209b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_DisplayObjectContainer_removeChild();
};

extern void (Handler::*AS3_ThunkFunc2_Method_4)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_256()
{
    AS3_ThunkFunc2_Method_4 = &Handler::fl_display_DisplayObjectContainer_removeChild;
}
}   // namespace f4m_142b209b0

// @f4 0x142b209d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,1,Scaleform::GFx::AS3::Value const ,unsigned long,double>::Method''   as3_obj_display_graphics.cpp:85
namespace f4m_142b209e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_beginFill();
};

extern void (Handler::*AS3_ThunkFunc2_Method_6)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_257()
{
    AS3_ThunkFunc2_Method_6 = &Handler::fl_display_Graphics_beginFill;
}
}   // namespace f4m_142b209e0

// @f4 0x142b20a00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,2,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_display_graphics.cpp:86
namespace f4m_142b20a10 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_beginGradientFill();
};

extern void (Handler::*AS3_ThunkFunc2_Method_8)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_258()
{
    AS3_ThunkFunc2_Method_8 = &Handler::fl_display_Graphics_beginGradientFill;
}
}   // namespace f4m_142b20a10

// @f4 0x142b20a30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,16,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_display_graphics.cpp:100
namespace f4m_142b20a40 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_moveTo();
};

extern void (Handler::*AS3_ThunkFunc2_Method_27)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_259()
{
    AS3_ThunkFunc2_Method_27 = &Handler::fl_display_Graphics_moveTo;
}
}   // namespace f4m_142b20a40

// @f4 0x142b20a60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,11,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_display_graphics.cpp:95
namespace f4m_142b20a70 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_drawRoundRectComplex();
};

extern void (Handler::*AS3_ThunkFunc2_Method_19)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_260()
{
    AS3_ThunkFunc2_Method_19 = &Handler::fl_display_Graphics_drawRoundRectComplex;
}
}   // namespace f4m_142b20a70

// @f4 0x142b20a90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_display_graphics.cpp:97
namespace f4m_142b20aa0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_lineGradientStyle();
};

extern void (Handler::*AS3_ThunkFunc2_Method_22)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_261()
{
    AS3_ThunkFunc2_Method_22 = &Handler::fl_display_Graphics_lineGradientStyle;
}
}   // namespace f4m_142b20aa0

// @f4 0x142b20ac0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,14,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_display_graphics.cpp:98
namespace f4m_142b20ad0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_lineStyle();
};

extern void (Handler::*AS3_ThunkFunc2_Method_23)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_262()
{
    AS3_ThunkFunc2_Method_23 = &Handler::fl_display_Graphics_lineStyle;
}
}   // namespace f4m_142b20ad0

// @f4 0x142b20af0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,15,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_display_graphics.cpp:99
namespace f4m_142b20b00 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_lineTo();
};

extern void (Handler::*AS3_ThunkFunc2_Method_25)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_263()
{
    AS3_ThunkFunc2_Method_25 = &Handler::fl_display_Graphics_lineTo;
}
}   // namespace f4m_142b20b00

// @f4 0x142b20b20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,4,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_display_graphicspath.cpp:43
namespace f4m_142b20b30 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_GraphicsPath_lineTo();
};

extern void (Handler::*AS3_ThunkFunc2_Method_11)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_264()
{
    AS3_ThunkFunc2_Method_11 = &Handler::fl_display_GraphicsPath_lineTo;
}
}   // namespace f4m_142b20b30

// @f4 0x142b20b50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,5,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_display_graphicspath.cpp:44
namespace f4m_142b20b60 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_GraphicsPath_moveTo();
};

extern void (Handler::*AS3_ThunkFunc2_Method_12)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_265()
{
    AS3_ThunkFunc2_Method_12 = &Handler::fl_display_GraphicsPath_moveTo;
}
}   // namespace f4m_142b20b60

// @f4 0x142b20b80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,6,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_display_graphicspath.cpp:45
namespace f4m_142b20b90 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_GraphicsPath_wideLineTo();
};

extern void (Handler::*AS3_ThunkFunc2_Method_14)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_266()
{
    AS3_ThunkFunc2_Method_14 = &Handler::fl_display_GraphicsPath_wideLineTo;
}
}   // namespace f4m_142b20b90

// @f4 0x142b20bb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,7,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_display_graphicspath.cpp:46
namespace f4m_142b20bc0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_GraphicsPath_wideMoveTo();
};

extern void (Handler::*AS3_ThunkFunc2_Method_16)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_267()
{
    AS3_ThunkFunc2_Method_16 = &Handler::fl_display_GraphicsPath_wideMoveTo;
}
}   // namespace f4m_142b20bc0

// @f4 0x142b20be0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Loader,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::URLRequest *,Sc   as3_obj_display_loader.cpp:62
namespace f4m_142b20bf0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Loader_load();
};

extern void (Handler::*AS3_ThunkFunc2_Method_18)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_268()
{
    AS3_ThunkFunc2_Method_18 = &Handler::fl_display_Loader_load;
}
}   // namespace f4m_142b20bf0

// @f4 0x142b20c10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Loader,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *,S   as3_obj_display_loader.cpp:63
namespace f4m_142b20c20 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Loader_loadBytes();
};

extern void (Handler::*AS3_ThunkFunc2_Method_20)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_269()
{
    AS3_ThunkFunc2_Method_20 = &Handler::fl_display_Loader_loadBytes;
}
}   // namespace f4m_142b20c20

// @f4 0x142b20c40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Method''   as3_obj_display_movieclip.cpp:94
namespace f4m_142b20c50 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_MovieClip_addFrameScript();
};

extern void (Handler::*AS3_ThunkFunc2_Method_17)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_270()
{
    AS3_ThunkFunc2_Method_17 = &Handler::fl_display_MovieClip_addFrameScript;
}
}   // namespace f4m_142b20c50

// @f4 0x142b20c70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,13,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::   as3_obj_display_movieclip.cpp:95
namespace f4m_142b20c80 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_MovieClip_gotoAndPlay();
};

extern void (Handler::*AS3_ThunkFunc2_Method_36)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_271()
{
    AS3_ThunkFunc2_Method_36 = &Handler::fl_display_MovieClip_gotoAndPlay;
}
}   // namespace f4m_142b20c80

// @f4 0x142b20ca0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,14,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::   as3_obj_display_movieclip.cpp:96
namespace f4m_142b20cb0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_MovieClip_gotoAndStop();
};

extern void (Handler::*AS3_ThunkFunc2_Method_37)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_272()
{
    AS3_ThunkFunc2_Method_37 = &Handler::fl_display_MovieClip_gotoAndStop;
}
}   // namespace f4m_142b20cb0

// @f4 0x142b20cd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Sprite,10,Scaleform::GFx::AS3::Value const ,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangl   as3_obj_display_sprite.cpp:64
namespace f4m_142b20ce0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Sprite_startDrag();
};

extern void (Handler::*AS3_ThunkFunc2_Method_38)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_273()
{
    AS3_ThunkFunc2_Method_38 = &Handler::fl_display_Sprite_startDrag;
}
}   // namespace f4m_142b20ce0

// @f4 0x142b20d00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,39,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scal   as3_obj_display_stage.cpp:131
namespace f4m_142b20d10 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Stage_addChildAt_3();
};

extern void (Handler::*AS3_ThunkFunc2_Method_39)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_274()
{
    AS3_ThunkFunc2_Method_39 = &Handler::fl_display_Stage_addChildAt_3;
}
}   // namespace f4m_142b20d10

// @f4 0x142b20d30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,41,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Interactive   as3_obj_display_stage.cpp:133
namespace f4m_142b20d40 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Stage_assignFocus();
};

extern void (Handler::*AS3_ThunkFunc2_Method_29)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_275()
{
    AS3_ThunkFunc2_Method_29 = &Handler::fl_display_Stage_assignFocus;
}
}   // namespace f4m_142b20d40

// @f4 0x142b20d60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,48,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObje   as3_obj_display_stage.cpp:140
namespace f4m_142b20d70 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Stage_setChildIndex_2();
};

extern void (Handler::*AS3_ThunkFunc2_Method)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_276()
{
    AS3_ThunkFunc2_Method = &Handler::fl_display_Stage_setChildIndex_2;
}
}   // namespace f4m_142b20d70

// @f4 0x142b20d90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,50,Scaleform::GFx::AS3::Value const ,long,long>::Method''   as3_obj_display_stage.cpp:142
namespace f4m_142b20da0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Stage_swapChildrenAt_2();
};

extern void (Handler::*AS3_ThunkFunc2_Method_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_277()
{
    AS3_ThunkFunc2_Method_3 = &Handler::fl_display_Stage_swapChildrenAt_2;
}
}   // namespace f4m_142b20da0

// @f4 0x142b20dc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,29,Scaleform::GFx::AS3::Value const ,long,long,unsigned long>::Method''   as3_obj_display_bitmapdata.cpp:205
namespace f4m_142b20dd0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_setPixel();
};

extern void (Handler::*AS3_ThunkFunc3_Method_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_278()
{
    AS3_ThunkFunc3_Method_3 = &Handler::fl_display_BitmapData_setPixel;
}
}   // namespace f4m_142b20dd0

// @f4 0x142b20df0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,30,Scaleform::GFx::AS3::Value const ,long,long,unsigned long>::Method''   as3_obj_display_bitmapdata.cpp:206
namespace f4m_142b20e00 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_setPixel32();
};

extern void (Handler::*AS3_ThunkFunc3_Method_4)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_279()
{
    AS3_ThunkFunc3_Method_4 = &Handler::fl_display_BitmapData_setPixel32;
}
}   // namespace f4m_142b20e00

// @f4 0x142b20e20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,13,Scaleform::GFx::AS3::Value const ,long,long,unsigned long>::Method''   as3_obj_display_bitmapdata.cpp:189
namespace f4m_142b20e30 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_floodFill();
};

extern void (Handler::*AS3_ThunkFunc3_Method)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_280()
{
    AS3_ThunkFunc3_Method = &Handler::fl_display_BitmapData_floodFill;
}
}   // namespace f4m_142b20e30

// @f4 0x142b20e50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,15,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,unsign   as3_obj_display_bitmapdata.cpp:191
namespace f4m_142b20e60 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_getColorBoundsRect();
};

extern void (Handler::*AS3_ThunkFunc3_Method_5)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_281()
{
    AS3_ThunkFunc3_Method_5 = &Handler::fl_display_BitmapData_getColorBoundsRect;
}
}   // namespace f4m_142b20e60

// @f4 0x142b20e80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,59,bool,double,double,bool>::Method''   as3_obj_display_displayobject.cpp:173
namespace f4m_142b20e90 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_DisplayObject_hitTestPoint();
};

extern void (Handler::*AS3_ThunkFunc3_Method_6)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_282()
{
    AS3_ThunkFunc3_Method_6 = &Handler::fl_display_DisplayObject_hitTestPoint;
}
}   // namespace f4m_142b20e90

// @f4 0x142b20eb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::Graphics,5,Scaleform::GFx::AS3::Value const ,double,double,double>::Method''   as3_obj_display_graphics.cpp:89
namespace f4m_142b20ec0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_drawCircle();
};

extern void (Handler::*AS3_ThunkFunc3_Method_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_283()
{
    AS3_ThunkFunc3_Method_2 = &Handler::fl_display_Graphics_drawCircle;
}
}   // namespace f4m_142b20ec0

// @f4 0x142b20ee0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::Graphics,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_vec::Vector_int *,   as3_obj_display_graphics.cpp:92
namespace f4m_142b20ef0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_drawPath();
};

extern void (Handler::*AS3_ThunkFunc3_Method_7)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_284()
{
    AS3_ThunkFunc3_Method_7 = &Handler::fl_display_Graphics_drawPath;
}
}   // namespace f4m_142b20ef0

// @f4 0x142b20f10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::Sprite,12,Scaleform::GFx::AS3::Value const ,long,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rec   as3_obj_display_sprite.cpp:66
namespace f4m_142b20f20 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Sprite_startTouchDrag();
};

extern void (Handler::*AS3_ThunkFunc3_Method_8)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_285()
{
    AS3_ThunkFunc3_Method_8 = &Handler::fl_display_Sprite_startTouchDrag;
}
}   // namespace f4m_142b20f20

// @f4 0x142b20f40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::Stage,47,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::V   as3_obj_display_stage.cpp:139
namespace f4m_142b20f50 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Stage_removeEventListener();
};

extern void (Handler::*AS3_ThunkFunc3_Method_9)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_286()
{
    AS3_ThunkFunc3_Method_9 = &Handler::fl_display_Stage_removeEventListener;
}
}   // namespace f4m_142b20f50

// @f4 0x142b20f70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapD   as3_obj_display_bitmapdata.cpp:180
namespace f4m_142b20f80 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_applyFilter();
};

extern void (Handler::*AS3_ThunkFunc4_Method_6)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_287()
{
    AS3_ThunkFunc4_Method_6 = &Handler::fl_display_BitmapData_applyFilter;
}
}   // namespace f4m_142b20f80

// @f4 0x142b20fa0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::Graphics,4,Scaleform::GFx::AS3::Value const ,double,double,double,double>::Method''   as3_obj_display_graphics.cpp:88
namespace f4m_142b20fb0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_curveTo_2();
};

extern void (Handler::*AS3_ThunkFunc4_Method_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_288()
{
    AS3_ThunkFunc4_Method_2 = &Handler::fl_display_Graphics_curveTo_2;
}
}   // namespace f4m_142b20fb0

// @f4 0x142b20fd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::Graphics,6,Scaleform::GFx::AS3::Value const ,double,double,double,double>::Method''   as3_obj_display_graphics.cpp:90
namespace f4m_142b20fe0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_drawEllipse();
};

extern void (Handler::*AS3_ThunkFunc4_Method_4)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_289()
{
    AS3_ThunkFunc4_Method_4 = &Handler::fl_display_Graphics_drawEllipse;
}
}   // namespace f4m_142b20fe0

// @f4 0x142b21000
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::Graphics,9,Scaleform::GFx::AS3::Value const ,double,double,double,double>::Method''   as3_obj_display_graphics.cpp:93
namespace f4m_142b21010 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_drawRect();
};

extern void (Handler::*AS3_ThunkFunc4_Method_5)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_290()
{
    AS3_ThunkFunc4_Method_5 = &Handler::fl_display_Graphics_drawRect;
}
}   // namespace f4m_142b21010

// @f4 0x142b21030
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::Graphics,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapDat   as3_obj_display_graphics.cpp:84
namespace f4m_142b21040 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_beginBitmapFill();
};

extern void (Handler::*AS3_ThunkFunc4_Method)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_291()
{
    AS3_ThunkFunc4_Method = &Handler::fl_display_Graphics_beginBitmapFill;
}
}   // namespace f4m_142b21040

// @f4 0x142b21060
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,3,Scaleform::GFx::AS3::Value const ,double,double,double,double>::Method''   as3_obj_display_graphicspath.cpp:42
namespace f4m_142b21070 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_GraphicsPath_curveTo();
};

extern void (Handler::*AS3_ThunkFunc4_Method_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_292()
{
    AS3_ThunkFunc4_Method_3 = &Handler::fl_display_GraphicsPath_curveTo;
}
}   // namespace f4m_142b21070

// @f4 0x142b21090
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapD   as3_obj_display_bitmapdata.cpp:184
namespace f4m_142b210a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_copyChannel();
};

extern void (Handler::*AS3_ThunkFunc5_Method)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_293()
{
    AS3_ThunkFunc5_Method = &Handler::fl_display_BitmapData_copyChannel;
}
}   // namespace f4m_142b210a0

// @f4 0x142b210c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,20,bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::   as3_obj_display_bitmapdata.cpp:196
namespace f4m_142b210d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_hitTest();
};

extern void (Handler::*AS3_ThunkFunc5_Method_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_294()
{
    AS3_ThunkFunc5_Method_3 = &Handler::fl_display_BitmapData_hitTest;
}
}   // namespace f4m_142b210d0

// @f4 0x142b210f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,24,Scaleform::GFx::AS3::Value const ,long,unsigned long,unsigned long,unsigned long,boo   as3_obj_display_bitmapdata.cpp:200
namespace f4m_142b21100 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_noise();
};

extern void (Handler::*AS3_ThunkFunc5_Method_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_295()
{
    AS3_ThunkFunc5_Method_2 = &Handler::fl_display_BitmapData_noise;
}
}   // namespace f4m_142b21100

// @f4 0x142b21120
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_display::Stage,40,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::V   as3_obj_display_stage.cpp:132
namespace f4m_142b21130 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Stage_addEventListener();
};

extern void (Handler::*AS3_ThunkFunc5_Method_4)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_296()
{
    AS3_ThunkFunc5_Method_4 = &Handler::fl_display_Stage_addEventListener;
}
}   // namespace f4m_142b21130

// @f4 0x142b21150
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapD   as3_obj_display_bitmapdata.cpp:185
namespace f4m_142b21160 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_copyPixels();
};

extern void (Handler::*AS3_ThunkFunc6_Method)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_297()
{
    AS3_ThunkFunc6_Method = &Handler::fl_display_BitmapData_copyPixels;
}
}   // namespace f4m_142b21160

// @f4 0x142b21180
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,27,long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::I   as3_obj_display_bitmapdata.cpp:203
namespace f4m_142b21190 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_pixelDissolve();
};

extern void (Handler::*AS3_ThunkFunc6_Method_4)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_298()
{
    AS3_ThunkFunc6_Method_4 = &Handler::fl_display_BitmapData_pixelDissolve;
}
}   // namespace f4m_142b21190

// @f4 0x142b211b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,11,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Object *,Scale   as3_obj_display_bitmapdata.cpp:187
namespace f4m_142b211c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_BitmapData_draw();
};

extern void (Handler::*AS3_ThunkFunc6_Method_5)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_299()
{
    AS3_ThunkFunc6_Method_5 = &Handler::fl_display_BitmapData_draw;
}
}   // namespace f4m_142b211c0

// @f4 0x142b211e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::Graphics,10,Scaleform::GFx::AS3::Value const ,double,double,double,double,double,double>::Method''   as3_obj_display_graphics.cpp:94
namespace f4m_142b211f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_Graphics_drawRoundRect();
};

extern void (Handler::*AS3_ThunkFunc6_Method_3)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_300()
{
    AS3_ThunkFunc6_Method_3 = &Handler::fl_display_Graphics_drawRoundRect;
}
}   // namespace f4m_142b211f0

// @f4 0x142b21210
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,2,Scaleform::GFx::AS3::Value const ,double,double,double,double,double,double>::Metho   as3_obj_display_graphicspath.cpp:41
namespace f4m_142b21220 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void fl_display_GraphicsPath_cubicCurveTo();
};

extern void (Handler::*AS3_ThunkFunc6_Method_2)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Method_301()
{
    AS3_ThunkFunc6_Method_2 = &Handler::fl_display_GraphicsPath_cubicCurveTo;
}
}   // namespace f4m_142b21220
