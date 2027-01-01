#include "f4_common.h"
#include <string.h>
#include <new.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14221df00
// Scaleform::GFx::AS3::Instances::fl_events::Event::Clone   as3_obj_events_event.cpp:253
namespace f4m_14221df10 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PC_PDB_2019 0x14221df10
                    SPtr<Event> Event::Clone() const
                    {
                        ASVM& asvm = static_cast<ASVM&>(GetVM());
                        StringManager& sm = asvm.GetStringManager();
                        SPtr<Event> result;
                        Value params[] = {Value(Type), Value(Bubbles), Value(Cancelable)};

                        if (GetTraits().IsUserDefined())
                        {
                            Multiname typePropName(asvm.GetPublicNamespace(), sm.CreateConstString("type"));
                            Multiname bubblesPropName(asvm.GetPublicNamespace(), sm.CreateConstString("bubbles"));
                            Multiname cancelablePropName(asvm.GetPublicNamespace(), sm.CreateConstString("cancelable"));
                            Value typeProp, bubblesProp, cancelableProp;
                            Event* self = const_cast<Event*>(this);
                            if (self->GetProperty(typePropName, typeProp))
                                params[0] = typeProp;
                            if (self->GetProperty(bubblesPropName, bubblesProp))
                                params[1] = bubblesProp;
                            if (self->GetProperty(cancelablePropName, cancelableProp))
                                params[2] = cancelableProp;
                        }

                        asvm.ConstructInstance(result, GetEventClass(), 3, params);
                        result->CurrentTarget = CurrentTarget;
                        result->Target = Target;
                        result->DefaultPrevented = DefaultPrevented;
                        result->PropagationStopped = PropagationStopped;
                        result->ImmPropagationStopped = ImmPropagationStopped;
                        result->Phase = Phase;

                        if (GetTraits().IsUserDefined())
                        {
                            Multiname targetPropName(asvm.GetPublicNamespace(), sm.CreateConstString("target"));
                            Multiname currentTargetPropName(asvm.GetPublicNamespace(), sm.CreateConstString("currentTarget"));
                            Multiname eventPhasePropName(asvm.GetPublicNamespace(), sm.CreateConstString("eventPhase"));
                            Value targetProp, currentTargetProp, eventPhaseProp;
                            Event* self = const_cast<Event*>(this);
                            if (self->GetProperty(targetPropName, targetProp) && targetProp.IsObject())
                                result->Target = targetProp.GetObject();
                            if (self->GetProperty(currentTargetPropName, currentTargetProp) && currentTargetProp.IsObject())
                                result->CurrentTarget = currentTargetProp.GetObject();
                            if (self->GetProperty(eventPhasePropName, eventPhaseProp))
                            {
                                eventPhaseProp.ToUInt32Value();
                                result->Phase = eventPhaseProp.AsUInt();
                            }
                        }
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221df10

// @f4 0x14221f1e0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateFocusEventObject   as3_obj_events_eventdispatcher.cpp:1543
namespace f4m_14221f1f0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    namespace GFx
    {
        class ASString;

        namespace AS3
        {
            class Object;

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                }

                namespace fl_events
                {
                    // stand-in: the controller index is at 0x70
                    class FocusEvent
                    {
                    public:
                        void* unk00[14];
                        UInt32 ControllerIdx;
                    };
                }
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* operator->() const { return pObject; }

                T* pObject;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kUInt = 3
                };

                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(0) { value.VBool = v; }
                Value(UInt32 v) : Flags(kUInt), Bonus(0) { value.VUInt = v; }
                // Value(Object*): unnamed in the symbol map
                static Value AS3_Value_ctor(Object* v);
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                bool IsRefCounted() const { return (int)(Flags & 0x1F) > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                union VU
                {
                    bool VBool;
                    UInt32 VUInt;
                    void* VPtr[2];
                } value;
            };

            // stand-in: only the fields reached here
            class ASVM
            {
            public:
                bool ExtensionsEnabled() const { return Extensions; }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv);

            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                void* unk00[103];
                SPtr<Object> FocusEventClass;
                SPtr<Object> FocusEventExClass;
                void* unk348[15];
                bool Extensions;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    ASVM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    ASVM* pVM;
                };
            }

            class Class
            {
            public:
                ASVM& GetVM() const { return pTraits->GetVM(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::FocusEvent> CreateFocusEventObject(const ASString& type, Instances::fl_display::DisplayObject* relatedObj, unsigned controllerIdx, bool shiftKey, unsigned keyCode);
                    };

                    // src: PC_PDB_2019 0x14221f1f0
                    SPtr<Instances::fl_events::FocusEvent> EventDispatcher::CreateFocusEventObject(const ASString& type, Instances::fl_display::DisplayObject* relatedObj, unsigned controllerIdx, bool shiftKey, unsigned keyCode)
                    {
                        ASVM& vm = GetVM();
                        SPtr<Instances::fl_events::FocusEvent> result;
                        Value params[] = {
                            Value(type),
                            Value(true),
                            Value(false),
                            Value::AS3_Value_ctor(reinterpret_cast<Object*>(relatedObj)),
                            Value(shiftKey),
                            Value((UInt32)keyCode)
                        };
                        vm.ConstructInstance(result, (vm.ExtensionsEnabled() ? vm.FocusEventExClass : vm.FocusEventClass).pObject, 6, params);
                        if (vm.ExtensionsEnabled())
                            result->ControllerIdx = controllerIdx;
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221f1f0

// @f4 0x14221f5f0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateIOErrorEventObject   as3_obj_events_eventdispatcher.cpp:1560
namespace f4m_14221f600 {
// src: PC_PDB_2019 0x14221f600 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* str) : pStr(str), Size(str ? strlen(str) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, AddRef, Release)
        struct ASStringNode
        {
            void ReleaseNode();

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) { pNode = node; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (CreateConstStringNode, CreateStringNode, CreateConstString, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* str, unsigned __int64 length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* str);

            ASString CreateConstString(const char* str) { return ASString(CreateConstStringNode(str, strlen(str), 0)); }
            ASString CreateString(const char* str) { return ASString(CreateStringNode(str)); }
        };

        // src: PDB 1.10.155 (members, CreateConstString, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* str) const { return pStringManager->CreateConstString(str); }
            ASString CreateString(const char* str) const { return pStringManager->CreateString(str); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class VM;
            class VMAppDomain;
            class WeakProxy;

            // src: PDB 1.10.155 (enum)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, KindType, constructors, destructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kBoolean = 1,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                explicit Value(const ASString& v);
                explicit Value(bool v) : Flags(kBoolean), Bonus() { value.VS._1.VBool = v; }
                ~Value() { Release(); }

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
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<VMAppDomain>
            {
            public:
                VMAppDomain& operator*() const { return *pObject; }

                VMAppDomain* pObject;
            };

            // src: PDB 1.10.155 (members, GetStringManager, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x188];
                SPtr<VMAppDomain> CurrentDomain;
                uint8_t unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (base, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_events
                {
                    class IOErrorEvent;
                }
            }

            // src: PDB 1.10.155 (member, constructor)
            template <>
            class SPtr<Instances::fl_events::IOErrorEvent>
            {
            public:
                SPtr() : pObject(0) {}

                Instances::fl_events::IOErrorEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateIOErrorEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::IOErrorEvent> CreateIOErrorEventObject(const char* errText);
                    };

                    // an "ioError" event (not bubbling, not cancelable) carrying the given text
                    SPtr<Instances::fl_events::IOErrorEvent> EventDispatcher::CreateIOErrorEventObject(const char* errText)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        SPtr<Instances::fl_events::IOErrorEvent> errorEvent;
                        Value params[] = { Value(vm.GetStringManager().CreateConstString("ioError")), Value(false),
                                           Value(false), Value(vm.GetStringManager().CreateString(errText)) };
                        Class* eventClass = GetVM().GetClass("flash.events.IOErrorEvent", GetVM().GetCurrentAppDomain());
                        vm.ConstructInstance(errorEvent, eventClass, 4, params);
                        return errorEvent;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221f600

// @f4 0x14221f910
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateMouseCursorEventObject   as3_obj_events_eventdispatcher.cpp:1591
namespace f4m_14221f920 {
// src: PC_PDB_2019 0x14221f920 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* str) : pStr(str), Size(str ? strlen(str) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, AddRef, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, operator=, AssignNode)
        class ASString : public ASConstString
        {
        public:
            void operator=(const ASString& source) { AssignNode(source.pNode); }

            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        class ASStringManager;

        // src: PDB 1.10.155 (members, GetBuiltinNodeHolder, GetBuiltin)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Kind type) const { return Builtins[type]; }
            const ASString& GetBuiltin(Kind type) const { return (const ASString&)GetBuiltinNodeHolder(type); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class VM;
            class VMAppDomain;
            class WeakProxy;

            // src: PDB 1.10.155 (enum value)
            enum BuiltinType
            {
                AS3Builtin_mouseCursorChange = 0x2e
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, KindType, constructors, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kBoolean = 1,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                explicit Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus() { value.VS._1.VBool = v; }
                ~Value() { Release(); }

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
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<VMAppDomain>
            {
            public:
                VMAppDomain& operator*() const { return *pObject; }

                VMAppDomain* pObject;
            };

            // src: PDB 1.10.155 (members, GetClass, GetCurrentAppDomain)
            class VM
            {
            public:
                Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                uint8_t unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                uint8_t unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (member, GetBuiltinsMgr)
            class MovieRoot
            {
            public:
                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

                uint8_t unknown000[0x160];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot, GetBuiltin, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                const ASString& GetBuiltin(BuiltinType type) const { return GetMovieRoot()->GetBuiltinsMgr().GetBuiltin(type); }

                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                MovieRoot* pMovieRoot;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (layout)
                    class Event
                    {
                        uint8_t unknown000[0x60];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, members, SetControllerIdx, SetCursor)
                    class MouseCursorEvent : public fl_events::Event
                    {
                    public:
                        void SetControllerIdx(unsigned long index) { mouseIdx = index; }
                        void SetCursor(const ASString& name) { cursor = name; }

                        ASString cursor;
                        unsigned long mouseIdx;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->)
            template <>
            class SPtr<Instances::fl_gfx::MouseCursorEvent>
            {
            public:
                SPtr() : pObject(0) {}

                Instances::fl_gfx::MouseCursorEvent* operator->() const { return pObject; }

                Instances::fl_gfx::MouseCursorEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateMouseCursorEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_gfx::MouseCursorEvent> CreateMouseCursorEventObject(const ASString& cursor,
                                                                                               unsigned int controllerIdx);
                    };

                    SPtr<Instances::fl_gfx::MouseCursorEvent> EventDispatcher::CreateMouseCursorEventObject(
                        const ASString& cursor, unsigned int controllerIdx)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        SPtr<Instances::fl_gfx::MouseCursorEvent> cursorEvent;
                        Value params[] = { Value(vm.GetBuiltin(AS3Builtin_mouseCursorChange)), Value(false), Value(true) };

                        Class* eventClass = GetVM().GetClass("scaleform.gfx.MouseCursorEvent", GetVM().GetCurrentAppDomain());
                        if (eventClass)
                        {
                            vm.ConstructInstance(cursorEvent, eventClass, 3, params);
                            cursorEvent->SetControllerIdx(controllerIdx);
                            cursorEvent->SetCursor(cursor);
                        }

                        return cursorEvent;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221f920

// @f4 0x142222360
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::InitLocalCoords   as3_obj_events_gestureevent.cpp:359
namespace f4m_142222370 {
extern const __m128 DAT_142c68f30, DAT_142c4c7e0;
extern void AS3_Value_ReleaseInternal(void *);

namespace Scaleform {
namespace Render {
template <class T> struct Point {
  T x, y;
  Point() {}
  Point(T x_, T y_) : x(x_), y(y_) {}
};
template <class T> struct Matrix2x4Data {
  T M[2][4];
};
template <class T>
class __declspec(align(16)) Matrix2x4 : public Matrix2x4Data<T> {
public:
  enum NoInit { NoInitValue };
  Matrix2x4(NoInit) {}
  Matrix2x4() {
    _mm_store_ps(M[0], DAT_142c68f30);
    _mm_store_ps(M[1], DAT_142c4c7e0);
  }
  Matrix2x4(const Matrix2x4 &other) {
    M[0][0] = other.M[0][0];
    M[0][1] = other.M[0][1];
    M[0][2] = other.M[0][2];
    M[0][3] = other.M[0][3];
    M[1][0] = other.M[1][0];
    M[1][1] = other.M[1][1];
    M[1][2] = other.M[1][2];
    M[1][3] = other.M[1][3];
  }
  void SetInverse(const Matrix2x4 &s) {
    T det = s.M[0][0] * s.M[1][1] - s.M[0][1] * s.M[1][0];
    if (det == 0) {
      M[0][0] = M[1][1] = 1;
      M[0][1] = M[0][2] = M[0][3] = M[1][0] = M[1][2] = M[1][3] = 0;
      M[0][3] = -s.M[0][3];
      M[1][3] = -s.M[1][3];
    } else {
      T r = T(1) / det;
      M[0][0] = s.M[1][1] * r;
      M[1][1] = s.M[0][0] * r;
      M[0][1] = -(s.M[0][1] * r);
      M[1][0] = -(s.M[1][0] * r);
      M[0][3] = -(M[0][0] * s.M[0][3] + M[0][1] * s.M[1][3]);
      M[1][3] = -(M[1][0] * s.M[0][3] + M[1][1] * s.M[1][3]);
    }
  }
  Point<T> Transform(const Point<T> &p) const {
    Point<T> out(p);
    out.y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    out.x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    return out;
  }
  Matrix2x4 GetInverse() const {
    Matrix2x4 inv(*this);
    Matrix2x4 src(inv);
    inv.SetInverse(src);
    return inv;
  }
  Point<T> TransformByInverse(const Point<T> &p) const {
    Matrix2x4 inv = GetInverse();
    return inv.Transform(p);
  }
};
} // namespace Render
namespace GFx {
class DisplayObjectBase {
public:
  Render::Matrix2x4<float> World() const {
    Render::Matrix2x4<float> result;
    GetWorldMatrix(&result);
    return result;
  }
  void GetWorldMatrix(Render::Matrix2x4<float> *) const;
};
namespace AS3 {
class Object;
class Value {
  unsigned Flags;
  void *Bonus;
  void *V[2];
  void ReleaseWeakRef();

public:
  void AssignUnsafe(Object *);
  Value(Object *obj) : Flags(0), Bonus(0) { AssignUnsafe(obj); }
  ~Value() {
    if (int(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        ReleaseWeakRef();
      else
        AS3_Value_ReleaseInternal(this);
    }
  }
};
class VMAppDomain;
class VM {
public:
  char state[416];
  VMAppDomain *CurrentDomain;
  VMAppDomain *current() const { return CurrentDomain; }
  bool IsOfType(const Value &, const char *, VMAppDomain &);
};
struct Traits {
  char traitData[128];
  VM *pVM;
};
class Object {
public:
  char objectData[40];
  Traits *pTraits;
  Traits &GetTraits() const { return *pTraits; }
  VM &GetVM() const { return *GetTraits().pVM; }
};
namespace Instances {
namespace fl_display {
class DisplayObject : public Object {
public:
  char displayState[48];
  GFx::DisplayObjectBase *pDispObj;
};
} // namespace fl_display
namespace fl_events {
class Event : public Object {
public:
  char eventState[32];
  Object *Target;
  Object *GetTarget() const { return Target; }
  char phaseState[8];
};
class GestureEvent : public Event {
  bool AltKey, CtrlKey, ShiftKey, CommandKey, ControlKey;

public:
  void InitLocalCoords();

private:
  double LocalX, LocalY, StageX, StageY;
  int Phase;
  bool LocalInitialized;
};
} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
using namespace Scaleform;
using namespace GFx::AS3;
using namespace Instances;
// src: PC_PDB_2019 0x142222370
void fl_events::GestureEvent::InitLocalCoords() {
  if (this->LocalInitialized)
    return;
  if (this->Target &&
      GetVM().IsOfType(Value(this->Target), "flash.display.DisplayObject",
                       *GetVM().current())) {
    Render::Matrix2x4<float> m(Render::Matrix2x4<float>::NoInitValue);
    m = static_cast<fl_display::DisplayObject *>(this->Target)
            ->pDispObj->World();
    float x = float(StageX);
    float y = float(StageY);
    Render::Point<float> stage;
    stage.x = x;
    stage.y = y;
    Render::Point<float> local = m.TransformByInverse(stage);
    this->LocalX = local.x;
    this->LocalY = local.y;
  } else {
    this->LocalX = this->LocalY = 0;
  }
  this->LocalInitialized = true;
}
}   // namespace f4m_142222370

// @f4 0x1422291a0
// Scaleform::GFx::AS3::Instances::fl_events::AccelerometerEvent::toString   as3_obj_events_accelerometerevent.cpp:134
namespace f4m_1422291b0 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_1422291b0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_1422291b0 {
    uint8_t pad00[0x10];
    StringManager_1422291b0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_1422291b0 {
    uint8_t pad00[0x80];
    VM_1422291b0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_1422291b0* pTraits;
    uint8_t pad30[0x30];

    VM_1422291b0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class AccelerometerEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats AccelerometerEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x1422291b0
void AccelerometerEvent::toString(ASString& result) {
    Value res;
    VM_1422291b0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("AccelerometerEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("timestamp")),
        Value(vm.GetStringManager().CreateConstString("accelerationX")),
        Value(vm.GetStringManager().CreateConstString("accelerationY")),
        Value(vm.GetStringManager().CreateConstString("accelerationZ"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422291b0

// @f4 0x1422294b0
// Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent::toString   as3_obj_events_applifecycleevent.cpp:66
namespace f4m_1422294c0 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_1422294c0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_1422294c0 {
    uint8_t pad00[0x10];
    StringManager_1422294c0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_1422294c0 {
    uint8_t pad00[0x80];
    VM_1422294c0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_1422294c0* pTraits;
    uint8_t pad30[0x30];

    VM_1422294c0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class AppLifecycleEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats AppLifecycleEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x1422294c0
void AppLifecycleEvent::toString(ASString& result) {
    Value res;
    VM_1422294c0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("AppLifecycleEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("status"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422294c0

// @f4 0x142229700
// Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent::toString   as3_obj_events_errorevent.cpp:63
namespace f4m_142229710 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_142229710 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_142229710 {
    uint8_t pad00[0x10];
    StringManager_142229710* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_142229710 {
    uint8_t pad00[0x80];
    VM_142229710* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_142229710* pTraits;
    uint8_t pad30[0x30];

    VM_142229710& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class ErrorEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats ErrorEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x142229710
void ErrorEvent::toString(ASString& result) {
    Value res;
    VM_142229710& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("ErrorEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("text")),
        Value(vm.GetStringManager().CreateConstString("errorID"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142229710

// @f4 0x1422299c0
// Scaleform::GFx::AS3::Instances::fl_events::Event::toString   as3_obj_events_event.cpp:211
namespace f4m_1422299d0 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        void formatToString(Value& result, unsigned argc, const Value* const argv);
                        void toString(ASString& result);
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PC_PDB_2019 0x1422299d0
                    void Event::toString(ASString& result)
                    {
                        Value res;
                        VM& vm = GetVM();
                        Value params[] = {
                            Value(vm.GetStringManager().CreateConstString(GetEventClassName())),
                            Value(vm.GetStringManager().CreateConstString("type")),
                            Value(vm.GetStringManager().CreateConstString("bubbles")),
                            Value(vm.GetStringManager().CreateConstString("cancelable")),
                            Value(vm.GetStringManager().CreateConstString("eventPhase"))
                        };
                        formatToString(res, 5, params);
                        res.Convert2String(result);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422299d0

// @f4 0x142229c10
// Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::toString   as3_obj_events_focusevent.cpp:131
namespace f4m_142229c20 {
extern "C" void AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    explicit ASString(ASStringNode* pnode) {
        pNode = pnode;
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    template <size_t N>
    ASString CreateConstString(const char (&pstr)[N]) {
        return ASString(CreateConstStringNode(pstr, N - 1, 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kThunkFunction = 9
    };

    union {
        uint32_t Flags;
        struct {
            uint32_t Kind : 5;
            uint32_t Reserved : 4;
            uint32_t WeakRef : 1;
        } Bits;
    };
    uint32_t Pad04;
    void* Bonus;
    uint64_t Data[2];

    Value() : Flags(0), Bonus(0) {}
    explicit Value(const ASString& v);

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsRefCounted() const {
        return GetKind() > kThunkFunction;
    }

    bool IsWeakRef() const {
        return Bits.WeakRef != 0;
    }

    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

class StringManagerHolder {
public:
    uint8_t pad00[0x208];
    ASStringManager* pStringManager;
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManagerHolder* pStringManagerHolder;

    ASStringManager& GetStringManager() const {
        return *pStringManagerHolder->pStringManager;
    }
};

namespace InstanceTraits {
class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};
} // namespace InstanceTraits

template <typename T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {

namespace fl_display {
class InteractiveObject;
} // namespace fl_display

namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    InstanceTraits::Traits* pTraits;
    uint8_t pad30[0x30];

    VM& GetVM() const { return *pTraits->pVM; }
    void formatToString(Value& result, unsigned int argc, const Value* const argv);
};

class FocusEvent : public Event {
public:
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;

    void toString(ASString& result);
};

// src: PC_PDB_2019 0x142229c20
void FocusEvent::toString(ASString& result) {
    Value res;
    VM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("FocusEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("keyCode"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142229c20

// @f4 0x142229f20
// Scaleform::GFx::AS3::Instances::fl_events::GeolocationEvent::toString   as3_obj_events_geolocationevent.cpp:210
namespace f4m_142229f30 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_142229f30 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_142229f30 {
    uint8_t pad00[0x10];
    StringManager_142229f30* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_142229f30 {
    uint8_t pad00[0x80];
    VM_142229f30* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_142229f30* pTraits;
    uint8_t pad30[0x30];

    VM_142229f30& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class GeolocationEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats GeolocationEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x142229f30
void GeolocationEvent::toString(ASString& result) {
    Value res;
    VM_142229f30& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("GeolocationEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("latitude")),
        Value(vm.GetStringManager().CreateConstString("longitude")),
        Value(vm.GetStringManager().CreateConstString("altitude")),
        Value(vm.GetStringManager().CreateConstString("hAccuracy")),
        Value(vm.GetStringManager().CreateConstString("vAccuracy")),
        Value(vm.GetStringManager().CreateConstString("speed")),
        Value(vm.GetStringManager().CreateConstString("heading")),
        Value(vm.GetStringManager().CreateConstString("timestamp"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142229f30

// @f4 0x14222a350
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::toString   as3_obj_events_gestureevent.cpp:246
namespace f4m_14222a360 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222a360 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222a360 {
    uint8_t pad00[0x10];
    StringManager_14222a360* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222a360 {
    uint8_t pad00[0x80];
    VM_14222a360* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222a360* pTraits;
    uint8_t pad30[0x30];

    VM_14222a360& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class GestureEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats GestureEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222a360
void GestureEvent::toString(ASString& result) {
    Value res;
    VM_14222a360& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("GestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222a360

// @f4 0x14222a810
// Scaleform::GFx::AS3::Instances::fl_events::IOErrorEvent::toString   as3_obj_events_ioerrorevent.cpp:75
namespace f4m_14222a820 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222a820 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222a820 {
    uint8_t pad00[0x10];
    StringManager_14222a820* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222a820 {
    uint8_t pad00[0x80];
    VM_14222a820* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222a820* pTraits;
    uint8_t pad30[0x30];

    VM_14222a820& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class IOErrorEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats IOErrorEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222a820
void IOErrorEvent::toString(ASString& result) {
    Value res;
    VM_14222a820& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("IOErrorEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("text"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222a820

// @f4 0x14222a9f0
// Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent::toString   as3_obj_events_keyboardevent.cpp:203
namespace f4m_14222aa00 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222aa00 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222aa00 {
    uint8_t pad00[0x10];
    StringManager_14222aa00* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222aa00 {
    uint8_t pad00[0x80];
    VM_14222aa00* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222aa00* pTraits;
    uint8_t pad30[0x30];

    VM_14222aa00& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class KeyboardEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats KeyboardEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222aa00
void KeyboardEvent::toString(ASString& result) {
    Value res;
    VM_14222aa00& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("KeyboardEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("charCode")),
        Value(vm.GetStringManager().CreateConstString("keyCode")),
        Value(vm.GetStringManager().CreateConstString("keyLocation")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222aa00

// @f4 0x14222ade0
// Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::toString   as3_obj_events_mouseevent.cpp:302
namespace f4m_14222adf0 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222adf0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222adf0 {
    uint8_t pad00[0x10];
    StringManager_14222adf0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222adf0 {
    uint8_t pad00[0x80];
    VM_14222adf0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222adf0* pTraits;
    uint8_t pad30[0x30];

    VM_14222adf0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class MouseEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats MouseEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222adf0
void MouseEvent::toString(ASString& result) {
    Value res;
    VM_14222adf0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("MouseEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("delta"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222adf0

// @f4 0x14222b2a0
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::toString   as3_obj_events_netstatusevent.cpp:87
namespace f4m_14222b2b0 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct EventStringMgrRef {
    uint8_t pad00[0x208];
    ASStringManager* pManager;

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(pManager->CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

struct EventVM {
    uint8_t pad00[0x10];
    EventStringMgrRef* StringManagerRef;

    EventStringMgrRef& GetStringManager() const {
        return *StringManagerRef;
    }
};

struct EventTraits {
    uint8_t pad00[0x80];
    EventVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual const char* GetEventName() const;

    uint8_t pad08[0x20];
    EventTraits* pTraits;
    uint8_t pad30[0x30];

    EventVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class NetStatusEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats NetStatusEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222b2b0
void NetStatusEvent::toString(ASString& result) {
    EventStringMgrRef& sm = GetVM().GetStringManager();
    Value params[] = {
        Value(sm.CreateConstString(GetEventName())),
        Value(sm.CreateConstString("type")),
        Value(sm.CreateConstString("bubbles")),
        Value(sm.CreateConstString("cancelable")),
        Value(sm.CreateConstString("info")),
        Value(sm.CreateConstString("target"))
    };
    Value res;
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222b2b0

// @f4 0x14222b520
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::toString   as3_obj_events_pressandtapgestureevent.cpp:118
namespace f4m_14222b530 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222b530 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222b530 {
    uint8_t pad00[0x10];
    StringManager_14222b530* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222b530 {
    uint8_t pad00[0x80];
    VM_14222b530* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222b530* pTraits;
    uint8_t pad30[0x30];

    VM_14222b530& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class PressAndTapGestureEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats PressAndTapGestureEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222b530
void PressAndTapGestureEvent::toString(ASString& result) {
    Value res;
    VM_14222b530& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("PressAndTapGestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("tapLocalX")),
        Value(vm.GetStringManager().CreateConstString("tapLocalY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222b530

// @f4 0x14222b9d0
// Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent::toString   as3_obj_events_progressevent.cpp:93
namespace f4m_14222b9e0 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222b9e0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222b9e0 {
    uint8_t pad00[0x10];
    StringManager_14222b9e0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222b9e0 {
    uint8_t pad00[0x80];
    VM_14222b9e0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222b9e0* pTraits;
    uint8_t pad30[0x30];

    VM_14222b9e0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class ProgressEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats ProgressEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222b9e0
void ProgressEvent::toString(ASString& result) {
    Value res;
    VM_14222b9e0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("ProgressEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("bytesLoaded")),
        Value(vm.GetStringManager().CreateConstString("bytesTotal"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222b9e0

// @f4 0x14222bc90
// Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent::toString   as3_obj_events_stageorientationevent.cpp:76
namespace f4m_14222bca0 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222bca0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222bca0 {
    uint8_t pad00[0x10];
    StringManager_14222bca0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222bca0 {
    uint8_t pad00[0x80];
    VM_14222bca0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222bca0* pTraits;
    uint8_t pad30[0x30];

    VM_14222bca0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class StageOrientationEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats StageOrientationEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222bca0
void StageOrientationEvent::toString(ASString& result) {
    Value res;
    VM_14222bca0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("StageOrientationEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("beforeOrientation")),
        Value(vm.GetStringManager().CreateConstString("afterOrientation"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222bca0

// @f4 0x14222bf10
// Scaleform::GFx::AS3::Instances::fl_events::StatusEvent::toString   as3_obj_events_statusevent.cpp:94
namespace f4m_14222bf20 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222bf20 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222bf20 {
    uint8_t pad00[0x10];
    StringManager_14222bf20* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222bf20 {
    uint8_t pad00[0x80];
    VM_14222bf20* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222bf20* pTraits;
    uint8_t pad30[0x30];

    VM_14222bf20& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class StatusEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats StatusEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222bf20
void StatusEvent::toString(ASString& result) {
    Value res;
    VM_14222bf20& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("StatusEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("code")),
        Value(vm.GetStringManager().CreateConstString("level"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222bf20

// @f4 0x14222c1d0
// Scaleform::GFx::AS3::Instances::fl_events::TextEvent::toString   as3_obj_events_textevent.cpp:75
namespace f4m_14222c1e0 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222c1e0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222c1e0 {
    uint8_t pad00[0x10];
    StringManager_14222c1e0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222c1e0 {
    uint8_t pad00[0x80];
    VM_14222c1e0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222c1e0* pTraits;
    uint8_t pad30[0x30];

    VM_14222c1e0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class TextEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats TextEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222c1e0
void TextEvent::toString(ASString& result) {
    Value res;
    VM_14222c1e0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("TextEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("text"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222c1e0

// @f4 0x14222c460
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::toString   as3_obj_events_touchevent.cpp:345
namespace f4m_14222c470 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222c470 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222c470 {
    uint8_t pad00[0x10];
    StringManager_14222c470* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222c470 {
    uint8_t pad00[0x80];
    VM_14222c470* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222c470* pTraits;
    uint8_t pad30[0x30];

    VM_14222c470& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class TouchEvent : public Event {
public:
    bool AltKey;
    bool CtrlKey;
    bool ShiftKey;
    bool CommandKey;
    bool ControlKey;
    uint8_t pad65[3];
    void* RelatedObj;
    double LocalX;
    double LocalY;
    double SizeX;
    double SizeY;
    double StageX;
    double StageY;
    double Pressure;
    long TouchPointID;
    bool PrimaryPoint;
    bool LocalInitialized;

    void toString(ASString& result);
};

// Formats TouchEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222c470
void TouchEvent::toString(ASString& result) {
    Value res;
    VM_14222c470& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("TouchEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("touchPointID")),
        Value(vm.GetStringManager().CreateConstString("isPrimaryTouchPoint")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("sizeX")),
        Value(vm.GetStringManager().CreateConstString("sizeY")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222c470

// @f4 0x14222ca70
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::toString   as3_obj_events_transformgestureevent.cpp:154
namespace f4m_14222ca80 {
extern "C" void AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_14222ca80 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_14222ca80 {
    uint8_t pad00[0x10];
    StringManager_14222ca80* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_14222ca80 {
    uint8_t pad00[0x80];
    VM_14222ca80* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_14222ca80* pTraits;
    uint8_t pad30[0x30];

    VM_14222ca80& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class TransformGestureEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats TransformGestureEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x14222ca80
void TransformGestureEvent::toString(ASString& result) {
    Value res;
    VM_14222ca80& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("TransformGestureEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("phase")),
        Value(vm.GetStringManager().CreateConstString("localX")),
        Value(vm.GetStringManager().CreateConstString("localY")),
        Value(vm.GetStringManager().CreateConstString("stageX")),
        Value(vm.GetStringManager().CreateConstString("stageY")),
        Value(vm.GetStringManager().CreateConstString("scaleX")),
        Value(vm.GetStringManager().CreateConstString("scaleY")),
        Value(vm.GetStringManager().CreateConstString("rotation")),
        Value(vm.GetStringManager().CreateConstString("offsetX")),
        Value(vm.GetStringManager().CreateConstString("offsetY")),
        Value(vm.GetStringManager().CreateConstString("ctrlKey")),
        Value(vm.GetStringManager().CreateConstString("altKey")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("commandKey")),
        Value(vm.GetStringManager().CreateConstString("controlKey"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222ca80

// @f4 0x14222d1f0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::willTrigger   as3_obj_events_eventdispatcher.cpp:340
namespace f4m_14222d200 {
namespace Scaleform {
namespace GFx {
class ASString {
public:
  struct Node {
    char stringData[28];
    unsigned HashFlags;
  };
  Node *pNode;
};
namespace AS3 {
namespace Instances {
namespace fl_events {
class EventDispatcher;
extern __int64 Scaleform_HashSetBase_findIndexCore(const void *, const ASString &, size_t);
extern void fl_events_EventDispatcher_CaptureEventFlow(EventDispatcher *, void *, void *);
extern void Scaleform_ArrayStaticBuff_Clear(void *);
extern void AS3_RefCountBaseGC_ReleaseInternal(void *);
struct ListenerArray {
  void *Data;
  size_t Size;
};
struct ListenerMap {
  struct Node {
    ASString Key;
    ListenerArray *Value;
  };
  struct Entry {
    ptrdiff_t next;
    Node data;
  };
  struct Table {
    size_t count, SizeMask;
    Entry Entries[1];
  } *pTable;
  Node *find(const ASString &type) const {
    Table *table = pTable;
    if (!table)
      return 0;
    ptrdiff_t i =
        Scaleform_HashSetBase_findIndexCore(this, type, type.pNode->HashFlags & table->SizeMask);
    return i >= 0 ? &table->Entries[i].data : 0;
  }
  ListenerArray **get(const ASString &type) const {
    Node *node = find(type);
    return node ? &node->Value : 0;
  }
  bool has(const ASString &type) const {
    ListenerArray **p = get(type);
    return p && *p && (*p)->Size > 0;
  }
};
struct Traits {
  char slots[112];
  unsigned __int64 Flags;
  bool isInstance() const {
    return (static_cast<unsigned char>(~(Flags >> 5)) & 1) != 0;
  }
  unsigned TraitsType;
  struct VM {
    char fields[48];
    void *heap;
  };
  VM *pVM;
};
struct FlowPtr {
  EventDispatcher *object;
  FlowPtr() : object(0) {}
  ~FlowPtr();
};
struct CaptureArray {
  void *heap;
  size_t Size, Capacity;
  FlowPtr Static[32];
  FlowPtr *Data;
  CaptureArray(void *h) : heap(h), Size(0), Capacity(32), Data(Static) {}
  ~CaptureArray() { Scaleform_ArrayStaticBuff_Clear(this); }
};
class EventDispatcher {
public:
  void *gcLinks[4];
  unsigned RefCount;
  Traits *pTraits;
  void *DynAttrs, *pUserDataHolder, *VMRef;
  struct Maps {
    ListenerMap capture, normal;
  } *pImpl;
  void *eventTarget;
  bool HasEventHandler(const ASString &t, bool capture) const {
    if (!pImpl)
      return false;
    return (capture ? pImpl->capture : pImpl->normal).has(t);
  }
  void willTrigger(bool &result, const ASString &type);
};
class DisplayEventDispatcher : public EventDispatcher {
public:
  void *pLoaderInfo;
  void *pDispObj;
};
inline FlowPtr::~FlowPtr() {
  EventDispatcher *p = object;
  if (p) {
    if (reinterpret_cast<size_t>(p) & 1)
      object =
          reinterpret_cast<EventDispatcher *>(reinterpret_cast<size_t>(p) - 1);
    else if (p->RefCount & 0x3fffff) {
      --p->RefCount;
      AS3_RefCountBaseGC_ReleaseInternal(p);
    }
  }
}
// src: PC_PDB_2019 0x14222d200
void EventDispatcher::willTrigger(bool &result, const ASString &type) {
  result = HasEventHandler(type, true);
  if (result)
    return;
  result = HasEventHandler(type, false);
  if (result)
    return;
  const unsigned trait = pTraits->TraitsType;
  if (trait >= 17 && trait <= 29 && pTraits->isInstance()) {
    CaptureArray captureArray(pTraits->pVM->heap);
    fl_events_EventDispatcher_CaptureEventFlow(this, static_cast<DisplayEventDispatcher *>(this)->pDispObj,
                  &captureArray);
    const size_t count = captureArray.Size;
    size_t i = 0;
    if (count) {
      FlowPtr *data = captureArray.Data;
      do {
        EventDispatcher *object = data[i].object;
        if (object->HasEventHandler(type, true)) {
          result = true;
          break;
        }
        result = object->HasEventHandler(type, false);
        if (result)
          break;
      } while (++i < count);
    }
  }
}
} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14222d200
