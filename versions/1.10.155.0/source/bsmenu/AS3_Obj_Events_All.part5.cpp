#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x1422149d0
// Scaleform::GFx::ASString::operator=<Scaleform::GFx::AS3::Value>   as3_value.h:2553
namespace f4m_1422149e0 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    char pad00[8];
    ASStringManager* pManager; // +8
    char pad10[8];
    unsigned int RefCount; // +0x18

    void ReleaseNode();
};

struct ASStringManager {
    char pad00[0x68];
    ASStringNode EmptyStringNode;
};

namespace AS3 {
class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    ASStringNode* VStr;

    unsigned int GetKind() const { return Flags & 0x1Fu; }
    bool IsNull() const {
        unsigned int k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && VStr == 0;
    }
};
}

class ASString {
public:
    ASStringNode* pNode;

    void AssignNode(ASStringNode* node) {
        ++node->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            old->ReleaseNode();
        }
        pNode = node;
    }

    void Assign_1422149e0(const AS3::Value& v);
};

void ASString::Assign_1422149e0(const AS3::Value& v) {
    if (v.IsNull()) {
        AssignNode(&pNode->pManager->EmptyStringNode);
    } else {
        AssignNode(v.VStr);
    }
}

}
}
}   // namespace f4m_1422149e0

// @f4 0x1422175e0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::KeyboardEvent   as3_obj_events_keyboardevent.cpp:78
namespace f4m_1422175f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0x3];
    void* m60; // +0x60
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    int m70; // +0x70
    unsigned int m74; // +0x74
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed2770[];
void fl_Object_ctor_3(void*);

void* fl_events_KeyboardEvent_ctor_4(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m0 = DAT_142ed0780;
    unsigned char* hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    Object6* sub = (Object6*)hoist0;
    ++sub->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] &= -0x40;
    apArg1->m0 = DAT_142ed2770;
    apArg1->m58 = 2;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m6c)[0] = 0;
    apArg1->m70 = 0xff00;
    (&apArg1->m74)[0] = 0xffffffff;
    return apArg1;
}
}   // namespace f4m_1422175f0

// @f4 0x14221a1a0
// Scaleform::AutoPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcherImpl>::operator=   sf_autoptr.h:57
namespace f4m_14221a1b0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void EventDispatcher_ListenersHash_dtor(uint64_t);

int64_t * Scaleform_AutoPtr_op_assign(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *argument1;
  if (value1 != argument2) {
    if ((value1 != 0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      EventDispatcher_ListenersHash_dtor((uint64_t)(value1 + 8));
      EventDispatcher_ListenersHash_dtor((uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *argument1 = argument2;
  }
  *(bool *)(argument1 + 1) = argument2 != 0;
  return argument1;
}
}   // namespace f4m_14221a1b0

// @f4 0x14221cc40
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::AS3Constructor   as3_obj_events_focusevent.cpp:184
namespace f4m_14221cc50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
    uint8_t pad30[0x30];
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
    Object2* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0xf];
    void* m70; // +0x70
    uint8_t pad78[0x8];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
};

struct Object4
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct StackObj48
{
};

unsigned char AS3_Value_Convert2Boolean(void*);
void* AS3_Value_Convert2UInt32(void*, void*, void*);
unsigned char AS3_VM_IsOfType(void*, void*, const char*, void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* fl_events_Event_AS3Constructor(void*, int, void*);
void* AS3_SPtr_SetPtr(void*, void*);

void fl_events_FocusEvent_AS3Constructor(Object* apArg1, int apArg2, Object3* apArg3)
{
    int tmp;
    StackObj48 tmp2;
    fl_events_Event_AS3Constructor(apArg1, apArg2, apArg3);
    if ((unsigned int)apArg2 >= 4)
    {
        if (apArg1->m68 != 0)
        {
            if ((((unsigned __int64)apArg1->m68) & 1) != 0)
            {
                apArg1->m68 = (Object2*)((uint8_t*)apArg1->m68 - 1);
            }
            else
            {
                if ((apArg1->m68->m20 & 0x3fffff) != 0)
                {
                    void* value3 = apArg1->m68;
                    apArg1->m68->m20 = apArg1->m68->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value3);
                }
            }
            apArg1->m68 = 0;
        }
        void* value8 = apArg3->m70;
        if (apArg3->m70 != 0)
        {
            void* value5 = apArg3->m70;
            unsigned char result3 = AS3_VM_IsOfType(apArg1->m28->m80, &apArg3->m60, "flash.display.InteractiveObject", apArg1->m28->m80->m1a0);
            if (result3 != 0)
            {
                AS3_SPtr_SetPtr(&apArg1->m68, value5);
            }
            value8 = value5;
        }
    }
    if ((unsigned int)apArg2 >= 5)
    {
        unsigned char result5 = AS3_Value_Convert2Boolean(&apArg3->m80);
        apArg1->m60 = result5;
    }
    if ((unsigned int)apArg2 >= 6)
    {
        AS3_Value_Convert2UInt32(&apArg3->ma0, &tmp2, &tmp);
        apArg1->m64 = tmp;
    }
}
}   // namespace f4m_14221cc50

// @f4 0x14221cee0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::AS3Constructor   as3_obj_events_mouseevent.cpp:357
namespace f4m_14221cef0 {
// src: PC_PDB_2019 0x14221cef0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (header helper PixelsToTwips)
        template <class T> T PixelsToTwips(T value);

        template <>
        inline double PixelsToTwips<double>(double value)
        {
            return value * 20.0;
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class VMAppDomain;

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (members, Number, GetObject, conversions)
            class Value
            {
            public:
                typedef double Number;

                Object* GetObject() const { return VObj; }

                CheckResult Convert2Number(Number& result) const;
                CheckResult Convert2Int32(long& result) const;
                bool Convert2Boolean() const;

                unsigned long Flags;
                uint8_t unknown004[0xc];
                Object* VObj;
                uint8_t unknown018[0x8];
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<VMAppDomain>
            {
            public:
                VMAppDomain& operator*() const { return *pObject; }

                VMAppDomain* pObject;
            };

            // src: PDB 1.10.155 (members, IsOfType, GetCurrentAppDomain)
            class VM
            {
            public:
                bool IsOfType(const Value& value, const char* typeName, VMAppDomain& domain);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, slots, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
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
            virtual void AS3Constructor(unsigned int argc, const Value* argv);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class InteractiveObject : public fl::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr, Release)
            template <>
            class SPtr<Instances::fl_display::InteractiveObject>
            {
            public:
                SPtr& operator=(Instances::fl_display::InteractiveObject* p) { return SetPtr(p); }

                SPtr& SetPtr(Instances::fl_display::InteractiveObject* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                        {
                            p->AddRef();
                        }
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

                void Release()
                {
                    if (pObject)
                    {
                        // a tagged pointer holds no reference
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_display::InteractiveObject*>(
                                reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable Instances::fl_display::InteractiveObject* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class Event : public fl::Object
                    {
                    protected:
                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                    public:
                        uint8_t unknown040[0x1c];
                        bool Bubbles : 1;
                    };

                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class MouseEvent : public Event
                    {
                    protected:
                        virtual void AS3Constructor(unsigned int argc, const Value* argv);

                    public:
                        int Delta;
                        SPtr<fl_display::InteractiveObject> RelatedObj;
                        double LocalX;
                        double LocalY;
                        unsigned int ButtonsMask;
                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                    };

                    void MouseEvent::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        Event::AS3Constructor(argc, argv);

                        if (argc < 2)
                        {
                            // a mouse event bubbles by default
                            Bubbles = true;
                        }
                        if (argc >= 4)
                        {
                            Value::Number v;
                            argv[3].Convert2Number(v).DoNotCheck();
                            LocalX = Render::PixelsToTwips(v);
                        }
                        if (argc >= 5)
                        {
                            Value::Number v;
                            argv[4].Convert2Number(v).DoNotCheck();
                            LocalY = Render::PixelsToTwips(v);
                        }
                        if (argc >= 6)
                        {
                            RelatedObj = 0;
                            AS3::Object* related = argv[5].GetObject();
                            if (related)
                            {
                                if (GetVM().IsOfType(argv[5], "flash.display.InteractiveObject", GetVM().GetCurrentAppDomain()))
                                {
                                    RelatedObj = static_cast<fl_display::InteractiveObject*>(related);
                                }
                            }
                        }
                        if (argc >= 7)
                        {
                            CtrlKey = argv[6].Convert2Boolean();
                        }
                        if (argc >= 8)
                        {
                            AltKey = argv[7].Convert2Boolean();
                        }
                        if (argc >= 9)
                        {
                            ShiftKey = argv[8].Convert2Boolean();
                        }
                        if (argc >= 10)
                        {
                            // the left button
                            if (argv[9].Convert2Boolean())
                            {
                                ButtonsMask |= 1;
                            }
                            else
                            {
                                ButtonsMask &= ~1;
                            }
                        }
                        if (argc >= 11)
                        {
                            long v;
                            argv[10].Convert2Int32(v).DoNotCheck();
                            Delta = v;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221cef0

// @f4 0x14221d350
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::AS3Constructor   as3_obj_events_stageorientationevent.cpp:111
namespace f4m_14221d360 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;
class VM;

class CheckResult
{
public:
    bool Result;
};

class Value
{
public:
    enum KindType
    {
        kString = 10,
        kObject = 12,
        kThunkClosure = 15
    };

    unsigned GetKind() const { return Flags & 0x1F; }
    bool IsObject() const { return static_cast<unsigned>(GetKind() - kObject) <= static_cast<unsigned>(kThunkClosure - kObject); }
    bool IsString() const { return GetKind() == kString; }
    bool IsNull() const { return (IsObject() || IsString()) && pObject == NULL; }

    void Assign(const Value& other);
    CheckResult ToStringValue(StringManager& sm);

    unsigned long Flags;
    void* Bonus;
    void* pObject;
    void* pObject2;
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }

    void* pVTable;
    void* pMovieRoot;
    StringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual ~Event();
    VM& GetVM() const { return pTraits->GetVM(); }

protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    void* pRCC;
    void* pNext;
    void* pPrev;
    unsigned int RefCount;
    Traits* pTraits;
    char unk30[0x60 - 0x30];
};

// src: PC_PDB_2019 0x14221d360
class StageOrientationEvent : public Event
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    Value BeforeOrientation;
    Value AfterOrientation;
};

} } // namespace Instances::fl_events
} } } // namespace Scaleform::GFx::AS3


namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void StageOrientationEvent::AS3Constructor(unsigned int argc, const Value* argv)
{
    Event::AS3Constructor(argc, argv);

    VM& vm = GetVM();
    if (argc >= 4)
    {
        BeforeOrientation.Assign(argv[3]);
        if (!argv[3].IsNull())
            BeforeOrientation.ToStringValue(vm.GetStringManager());
    }
    if (argc >= 5)
    {
        AfterOrientation.Assign(argv[4]);
        if (!argv[3].IsNull())
            AfterOrientation.ToStringValue(vm.GetStringManager());
    }
}

} } } } }
}   // namespace f4m_14221d360

// @f4 0x14221d420
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::AS3Constructor   as3_obj_events_touchevent.cpp:405
namespace f4m_14221d430 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
    uint8_t pad30[0x30];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    Object3* m68; // +0x68
    double m70; // +0x70
    double m78; // +0x78
    double m80; // +0x80
    double m88; // +0x88
    uint8_t pad90[0x10];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x3];
    unsigned char mac; // +0xac
    unsigned char mad; // +0xad
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0xf];
    void* mb0; // +0xb0
    uint8_t padb8[0x8];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x1f];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x1f];
    unsigned char m100; // +0x100
    uint8_t pad101[0x1f];
    unsigned char m120; // +0x120
    uint8_t pad121[0x1f];
    unsigned char m140; // +0x140
    uint8_t pad141[0x1f];
    unsigned char m160; // +0x160
    uint8_t pad161[0x1f];
    unsigned char m180; // +0x180
    uint8_t pad181[0x1f];
    unsigned char m1a0; // +0x1a0
    uint8_t pad1a1[0x1f];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x1f];
    unsigned char m1e0; // +0x1e0
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct StackObj58
{
};

unsigned char AS3_Value_Convert2Boolean(void*);
void* AS3_Value_Convert2Int32(void*, void*, void*);
void* AS3_Value_Convert2Number(void*, void*, void*);
unsigned char AS3_VM_IsOfType(void*, void*, const char*, void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* fl_events_Event_AS3Constructor(void*, int, void*);
void* AS3_SPtr_SetPtr(void*, void*);

void fl_events_TouchEvent_AS3Constructor(Object* apArg1, int apArg2, Object2* apArg3)
{
    StackObj58 tmp;
    double tmp2;
    fl_events_Event_AS3Constructor(apArg1, apArg2, apArg3);
    if ((unsigned int)apArg2 >= 4)
    {
        AS3_Value_Convert2Int32(&apArg3->m60, &tmp, &apArg1->ma8);
    }
    if ((unsigned int)apArg2 >= 5)
    {
        unsigned char result3 = AS3_Value_Convert2Boolean(&apArg3->m80);
        apArg1->mac = result3;
    }
    if ((unsigned int)apArg2 >= 6)
    {
        AS3_Value_Convert2Number(&apArg3->ma0, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m70 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 7)
    {
        AS3_Value_Convert2Number(&apArg3->mc0, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m78 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 8)
    {
        AS3_Value_Convert2Number(&apArg3->me0, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m80 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 9)
    {
        AS3_Value_Convert2Number(&apArg3->m100, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m88 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 0xa)
    {
        AS3_Value_Convert2Number(&apArg3->m120, &tmp, &apArg1->ma0);
    }
    if ((unsigned int)apArg2 >= 0xb)
    {
        if (apArg1->m68 != 0)
        {
            if ((((unsigned __int64)apArg1->m68) & 1) != 0)
            {
                apArg1->m68 = (Object3*)((uint8_t*)apArg1->m68 - 1);
            }
            else
            {
                if ((apArg1->m68->m20 & 0x3fffff) != 0)
                {
                    void* value10 = apArg1->m68;
                    apArg1->m68->m20 = apArg1->m68->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value10);
                }
            }
            apArg1->m68 = 0;
        }
        void* value15 = apArg3->mb0;
        if (apArg3->mb0 != 0)
        {
            void* value12 = apArg3->mb0;
            unsigned char result10 = AS3_VM_IsOfType(apArg1->m28->m80, &apArg3->m140, "flash.display.InteractiveObject", apArg1->m28->m80->m1a0);
            if (result10 != 0)
            {
                AS3_SPtr_SetPtr(&apArg1->m68, value12);
            }
            value15 = value12;
        }
    }
    if ((unsigned int)apArg2 >= 0xc)
    {
        unsigned char result12 = AS3_Value_Convert2Boolean(&apArg3->m160);
        apArg1->m61 = result12;
    }
    if ((unsigned int)apArg2 >= 0xd)
    {
        unsigned char result13 = AS3_Value_Convert2Boolean(&apArg3->m180);
        apArg1->m60 = result13;
    }
    if ((unsigned int)apArg2 >= 0xe)
    {
        unsigned char result14 = AS3_Value_Convert2Boolean(&apArg3->m1a0);
        apArg1->m62 = result14;
    }
    if ((unsigned int)apArg2 >= 0xf)
    {
        unsigned char result15 = AS3_Value_Convert2Boolean(&apArg3->m1c0);
        apArg1->m63 = result15;
    }
    if ((unsigned int)apArg2 >= 0x10)
    {
        unsigned char result16 = AS3_Value_Convert2Boolean(&apArg3->m1e0);
        apArg1->m64 = result16;
    }
}
}   // namespace f4m_14221d430

// @f4 0x14221dce0
// Scaleform::ArrayStaticBuff<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,32,2>::Clear   sf_arraystaticbuff.h:119
namespace f4m_14221dcf0 {
struct RefCounted_14221dcf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refAndFlags;           
};

struct Allocator_14221dcf0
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
    virtual void Free(void* memory);
};

struct Container_14221dcf0
{
    uint64_t unk00;
    uint64_t count;                 
    uint64_t unk10;
    uint64_t inlineBuffer;          
    uint8_t unk20[0xf8];
    RefCounted_14221dcf0** items;   
};

extern Allocator_14221dcf0* Scaleform_Memory_pGlobalHeap;

void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_14221dcf0* object);

void Scaleform_ArrayStaticBuff_Clear(Container_14221dcf0* container)
{
    RefCounted_14221dcf0** items = container->items;
    RefCounted_14221dcf0** inlineBuffer = (RefCounted_14221dcf0**)&container->inlineBuffer;

    if (items != inlineBuffer) {
        uint64_t remaining = container->count;
        if (remaining != 0) {
            do {
                RefCounted_14221dcf0* object = *items;
                if (object != 0) {
                    if ((uintptr_t)object & 1) {
                        *items = (RefCounted_14221dcf0*)((uintptr_t)object - 1);
                    } else {
                        uint32_t refAndFlags = object->refAndFlags;
                        if ((refAndFlags & 0x3fffff) != 0) {
                            object->refAndFlags = refAndFlags - 1;
                            AS3_RefCountBaseGC_ReleaseInternal(object);
                        }
                    }
                }
                ++items;
                --remaining;
            } while (remaining != 0);
        }
        Allocator_14221dcf0* allocator = Scaleform_Memory_pGlobalHeap;
        allocator->Free(container->items);
        container->items = inlineBuffer;
        container->count = 0;
    } else {
        container->items = inlineBuffer;
        container->count = 0;
    }
}
}   // namespace f4m_14221dcf0

// @f4 0x14221efa0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateAccelerometerEventObject   as3_obj_events_eventdispatcher.cpp:1360
namespace f4m_14221efb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object5* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x380];
    void* m380;
};

struct Object5
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    void* m60;
    void* m68;
    void* m70;
    void* m78;
};

struct Object6
{
    uint8_t pad0[0x18];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};

extern "C" void AS3_Value_ctor(void*, void*, void*, void*);
extern "C" void AS3_Value_ReleaseInternal(void*);
extern "C" void AS3_Value_ReleaseWeakRef(void*);
extern "C" void AS3_SPtr_SetPtr_2(void*, void*);
extern "C" void AS3_ASVM_constructInstance(void*, void*, void*, int, void*);

void* fl_events_EventDispatcher_CreateAccelerometerEventObject(Object2* apArg1, Object* apArg2, Object6* apArg3, void* apArg4, void* apArg5)
{
    struct { uint32_t m0; uint8_t pad[0x1c]; } tmp_o;
    uint32_t& tmp = tmp_o.m0;
    apArg2->m0 = 0;
    AS3_Value_ctor(&tmp, apArg4, apArg3, apArg4);
    AS3_ASVM_constructInstance(apArg1->m28->m80, apArg2, apArg1->m28->m80->m380, 1, &tmp);
    AS3_SPtr_SetPtr_2(&apArg2->m0->m50, apArg5);
    apArg2->m0->m5c |= 1;
    apArg2->m0->m5c &= -3;
    apArg2->m0->m78 = apArg3->m18;
    apArg2->m0->m60 = apArg3->m20;
    apArg2->m0->m68 = apArg3->m28;
    apArg2->m0->m70 = apArg3->m30;
    uint32_t value = tmp;
    if ((int)(value & 0x1f) > 9)
    {
        if (((uint8_t)(value >> 9) & 1) != 0)
        {
            AS3_Value_ReleaseWeakRef(&tmp);
            return apArg2;
        }
        AS3_Value_ReleaseInternal(&tmp);
    }
    return apArg2;
}
}   // namespace f4m_14221efb0

// @f4 0x14221f190
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateEventObject   as3_obj_events_eventdispatcher.cpp:447
namespace f4m_14221f1a0 {
struct Holder_14221f1a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* inner;
};

void* AS3_Traits_GetConstructor(void* inner);
void* fl_events_EventDispatcher_CreateEventObject(void* target, void* arg2, void* arg3, uint8_t arg4, uint8_t arg5);

void* fl_events_EventDispatcher_CreateEventObject_2(Holder_14221f1a0* holder, void* arg2, void* arg3, uint8_t arg4, uint8_t arg5)
{
    void* inner = AS3_Traits_GetConstructor(holder->inner);
    fl_events_EventDispatcher_CreateEventObject(inner, arg2, arg3, arg4, arg5);
    return arg2;
}
}   // namespace f4m_14221f1a0

// @f4 0x14221f350
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateFocusEventObject   as3_obj_events_eventdispatcher.cpp:469
namespace f4m_14221f360 {
struct Owner_14221f360 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* AS3_Traits_GetConstructor(void* obj);
void fl_events_EventDispatcher_CreateFocusEventObject(void* target, void* arg2, void* arg3, void* arg4, uint32_t stack20, uint8_t stack28, uint32_t stack30);

void* fl_events_EventDispatcher_CreateFocusEventObject_2(Owner_14221f360* owner, void* arg2, void* arg3, void* arg4,
                    uint32_t a5, uint8_t a6, uint32_t a7)
{
    void* result = AS3_Traits_GetConstructor(owner->unk28);
    fl_events_EventDispatcher_CreateFocusEventObject(result, arg2, arg3, arg4, a5, a6, a7);
    return arg2;
}
}   // namespace f4m_14221f360

// @f4 0x14221f3c0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateGamePadAnalogEventObject   as3_obj_events_eventdispatcher.cpp:1322
namespace f4m_14221f3d0 {
struct Variant_14221f3d0
{
    int32_t bits;        
    uint64_t value;      
    uint64_t extra;      

    inline void Release();
};
void AS3_Value_ReleaseWeakRef(uint32_t*);
void AS3_Value_ReleaseInternal(uint32_t*);

inline void Variant_14221f3d0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef((uint32_t*)this);
        else
            AS3_Value_ReleaseInternal((uint32_t*)this);
    }
}

struct Args_14221f3d0
{
    uint64_t unk00;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint8_t unk10;       
    int8_t unk11;        
    uint16_t unk12;      
    float flt14;         
    float flt18;         
};

struct Object_14221f3d0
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
    uint32_t unk58;      
    uint8_t flag5c;      
    uint8_t unk5d;       
    uint16_t unk5e;      
    uint32_t unk60;      
    int32_t unk64;       
    double dbl68;        
    double dbl70;        
};

struct Provider_14221f3d0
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
    uint64_t unk2b0;     
    uint64_t unk2b8;     
    uint64_t unk2c0;     
    uint64_t unk2c8;     
    uint64_t unk2d0;     
    uint64_t unk2d8;     
    uint64_t unk2e0;     
    uint64_t unk2e8;     
    uint64_t unk2f0;     
    uint64_t unk2f8;     
    uint64_t unk300;     
    uint64_t unk308;     
    uint64_t unk310;     
    uint64_t unk318;     
    uint64_t unk320;     
    uint64_t unk328;     
    void* unk330;        
};

struct Source_14221f3d0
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
    Provider_14221f3d0* provider80; 
};

struct State_14221f3d0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    Source_14221f3d0* source28; 
};

void AS3_Value_ctor(Variant_14221f3d0* variant, void* handle, Args_14221f3d0* args);
void AS3_ASVM_constructInstance(Provider_14221f3d0* provider, Object_14221f3d0** result, void* data, int flags, Variant_14221f3d0* variant);
void AS3_SPtr_SetPtr_2(uint64_t* slot, void* value);

Object_14221f3d0** fl_events_EventDispatcher_CreateGamePadAnalogEventObject(State_14221f3d0* state, Object_14221f3d0** result, Args_14221f3d0* args, void* handle, void* extra)
{
    *result = 0;

    Variant_14221f3d0 variant;
    AS3_Value_ctor(&variant, handle, args);

    Provider_14221f3d0* provider = state->source28->provider80;
    AS3_ASVM_constructInstance(provider, result, provider->unk330, 1, &variant);

    AS3_SPtr_SetPtr_2(&(*result)->unk50, extra);

    (*result)->flag5c |= 1;
    (*result)->flag5c &= 0xfd;
    (*result)->unk60 = args->unk08;
    (*result)->unk64 = args->unk11;
    (*result)->dbl68 = (double)args->flt14;
    (*result)->dbl70 = (double)args->flt18;

    variant.Release();
    return result;
}
}   // namespace f4m_14221f3d0

// @f4 0x14221f7a0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateIOErrorEventObject   as3_obj_events_eventdispatcher.cpp:475
namespace f4m_14221f7b0 {
extern uint64_t AS3_Traits_GetConstructor(uint64_t);
extern void fl_events_EventDispatcher_CreateIOErrorEventObject(uint64_t, uint64_t, uint64_t);

uint64_t fl_events_EventDispatcher_CreateIOErrorEventObject_2(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = AS3_Traits_GetConstructor((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  fl_events_EventDispatcher_CreateIOErrorEventObject((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_14221f7b0

// @f4 0x14221f7e0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateKeyboardEventObject   as3_obj_events_eventdispatcher.cpp:1300
namespace f4m_14221f7f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object6* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x320];
    unsigned char m320;
    uint8_t pad321[0x7];
    unsigned char m328;
    uint8_t pad329[0x97];
    unsigned char m3c0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    unsigned char m60;
    uint8_t pad61[0xb];
    unsigned char m6c;
    uint8_t pad6d[0xb];
    int m78;
};

struct Object7
{
    int m0;
    int m4;
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    unsigned char m10;
    signed char m11;
    unsigned char m12;
    unsigned char m13;
};

struct Object8
{
    int m0;
    int m4;
    int m8;
    unsigned char mc;
    uint8_t padd[0x3];
    unsigned char m10;
    signed char m11;
    unsigned char m12;
    unsigned char m13;
};

extern "C" void* AS3_Value_ctor(void*, void*, void*, void*);
extern "C" void AS3_Value_ReleaseInternal(void*);
extern "C" void AS3_Value_ReleaseWeakRef(void*);
extern "C" void* AS3_SPtr_SetPtr_2(void*, void*);
extern "C" void* AS3_ASVM_constructInstance(void*, void*, void*, int, void*);
extern "C" unsigned char GFx_EventId_ConvertKeyCodeToAscii(Object8*);

void* fl_events_EventDispatcher_CreateKeyboardEventObject(Object2* apArg1, Object* apArg2, Object7* apArg3, void* apArg4, void* apArg5)
{
    struct { int m0; uint8_t pad[0x1c]; } tmp_o;
    int& tmp = tmp_o.m0;
    apArg2->m0 = 0;
    AS3_Value_ctor(&tmp, apArg4, apArg3, apArg4);
    Object5* value2 = (Object5*)&apArg1->m28->m80->m328;
    if (apArg1->m28->m80->m3c0 == 0)
    {
        value2 = (Object5*)&apArg1->m28->m80->m320;
    }
    Object4* value3 = apArg1->m28->m80;
    AS3_ASVM_constructInstance(apArg1->m28->m80, apArg2, value2->m0, 1, &tmp);
    AS3_SPtr_SetPtr_2(&apArg2->m0->m50, apArg5);
    Object8* sub = (Object8*)&apArg2->m0->m60;
    Object6* value7 = apArg2->m0;
    sub->m0 = apArg3->m0;
    sub->m4 = apArg3->m4;
    sub->m8 = apArg3->m8;
    sub->mc = apArg3->mc;
    sub->m10 = apArg3->m10;
    sub->m11 = apArg3->m11;
    sub->m12 = apArg3->m12;
    sub->m13 = apArg3->m13;
    if (value7->m6c == 0)
    {
        unsigned char result4 = GFx_EventId_ConvertKeyCodeToAscii(sub);
        value7->m6c = result4;
    }
    apArg2->m0->m5c |= 1;
    apArg2->m0->m5c &= -3;
    if (value3->m3c0 != 0)
    {
        apArg2->m0->m78 = apArg3->m11;
    }
    uint32_t value = (uint32_t)tmp;
    if ((int)(value & 0x1f) > 9)
    {
        uint32_t shifted = value >> 9;
        if ((uint8_t)shifted & 1)
        {
            AS3_Value_ReleaseWeakRef(&tmp);
        }
        else
        {
            AS3_Value_ReleaseInternal(&tmp);
        }
    }
    return apArg2;
}
}   // namespace f4m_14221f7f0

// @f4 0x14221fa70
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateMouseCursorEventObject   as3_obj_events_eventdispatcher.cpp:507
namespace f4m_14221fa80 {
extern uint64_t AS3_Traits_GetConstructor(uint64_t);
extern void fl_events_EventDispatcher_CreateMouseCursorEventObject(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t fl_events_EventDispatcher_CreateMouseCursorEventObject_2(int64_t argument1,uint64_t argument2,uint64_t argument3,uint32_t argument4)
{
  uint64_t value1;

  value1 = AS3_Traits_GetConstructor((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  fl_events_EventDispatcher_CreateMouseCursorEventObject((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return argument2;
}
}   // namespace f4m_14221fa80

// @f4 0x14221fe20
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateNetStatusEvent   as3_obj_events_eventdispatcher.cpp:500
namespace f4m_14221fe30 {
extern uint64_t AS3_Traits_GetConstructor(uint64_t);
extern void fl_events_EventDispatcher_CreateNetStatusEvent(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t fl_events_EventDispatcher_CreateNetStatusEvent_2(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint64_t value1;

  value1 = AS3_Traits_GetConstructor((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  fl_events_EventDispatcher_CreateNetStatusEvent((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return argument2;
}
}   // namespace f4m_14221fe30

// @f4 0x14221ff50
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CreateProgressEventObject   as3_obj_events_eventdispatcher.cpp:453
namespace f4m_14221ff60 {
extern uint64_t AS3_Traits_GetConstructor(uint64_t);
extern void fl_events_EventDispatcher_CreateProgressEventObject(uint64_t, uint64_t, uint64_t);

uint64_t fl_events_EventDispatcher_CreateProgressEventObject_2(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = AS3_Traits_GetConstructor((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  fl_events_EventDispatcher_CreateProgressEventObject((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_14221ff60

// @f4 0x14221ff90
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateStatusEventObject   as3_obj_events_eventdispatcher.cpp:1342
namespace f4m_14221ffa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object5* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x378];
    void* m378;
};

struct Object5
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    unsigned char m60;
    uint8_t pad61[0x7];
    unsigned char m68;
};

struct Object6
{
    uint8_t pad0[0x18];
    Object7* m18;
    Object8* m20;
};

struct Object7
{
    void* m0;
};

struct Object8
{
    void* m0;
};

extern "C" void AS3_Value_ReleaseInternal();
extern "C" void AS3_Value_ReleaseWeakRef();
void* AS3_Value_ctor(void*, void*, void*, void*);
void* AS3_SPtr_SetPtr_2(void*, void*);
bool AS3_ASVM_constructInstance(void*, void*, void*, uint32_t, void*);
void GFx_ASString_op_assign(void*, unsigned __int64);

struct Value
{
    uint32_t m0;
    uint8_t pad[0x1c];
};

void AS3_Value_ReleaseWeakRef(Value*);
void AS3_Value_ReleaseInternal(Value*);

void* fl_events_EventDispatcher_CreateStatusEventObject(Object2* apArg1, Object* apArg2, Object6* apArg3, void* apArg4, void* apArg5)
{
    Value tmp;
    apArg2->m0 = 0;
    AS3_Value_ctor(&tmp, apArg4, apArg3, apArg4);
    AS3_ASVM_constructInstance(apArg1->m28->m80, apArg2, apArg1->m28->m80->m378, 1, &tmp);
    AS3_SPtr_SetPtr_2(&apArg2->m0->m50, apArg5);
    (&apArg2->m0->m5c)[0] |= 1;
    (&apArg2->m0->m5c)[0] &= 0xfd;
    GFx_ASString_op_assign(&apArg2->m0->m60, (((unsigned __int64)apArg3->m18->m0) & 0xfffffffffffffffc) + 0xc);
    GFx_ASString_op_assign(&apArg2->m0->m68, (((unsigned __int64)apArg3->m20->m0) & 0xfffffffffffffffc) + 0xc);
    uint32_t flags = (&tmp.m0)[0];
    if ((int)(flags & 0x1f) > 9)
    {
        if ((((uint8_t)(flags >> 9)) & 1) != 0)
        {
            AS3_Value_ReleaseWeakRef(&tmp);
            return apArg2;
        }
        AS3_Value_ReleaseInternal(&tmp);
    }
    return apArg2;
}
}   // namespace f4m_14221ffa0

// @f4 0x142220b60
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Dispatch   as3_obj_events_eventdispatcher.cpp:719
namespace f4m_142220b70 {
extern void AS3_SPtr_SetPtr_2(uint64_t, uint64_t);
extern void fl_events_EventDispatcher_DoDispatchEvent(uint64_t, uint64_t, uint64_t);

uint8_t fl_events_EventDispatcher_Dispatch(uint64_t argument1,int64_t argument2,uint64_t argument3)
{
  AS3_SPtr_SetPtr_2((uint64_t)(argument2 + 0x50), (uint64_t)(argument1));
  fl_events_EventDispatcher_DoDispatchEvent((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  return ~(*(uint8_t *)(argument2 + 0x5c) >> 2) & 1;
}
}   // namespace f4m_142220b70

// @f4 0x142221680
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ExecuteBubblePhase   as3_obj_events_eventdispatcher.cpp:790
namespace f4m_142221690 {
struct State_142221690 {
    uint8_t unk00[0x58];
    uint32_t status;
};

struct Sub_142221690 {
    uint8_t unk00[0x60];
    void* unk60;
};

struct Context_142221690 {
    uint8_t unk00[0x08];
    uint64_t count;
    uint8_t unk10[0x108];
    Sub_142221690** items;
};

bool fl_events_EventDispatcher_DispatchSingleEvent(Sub_142221690* item, State_142221690* state, int zero);
bool fl_events_Event_IsPropagationStopped(State_142221690* state);

bool fl_events_EventDispatcher_ExecuteBubblePhase(void* unused, State_142221690* state, Context_142221690* context)
{
    state->status = 3;
    uint64_t count = context->count;
    for (uint64_t i = 0; i < count; i++)
    {
        Sub_142221690* item = context->items[i];
        if (!fl_events_EventDispatcher_DispatchSingleEvent(item, state, 0))
        {
            void* flag = context->items[i]->unk60;
            if (flag != 0)
                *(uint16_t*)((uint8_t*)flag + 0x88) |= 0x20;
            return false;
        }
        if (fl_events_Event_IsPropagationStopped(state))
            return false;
    }
    return true;
}
}   // namespace f4m_142221690

// @f4 0x1422219a0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::ListenersHash::ForEachChild_GC   as3_obj_events_eventdispatcher.cpp:391
namespace f4m_1422219b0 {
namespace Scaleform { namespace GFx {
class ASString { public: void *pNode; };
namespace AS3 {
template<int> class RefCountCollector;
template<int> class RefCountBaseGC;
typedef RefCountCollector<328> Collector;
typedef void (*ChildOp)(Collector *, const RefCountBaseGC<328> **);
class VM {
public:
    void *pVTable;
    bool Initialized, InDestructor;
};
class Value {
public:
    unsigned long Flags;
    void *Bonus;
    unsigned __int64 value[2];
    bool IsValidWeakRef() const;
};
void ForEachChild_GC_Internal(Collector *, const Value &, ChildOp);
inline void ForEachChild_GC(Collector *prcc, const Value &value, ChildOp op) {
    enum { KindMask = 31 };
    unsigned long flags = value.Flags;
    if (static_cast<int>(flags & KindMask) > 10 && !(static_cast<unsigned char>(flags >> 9) & 1))
        ForEachChild_GC_Internal(prcc, value, op);
}
namespace Instances { namespace fl_events {
class EventDispatcher {
public:
    struct Listener { unsigned Priority; Value mFunction; };
    struct ListenerArray {
        Listener *Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };
    class ListenersHash {
    public:
        struct Entry { __int64 NextInChain; ASString Key; ListenerArray *Value; };
        struct Table { unsigned __int64 EntryCount, SizeMask; Entry Entries[1]; };
        Table *pTable;
        struct ConstIterator {
            const ListenersHash *pHash;
            __int64 Index;
            ConstIterator(const ListenersHash *hash, __int64 index) : pHash(hash), Index(index) {}
            bool IsEnd() const { return !pHash || !pHash->pTable || Index > (__int64)pHash->pTable->SizeMask; }
            const Entry &operator*() const { return pHash->pTable->Entries[Index]; }
            void operator++() {
                const Table *table = pHash->pTable;
                if (Index <= (__int64)table->SizeMask) { ++Index; while ((unsigned __int64)Index <= table->SizeMask && table->Entries[Index].NextInChain == -2) ++Index; }
            }
        };
        struct Iterator : ConstIterator { Iterator(const ConstIterator &it) : ConstIterator(it) {} };
        ConstIterator Begin() const {
            if (!pTable) return ConstIterator(0,0);
            unsigned __int64 i=0;
            while (i <= pTable->SizeMask && pTable->Entries[i].NextInChain == -2) ++i;
            return ConstIterator(this,i);
        }
        void ForEachChild_GC(Collector *, ChildOp, const VM &, const EventDispatcher &, bool) const;
    };
protected:
    void OnRemoveEventListener(const ASString &, bool, unsigned __int64);
};
extern void Scaleform_ArrayBase_RemoveAt(EventDispatcher::ListenerArray *, unsigned __int64);

// src: PC_PDB_2019 0x1422219b0
void EventDispatcher::ListenersHash::ForEachChild_GC(Collector *prcc, ChildOp op, const VM &vm, const EventDispatcher &ed, bool useCapture) const {
    for (Iterator it = Begin(); !it.IsEnd(); ++it) {
        ListenerArray *listeners = (*it).Value;
        if (!listeners) continue;
        if (vm.InDestructor) {
            for (unsigned __int64 i = 0, size = listeners->Size; i < size; ++i) {
                const Value &v = listeners->Data[i].mFunction;
                if (v.IsValidWeakRef()) AS3::ForEachChild_GC(prcc,v,op);
            }
        } else {
            for (unsigned __int64 i = 0, size = listeners->Size; i < size;) {
                const Value &v = listeners->Data[i].mFunction;
                if (v.IsValidWeakRef()) {
                    AS3::ForEachChild_GC(prcc,v,op);
                    ++i;
                } else {
                    Scaleform_ArrayBase_RemoveAt(listeners,i);
                    const_cast<EventDispatcher &>(ed).OnRemoveEventListener((*it).Key,useCapture,--size);
                }
            }
        }
    }
}
} } } } }
}   // namespace f4m_1422219b0

// @f4 0x1422222c0
// Scaleform::GFx::AS3::Object::GetVMSafe   as3_traits.h:935
namespace f4m_1422222d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

struct SPtrTraits
{
    uint8_t unknown000[0x80];
    VM* vm;
};

class Object
{
public:
    uint8_t unknown000[0x28];
    SPtrTraits* pTraits;

    VM& AS3_Object_GetVMSafe() const;
};

}
}
}

Scaleform::GFx::AS3::VM& Scaleform::GFx::AS3::Object::AS3_Object_GetVMSafe() const
{
    return *((SPtrTraits*)((uintptr_t)pTraits & ~(uintptr_t)1))->vm;
}
}   // namespace f4m_1422222d0

// @f4 0x1422222f0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::HasEventHandler   as3_obj_events_eventdispatcher.cpp:981
namespace f4m_142222300 {
namespace Scaleform {
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
public:
    size_t GetSize() const { return Size; }
};
template<class T> class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

template<class K, class V, class H> struct HashNode {
    struct NodeHashF {
        size_t operator()(const HashNode& node) const { return H()(node.First); }
    };
    struct NodeAltHashF {
        size_t operator()(const K& key) const { return H()(key); }
    };
    K First;
    V Second;
    bool operator==(const K& key) const { return First == key; }
};
template<class N, class H> class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    N Value;
    size_t GetCachedHash(size_t mask) const { return H()(Value) & mask; }
};
template<class N, class H> class HashsetCachedNodeEntry;
template<class T, class HashF, class AltHashF, class Alloc, class Entry> class HashSetBase {
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;
    template<class K> ptrdiff_t findIndexCore(const K& key, size_t hash) const {
        ptrdiff_t index = hash;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain == -2 || entry->GetCachedHash(pTable->SizeMask) != hash)
            return -1;
        for (;;) {
            if (entry->GetCachedHash(pTable->SizeMask) == hash && entry->Value == key)
                return index;
            index = entry->NextInChain;
            if (index == -1)
                return -1;
            entry = &pTable->Entries[index];
        }
    }
    template<class K> ptrdiff_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        size_t hash = AltHashF()(key);
        return findIndexCore(key, hash & pTable->SizeMask);
    }
public:
    template<class K> T* GetAlt(const K& key) {
        ptrdiff_t index = findIndexAlt(key);
        if (index >= 0)
            return &pTable->Entries[index].Value;
        return 0;
    }
};
template<class T, class H, class A, class Alloc, class Entry> class HashSet : public HashSetBase<T, H, A, Alloc, Entry> {};
template<class K, class V, class H, class Alloc, class Node = HashNode<K,V,H>,
         class Entry = HashsetCachedNodeEntry<Node, typename Node::NodeHashF>,
         class Set = HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Alloc, Entry> >
class Hash {
    Set Nodes;
public:
    V* Get(const K& key) {
        Node* node = Nodes.GetAlt(key);
        return node ? &node->Second : 0;
    }
};

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount, HashFlags, Size;
};
class ASConstString {
    ASStringNode* pNode;
public:
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
};
class ASString : public ASConstString {};
struct ASStringHashFunctor {
    size_t operator()(const ASString& string) const { return string.GetHashFlags(); }
};
namespace AS3 {
class VM;
class Traits;
class WeakProxy;
class GASRefCountBase;
struct ThunkInfo;
class Value {
    unsigned Flags;
    WeakProxy* pWeakProxy;
    union { GASRefCountBase* object; const ThunkInfo* thunk; unsigned index; } first;
    union { GASRefCountBase* receiver; const Traits* traits; } second;
};
template<class T> class SPtr { T* pObject; };
template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
protected:
    virtual void Finalize_GC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class Object : public GASRefCountBase {
    struct DynAttrsKey {
        struct HashFunctor;
        unsigned Attributes;
        ASString Name;
    };
    struct UserDataHolder;
    SPtr<Traits> pTraits;
    Hash<DynAttrsKey, Value, DynAttrsKey::HashFunctor, AllocatorLH<DynAttrsKey, 2> > DynAttrs;
    UserDataHolder* pUserData;
};
class Instance : public Object {};
namespace Instances {
namespace fl { class Object : public Instance {}; }
namespace fl_events {
class EventDispatcher : public fl::Object {
    struct Listener;
    typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenerArray;
    typedef HashNode<ASString, ListenerArray*, ASStringHashFunctor> ListenerNode;
    struct ListenersHash : Hash<ASString, ListenerArray*, ASStringHashFunctor,
                                AllocatorLH<ASString, 324>, ListenerNode,
                                HashsetNodeEntry<ListenerNode, ListenerNode::NodeHashF> > {};
    struct EventDispatcherImpl {
        ListenersHash CaptureListeners, BubbleListeners;
    };
    VM& Vm;
    AutoPtr<EventDispatcherImpl> pImpl;
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
};

// src: PC_PDB_2019 0x142222300
bool EventDispatcher::HasEventHandler(const ASString& type, bool useCapture) const
{
    if (pImpl.pObject) {
        ListenersHash& listeners = useCapture ? pImpl.pObject->CaptureListeners : pImpl.pObject->BubbleListeners;
        ListenerArray** found = listeners.Get(type);
        if (found && *found && (*found)->GetSize() > 0)
            return true;
    }
    return false;
}
}}}}}
}   // namespace f4m_142222300

// @f4 0x142224670
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::OnRemoveEventListener   as3_obj_events_eventdispatcher.cpp:1021
namespace f4m_142224680 {
// src: PC_PDB_2019 0x142224680

namespace Scaleform {
namespace GFx {

class DisplayObject;

class ASString {
public:
    const void* pNode;
};

namespace EventId {
enum IdCode {
    Id_Dummy = 0
};
}

namespace AS3 {

class EventChains {
public:
    void RemoveFromChain(EventId::IdCode id, GFx::DisplayObject* obj);
};

namespace Instances {
namespace fl_events {

struct ChainHolder142224680 {
    char f00[0x10];
    char* f10;              // 0x10
    char f18[0x138];
    EventChains chains;     // 0x150
    char f151[0xef];
    const void* s240;       // 0x240
    char f248[0x20];
    const void* s268;       // 0x268
    const void* s270;       // 0x270
    const void* s278;       // 0x278
    const void* s280;       // 0x280
    char f288[0x38];
    const void* s2c0;       // 0x2c0
    char f2c8[0x10];
    const void* s2d8;       // 0x2d8
    const void* s2e0;       // 0x2e0
    const void* s2e8;       // 0x2e8
    char f2f0[0x08];
    const void* s2f8;       // 0x2f8
    const void* s300;       // 0x300
    const void* s308;       // 0x308
    char f310[0x08];
    const void* s318;       // 0x318
    const void* s320;       // 0x320
};

struct VM142224680 {
    char f00[0x2d0];
    ChainHolder142224680* holder; // 0x2d0
};

struct Traits142224680 {
    char f00[0x70];
    unsigned char f70_low : 5; // 0x70
    unsigned char f70_b5 : 1;
    char f71[0x07];
    unsigned int f78;       // 0x78
    char f7c[0x04];
    VM142224680* vm;        // 0x80
};

struct Counter142224680 {
    char f00[0x12];
    unsigned char c12;      // 0x12
    unsigned char c13;      // 0x13
};

class EventDispatcher {
public:
    char f00[0x28];
    unsigned long long traitsRaw; // 0x28
    char f30[0x18];
    Counter142224680* counter;    // 0x48
    char f50[0x10];
    GFx::DisplayObject* dispObj;  // 0x60

protected:
    void OnRemoveEventListener(const ASString& type, bool useCapture, unsigned long long listener);
};

void EventDispatcher::OnRemoveEventListener(const ASString& type, bool useCapture, unsigned long long listener) {
    Traits142224680* tr = (Traits142224680*)(traitsRaw & ~1ULL);
    VM142224680* vm = tr->vm;
    ChainHolder142224680* h = vm->holder;
    if (!h) {
        return;
    }
    const void* s = type.pNode;
    int id;
    if (s == h->s270) {
        *(unsigned int*)(h->f10 + 0x2f80) |= 0x80000u;
        id = 2;
    } else if (s == h->s278) {
        id = 0x1000015;
    } else if (s == h->s280) {
        id = 0x1000016;
    } else if (s == h->s240) {
        id = 0x1000011;
    } else if (s == h->s268) {
        id = 0x1000012;
    } else if (s == h->s2c0) {
        id = 0x1000013;
    } else {
        if (h->s2e8 == s || h->s308 == s || h->s2d8 == s || h->s2e0 == s ||
            h->s300 == s || h->s2f8 == s || h->s320 == s || h->s318 == s) {
            if (useCapture) {
                if (counter->c12 < 0xff) {
                    --counter->c12;
                }
            } else {
                if (counter->c13 < 0xff) {
                    --counter->c13;
                }
            }
        }
        return;
    }

    if (listener != 0) {
        return;
    }
    Traits142224680* trRaw = (Traits142224680*)traitsRaw;
    switch (trRaw->f78) {
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16:
    case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d:
        if (((unsigned char)~((unsigned char)(((const unsigned char*)trRaw)[0x70] >> 5))) & 1) {
            vm->holder->chains.RemoveFromChain((EventId::IdCode)id, dispObj);
        }
        break;
    default:
        break;
    }
}

}
}
}
}
}
}   // namespace f4m_142224680

// @f4 0x142224c10
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::RemoveListenersForMovieDef   as3_obj_events_eventdispatcher.cpp:1094
namespace f4m_142224c20 {
// src: PC_PDB_2019 0x142224c20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, comparison)
    template <class Item>
    class Ptr
    {
    public:
        bool operator==(const Item* other) const { return pObject == other; }

        Item* pObject;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class Item, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class Item, class Heap, class Growth>
    struct ArrayDataBase
    {
        Item* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    template <class Item, class Heap, class Growth>
    struct ArrayData : public ArrayDataBase<Item, Heap, Growth>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class Item, class Heap, class Growth>
    class ArrayBase<ArrayData<Item, Heap, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Item& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveAt(unsigned __int64 index);

        ArrayData<Item, Heap, Growth> Data;
    };

    template <class Item, int Id, class Growth>
    class ArrayLH : public ArrayBase<ArrayData<Item, AllocatorLH<Item, Id>, Growth> >
    {
    };

    // src: PDB 1.10.155 (members)
    template <class Key, class Mapped>
    struct HashNode
    {
        Key First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class Item>
    struct HashsetNodeEntry
    {
        __int64 NextInChain;
        Item Value;

        bool IsEmpty() const { return NextInChain == -2; }   // an empty slot's chain mark
    };

    // src: PDB 1.10.155 (member, table layout, iterators, E)
    template <class Item, class Slot>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        struct ConstIterator
        {
            ConstIterator(const HashSetBase* owner, __int64 index) : pHash(owner), Index(index) {}

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const HashSetBase* pHash;
            __int64 Index;
        };

        struct Iterator : public ConstIterator
        {
            Iterator(const HashSetBase* owner, __int64 index) : ConstIterator(owner, index) {}

            Item& operator*() const { return const_cast<HashSetBase*>(this->pHash)->E(this->Index).Value; }
            Item* operator->() const { return &(operator*()); }
        };

        Slot& E(unsigned __int64 index) const { return ((Slot*)(pTable + 1))[index]; }

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (member, iterator types, Begin, End)
    template <class Key, class Mapped>
    class Hash
    {
    public:
        typedef HashSetBase<HashNode<Key, Mapped>, HashsetNodeEntry<HashNode<Key, Mapped> > > NodeSet;
        typedef typename NodeSet::Iterator Iterator;

        Iterator Begin() { return mHash.Begin(); }
        Iterator End() { return mHash.End(); }

        NodeSet mHash;
    };

    namespace GFx
    {
        class MovieDefImpl;

        // src: PDB 1.10.155 (member)
        class ASString
        {
        public:
            struct ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base; the hash's template chain is written as one level)
        template <class Mapped>
        class ASStringHash : public Hash<ASString, Mapped>
        {
        };

        namespace AS3
        {
            class VM;
            class VMAbcFile;
            class Traits;

            namespace Abc
            {
                // src: PDB 1.10.155 (size; its members are not used here)
                class File
                {
                public:
                    uint8_t unknown000[0x170];
                };
            }

            namespace ASVM
            {
                // src: PDB 1.10.155 (base, member)
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    Ptr<MovieDefImpl> pDefImpl;
                };
            }

            // src: PDB 1.10.155 (member, GetAbcFile)
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File.pObject; }

                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (slots 0-7, member, GetVM)
            class Traits
            {
            public:
                virtual void ForEachChild_GC();
                virtual ~Traits();
                virtual void Finalize_GC();
                virtual bool IsGlobal() const;
                virtual void GetName() const;
                virtual void GetQualifiedName() const;
                virtual unsigned int GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;

                VM& GetVM() const { return *pVM; }

                uint8_t unknown008[0x78];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, dereference)
            template <class Item>
            class SPtr
            {
            public:
                Item& operator*() const { return *pObject; }

                Item* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (members, kinds, helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kVTableInd = 7,
                    kVTableIndClosure = 17
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    uint8_t unknown000[0x8];
                    V2U _2;
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsValidWeakRef() const;
                const Traits& GetTraits() const { return *value.VS._2.pTraits; }
                Object* GetClosure() const { return value.VS._2.VObj; }

                unsigned long Flags;
                void* Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (GetValueTraits)
            class VM
            {
            public:
                Traits& GetValueTraits(const Value& value) const;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, nested types, RemoveListenersForMovieDef)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        struct Listener
                        {
                            unsigned int Priority;
                            Value mFunction;
                        };

                        typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenerList;

                        struct ListenersHash : public ASStringHash<ListenerList*>
                        {
                        };

                    protected:
                        void RemoveListenersForMovieDef(MovieDefImpl* defimpl, ListenersHash& hash);
                    };

                    void EventDispatcher::RemoveListenersForMovieDef(MovieDefImpl* defimpl, ListenersHash& hash)
                    {
                        for (ListenersHash::Iterator pos = hash.Begin(); pos != hash.End(); ++pos)
                        {
                            ListenerList* listeners = pos->Second;
                            for (unsigned __int64 index = 0; index < listeners->GetSize();)
                            {
                                Listener& entry = (*listeners)[index];
                                VMAbcFile* file = 0;

                                if (entry.mFunction.IsValidWeakRef())
                                {
                                    // a method slot names its traits directly; a closure through its object
                                    switch (entry.mFunction.GetKind())
                                    {
                                    case Value::kVTableInd:
                                        file = entry.mFunction.GetTraits().GetFilePtr();
                                        break;
                                    case Value::kVTableIndClosure:
                                        file = entry.mFunction.GetClosure()->GetTraits().GetFilePtr();
                                        break;
                                    default:
                                        file = GetVM().GetValueTraits(entry.mFunction).GetFilePtr();
                                        break;
                                    }

                                    if (file)
                                    {
                                        const ASVM::AbcFileWithMovieDef& abcFile =
                                            static_cast<const ASVM::AbcFileWithMovieDef&>(file->GetAbcFile());
                                        if (abcFile.pDefImpl == defimpl)
                                        {
                                            listeners->RemoveAt(index);
                                            continue;
                                        }
                                    }
                                }
                                ++index;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142224c20

// @f4 0x142224e70
// Scaleform::AutoPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcherImpl>::Reset   sf_autoptr.h:74
namespace f4m_142224e80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
class MemoryHeap
{
public:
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
    virtual void Free(void* p);
};
}

// Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
void EventDispatcher_ListenersHash_dtor(void*);

namespace Scaleform {
template <int Stat>
class NewOverrideBase
{
public:
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {
class EventDispatcher
{
public:
    class ListenersHash
    {
    public:
        void* pTable;
    };

    struct EventDispatcherImpl : public NewOverrideBase<323>
    {
        ListenersHash CaptureListeners;
        ListenersHash Listeners;
        unsigned short Flags;
        unsigned char CaptureButtonHandlersCnt;
        unsigned char ButtonHandlersCnt;
    };
};
}
}
}
}

template <class T>
class AutoPtr
{
public:
    void Reset(T* p, bool owner);
    T* pObject;
    bool Owner;
};

typedef GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcherImpl EventDispatcherImpl;

// src: PC_PDB_2019 0x142224e80
template <>
void AutoPtr<EventDispatcherImpl>::Reset(EventDispatcherImpl* p, bool owner)
{
    if (pObject != p)
    {
        if (pObject != 0 && Owner)
        {
            EventDispatcherImpl* old = pObject;
            Owner = false;
            EventDispatcher_ListenersHash_dtor(&old->Listeners);   // ~EventDispatcherImpl: ~ListenersHash, last member first
            EventDispatcher_ListenersHash_dtor(&old->CaptureListeners);
            Scaleform_Memory_pGlobalHeap->Free(old);
        }
        pObject = p;
    }
    Owner = (p != 0 && owner) ? true : false;
}
}
}   // namespace f4m_142224e80

// @f4 0x142225d20
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::afterOrientationGet   as3_obj_events_stageorientationevent.cpp:55
namespace f4m_142225d30 {
namespace Scaleform {
namespace GFx {

struct ASStringNode;

class ASStringManager {
public:
    char pad00[0x68];
    char NullStringNode[1];
};

struct ASStringNode {
    char pad00[0x08];
    ASStringManager* pManager;
    char pad10[0x08];
    unsigned int RefCount;

    void AddRef() {
        ++RefCount;
    }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }

    void SetNull() {
        AssignNode(reinterpret_cast<ASStringNode*>(&pNode->pManager->NullStringNode));
    }
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kString = 10,
        kObject = 12
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    ASStringNode* VStr;
    void* VObj2;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsNull() const {
        KindType k = GetKind();
        return ((static_cast<unsigned int>(k - kObject) <= 3) || (k == kString)) && (VStr == 0);
    }
};

struct Obj {
    char pad00[0x80];
    Value m_80;

    void GetString(ASString& result);
};

void Obj::GetString(ASString& result) {
    if (m_80.IsNull()) {
        result.SetNull();
    } else {
        result.AssignNode(m_80.VStr);
    }
}

}
}
}
}   // namespace f4m_142225d30

// @f4 0x142225e20
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::beforeOrientationGet   as3_obj_events_stageorientationevent.cpp:62
namespace f4m_142225e30 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }


    void ReleaseNode();
};

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

private:
    unsigned char allocatorState[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

namespace AS3 { class Value; }

class ASString : public ASConstString
{
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void operator=(const AS3::Value& value);


    void AssignNode(ASStringNode* node)
    {
        ++node->RefCount;
        pNode->Release();
        pNode = node;
    }
};

namespace AS3
{
class Value
{
public:
    bool IsNull() const
    {
        const unsigned kind = Flags & KindMask;
        return ((kind >= kObject && kind <= kThunkFunction) || kind == kString) && value.VStr == nullptr;
    }

    ASStringNode* GetStringNode() const { return value.VStr; }

private:
    enum KindType { kString = 10, kObject = 12, kThunkFunction = 15, KindMask = 0x1f };

    unsigned Flags;
    uintptr_t Bonus;
    union
    {
        ASStringNode* VStr;
        uintptr_t words[2];
    } value;
};
} // namespace AS3

inline void ASString::operator=(const AS3::Value& value)
{
    if (value.IsNull())
        AssignNode(GetManager()->GetNullStringNode());
    else
        AssignNode(value.GetStringNode());
}

namespace AS3
{

namespace Instances
{
namespace fl_events
{
class StageOrientationEvent
{
public:
    void beforeOrientationGet(ASString& result);

private:
    unsigned char objectState[0x60];
    Value BeforeOrientation;
};

// src: PC_PDB_2019 0x142225e30
void StageOrientationEvent::beforeOrientationGet(ASString& result)
{
    result = BeforeOrientation;
}
} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142225e30

// @f4 0x142227ab0
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::infoGet   as3_obj_events_netstatusevent.cpp:54
namespace f4m_142227ac0 {
namespace Scaleform
{
// src: PC_PDB_2019 Pickable
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace GFx
{

// src: reasoned names for the string node data and reference count
class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode() throw();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node)
    {
        ++pNode->RefCount;
    }

    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* text) throw();

    ASString CreateString(const char* text)
    {
        return ASString(CreateStringNode(text));
    }
};

namespace AS3
{

// src: PC_PDB_2019 RefCountBaseGC, Pickable and SPtr
template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }

    void Release() const
    {
        if (RefCount & 0x003FFFFF)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const throw();

    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    void* pCollector;
    mutable unsigned RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr(Pickable<T> other) : pObject(other.GetPtr()) {}
    ~SPtr() { Release(); }

    T* operator->() const { return pObject; }

    SPtr& operator=(const SPtr& other)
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

private:
    void Release()
    {
        if (pObject)
        {
            const uintptr_t tagged = reinterpret_cast<uintptr_t>(pObject);
            if (tagged & 1)
                pObject = reinterpret_cast<T*>(tagged - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class Value;
extern "C" void AS3_Value_ReleaseInternal(Value* value);

// src: PC_PDB_2019 Value; reasoned names for the ownership flags and value payload
class Value
{
public:
    Value(const ASString& value) throw();
    ~Value()
    {
        if (GetKind() > kNumber)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

private:
    enum Kind { kNumber = 9 };

    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1F); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void ReleaseWeakRef() throw();

    unsigned Flags;
    uintptr_t Bonus;
    uintptr_t ValueData;
    uintptr_t ClosureData;
};

// src: PC_PDB_2019 SlotInfo, Traits and Object
class SlotInfo
{
public:
    enum Attribute { aNone = 0 };
};

class VM;
class Traits : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return *pVM; }

private:
    std::aligned_storage<0x58, 8>::type SlotStorage;
    VM* pVM;
};

class Object : public RefCountBaseGC<328>
{
public:
    void AddDynamicSlotValuePair(const ASString& name, const Value& value, SlotInfo::Attribute attr) throw();

    VM& GetVM() const { return pTraits->GetVM(); }

private:
    Traits* pTraits;

protected:
    std::aligned_storage<0x18, 8>::type DynamicSlots;
};

namespace Instances
{
namespace fl
{

class Object : public AS3::Object {};

} // namespace fl
} // namespace Instances

// src: PC_PDB_2019 StringManager and VM; reasoned names for the builtin strings
class StringManager
{
public:
    ASStringNode* CreateStringNode(const char* text) const { return pManager->CreateStringNode(text); }

private:
    ASStringNode* BuiltinStrings[65];
    ASStringManager* pManager;
};

class FlashUI;

class VM
{
public:
    virtual ~VM();
    Pickable<Instances::fl::Object> MakeObject() const throw();
    StringManager& GetStringManager() const { return *pStringManager; }

private:
    FlashUI* pUI;
    StringManager* pStringManager;
};

namespace Instances
{
namespace fl_events
{

// src: PC_PDB_2019 Event and NetStatusEvent
class Event : public fl::Object
{
protected:
    std::aligned_storage<0x18, 8>::type EventState;
};

class NetStatusEvent : public Event
{
public:
    void infoGet(SPtr<fl::Object>& result);

private:
    ASString Code;
    ASString Level;
};

// src: PC_PDB_2019 0x142227ac0
void NetStatusEvent::infoGet(SPtr<fl::Object>& result)
{
    SPtr<fl::Object> pobj(GetVM().MakeObject());
    const StringManager& stringManager = GetVM().GetStringManager();
    {
        Value code(Code);
        pobj->AddDynamicSlotValuePair(ASString(stringManager.CreateStringNode("code")), code, SlotInfo::aNone);
    }
    {
        Value level(Level);
        pobj->AddDynamicSlotValuePair(ASString(stringManager.CreateStringNode("level")), level, SlotInfo::aNone);
    }
    result = pobj;
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142227ac0

// @f4 0x142228360
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::phaseGet   as3_obj_events_gestureevent.cpp:180
namespace f4m_142228370 {
extern "C" {
extern const char* phases[];
void* GFx_ASStringManager_CreateConstStringNode(void* creator, const char* name, size_t length, uint32_t flags);
void GFx_ASStringNode_ReleaseNode(void* node);
}

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint64_t unk00;
    void* manager;
    uint64_t unk10;
    int32_t refCount;
};

struct ASStringManager
{
    uint64_t unk00[13];
    ASStringNode emptyNode;
    uint64_t unk88[48];
    void* creator;
};

struct ASStringManagerHolder
{
    uint64_t unk00;
    uint64_t unk08;
    ASStringManager* manager;
};

struct ASStringData
{
    uint64_t unk00[16];
    ASStringManagerHolder* holder;
};

class ASString
{
public:
    ASStringNode* node;
};

namespace AS3 { namespace Instances { namespace fl_events {

class GestureEvent
{
    uint64_t unk00[5];
    ASStringData* data;
    uint64_t unk30[11];
    int32_t phase;

public:
    void phaseGet(ASString& result);
};

// src: PC_PDB_2019 0x142228370
void GestureEvent::phaseGet(ASString& result)
{
    const char* name = phases[static_cast<int64_t>(phase)];
    if (name != 0)
    {
        void* creator = data->holder->manager->creator;
        size_t length = strlen(name);
        ASStringNode* node = static_cast<ASStringNode*>(GFx_ASStringManager_CreateConstStringNode(creator, name, length, 0));
        node->refCount += 2;
        ASStringNode* oldNode = result.node;
        if (--oldNode->refCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(oldNode);
        }
        result.node = node;
        if (--node->refCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
    }
    else
    {
        ASStringNode* oldNode = result.node;
        ASStringManager* mgr = static_cast<ASStringManager*>(oldNode->manager);
        ASStringNode* node = &mgr->emptyNode;
        ++node->refCount;
        oldNode = result.node;
        if (--oldNode->refCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(oldNode);
        }
        result.node = node;
    }
}

}}} }}
}   // namespace f4m_142228370

// @f4 0x142228410
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::phaseSet   as3_obj_events_gestureevent.cpp:193
namespace f4m_142228420 {
struct ASStringManager { char unk00[0x68]; char emptyNode[1]; };
struct ASStringNode { const char* pData; ASStringManager* pManager; };
struct ASString { ASStringNode* pNode; };
class GestureEvent
{
public:
    char unk00[0x88];
    int Phase;
    void fl_events_GestureEvent_phaseSet(const void* result, const ASString& value);
};
// src: PC_PDB_2019 0x142228420
void GestureEvent::fl_events_GestureEvent_phaseSet(const void* result, const ASString& value)
{
    ASStringNode* n = value.pNode;
    if ((char*)n == (char*)n->pManager + 0x68) { Phase = 0; return; }
    const char* s = n->pData;
    if (!strcmp(s, "all")) Phase = 1;
    else if (!strcmp(s, "begin")) Phase = 2;
    else if (!strcmp(s, "end")) Phase = 3;
    else if (!strcmp(s, "update")) Phase = 4;
    else Phase = 0;
}
}   // namespace f4m_142228420

// @f4 0x142228740
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::removeEventListener   as3_obj_events_eventdispatcher.cpp:310
namespace f4m_142228750 {
struct Container_142224b70;

struct Context_142228750;
struct Element_142228750;
struct Object2_142228750;
struct Region_142228750;
struct State_142228750;

int64_t Scaleform_HashSetBase_findIndexCore(Region_142228750** slots, Context_142228750* context, uint64_t mask);
bool AS3_Value_IsValidWeakRef(uint64_t* value);
bool GFx_AS3_StrictEqual(uint64_t* value, void* arg);
void Scaleform_ArrayBase_RemoveAt(Container_142224b70*,uint64_t);
void fl_events_EventDispatcher_OnRemoveEventListener(State_142228750* state, Context_142228750* context, bool flag, uint64_t count);

struct Filter_142228750 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint32_t unk18;    
    uint32_t flags;    
};

struct Context_142228750 {
    Filter_142228750* filter;    
};

struct Element_142228750 {
    uint64_t unk00;    
    uint64_t field08;  
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
};

struct Object2_142228750 {
    Element_142228750* elements;    
    uint64_t count;                 
};

struct Object_142228750 {
    uint64_t unk00;                   
    Object2_142228750* collection; 
    uint64_t unk10;                   
};

struct Region_142228750 {
    uint64_t unk00;               
    uint64_t mask;                
    uint64_t unk10;               
    Object_142228750 entries[1];   
};

struct State_142228750 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
    uint64_t unk40;    
    Region_142228750** slots;    
};

void fl_events_EventDispatcher_removeEventListener(State_142228750* state, void* unused, Context_142228750* context, void* arg4, bool flag)
{
    Region_142228750** slot = state->slots;
    if (!slot)
        return;
    if (!flag)
        ++slot;
    Region_142228750* region = *slot;
    if (!region)
        return;

    uint64_t mask = context->filter->flags & region->mask;
    int64_t index = Scaleform_HashSetBase_findIndexCore(slot, context, mask);
    if (index < 0)
        return;

    Object_142228750* entry = &region->entries[index];
    if (!entry)
        return;
    Object2_142228750** slot2 = &entry->collection;
    if (!slot2)
        return;
    Object2_142228750* collection = *slot2;

    uint64_t count = collection->count;
    for (uint64_t i = 0; i < count; ++i)
    {
        Element_142228750* element = &collection->elements[i];
        if (AS3_Value_IsValidWeakRef(&element->field08) && GFx_AS3_StrictEqual(&element->field08, arg4))
        {
            Scaleform_ArrayBase_RemoveAt((Container_142224b70*)collection, i);
            fl_events_EventDispatcher_OnRemoveEventListener(state, context, flag, collection->count);
            break;
        }
    }
}
}   // namespace f4m_142228750

// @f4 0x142b1b130
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b1b140 {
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
}   // namespace f4m_142b1b140
