#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423bc470
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::ISimpleTextSelection::MakeClassTraits   as3_obj_accessibility_isimpletextselection.cpp:60
namespace f4m_1423bc480 {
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
extern "C" void* InstanceTraits_Interface_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_accessibility_ISimpleTextSelectionCI;
extern const void* const DAT_142f085e0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class ISimpleTextSelection
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ISimpleTextSelection(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f085e0;
    }
    static Pickable<ISimpleTextSelection> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class ISimpleTextSelection;
}}

namespace Classes { namespace fl_accessibility {
class ISimpleTextSelection;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f07fb0 (TypeInfo "ISimpleTextSelection", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::ISimpleTextSelection> ClassTraits::fl_accessibility::ISimpleTextSelection::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ISimpleTextSelection> ctr(new (mh) ISimpleTextSelection(vm, AS3_fl_accessibility_ISimpleTextSelectionCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_accessibility::ISimpleTextSelection> itr(static_cast<InstanceTraits::fl_accessibility::ISimpleTextSelection*>(itrMemory ? InstanceTraits_Interface_ctor(itrMemory, vm, AS3_fl_accessibility_ISimpleTextSelectionCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bc480

// @f4 0x1423bc550
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::AccessibilityProperties::MakeClassTraits   as3_obj_accessibility_accessibilityproperties.cpp:97
namespace f4m_1423bc560 {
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
extern const ClassInfo AS3_fl_accessibility_AccessibilityPropertiesCI;
extern const void* const DAT_142f08a10[];
extern const void* const DAT_142f08990[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class AccessibilityProperties
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityProperties(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f08a10;
    }
    static Pickable<AccessibilityProperties> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class AccessibilityProperties
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityProperties(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f08990;
    }
};
}}

namespace Classes { namespace fl_accessibility {
class AccessibilityProperties;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f07e90 (TypeInfo "AccessibilityProperties", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::AccessibilityProperties> ClassTraits::fl_accessibility::AccessibilityProperties::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<AccessibilityProperties> ctr(new (mh) AccessibilityProperties(vm, AS3_fl_accessibility_AccessibilityPropertiesCI));
    Pickable<InstanceTraits::fl_accessibility::AccessibilityProperties> itr(new (mh) InstanceTraits::fl_accessibility::AccessibilityProperties(vm, AS3_fl_accessibility_AccessibilityPropertiesCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bc560

// @f4 0x1423bc630
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::Accessibility::MakeClassTraits   as3_obj_accessibility_accessibility.cpp:68
namespace f4m_1423bc640 {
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
extern const ClassInfo AS3_fl_accessibility_AccessibilityCI;
extern const void* const DAT_142f08640[];
extern const void* const DAT_142f086a0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class Accessibility
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Accessibility(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f08640;
    }
    static Pickable<Accessibility> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class Accessibility;
}}

namespace Classes { namespace fl_accessibility {
class Accessibility
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Accessibility(ClassTraits::fl_accessibility::Accessibility& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f086a0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08070 (TypeInfo "Accessibility", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::Accessibility> ClassTraits::fl_accessibility::Accessibility::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Accessibility> ctr(new (mh) Accessibility(vm, AS3_fl_accessibility_AccessibilityCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_accessibility::Accessibility> itr(static_cast<InstanceTraits::fl_accessibility::Accessibility*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_accessibility_AccessibilityCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_accessibility::Accessibility> cl(new (mh) Classes::fl_accessibility::Accessibility(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423bc640

// @f4 0x1423bc720
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::ISearchableText::MakeClassTraits   as3_obj_accessibility_isearchabletext.cpp:58
namespace f4m_1423bc730 {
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
extern "C" void* InstanceTraits_Interface_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_accessibility_ISearchableTextCI;
extern const void* const DAT_142f08580[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class ISearchableText
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ISearchableText(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f08580;
    }
    static Pickable<ISearchableText> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class ISearchableText;
}}

namespace Classes { namespace fl_accessibility {
class ISearchableText;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08130 (TypeInfo "ISearchableText", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::ISearchableText> ClassTraits::fl_accessibility::ISearchableText::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ISearchableText> ctr(new (mh) ISearchableText(vm, AS3_fl_accessibility_ISearchableTextCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_accessibility::ISearchableText> itr(static_cast<InstanceTraits::fl_accessibility::ISearchableText*>(itrMemory ? InstanceTraits_Interface_ctor(itrMemory, vm, AS3_fl_accessibility_ISearchableTextCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bc730

// @f4 0x1423bc800
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::AccessibilityImplementation::MakeClassTraits   as3_obj_accessibility_accessibilityimplementation.cpp:121
namespace f4m_1423bc810 {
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
extern const ClassInfo AS3_fl_accessibility_AccessibilityImplementationCI;
extern const void* const DAT_142f08890[];
extern const void* const DAT_142f08810[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class AccessibilityImplementation
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityImplementation(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f08890;
    }
    static Pickable<AccessibilityImplementation> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class AccessibilityImplementation
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityImplementation(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f08810;
    }
};
}}

namespace Classes { namespace fl_accessibility {
class AccessibilityImplementation;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08190 (TypeInfo "AccessibilityImplementation", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::AccessibilityImplementation> ClassTraits::fl_accessibility::AccessibilityImplementation::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<AccessibilityImplementation> ctr(new (mh) AccessibilityImplementation(vm, AS3_fl_accessibility_AccessibilityImplementationCI));
    Pickable<InstanceTraits::fl_accessibility::AccessibilityImplementation> itr(new (mh) InstanceTraits::fl_accessibility::AccessibilityImplementation(vm, AS3_fl_accessibility_AccessibilityImplementationCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bc810

// @f4 0x1423bc8e0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation>   as3_value.h:712
namespace f4m_1423bc8f0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423bc8f0

// @f4 0x1423bc900
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties>   as3_value.h:712
namespace f4m_1423bc910 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_2(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423bc910

// @f4 0x1423bc920
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation>   as3_value.h:675
namespace f4m_1423bc930 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423bc930 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423bc930 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_1423bc930 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423bc930

// @f4 0x1423bc930
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties>   as3_value.h:675
namespace f4m_1423bc940 {
// AS3_Value_Pick_3: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423bc940 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423bc940 a_pred);

void AS3_Value_Pick_3(void* a_first, void* a_last, Less_1423bc940 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423bc940

// @f4 0x1423bc960
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::Accessibility::Accessibility   as3_obj_accessibility_accessibility.cpp:61
namespace f4m_1423bc970 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08640[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_accessibility_Accessibility_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_accessibility_Accessibility_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f08640;
    return this;
}
}   // namespace f4m_1423bc970

// @f4 0x1423bc990
// Scaleform::GFx::AS3::Classes::fl_accessibility::Accessibility::Accessibility   as3_obj_accessibility_accessibility.cpp:35
namespace f4m_1423bc9a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f086a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_accessibility_Accessibility_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_accessibility_Accessibility_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f086a0;
    return this;
}
}   // namespace f4m_1423bc9a0

// @f4 0x1423bc9c0
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::AccessibilityImplementation::AccessibilityImplementation   as3_obj_accessibility_accessibilityimplementation.cpp:114
namespace f4m_1423bc9d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08890[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_accessibility_AccessibilityImplementation_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_accessibility_AccessibilityImplementation_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f08890;
    return this;
}
}   // namespace f4m_1423bc9d0

// @f4 0x1423bc9f0
// Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityImplementation::AccessibilityImplementation   as3_obj_accessibility_accessibilityimplementation.cpp:92
namespace f4m_1423bca00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08810[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_accessibility_AccessibilityImplementation_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_accessibility_AccessibilityImplementation_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f08810;
    return this;
}
}   // namespace f4m_1423bca00

// @f4 0x1423bca20
// Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation::AccessibilityImplementation   as3_obj_accessibility_accessibilityimplementation.cpp:40
namespace f4m_1423bca30 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned int u40;
	unsigned char u44;
};
extern void* DAT_142f08770[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_accessibility_AccessibilityImplementation_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f08770;
	apThis->u40 = 0;
	apThis->u44 = 0;
	return apThis;
}
}   // namespace f4m_1423bca30

// @f4 0x1423bca50
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::AccessibilityProperties::AccessibilityProperties   as3_obj_accessibility_accessibilityproperties.cpp:90
namespace f4m_1423bca60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08a10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_accessibility_AccessibilityProperties_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_accessibility_AccessibilityProperties_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f08a10;
    return this;
}
}   // namespace f4m_1423bca60

// @f4 0x1423bca80
// Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties::AccessibilityProperties   as3_obj_accessibility_accessibilityproperties.cpp:68
namespace f4m_1423bca90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08990[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_accessibility_AccessibilityProperties_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_accessibility_AccessibilityProperties_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f08990;
    return this;
}
}   // namespace f4m_1423bca90

// @f4 0x1423bcab0
// Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties::AccessibilityProperties   as3_obj_accessibility_accessibilityproperties.cpp:43
namespace f4m_1423bcac0 {
extern "C" void fl_Object_ctor_3(void* self);
extern "C" void* DAT_142f088f0;

struct Cls_1423bcac0 {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
    uint8_t unk48;
    uint8_t unk49[7];
    void* unk50;
    uint8_t unk58;
    uint8_t unk59[7];
    void* unk60;
    uint8_t unk68;
};

struct RefCounted_1423bcac0 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

static inline void IncRef_1423bcac0(RefCounted_1423bcac0* r)
{
    ++r->refCount;
}

extern "C" Cls_1423bcac0* fl_accessibility_AccessibilityProperties_ctor_3(Cls_1423bcac0* self)
{
    fl_Object_ctor_3(self);
    self->vtable = &DAT_142f088f0;

    void* a = self->unk28;
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x80);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x10);
    void* d = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x208);
    RefCounted_1423bcac0* r1 = reinterpret_cast<RefCounted_1423bcac0*>(reinterpret_cast<uint8_t*>(d) + 0x40);
    self->unk40 = r1;
    IncRef_1423bcac0(r1);
    self->unk48 = 0;

    void* a2 = self->unk28;
    void* b2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a2) + 0x80);
    void* c2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b2) + 0x10);
    void* d2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c2) + 0x208);
    RefCounted_1423bcac0* r2 = reinterpret_cast<RefCounted_1423bcac0*>(reinterpret_cast<uint8_t*>(d2) + 0x40);
    self->unk50 = r2;
    IncRef_1423bcac0(r2);
    self->unk58 = 0;

    void* a3 = self->unk28;
    void* b3 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a3) + 0x80);
    void* c3 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b3) + 0x10);
    void* d3 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c3) + 0x208);
    RefCounted_1423bcac0* r3 = reinterpret_cast<RefCounted_1423bcac0*>(reinterpret_cast<uint8_t*>(d3) + 0x40);
    self->unk60 = r3;
    IncRef_1423bcac0(r3);
    self->unk68 = 0;

    return self;
}
}   // namespace f4m_1423bcac0

// @f4 0x1423bcb40
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::ISearchableText::ISearchableText   as3_obj_accessibility_isearchabletext.cpp:51
namespace f4m_1423bcb50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f08580[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_accessibility_ISearchableText_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_accessibility_ISearchableText_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f08580;
    return this;
}
}   // namespace f4m_1423bcb50

// @f4 0x1423bcb70
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::ISimpleTextSelection::ISimpleTextSelection   as3_obj_accessibility_isimpletextselection.cpp:53
namespace f4m_1423bcb80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f085e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_accessibility_ISimpleTextSelection_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_accessibility_ISimpleTextSelection_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f085e0;
    return this;
}
}   // namespace f4m_1423bcb80

// @f4 0x1423bcba0
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::Accessibility::~Accessibility
namespace f4m_1423bcbb0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_accessibility_Accessibility_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bcbb0

// @f4 0x1423bcc10
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::AccessibilityImplementation::~AccessibilityImplementation
namespace f4m_1423bcc20 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_accessibility_AccessibilityImplementation_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bcc20

// @f4 0x1423bcc90
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::AccessibilityProperties::~AccessibilityProperties
namespace f4m_1423bcca0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_accessibility_AccessibilityProperties_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bcca0

// @f4 0x1423bcd00
// Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties::~AccessibilityProperties
namespace f4m_1423bcd10 {
extern "C" void GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void AS3_Instance_dtor(void* self);

struct Cls_1423bcd10 {
    uint8_t unk00[0x40];
    void* ptr40;
    uint8_t unk48[0x8];
    void* ptr50;
    uint8_t unk58[0x8];
    void* ptr60;
};

extern "C" void fl_accessibility_AccessibilityProperties_dtor_2(Cls_1423bcd10* self)
{
    void* p60 = self->ptr60;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p60) + 0x18) == 0) {
        GFx_ASStringNode_ReleaseNode(p60);
    }
    void* p50 = self->ptr50;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p50) + 0x18) == 0) {
        GFx_ASStringNode_ReleaseNode(p50);
    }
    void* p40 = self->ptr40;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p40) + 0x18) == 0) {
        GFx_ASStringNode_ReleaseNode(p40);
    }
    AS3_Instance_dtor(self);
}
}   // namespace f4m_1423bcd10

// @f4 0x1423bcd40
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::ISearchableText::~ISearchableText
namespace f4m_1423bcd50 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_accessibility_ISearchableText_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423bcd50

// @f4 0x1423bcda0
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::ISimpleTextSelection::~ISimpleTextSelection
namespace f4m_1423bcdb0 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void AS3_RefCountBaseGC_ReleaseInternal(GcObject* object);

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    uintptr_t objectLink;
    uintptr_t ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    uintptr_t retainedObject;

    void fl_accessibility_ISimpleTextSelection_dtor();
};

void AS3_Traits_dtor(ScriptObject* object);

void ScriptObject::fl_accessibility_ISimpleTextSelection_dtor()
{
    const uintptr_t taggedObject = retainedObject;
    if (taggedObject)
    {
        if (taggedObject & 1)
        {
            retainedObject = taggedObject - 1;
            return AS3_Traits_dtor(this);
        }

        GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
        const uint32_t state = object->referenceState;
        const uint32_t referenceCountMask = 0x3fffff;
        if (state & referenceCountMask)
        {
            object->referenceState = state - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }

    return AS3_Traits_dtor(this);
}
}   // namespace f4m_1423bcdb0

// @f4 0x1423bce00
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::Accessibility::`scalar deleting destructor'
namespace f4m_1423bce10 {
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
Object* fl_accessibility_Accessibility_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423bce10

// @f4 0x1423bce70
// Scaleform::GFx::AS3::Classes::fl_accessibility::Accessibility::`scalar deleting destructor'
namespace f4m_1423bce80 {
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

void* fl_accessibility_Accessibility_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bce80

// @f4 0x1423bceb0
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::AccessibilityImplementation::`scalar deleting destructor'
namespace f4m_1423bcec0 {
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
Object* fl_accessibility_AccessibilityImplementation_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423bcec0

// @f4 0x1423bcf20
// Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityImplementation::`scalar deleting destructor'
namespace f4m_1423bcf30 {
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
void* Owner_Destroy_1423bcf30(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423bcf30

// @f4 0x1423bcf60
// Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityImplementation::`scalar deleting destructor'
namespace f4m_1423bcf70 {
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
void AS3_Instance_dtor(void* apThis);

void* fl_accessibility_AccessibilityImplementation_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bcf70

// @f4 0x1423bcfa0
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::AccessibilityProperties::`scalar deleting destructor'
namespace f4m_1423bcfb0 {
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
Object* fl_accessibility_AccessibilityProperties_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423bcfb0

// @f4 0x1423bd010
// Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties::`scalar deleting destructor'
namespace f4m_1423bd020 {
// The engine's memory manager interface. Only the block-free entry is used here.
class MemoryManager {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Free(void* block);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

class Owner {
public:
    void ReleaseResources();
    Owner* fl_accessibility_AccessibilityProperties_scalar_deleting_destructor_2(unsigned int flags);
};

Owner* Owner::fl_accessibility_AccessibilityProperties_scalar_deleting_destructor_2(unsigned int flags)
{
    ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1423bd020

// @f4 0x1423bd050
// Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties::`scalar deleting destructor'
namespace f4m_1423bd060 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct AccessibilityProperties;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct AccessibilityProperties
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
    uint8_t pad48[0x8];
    Object3* m50; // +0x50
    uint8_t pad58[0x8];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object5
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

extern Object5* Scaleform_Memory_pGlobalHeap;
void* AS3_Instance_dtor(void*);
void* GFx_ASStringNode_ReleaseNode(void*);

// src: PC_PDB_2019 0x1423bd060 (Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties scalar deleting destructor)
void* AccessibilityProperties_ScalarDeletingDestructor(AccessibilityProperties* self, int flags)
{
    void* value = self->m60;
    if (--self->m60->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value);
    }
    void* value3 = self->m50;
    if (--self->m50->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value3);
    }
    void* value5 = self->m40;
    if (--self->m40->m18 == 0)
    {
        GFx_ASStringNode_ReleaseNode(value5);
    }
    AS3_Instance_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace f4m_1423bd060

// @f4 0x1423bd0c0
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::ISearchableText::`scalar deleting destructor'
namespace f4m_1423bd0d0 {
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
Object* fl_accessibility_ISearchableText_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423bd0d0

// @f4 0x1423bd130
// Scaleform::GFx::AS3::ClassTraits::fl_accessibility::ISimpleTextSelection::`scalar deleting destructor'
namespace f4m_1423bd140 {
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
Object* fl_accessibility_ISimpleTextSelection_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423bd140

// @f4 0x1423bd1c0
// Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityImplementation::MakeInstance   as3_obj_accessibility_accessibilityimplementation.h:136
namespace f4m_1423bd1d0 {
extern "C" void* AS3_Traits_Alloc(void* param);
extern "C" void fl_Object_ctor_3(void* self, void* param);
extern "C" void* DAT_142f08770;

struct Result_1423bd1d0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t unk44;
};

extern "C" Result_1423bd1d0** fl_accessibility_AccessibilityImplementation_MakeInstance(Result_1423bd1d0** out, void* param)
{
    void* obj = AS3_Traits_Alloc(param);
    if (obj != nullptr) {
        fl_Object_ctor_3(obj, param);
        Result_1423bd1d0* result = static_cast<Result_1423bd1d0*>(obj);
        result->unk40 = 0;
        result->vtable = &DAT_142f08770;
        result->unk44 = 0;
        *out = result;
        return out;
    }
    *out = nullptr;
    return out;
}
}   // namespace f4m_1423bd1d0

// @f4 0x1423bd240
// Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties::MakeInstance   as3_obj_accessibility_accessibilityproperties.h:115
namespace f4m_1423bd250 {
void *AS3_Traits_Alloc(void *key);
void *fl_accessibility_AccessibilityProperties_ctor_3(void *parent, void *key);

void **fl_accessibility_AccessibilityProperties_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_accessibility_AccessibilityProperties_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423bd250

// @f4 0x1423bd290
// Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityImplementation::MakeObject   as3_obj_accessibility_accessibilityimplementation.cpp:99
namespace f4m_1423bd2a0 {
extern "C" void* AS3_Traits_Alloc(void* self);
extern "C" void fl_Object_ctor_3(void* self, void* arg);
extern "C" void AS3_Value_Pick(void* self, void* arg);
extern "C" void* DAT_142f08770;

struct Cls_1423bd2a0 {
    void* vtable;
    uint8_t unk08[0x38];
    uint32_t unk40;
    uint8_t unk44;
};

extern "C" void fl_accessibility_AccessibilityImplementation_MakeObject(void* self, void* a, void* b)
{
    void* result = AS3_Traits_Alloc(b);
    Cls_1423bd2a0* obj = static_cast<Cls_1423bd2a0*>(result);
    if (obj != nullptr) {
        fl_Object_ctor_3(obj, b);
        obj->vtable = &DAT_142f08770;
        obj->unk40 = 0;
        obj->unk44 = 0;
    } else {
        obj = nullptr;
    }
    AS3_Value_Pick(a, obj);
}
}   // namespace f4m_1423bd2a0

// @f4 0x1423bd300
// Scaleform::GFx::AS3::InstanceTraits::fl_accessibility::AccessibilityProperties::MakeObject   as3_obj_accessibility_accessibilityproperties.cpp:75
namespace f4m_1423bd310 {
void* AS3_Traits_Alloc(void* object);
void* fl_accessibility_AccessibilityProperties_ctor_3(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_accessibility_AccessibilityProperties_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_accessibility_AccessibilityProperties_ctor_3(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1423bd310
