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

// @f4 0x14221fc90
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateNetStatusEvent   as3_obj_events_eventdispatcher.cpp:1573
namespace f4m_14221fca0 {
// src: PC_PDB_2019 0x14221fca0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, members pData and Size, the constructors from a pointer and a length and from a text)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}
        StringDataPtr(const char* pstr) : pStr(pstr), Size((pstr != 0) ? strlen(pstr) : 0) {}

        const char* pStr;
        size_t Size;
    };

    namespace GFx
    {
        class ASStringManager;
        class ASString;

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

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);

            ASString CreateConstString(const char* pstr)
            {
                return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
            }
        };

        // src: PDB 1.10.155 (class template, members Builtins and pStringManager, CreateConstString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
        };

        namespace AS3
        {
            class Object;
            class Class;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (enumeration, the first and the last built-in string: the count only)
            enum BuiltinType
            {
                AS3Builtin_Count = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                enum States
                {
                    State_InUse = 0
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
                void ReleaseInternal() const;
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, GetPtr,
            // AddRef, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                T* GetPtr() const { return pObject; }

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

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing, a flag and a
            // string, the destructor, the kind enumerators, GetKind, the weak-reference and kind helpers, Release,
            // ReleaseInternal, ReleaseWeakRef)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12
                };

                Value() : Flags(0), Bonus() {}
                Value(bool v) : Flags(kBoolean), Bonus(), value(v) {}
                Value(const ASString& v);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool v) : VBool(v) {}

                    bool VBool;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and CurrentDomain, GetStringManager, GetClass,
            // GetCurrentAppDomain); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
                Class* GetClass(const StringDataPtr& className, VMAppDomain& appDomain);

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x188];
                VMAppDomain* CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots up to Construct's neighbours (named by
            // their offset), GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknownVirtual030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, members ParentClass and pPrototype)
            class Class : public Object
            {
            private:
                SPtr<Class> ParentClass;
                SPtr<Object> pPrototype;
            };

            // src: PDB 1.10.155 (class, base, _constructInstance)
            class ASVM : public VM
            {
            public:
                // makes an instance of the class from the arguments; the result slot is an object pointer of the
                // instance's own type
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned argc = 0, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base): the net status event object
                    class NetStatusEvent : public Object
                    {
                    };
                }
            }

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, CreateNetStatusEvent)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::NetStatusEvent> CreateNetStatusEvent(const ASString& code, const ASString& level);

                    private:
                        unsigned char unknown050[0x10];
                    };

                    // written after the Scaleform GFx 4.3 source: makes a netStatus event of the flash.events.NetStatusEvent
                    // class with the event name, two false flags, the code and the level
                    SPtr<Instances::fl_events::NetStatusEvent> EventDispatcher::CreateNetStatusEvent(const ASString& code, const ASString& level)
                    {
                        ASVM& asvm = static_cast<ASVM&>(GetVM());
                        SPtr<Instances::fl_events::NetStatusEvent> evt;

                        Class* result = GetVM().GetClass("flash.events.NetStatusEvent", GetVM().GetCurrentAppDomain());

                        Value params[] = {
                            Value(asvm.GetStringManager().CreateConstString("netStatus")),
                            Value(false), Value(false), code, level
                        };
                        asvm.ConstructInstance(evt, result, sizeof(params) / sizeof(params[0]), params);

                        return evt;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221fca0

// @f4 0x142220bb0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::DispatchSingleEvent   as3_obj_events_eventdispatcher.cpp:826
namespace f4m_142220bc0 {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:825 (EventDispatcher::DispatchSingleEvent)
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Events/AS3_Obj_Events_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
// this one function needs; type text after the verified addEventListener donor 0x142225860 in the same unit)
// src: PC_PDB_2019 0x142220bc0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t UPInt;
typedef ptrdiff_t SPInt; }
namespace Scaleform {
typedef unsigned char UInt8;
typedef UInt8 UByte;
typedef unsigned short UInt16;
typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UInt64; }
namespace Scaleform {
typedef double Double; }
namespace Scaleform {
enum StatBasicValues {
StatGroup_Default = 0,
StatGroup_Core = 16,
Stat_Mem = StatGroup_Default + 1,
Stat_Default_Mem = Stat_Mem + 1,
StatHeap_Start = StatGroup_Core,
Stat_MaxId = 64 << 6,
Stat_EntryCount = 512, HeapId_Default = 1 }; enum StatGroup {
StatGroup_Renderer = 1 << 6,
StatGroup_RenderGen = 2 << 6,
StatGroup_GFxFontCache = 3 << 6,
StatGroup_GFxMovieData = 4 << 6,
StatGroup_GFxMovieView = 5 << 6,
StatGroup_GFxRenderCache = 6 << 6,
StatGroup_GFxPlayer = 7 << 6,
StatGroup_GFxIME = 8 << 6,
StatGroup_GFxAmp = 9 << 6,
Stat_Image_Mem = Stat_Default_Mem + 1, Stat_String_Mem, Stat_Debug_Mem, Stat_DebugHUD_Mem,
Stat_DebugTracker_Mem, Stat_StatBag_Mem, }; }
namespace Scaleform { template<class T> struct ListNode { union { T* pPrev; void* pVoidPrev; }; union { T* pNext; void* pVoidNext; }; };
template<class T, class B = T> class List { private: ListNode<B> Root; }; }
namespace Scaleform { class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { }; }
namespace Scaleform { struct AllocInfo { }; }
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> { public: struct HeapDesc { }; struct LimitHandler { }; protected:
virtual ~MemoryHeap() ; public:
virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
virtual void DestroyArena(UPInt arena) = 0;
virtual bool ArenaIsEmpty(UPInt arena) = 0;
virtual MemoryHeap* CreateHeap(const char* name,
const HeapDesc& desc) = 0;
virtual void SetLimitHandler(LimitHandler* handler) = 0;
virtual void SetLimit(UPInt newLimit) = 0;
virtual void AddRef() = 0;
virtual void Release() = 0;
virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
virtual void Free(void* ptr) = 0;
virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align) = 0;
virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info, int unused) = 0; }; }
namespace Scaleform { class Memory { public:
static MemoryHeap* pGlobalHeap;
static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size) { return heap->Alloc(size); }
static void* __stdcall AllocAutoHeap(const void* p, UPInt size) { return pGlobalHeap->AllocAutoHeap(p, size, (UPInt)0); }
static void __stdcall Free(void* p) { pGlobalHeap->Free(p); } };
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr; template<int Stat>
class NewOverrideBase { public:
void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; } void operator delete(void *p, Scaleform::MemoryHeap*) ;
}; }
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH { };
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH { }; template<class T>
class ConstructorPOD { }; template<class T>
class ConstructorMov { };
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> {}; }
namespace Scaleform {
struct ArrayDefaultPolicy {
ArrayDefaultPolicy() : Capacity(0) {} private: UPInt Capacity; };
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
typedef T ValueType; ArrayDataBase()
: Data(0), Size(0), Policy() {} ValueType* Data; UPInt Size; SizePolicy Policy; };
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> {
const MemoryHeap* pHeap; };
template<class T, class Allocator, class SizePolicy> struct ArrayDataCC :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class ArrayData> class ArrayBase { public:
typedef typename ArrayData::ValueType ValueType;
void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; } void operator delete(void *p, Scaleform::MemoryHeap*) ;
UPInt GetSize() const { return Data.Size; }
ValueType& operator [] (UPInt index) {
return Data.Data[index]; }
void InsertAt(UPInt index, const ValueType& val = ValueType()); protected: ArrayData Data; };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { }; }
namespace Scaleform { template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T> { };
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator { public:
typedef T ValueType; private: UPInt Size; UPInt NumPages; UPInt MaxPages; T** Pages; };
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > { private:
ValueType DefaultValue; }; }
namespace Scaleform { template<class C> class IdentityHash { };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
class Allocator = AllocatorGH<C>,
class Entry = HashsetCachedEntry<C, HashF> > class HashSetBase { public:
HashSetBase() : pTable(0) { }
template<class CRef>
inline void Add(void* pmemAddr, const CRef& key) {
UPInt hashValue = HashF()(key);
add(pmemAddr, key, hashValue); } template<class K>
C* GetAlt(const K& key) {
SPInt index = findIndexAlt(key); if (index >= 0)
return &E(index).Value; return 0; } private: template<class K>
SPInt findIndexAlt(const K& key) const { if (pTable == 0) return -1;
UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
return findIndexCore(key, hashValue); } template<class K>
SPInt findIndexCore(const K& key, UPInt hashValue) const {
UPInt index = hashValue;
const Entry* e = &E(index);
if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index)) return -1; while(1) {
if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key) { return index; }
index = e->NextInChain;
if (index == (UPInt)-1) break; e = &E(index); } return -1; }
template<class CRef>
void add(void* pmemAddr, const CRef& key, UPInt hashValue);
Entry& E(UPInt index) {
return *(((Entry*) (pTable + 1)) + index); }
const Entry& E(UPInt index) const {
return *(((Entry*) (pTable + 1)) + index); } struct TableType { UPInt EntryCount; UPInt SizeMask; }; TableType* pTable; };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
class Allocator = AllocatorGH<C>,
class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { public:
typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
template<class CRef>
inline void Add(const CRef& key) {
BaseType::Add(this, key); } };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
int SID = Stat_Default_Mem,
class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> { };
template<class C, class U, class HashF> struct HashNode { C First; U Second; struct NodeRef { const C* pFirst; const U* pSecond;
NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
inline UPInt GetHash() const { return HashF()(*pFirst); } }; template<class K>
bool operator == (const K& src) const { return (First == src); } template<class K>
static UPInt CalcHash(const K& data) { return HashF()(data); }
inline UPInt GetHash() const { return HashF()(First); } struct NodeHashF { template<class K>
UPInt operator()(const K& data) const { return data.GetHash(); } }; struct NodeAltHashF { template<class K>
UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); } }; };
template<class C, class HashF>
class HashsetNodeEntry { public: SPInt NextInChain; C Value;
bool IsEmpty() const { return NextInChain == -2; }
UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; } };
template<class C, class HashF>
class HashsetCachedNodeEntry { };
template<class C, class U,
class HashF = FixedSizeHash<C>,
class Allocator = AllocatorGH<C>,
class HashNode = Scaleform::HashNode<C,U,HashF>,
class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
class Container = HashSet<HashNode, typename HashNode::NodeHashF,
typename HashNode::NodeAltHashF, Allocator, Entry> > class Hash { public: Container mHash; public:
inline void Add(const C& key, const U& value) {
typename HashNode::NodeRef e(key, value); mHash.Add(e); }
inline U* Get(const C& key) {
HashNode* p = mHash.GetAlt(key);
return p ? &p->Second : 0; } };
template<class C, class U,
class HashF = FixedSizeHash<C>,
int SID = Stat_Default_Mem,
class HashNode = Scaleform::HashNode<C,U,HashF>,
class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> > class HashLH
: public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
: public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityLH
: public HashUncachedLH<C, U, HashF, SID> { }; }
namespace Scaleform { class WeakPtrProxy;
class RefCountImplCore { protected: int RefCount; public:
virtual ~RefCountImplCore(); };
class RefCountNTSImplCore { };
class RefCountImpl : public RefCountImplCore { };
class RefCountVImpl : public RefCountImplCore { };
class RefCountNTSImpl : public RefCountNTSImplCore { };
class RefCountWeakSupportImpl : public RefCountNTSImpl { };
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base { };
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> { }; template<class C> class Ptr { protected: C *pObject; public:
inline operator C* () const { return pObject; } }; template<class C> class WeakPtr { private:
mutable Ptr<WeakPtrProxy> pProxy; }; }
namespace Scaleform { namespace GFx { enum StatMovieView {
StatMV_Default = StatGroup_GFxMovieView, StatMV_Mem,
StatMV_MovieClip_Mem,
StatMV_ActionScript_Mem,
StatMV_ASString_Mem, StatMV_Text_Mem, StatMV_XML_Mem, StatMV_Other_Mem, StatMV_VM, StatMV_VM_VM_Mem,
StatMV_VM_CallFrame_Mem,
StatMV_VM_VTable_Mem,
StatMV_VM_SlotInfo_Mem,
StatMV_VM_SlotInfoHash_Mem,
StatMV_VM_CTraits_Mem,
StatMV_VM_Class_Mem,
StatMV_VM_ITraits_Mem,
StatMV_VM_Instance_Mem,
StatMV_VM_AbcFile_Mem,
StatMV_VM_AbcConstPool_Mem,
StatMV_VM_VMAbcFile_Mem,
StatMV_VM_Tracer_Mem, StatMV_Tks, StatMV_Advance_Tks, StatMV_Action_Tks, StatMV_Seek_Tks,
StatMV_Timeline_Tks, StatMV_Input_Tks, StatMV_Mouse_Tks,
StatMV_ScriptCommunication_Tks,
StatMV_GetVariable_Tks,
StatMV_SetVariable_Tks, StatMV_Invoke_Tks,
StatMV_InvokeAction_Tks, StatMV_Display_Tks,
StatMV_FontThrash_Tks,
StatMV_GradientGen_Tks,
StatMV_FontMiss_Tks, StatMV_Counters, StatMV_Invoke_Cnt,
StatMV_MCAdvance_Cnt,
StatMV_Tessellate_Cnt }; }}
namespace Scaleform { namespace GFx { class ASString;
class ASStringManager; struct ASStringNode { const char* pData;
ASStringManager* pManager; union {
ASStringNode* pLower;
ASStringNode* pNextAlloc; }; UInt32 RefCount; UInt32 HashFlags; void AddRef() { RefCount++; } void Release() {
if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); };
struct ASStringNodeHolder {
ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
ASStringNode* pNode; };
class ASConstString : protected ASStringNodeHolder { public:
explicit ASConstString(const ASString& other); public:
unsigned GetHashFlags() const { return pNode->HashFlags; }
ASStringNode* GetNode() const { return pNode; } };
class ASString : public ASConstString { public:
ASString(const ASString& src)
: ASConstString(src) { pNode->AddRef(); } ~ASString() { pNode->Release(); }
bool operator == (const ASString& str) const {
return pNode == str.pNode; } }; inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode()) { }
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT {
ASStringNodeHolder Builtins[Builtin_Count]; public:
const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin_Type btype) const { return Builtins[btype]; }
const ASString& GetBuiltin(Builtin_Type btype) const { return (const ASString&)GetBuiltinNodeHolder(btype); } };
struct ASStringHashFunctor {
inline UPInt operator() (const ASString& str) const {
return str.GetHashFlags(); } };
template<class U, class BaseType>
class ASStringHashBase : public BaseType { }; template <class U>
class ASStringHash : public ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, StatMV_ASString_Mem> > { }; }}
namespace Scaleform { namespace GFx { namespace AS3 { enum BuiltinType { AS3Builtin_empty_,
AS3Builtin_undefined, AS3Builtin_null, AS3Builtin_void, AS3Builtin_true, AS3Builtin_false, AS3Builtin_boolean, AS3Builtin_number, AS3Builtin_string,
AS3Builtin_function, AS3Builtin_object, AS3Builtin_xml, AS3Builtin_unknown, AS3Builtin_hitArea, AS3Builtin_comma, AS3Builtin_zero, AS3Builtin_NaN,
AS3Builtin_Infinity,
AS3Builtin_minusInfinity_,
AS3Builtin_objPrefix,
AS3Builtin_squareBracketClose,
AS3Builtin_namespace, AS3Builtin_global, AS3Builtin_length,
AS3Builtin_toString, AS3Builtin_valueOf, AS3Builtin_Class, AS3Builtin_Date,
AS3Builtin_activate, AS3Builtin_added,
AS3Builtin_addedToStage, AS3Builtin_removed,
AS3Builtin_removedFromStage,
AS3Builtin_deactivate,
AS3Builtin_enterFrame,
AS3Builtin_frameConstructed,
AS3Builtin_exitFrame, AS3Builtin_timer,
AS3Builtin_timerComplete,
AS3Builtin_complete,
AS3Builtin_progress,
AS3Builtin_socketData, AS3Builtin_open, AS3Builtin_init, AS3Builtin_render, AS3Builtin_resize,
AS3Builtin_mouseCursorChange, AS3Builtin_click,
AS3Builtin_doubleClick,
AS3Builtin_mouseDown,
AS3Builtin_mouseMove,
AS3Builtin_mouseOut,
AS3Builtin_mouseOver, AS3Builtin_mouseUp,
AS3Builtin_mouseWheel, AS3Builtin_rollOut,
AS3Builtin_rollOver, AS3Builtin_keyDown, AS3Builtin_keyUp,
AS3Builtin_gamePadAnalogChange, AS3Builtin_update, AS3Builtin_status,
AS3Builtin_textInput, AS3Builtin_change, AS3Builtin_scroll,
AS3BuiltinConst_Count_ }; class StringManager
: public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> { }; }}} namespace Scaleform {
enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class Class; class VM; class VMAppDomain;
template<typename T>
class SPtr
{
public:
    typedef T ObjType;
    SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
    SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator = (const SPtr& other) { return Set(other); }
    SPtr& operator = (ObjType* p) { return SetPtr(p); }
    SPtr& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p) p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
    SPtr& Set(const SPtr& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    ObjType* operator -> () const { return pObject; }
    ObjType& operator * () const { return *pObject; }
    ObjType* GetPtr() const { return pObject; }
    operator ObjType*() const { return pObject; }
private:
    void AddRef() const
    {
        if (pObject) pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
    mutable ObjType* pObject;
};
namespace ClassTraits { class Traits; } namespace Abc { class MbiInd { }; } }}}
namespace Scaleform { class Key { public: enum Code { None = 0, A = 65, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z, Num0 = 48,
Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9, KP_0 = 96, KP_1, KP_2, KP_3, KP_4, KP_5, KP_6, KP_7, KP_8, KP_9, KP_Multiply, KP_Add, KP_Enter,
KP_Subtract, KP_Decimal, KP_Divide, F1 = 112, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12, F13, F14, F15, Backspace = 8, Tab, Clear = 12, Return, Shift = 16,
Control, Alt, Pause, CapsLock = 20, Escape = 27, Space = 32, PageUp, PageDown, End = 35, Home, Left, Up, Right, Down, PrintScreen = 44, Insert = 45, Delete,
Help, NumLock = 144, ScrollLock = 145, LeftShift = 160, RightShift, LeftControl, RightControl, LeftAlt, RightAlt, Semicolon = 186, Equal = 187, Comma = 188,
Minus = 189, Period = 190, Slash = 191, Bar = 192, BracketLeft = 219, Backslash = 220, BracketRight = 221, Quote = 222, OEM_AX = 0xE1, OEM_102 = 0xE2,
ICO_HELP = 0xE3, ICO_00 = 0xE4, KeyCount }; }; }
namespace Scaleform { namespace GFx {
class Event : public NewOverrideBase<Stat_Default_Mem> { public: enum EventType { Unknown, MouseMove, MouseDown, MouseUp, MouseWheel, KeyDown, KeyUp,
SceneResize, SetFocus, KillFocus, TouchBegin, TouchEnd, TouchMove, TouchTap, GestureBegin, Gesture, GestureEnd, GestureSimple, GamePadAnalog,
OrientationChanged, AppLifecycle, DoShowMouse, DoHideMouse, DoSetMouseCursor, EnableClipping, DisableClipping, Accelerometer, Geolocation, Status, Char, IME };
};
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem> { public: class IListener { public:
virtual ~IListener() ; }; protected:
IListener* pListener; class KeyQueue { private:
enum { KeyQueueSize = 100 }; struct KeyRecord { UInt32 wcharCode; short code;
Event::EventType event; UByte ascii;
} Buffer[KeyQueueSize]; unsigned PutIdx; unsigned GetIdx; unsigned Count; public: } KeyQueue;
UByte Keymap[Key::KeyCount / 8 + 1]; }; }}
namespace Scaleform { namespace Render { template <class T> class Point { public: T x; T y; }; template <class T> class RectData { }; template <class T>
class Rect : public RectData<T> { };
typedef Point<float> PointF;
typedef Rect<float> RectF; template<>
class RectData<float> { public:
__declspec(align(16)) float x1; }; }}
namespace Scaleform { namespace Render { class Color { }; }}
namespace Scaleform { namespace Render {
template <typename T> class Matrix2x4Data { public:
static const unsigned Rows = 2; T M[Rows][4]; };
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> { };
typedef Matrix2x4<float> Matrix2F; }}
namespace Scaleform { enum GStatRenderer {
StatRender_Default = StatGroup_Renderer, StatRender_Mem,
StatRender_MeshStaging_Mem,
StatRender_RenderPipeline_Mem,
StatRender_MeshCacheMgmt_Mem,
StatRender_Context_Mem,
StatRender_NodeData_Mem,
StatRender_TreeCache_Mem,
StatRender_TextureManager_Mem,
StatRender_MatrixPool_Mem,
StatRender_Text_Mem, StatRender_Font_Mem }; }
namespace Scaleform { namespace Render {
template <typename T> class Matrix3x4Data { public:
static const unsigned Rows = 3; T M[Rows][4]; };
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T> { };
typedef Matrix3x4<float> Matrix3F; }}
namespace Scaleform { namespace Render {
template <typename T> class Matrix4x4Data { public:
static const unsigned Rows = 4; T M[Rows][4]; };
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> { };
typedef Matrix4x4<float> Matrix4F; }}
namespace Scaleform { namespace GFx {
using Render::Color;
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state) {
(state) ? (pvalue |= mask) : (pvalue &= (~mask)); } }}
namespace Scaleform { namespace GFx { namespace AS3 { class Traits; class WeakProxy; namespace Instances { class Function;
class ThunkFunction; }
namespace Instances { namespace fl { class GlobalObject; class Namespace; } }
namespace InstanceTraits { class Traits; } struct ThunkInfo { }; enum StrongRefType { StrongRefValue }; class Value { public:
typedef Double Number; enum KindType { kUndefined = 0, kBoolean, kInt, kUInt, kNumber, kThunk, kMethodInd, kVTableInd, kInstanceTraits, kClassTraits, kString,
kNamespace, kObject, kClass, kFunction, kThunkFunction, kThunkClosure, kVTableIndClosure, }; public: inline
Value(const Value& other)
: Flags(other.Flags)
, Bonus(other.Bonus)
, value(other.value) { other.AddRef(); } ~Value() { Release(); }
Value() : Flags(kUndefined) { }
Value(const Value& other, StrongRefType); public:
bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
bool IsValidWeakRef() const; bool MakeWeakRef(); public:
enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 }; inline
KindType GetKind() const {
return static_cast<KindType>(Flags & kindMask); } public:
static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
bool IsRefCounted() const { return IsRefCounted(GetKind()); }
void SetKind(KindType v) { Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v)); }
void SetUndefined() { Release(); SetKind(kUndefined); } private:
void AddRefInternal() const;
void ReleaseInternal();
void AddRefWeakRef() const;
void ReleaseWeakRef(); inline void AddRef() const { if (IsRefCounted()) { if (IsWeakRef()) AddRefWeakRef(); else AddRefInternal(); } } inline void Release() {
if (IsRefCounted()) { if (IsWeakRef()) ReleaseWeakRef(); else ReleaseInternal(); } } private: union Extra {
Extra() : pWeakProxy(0) {}
Extra(WeakProxy* v) : pWeakProxy(v) {}
WeakProxy* pWeakProxy; }; union V1U { bool VBool; SInt32 VInt; UInt32 VUInt; ASStringNode* VStr; Object* VObj; Class* VClass;
Instances::Function* VFunct;
const ThunkInfo* VThunk;
Instances::ThunkFunction* VThunkFunct;
Instances::fl::Namespace* VNs;
InstanceTraits::Traits* ITr;
ClassTraits::Traits* CTr; }; union V2U { Object* VObj;
const Traits* pTraits; }; struct VStruct { V1U _1; V2U _2; }; union VU { public: VU() {}
VU(bool v) { VS._1.VBool = v; }
VU(SInt32 v) { VS._1.VInt = v; }
VU(UInt32 v) { VS._1.VUInt = v; }
VU(float v) { VNumber = v; }
VU(Number v) { VNumber = v; }
VU(ASStringNode* v) { VS._1.VStr = v; }
VU(Object* v) { VS._1.VObj = v; }
VU(Class* v) { VS._1.VClass = v; }
VU(Instances::Function* v) { VS._1.VFunct = v; }
VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
VU(Object* p, const ThunkInfo& f) { VS._2.VObj = p; VS._1.VThunk = &f; }
VU(Object* p, SInt32 v) { VS._2.VObj = p; VS._1.VInt = v; }
VU(SInt32 v, const Traits& tr) {
VS._2.pTraits = &tr; VS._1.VInt = v; } public:
operator bool&() { return VS._1.VBool; }
operator bool() const { return VS._1.VBool; }
operator SInt32&() { return VS._1.VInt; }
operator SInt32() const { return VS._1.VInt; }
operator UInt32&() { return VS._1.VUInt; }
operator UInt32() const { return VS._1.VUInt; }
operator UPInt() const { return VS._1.VUInt; }
operator Number&() { return reinterpret_cast<Number&>(VNumber); }
operator Number() const { return VNumber; }
operator ASStringNode*() const { return VS._1.VStr; }
operator Object*() const { return VS._1.VObj; }
operator Class*() const { return VS._1.VClass; }
operator Instances::Function*() const { return VS._1.VFunct; }
operator const ThunkInfo&() const { return *VS._1.VThunk; }
operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
operator Instances::fl::Namespace*() const { return VS._1.VNs; }
Instances::Function* GetFunct() const { return VS._1.VFunct; }
const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
const Traits& GetTraits() const { return *VS._2.pTraits; } public: double VNumber; VStruct VS; }; private: UInt32 Flags; Extra Bonus; VU value; };
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value> ValueArrayDH;
typedef ValueArrayDH ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
bool StrictEqual(const Value& x, const Value& y); }}}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex { }; }}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem> { }; }
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC
{
    template<typename T> friend class SPtr;
    enum OperationGC { Operation_Release };
    enum Generation { Gen_NewBorn = 0, Gen_Young = 1, Gen_Old = 2, Gen_Max = Gen_Old };
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        void*   _pRCC;
        UPInt   pRCCRaw;
    };
    union
    {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union
    {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32 RefCount;
private:
    void ReleaseInternal() const;
public:
    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }
protected:
    virtual ~RefCountBaseGC() { }
    virtual void Finalize_GC() { }
    virtual void ForEachChild_GC() const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat> { };
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType { }; }}}
namespace Scaleform { namespace GFx { namespace AS3 { class VMAbcFile; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem> TOpCode;
typedef const TOpCode::ValueType* TOpCodeVTP;
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { }; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { class SlotInfo { }; }}}
namespace Scaleform {
template<class T> class AutoPtr { public:
AutoPtr<T>& operator=(T* p);
T* operator->() const { return pObject; }
operator bool(void) const { return pObject != 0; } private: T* pObject; bool Owner; }; }
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinTraitsType { Traits_Unknown, Traits_Boolean, Traits_SInt, Traits_UInt, Traits_Number, Traits_String, Traits_Namespace, Traits_Array, Traits_Date,
Traits_Function, Traits_Dictionary,
Traits_Vector_object, Traits_QName, Traits_XML, Traits_XMLList, Traits_Activation, Traits_Catch,
Traits_DisplayObject_Begin,
Traits_DisplayObject = Traits_DisplayObject_Begin,
Traits_InteractiveObject, Traits_Shape, Traits_MorphShape, Traits_AVM1Movie, Traits_Bitmap,
Traits_SimpleButton,
Traits_DisplayObjectContainer, Traits_Sprite, Traits_MovieClip, Traits_Stage, Traits_Loader,
Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String }; namespace Instances {
namespace fl {
class GlobalObjectCPP; } }
class Object : public GASRefCountBase { public: struct DynAttrsKey { struct HashFunctor { }; };
typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType; public: virtual ~Object(); public:
const Traits& GetTraits() const { return *pTraits; } VM& GetVM() const;
BuiltinTraitsType GetTraitsType() const; protected:
struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem> { }; private:
SPtr<Traits> pTraits;
DynAttrsType DynAttrs;
UserDataHolder* pUserDataHolder; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { }; class Slots { public:
typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType; private: struct Pair { };
typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
UPInt FirstOwnSlotNum;
const Slots* Parent; VArrayType VArray; SetType Set; };
namespace ClassTraits { class ClassClass; class Function; }
class Traits : public GASRefCountBase, public Slots { public:
BuiltinTraitsType GetTraitsType() const { return TraitsType; }
virtual ASString GetName() const = 0; public:
bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; } public: VM& GetVM() const { return *pVM; } protected:
AbsoluteIndex FirstOwnSlotInd;
UPInt FixedValueSlotNumber; private: enum {
ArrayLikeOffset = 0,
ObjectTypeOffset = 1,
IsInterfaceOffset = 2, HasTailOffset = 3,
IsAbcObjectOffset = 4, IsClassOffset = 5, IsFinalOffset = 6, TmpBitOffset = 7, }; enum {
ArrayLikeMask = 1 << ArrayLikeOffset,
ObjectTypeMask = 1 << ObjectTypeOffset,
IsInterfaceMask = 1 << IsInterfaceOffset,
HasTailMask = 1 << HasTailOffset,
IsAbcObjectMask = 1 << IsAbcObjectOffset,
IsClassMask = 1 << IsClassOffset,
IsFinalMask = 1 << IsFinalOffset,
TmpBitMask = 1 << TmpBitOffset, }; unsigned MemSize;
mutable SPInt Flags;
BuiltinTraitsType TraitsType; VM* pVM; };
namespace ClassTraits {
class Traits : public AS3::Traits { }; } inline
BuiltinTraitsType Object::GetTraitsType() const {
return GetTraits().GetTraitsType(); } inline
VM& Object::GetVM() const {
return GetTraits().GetVM(); } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
class Traits : public AS3::Traits { };
class CTraits : public Traits { }; }
class Instance : public AS3::Object { }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
class Object : public Instance { }; }}
namespace ClassTraits { namespace fl {
class Object : public Traits { }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { class Function; } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
class Namespace : public fl::Object { }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 { class FlashUI { public:
enum StateType {sError, sBreakpoint, sPreStep, sStep}; public:
virtual ~FlashUI() ; protected: StateType State; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 { class VSBase { public:
typedef Value ValueType; protected:
ValueType* pCurrent; ValueType* pStack; };
class ValueStack : public VSBase { public: struct Page { }; private: Page* pCurrentPage; Page* pReserved; }; class VRFBase { public:
typedef Value ValueType; protected: UInt16 ReservedNum; ValueType* pRF; };
class ValueRegisterFile : public VRFBase { public: struct Page { }; private:
UInt16 MaxAllocatedPageSize; Page* pCurrentPage; Page* pReserved; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl { class Boolean; class Number; class int_; class uint; class String; class Array; class Catch; class QName; class Domain; }
namespace fl_vec { class Vector; class Vector_int; class Vector_uint;
class Vector_double;
class Vector_String; } namespace fl_system {
class ApplicationDomain; } }
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> { private: bool DiscardResult;
UPInt ScopeStackBaseInd;
mutable Abc::TOpCodeVTP CP;
RegistersType* pRegisterFile; MemoryHeap* pHeap; VMAbcFile* pFile;
Abc::MbiInd MBIIndex;
const ScopeStackType* pSavedScope;
const Traits* OriginationTraits;
ScopeStackType* pScopeStack;
Value* PrevInitialStackPos;
SPtr<Instances::fl::Namespace> DefXMLNamespace;
Value* PrevFirstStackPos; Value Invoker; };
class XMLSupport : public GASRefCountBase { };
namespace InstanceTraits { namespace fl { class GlobalObject; } }
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
friend class MovieRoot; public: virtual ~VM(); public:
typedef ValueStack OpStackType;
typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType; public:
StringManager& GetStringManager() const {
return StringManagerRef; } public:
MemoryHeap* GetMemoryHeap() const { return MHeap; }
bool IsException() const { return HandleException; }
const Value& GetExceptionValue() const { return ExceptionObj; }
void IgnoreException() { HandleException = false; }
void OutputError(const Value& e);
void OutputAndIgnoreException() { IgnoreException(); OutputError(ExceptionObj); ExceptionObj.SetUndefined(); }
void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    ExecuteInternalUnsafe(func, _this, result, argc, argv);
}
private:
void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
private: class GCGuard { }; private: bool InDestructor;
AS3::StringManager& StringManagerRef; GCGuard GC; FlashUI& UI; int InInitializer;
MemoryHeap* const MHeap;
SPtr<XMLSupport> XMLSupport_;
OpStackType OpStack;
RegistersType RegisterFile;
ScopeStackType ScopeStack;
bool HandleException; Value ExceptionObj;
TGlobalObjects GlobalObjects;
CallStackType CallStack;
SPtr<VMAppDomain> SystemDomain;
SPtr<VMAppDomain> CurrentDomain;
SPtr<Instances::fl::Namespace> PublicNamespace;
SPtr<Instances::fl::Namespace> AS3Namespace;
SPtr<Instances::fl::Namespace> VectorNamespace;
SPtr<Instances::fl::Namespace> ProxyNamespace;
SPtr<Instances::fl::Namespace> XMLNamespace;
SPtr<ClassTraits::ClassClass> TraitsClassClass;
SPtr<ClassTraits::fl::Object> TraitsObject;
SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
SPtr<ClassTraits::Function> TraitsFunction;
SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
SPtr<ClassTraits::fl::Number> TraitsNumber;
SPtr<ClassTraits::fl::int_> TraitsInt;
SPtr<ClassTraits::fl::uint> TraitsUint;
SPtr<ClassTraits::fl::String> TraitsString;
SPtr<ClassTraits::fl::Array> TraitsArray;
SPtr<ClassTraits::fl::QName> TraitsQName;
SPtr<ClassTraits::fl::Catch> TraitsCatch;
SPtr<ClassTraits::fl_vec::Vector> TraitsVector;
SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
SPtr<ClassTraits::fl_system::ApplicationDomain> TraitsApplicationDomain;
SPtr<ClassTraits::fl::Domain> TraitsDomain;
SPtr<InstanceTraits::Traits> TraitsNull;
SPtr<InstanceTraits::Traits> TraitsVoid;
SPtr<InstanceTraits::Function> NoFunctionTraits;
SPtr<Instances::fl::Namespace> DefXMLNamespace;
SPtr<InstanceTraits::fl::GlobalObject> TraitaGlobalObject;
SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
Value GlobalObjectValue;
ArrayLH_POD<VMAbcFile*, StatMV_VM_VM_Mem> VMAbcFilesWeak; }; }}}
namespace Scaleform { namespace GFx {
class FileTypeConstants { }; }}
namespace Scaleform { namespace GFx { class MovieDefImpl; }}
namespace Scaleform { namespace GFx {
class State : public RefCountBase<State, Stat_Default_Mem> { };
class UserEventHandler : public State { };
class FSCommandHandler : public State { };
class ASSupport : public State { };
class StateBag : public FileTypeConstants { protected:
virtual StateBag* GetStateBagImpl() const ; }; }}
namespace Scaleform { namespace GFx {
template<class Derived> class LogBase { }; }}
namespace Scaleform { namespace Render {
namespace ContextImpl { class Context;
template <class C, class B> class ContextData_ImplMixin;
template <class C> class DisplayHandle; }
using ContextImpl::Context;
using ContextImpl::DisplayHandle; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class RTHandle { }; template<class C>
class DisplayHandle : public RTHandle { }; class Entry { }; class Context { public:
typedef ContextImpl::Entry Entry; }; }}}
namespace Scaleform { namespace Render { class Viewport { public:
int BufferWidth, BufferHeight; int Left, Top; int Width, Height;
int ScissorLeft, ScissorTop;
int ScissorWidth, ScissorHeight; unsigned Flags; }; }}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry { };
class TreeContainer : public TreeNode { };
class TreeRoot : public TreeContainer { }; }}
namespace Scaleform { namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport { public: float Scale; float AspectRatio; };
class MemoryContext : public RefCountBase<MemoryContext, Stat_Default_Mem> { };
class Value : public ListNode<Value> {
friend class MovieImpl; protected:
class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem> { }; };
class ExternalInterface : public State { };
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag { public:
Ptr<ASMovieRootBase> pASMovieRoot; enum ScaleModeType { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder }; };
class ExternalLibPtr { }; }}
namespace Scaleform { namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem> { protected:
MovieImpl* pMovieImpl;
Ptr<ASSupport> pASSupport; UByte AVMVersion; public:
inline MovieImpl* GetMovieImpl() const { return pMovieImpl; } }; }}
namespace Scaleform { namespace GFx {
class AvmDisplayObjBase { };
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
public LogBase<DisplayObjectBase> { };
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem> { };
class DisplayObject : public DisplayObjectBase { }; }}
namespace Scaleform { namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>, public StateBag,
public LogBase<StateBagImpl> { }; }}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject { };
class AvmInteractiveObjBase : public AvmDisplayObjBase { }; }}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject { }; }}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag { }; }}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry { public: enum QueueEntryType { QE_Mouse, QE_Key, QE_Touch, QE_Gesture, QE_AnalogGamePad, QE_Accelerometer, QE_Geolocation,
QE_Status } t; struct MouseEntry { }; struct KeyEntry { };
struct GamePadAnalogEntry { }; struct TouchEntry { }; struct GestureEntry { };
struct AccelerometerEntry { };
struct GeolocationEntry { int IdGeo;
double Latitude, Longitude, Altitude;
double HAccuracy, VAccuracy, Speed, Heading, Timestamp; }; struct StatusEntry { }; union Entry {
MouseEntry mouseEntry; KeyEntry keyEntry;
TouchEntry touchEntry;
GestureEntry gestureEntry;
GamePadAnalogEntry gamepadAnalogEntry;
AccelerometerEntry accelerometerEntry;
GeolocationEntry geolocationEntry;
StatusEntry statusEntry; } u; };
class InputEventsQueue { public:
typedef InputEventsQueueEntry QueueEntry; protected: enum { Queue_Length = 100 };
QueueEntry Queue[Queue_Length]; UPInt StartPos; UPInt UsedEntries;
PointF LastMousePos[1];
UInt32 LastMousePosMask; }; class MouseState { protected:
mutable WeakPtr<InteractiveObject> TopmostEntity;
mutable WeakPtr<InteractiveObject> PrevTopmostEntity;
mutable WeakPtr<InteractiveObject> ActiveEntity;
mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
unsigned CurButtonsState;
unsigned PrevButtonsState;
PointF LastPosition;
unsigned mPresetCursorType; int WheelDelta; bool MouseMoved :1; }; class EventId { public: enum IdCode { Event_Invalid,
Event_Load = 0x000001,
Event_EnterFrame = 0x000002,
Event_Unload = 0x000004,
Event_MouseMove = 0x000008,
Event_MouseDown = 0x000010,
Event_MouseUp = 0x000020,
Event_KeyDown = 0x000040,
Event_KeyUp = 0x000080,
Event_Data = 0x000100,
Event_Initialize = 0x000200,
Event_Press = 0x000400,
Event_Release = 0x000800,
Event_ReleaseOutside = 0x001000,
Event_RollOver = 0x002000,
Event_RollOut = 0x004000,
Event_DragOver = 0x008000,
Event_DragOut = 0x010000,
Event_KeyPress = 0x020000,
Event_Construct = 0x040000,
Event_PressAux = 0x080000,
Event_ReleaseAux = 0x100000,
Event_ReleaseOutsideAux = 0x200000,
Event_DragOverAux = 0x400000,
Event_DragOutAux = 0x800000,
Event_AuxEventMask = 0xF80000,
Event_ButtonEventsMask = 0xFBFC00,
Event_LastCombined = Event_DragOutAux,
Event_NextAfterCombined = (Event_LastCombined << 1),
Event_LoadStart = Event_NextAfterCombined, Event_LoadError, Event_LoadProgress, Event_LoadInit, Event_SockClose, Event_SockConnect, Event_SockData,
Event_SockXML, Event_XMLLoad, Event_XMLData, Event_MouseOver, Event_MouseOut, Event_Click, Event_DoubleClick, Event_MouseWheel, Event_Added, Event_Removed,
Event_Activate, Event_Deactivate, Event_Render, Event_Resize,
Event_FrameConstructed, Event_ExitFrame, Event_TouchBegin, Event_TouchEnd, Event_TouchMove, Event_TouchTap, Event_TouchOver, Event_TouchOut,
Event_TouchRollOver, Event_TouchRollOut, Event_GestureBegin, Event_GestureEnd,
Event_GestureUpdate, Event_GestureAll,
Event_GamePadAnalogChange,
Event_AccelerometerUpdate,
Event_GeolocationUpdate, Event_Status, Event_End,
Event_COUNT = 20 + (Event_End - Event_NextAfterCombined) + 5 }; }; }}
namespace Scaleform { namespace Render { class ScreenToWorld { private: float Sx, Sy; float LastX, LastY; Matrix4F MatProj; Matrix3F MatView; Matrix3F MatWorld;
Matrix4F MatInvProj; }; }}
namespace Scaleform { namespace GFx {
class ASIntervalTimerIntf : public RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem> { };
struct FocusGroupDescr {
ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem> TabableArray;
mutable WeakPtr<InteractiveObject> LastFocused;
Ptr<CharacterHandle> ModalClip;
UInt32 LastFocusKeyCode;
RectF LastFocusedRect;
bool FocusRectShown; };
class MovieImpl : public Movie { public:
typedef Matrix2F Matrix; struct LevelInfo { };
struct ReturnValueHolder : public NewOverrideBase<StatMV_ActionScript_Mem> { }; class DragState { public:
InteractiveObject* pCharacter;
InteractiveObject* pTopmostEntity; bool LockCenter; PointF BoundLT; PointF BoundRB; PointF CenterDelta; };
struct StickyVarNode : public NewOverrideBase<StatMV_ActionScript_Mem> { }; enum FlagsType {
Flag_ViewportSet = 0x0001,
Flag_CachedLogFlag = 0x0002,
Flag_VerboseAction = 0x0004,
Flag_LogRootFilenames = 0x0008,
Flag_LogChildFilenames = 0x0010,
Flag_LogLongFilenames = 0x0020,
Flag_SuppressActionErrors = 0x0040,
Flag_NeedMouseUpdate = 0x0080,
Flag_LevelClipsChanged = 0x0100,
Flag_AdvanceCalled = 0x0200,
Flag_HasChanges = 0x0400,
Flag_NoInvisibleAdvanceFlag = 0x0800,
Flag_SetCursorTypeFuncOverloaded = 0x1000,
Flag_ContinueAnimation = 0x2000,
Flag_StageAutoOrients = 0x4000,
Flag_OnEventLoadProgressCalled = 0x8000,
Flag_DisableFocusAutoRelByClick = 0x010000,
Flag_BackgroundSetByTag = 0x020000,
Flag_MovieIsFocused = 0x040000,
Flag_OptimizedAdvanceListInvalid = 0x080000,
Flag_Paused = 0x100000,
Flag_ExitRequested = 0x200000,
Shift_DisableFocusAutoRelease = 22,
Shift_AlwaysEnableFocusArrowKeys = 24,
Shift_AlwaysEnableKeyboardPress = 26,
Shift_DisableFocusRolloverEvent = 28,
Shift_DisableFocusKeys = 30 };
LoadQueueEntry* pLoadQueueHead;
UInt32 LastLoadQueueEntryCnt;
void InvalidateOptAdvanceList() { G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, true); } public:
Value::ObjectInterface* pObjectInterface; MemoryHeap* pHeap;
Ptr<MovieDefImpl> pMainMovieDef;
InteractiveObject* pMainMovie;
ArrayLH<LevelInfo, StatMV_Other_Mem> MovieLevels;
List<MovieDefRootNode> RootMovieDefNodes;
Ptr<StateBagImpl> pStateBag;
Ptr<Render::TreeRoot> pRenderRoot;
MovieDisplayHandle hDisplayRoot;
Ptr<Render::TreeContainer> pTopMostRoot;
GFx::Viewport mViewport; float PixelScale;
float ViewScaleX, ViewScaleY;
float ViewOffsetX, ViewOffsetY;
ScaleModeType ViewScaleMode;
RectF VisibleFrameRect; RectF SafeRect;
Matrix ViewportMatrix;
Render::ScreenToWorld ScreenToWorld;
mutable Ptr<Log> pCachedLog;
Ptr<UserEventHandler> pUserEventHandler;
Ptr<FSCommandHandler> pFSCommandHandler;
Ptr<ExternalInterface> pExtIntfHandler;
Ptr<FontManagerStates> pFontManagerStates;
ExternalLibPtr* pXMLObjectManager; UInt64 TimeElapsed;
float TimeRemainder; float FrameTime;
unsigned ForceFrameCatchUp;
GFx::InputEventsQueue			InputEventsQueue;
Color BackgroundColor;
MouseState mMouseState[1];
unsigned MouseCursorCount; void* UserData;
KeyboardState KeyboardStates[1]; protected:
ReturnValueHolder* pRetValHolder; public:
UInt32 InstanceNameCount;
DragState CurrentDragStates[1];
ASStringHash<StickyVarNode*> StickyVariables;
ArrayLH<Ptr<InteractiveObject>, StatMV_Other_Mem> TopmostLevelCharacters;
UInt64 StartTickMs, PauseTickMs;
ArrayLH<Ptr<ASIntervalTimerIntf> ,StatMV_Other_Mem> IntervalTimers;
int LastIntervalTimerId;
Ptr<Render::TreeContainer> FocusRectContainerNode;
FocusGroupDescr FocusGroups[16];
unsigned FocusGroupsCnt;
UInt8 FocusGroupIndexes[16];
InteractiveObject* pPlayListHead;
InteractiveObject* pPlayListOptHead;
InteractiveObject* pUnloadListHead; UInt32 Flags; }; }}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
class Event : public Instances::fl::Object { public:
ASString Type;
SPtr<Instances::fl::Object> CurrentTarget;
SPtr<Instances::fl::Object> Target;
unsigned Phase;
bool Bubbles : 1;
bool Cancelable : 1;
bool DefaultPrevented : 1;
bool PropagationStopped : 1;
bool ImmPropagationStopped : 1;
bool WasDispatched : 1;
bool IsImmPropagationStopped() const { return ImmPropagationStopped; } };
class EventDispatcher : public Instances::fl::Object { public: struct Listener { unsigned Priority; Value mFunction;
Listener(unsigned p, const Value& v):Priority(p), mFunction(v) {} };
typedef ArrayLH<Listener> ListenersArray;
struct ListenersHash : ASStringHash<ListenersArray*> { };
struct EventDispatcherImpl : public NewOverrideBase<StatMV_ActionScript_Mem> {
ListenersHash CaptureListeners;
ListenersHash Listeners; enum {
Flag_EnterFrame = 0x1,
Flag_Activate = 0x2,
Flag_Deactivate = 0x4, Flag_Render = 0x8,
Flag_Resize				= 0x10,
Flag_FrameConstructed = 0x20,
Flag_ExitFrame = 0x40 }; UInt16 Flags;
UInt8 CaptureButtonHandlersCnt;
UInt8 ButtonHandlersCnt;
EventDispatcherImpl() : Flags(0),
CaptureButtonHandlersCnt(0), ButtonHandlersCnt(0) {} }; public:
void addEventListener(const Value& result, const ASString& type, const Value& listener, bool useCapture, SInt32 priority, bool useWeakReference);
protected:
bool DispatchSingleEvent(Instances::fl_events::Event* evtObj, bool useCapture);
public:
AS3::VM& VMRef;
AutoPtr<EventDispatcherImpl> pImpl; }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {
namespace fl_display { class LoaderInfo; } }
namespace Instances { namespace fl_display {
class DisplayObject : public Instances::fl_events::EventDispatcher { public:
SPtr<LoaderInfo> pLoaderInfo;
Ptr<GFx::DisplayObject> pDispObj; }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 {
class MemoryContextImpl : public MemoryContext { };
class ASVM : public VM { protected:
MovieRoot* pMovieRoot; public:
MovieRoot* GetMovieRoot() const { return pMovieRoot; }
inline GFx::MovieImpl* GetMovieImpl() const; }; class EventChains { public:
typedef ArrayLH<WeakPtr<DisplayObject> > Chain; public:
void AddToChain(EventId::IdCode evtId, DisplayObject* obj); };
class MovieRoot : public ASMovieRootBase, public FlashUI,
public KeyboardState::IListener { protected:
struct MemContextPtr : public Ptr<MemoryContextImpl> { };
MemContextPtr MemContext; AutoPtr<ASVM> pAVM; public: enum ActionLevel { AL_Highest = 0, AL_High, AL_EnterFrame, AL_Frame,
AL_ControllerEvents, AL_Render, AL_Count_,
AL_Lowest = AL_Count_ - 1,
AL_Manual = AL_Count_, AL_Total };
Value ExternalIntfRetVal; protected:
unsigned NumAdvancesSinceCollection;
ASStringHash<Value>* pInvokeAliases; public:
struct ActionEntry : public NewOverrideBase<StatMV_ActionScript_Mem> { }; protected:
struct ActionQueueEntry {
ActionEntry* pActionRoot;
ActionEntry* pInsertEntry;
ActionEntry* pLastEntry; };
struct ActionQueueType {
ActionQueueEntry Entries[AL_Total]; int ModId;
ActionEntry* pFreeEntry;
unsigned FreeEntriesCount; MemoryHeap* pHeap; };
ActionQueueType ActionQueue;
EventChains mEventChains; public:
void AddToEventChain(EventId::IdCode evtId, DisplayObject* obj) {
mEventChains.AddToChain(evtId, obj); } };
GFx::MovieImpl* ASVM::GetMovieImpl() const {
return pMovieRoot->GetMovieImpl(); } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
Value AS3_Value_ctor(Object* v);
bool EventDispatcher::DispatchSingleEvent(Instances::fl_events::Event* evtObj, bool useCapture)
{
    if (!pImpl)
        return true;
    SPtr<EventDispatcher> saved(this);
    ASStringHash<ListenersArray*>& listeners = (useCapture) ? pImpl->CaptureListeners : pImpl->Listeners;
    ListenersArray** pplistenersArr = listeners.Get(evtObj->Type);
    bool rv = true;
    if (pplistenersArr)
    {
        evtObj->CurrentTarget = this;
        ListenersArray* plistenersArr  = *pplistenersArr;
        if (plistenersArr->GetSize() == 1)
        {
            const Value& func = (*plistenersArr)[0].mFunction;
            if (func.IsValidWeakRef())
            {
                Value _this;
                Value param = AS3_Value_ctor(evtObj);
                Value result;
                GetVM().ExecuteUnsafe(
                    func.IsWeakRef() ? Value(func, StrongRefValue) : func,
                    _this, result, 1, &param);
                if (GetVM().IsException())
                {
                    GetVM().OutputAndIgnoreException();
                    rv = false;
                }
            }
        }
        else if (plistenersArr->GetSize() > 1)
        {
            UByte fixedarr[sizeof(Listener)*10];
            UByte* arr;
            if (plistenersArr->GetSize() <= 10)
            {
                arr = fixedarr;
            }
            else
            {
                arr = (UByte*)Scaleform::Memory::AllocAutoHeap(this, sizeof(Listener)*plistenersArr->GetSize());
            }
            UPInt n = plistenersArr->GetSize();
            Listener* copiedListeners = reinterpret_cast<Listener*>(arr);
            for(UPInt i = 0; i < n; ++i)
            {
                new (&copiedListeners[i]) Listener((*plistenersArr)[i]);
            }
            UPInt i = 0;
            for (; i < n; ++i)
            {
                const Value& func = copiedListeners[i].mFunction;
                if (func.IsValidWeakRef())
                {
                    Value _this;
                    Value result;
                    Value param = AS3_Value_ctor(evtObj);
                    GetVM().ExecuteUnsafe(
                        func.IsWeakRef() ? Value(func, StrongRefValue) : func,
                        _this, result, 1, &param);
                    if (GetVM().IsException())
                    {
                        GetVM().OutputAndIgnoreException();
                        rv = false;
                    }
                    copiedListeners[i].~Listener();
                    if (evtObj->IsImmPropagationStopped() || !rv)
                        break;
                }
                else
                {
                    copiedListeners[i].~Listener();
                }
            }
            for (++i; i < n; ++i)
            {
                copiedListeners[i].~Listener();
            }
            if (arr != fixedarr)
                Scaleform::Memory::Free(arr);
        }
    }
    return rv;
}
} }}}}
}   // namespace f4m_142220bc0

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

// @f4 0x1422225c0
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::InitLocalCoords   as3_obj_events_pressandtapgestureevent.cpp:226
namespace f4m_1422225d0 {
// src: PC_PDB_2019 0x1422225d0 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Invert,
        // Transform, TransformByInverse)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void SetInverse(const Matrix2x4& m);

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const { Matrix2x4(*this).Invert().Transform(result, p); }

            Point<T> TransformByInverse(const Point<T>& p) const
            {
                Point<T> pt(0, 0);
                TransformByInverse(&pt, p);
                return pt;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the world matrix of a display object)
        class DisplayObjectBase
        {
        public:
            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }
        };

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

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from an object, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, AssignUnsafe)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(Object* pobj) : Flags(0), Bonus()
                {
                    AssignUnsafe(pobj);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void AssignUnsafe(Object* pobj);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain); the members before the current domain
            // are one gap, those after it another
            class VM
            {
            public:
                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::DisplayObjectBase* pDispObj;
                        unsigned char unknown068[8];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, member Target); the members before it are one gap
                    class Event : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x10];
                        SPtr<fl::Object> Target;
                        unsigned char unknown058[0x38];
                    };

                    // src: PDB 1.10.155 (class, base)
                    class GestureEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base, members TapLocalX, TapLocalY, TapStageX, TapStageY, LocalInitialized, TapStageSet,
                    // InitLocalCoords)
                    class PressAndTapGestureEvent : public GestureEvent
                    {
                    protected:
                        void InitLocalCoords();

                    private:
                        double TapLocalX;
                        double TapLocalY;
                        double TapStageX;
                        double TapStageY;
                        bool LocalInitialized;
                        bool TapStageSet;
                    };

                    // written after the Scaleform GFx 4.3 source: once only; when the stage position was set and the target is a
                    // display object, the stage position is carried back through the inverse of the target's world matrix to the
                    // target's own coordinates, otherwise both local coordinates are zero
                    void PressAndTapGestureEvent::InitLocalCoords()
                    {
                        if (!LocalInitialized)
                        {
                            if (TapStageSet && Target.GetPtr() && GetVM().IsOfType(Value(Target.GetPtr()), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
                            {
                                fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(Target.GetPtr());
                                Render::Matrix2F m = dobj->pDispObj->GetWorldMatrix();

                                Render::PointF p(static_cast<float>(TapStageX), static_cast<float>(TapStageY));
                                p = m.TransformByInverse(p);
                                TapLocalX = p.x;
                                TapLocalY = p.y;
                            }
                            else
                            {
                                TapLocalX = TapLocalY = 0;
                            }
                            LocalInitialized = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422225d0

// @f4 0x142222840
// Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::InitLocalCoords   as3_obj_events_touchevent.cpp:513
namespace f4m_142222850 {
// src: PC_PDB_2019 0x142222850 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Invert,
        // Transform, TransformByInverse)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void SetInverse(const Matrix2x4& m);

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const { Matrix2x4(*this).Invert().Transform(result, p); }

            Point<T> TransformByInverse(const Point<T>& p) const
            {
                Point<T> pt(0, 0);
                TransformByInverse(&pt, p);
                return pt;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the world matrix of a display object)
        class InteractiveObject;

        class DisplayObjectBase
        {
        public:
            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;
            InteractiveObject* GetParent() const { return pParent; }

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }

        private:
            unsigned char unknown000[0x38];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObjectBase
        {
        };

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

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from an object, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, AssignUnsafe)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(Object* pobj) : Flags(0), Bonus()
                {
                    AssignUnsafe(pobj);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void AssignUnsafe(Object* pobj);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain); the members before the current domain
            // are one gap, those after it another
            class VM
            {
            public:
                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::DisplayObjectBase* pDispObj;
                        unsigned char unknown068[8];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, member Target); the members around it are gaps
                    class Event : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x10];
                        SPtr<fl::Object> Target;
                        unsigned char unknown058[0x18];
                    };

                    // src: PDB 1.10.155 (class, base, members LocalX, LocalY, SizeX, SizeY, StageX, StageY, LocalInitialized, InitLocalCoords)
                    class TouchEvent : public Event
                    {
                    protected:
                        void InitLocalCoords();

                    private:
                        double LocalX;
                        double LocalY;
                        double SizeX;
                        double SizeY;
                        double StageX;
                        double StageY;
                        unsigned char unknown0a0[0xd];
                        bool LocalInitialized;
                    };

                    // written after the Scaleform GFx 4.3 source: once only; when the target is a display object, the stage position
                    // and the contact size are carried back through the inverse of the target's world matrix into the target's own
                    // coordinates (the position into the local coordinates, the size over itself), otherwise all four are zero
                    void TouchEvent::InitLocalCoords()
                    {
                        if (!LocalInitialized)
                        {
                            if (Target.GetPtr() && GetVM().IsOfType(Value(Target.GetPtr()), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
                            {
                                fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(Target.GetPtr());
                                Render::Matrix2F m = dobj->pDispObj->GetWorldMatrix();

                                Render::PointF p(static_cast<float>(StageX), static_cast<float>(StageY));
                                p = m.TransformByInverse(p);
                                LocalX = p.x;
                                LocalY = p.y;

                                Render::PointF p1(static_cast<float>(SizeX), static_cast<float>(SizeY));
                                p1 = m.TransformByInverse(p1);
                                SizeX = p1.x;
                                SizeY = p1.y;
                            }
                            else
                            {
                                LocalX = LocalY = SizeX = SizeY = 0;
                            }
                            LocalInitialized = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142222850

// @f4 0x142222c40
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::InitLocalCoords   as3_obj_events_transformgestureevent.cpp:290
namespace f4m_142222c50 {
// src: PC_PDB_2019 0x142222c50 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Invert,
        // Transform, TransformByInverse)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void SetInverse(const Matrix2x4& m);

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const { Matrix2x4(*this).Invert().Transform(result, p); }

            Point<T> TransformByInverse(const Point<T>& p) const
            {
                Point<T> pt(0, 0);
                TransformByInverse(&pt, p);
                return pt;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the world matrix of a display object)
        class InteractiveObject;

        class DisplayObjectBase
        {
        public:
            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;
            InteractiveObject* GetParent() const { return pParent; }

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }

        private:
            unsigned char unknown000[0x38];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObjectBase
        {
        };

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

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from an object, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, AssignUnsafe)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(Object* pobj) : Flags(0), Bonus()
                {
                    AssignUnsafe(pobj);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void AssignUnsafe(Object* pobj);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain); the members before the current domain
            // are one gap, those after it another
            class VM
            {
            public:
                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::DisplayObjectBase* pDispObj;
                        unsigned char unknown068[8];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, member Target); the members around it are gaps
                    class Event : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x10];
                        SPtr<fl::Object> Target;
                        unsigned char unknown058[0x18];
                    };

                    // src: PDB 1.10.155 (class, base, members StageX and StageY)
                    class GestureEvent : public Event
                    {
                    protected:
                        unsigned char unknown070[8];
                        double StageX;
                        double StageY;
                    };

                    // src: PDB 1.10.155 (class, base, members OffsetX, OffsetY, LocalOffsetX, LocalOffsetY, LocalInitialized,
                    // InitLocalCoords)
                    class TransformGestureEvent : public GestureEvent
                    {
                    protected:
                        void InitLocalCoords();

                    private:
                        unsigned char unknown088[8];
                        double OffsetX;
                        double OffsetY;
                        double LocalOffsetX;
                        double LocalOffsetY;
                        unsigned char unknown0b0[0x18];
                        bool LocalInitialized;
                    };

                    // written after the Scaleform GFx 4.3 source: once only; when the target is a display object, the stage position
                    // and the stage position moved by the gesture's offset are each carried back through the inverse of the
                    // parent's world matrix (the identity when there is no parent), and the local offset is their difference;
                    // otherwise the local offset is zero
                    void TransformGestureEvent::InitLocalCoords()
                    {
                        if (!LocalInitialized)
                        {
                            if (Target.GetPtr() && GetVM().IsOfType(Value(Target.GetPtr()), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
                            {
                                fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(Target.GetPtr());
                                Render::Matrix2F m;
                                if (dobj->pDispObj->GetParent())
                                    m = dobj->pDispObj->GetParent()->GetWorldMatrix();

                                Render::PointF p(static_cast<float>(StageX), static_cast<float>(StageY));
                                p = m.TransformByInverse(p);
                                Render::PointF p1(static_cast<float>(StageX + OffsetX), static_cast<float>(StageY + OffsetY));
                                p1 = m.TransformByInverse(p1);

                                LocalOffsetX = p1.x - p.x;
                                LocalOffsetY = p1.y - p.y;
                            }
                            else
                            {
                                LocalOffsetX = LocalOffsetY = 0;
                            }
                            LocalInitialized = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142222c50

// @f4 0x1422273e0
// Scaleform::GFx::AS3::Instances::fl_events::Event::formatToString   as3_obj_events_event.cpp:123
namespace f4m_1422273f0 {
// src: PC_PDB_2019 0x1422273f0 (function name, parameter names, local names str, sb, asstr, prop, asval and mn)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    class MemoryHeap;

    // the formatted print into a sized buffer (the game calls its out-of-line copy)
    unsigned __int64 SFsprintf(char*, unsigned __int64, const char*, ...);

    // src: PDB 1.10.155 (class, members pData, Size, BufferSize, GrowSize, LengthIsSize and pHeap, the constructor from a
    // heap, the destructor, ToCStr, AppendChar, AppendString)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap*);
        ~StringBuffer();

        const char* ToCStr() const { return (pData) ? pData : ""; }

        void AppendChar(unsigned long);
        void AppendString(const char*, __int64 = -1);

    private:
        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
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

        // src: PDB 1.10.155 (class, base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, CreateString, CreateStringNode)
        class ASStringManager
        {
        public:
            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }

            ASStringNode* CreateStringNode(const char*);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Traits;
            class VM;
            class PropRef;
            class Multiname;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, member RefCount, the first three virtual slots, IsRefCntZero, Decrement,
            // Release, ReleaseInternal); the reference count is the low 22 bits (a literal, the PDB lacks the enumerator);
            // the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC
            {
                friend class RefCountCollector<Id>;
                friend class Value;
                template <class Pointee>
                friend class SPtr;

            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void Release() const;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines Release after the class
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the destructor, operator*, Release); a pointer with its
            // low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                Pointee& operator*() const { return *pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructor, the copy constructor, the destructor, DoNotCheck,
            // operator!)
            class CheckResult
            {
            public:
                CheckResult(bool outcome) : Result(outcome) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, the union Extra with its constructor, the unions V1U, V2U and VU, the struct VStruct, GetKind,
            // IsString, IsUndefined, IsRefCounted, IsWeakRef, Convert2String, Assign, operator=, Release, ReleaseWeakRef,
            // ReleaseInternal)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                // the library declares this constructor force-inlined
                __forceinline Value() : Flags(kUndefined) {}
                Value(const ASString&);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // the library declares GetKind force-inlined
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType kind) { return kind == kString; }
                bool IsString() const { return IsString(GetKind()); }

                static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }

                CheckResult Convert2String(ASString&) const;

                void Assign(const ASString&);

                Value& operator=(const ASString& text) { Assign(text); return *this; }

            private:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                // the library declares Release force-inlined
                __forceinline void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration, its first enumerator)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a namespace and a name)
            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace&, const Value&);

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (class, the ValTarget enumeration)
            class SlotInfo
            {
            public:
                enum ValTarget
                {
                    valGet = 0,
                    valExecute = 1
                };
            };

            // src: PDB 1.10.155 (class, members pSI, pValue, pObject, SlotIndex and This, the constructor, operator bool,
            // IsFound, IsAsValue, IsAsObject, GetAsValue, GetAsObject, GetSlotValueUnsafe); the value and object flags are
            // the pointer's low two bits (literals, the PDB lacks the enumerators)
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                operator bool() const { return IsFound(); }

                bool IsFound() const
                {
                    return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
                }
                bool IsAsValue() const { return (reinterpret_cast<unsigned __int64>(pValue) & 1) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<unsigned __int64>(pValue) & 2) != 0; }

                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<unsigned __int64>(pValue) & ~1ull); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pValue) & ~2ull); }

                CheckResult GetSlotValueUnsafe(VM&, Value&, SlotInfo::ValTarget = SlotInfo::valGet) const;

            private:
                union
                {
                    const SlotInfo* pSI;
                    Value* pValue;
                    Object* pObject;
                };
                unsigned __int64 SlotIndex;
                Value This;
            };

            // src: PDB 1.10.155 (enumeration and enumerators)
            enum FindPropAttr
            {
                FindGet = 0,
                FindSet = 1,
                FindCall = 2
            };

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, member BuiltinsMgr, GetBuiltinsMgr); the members before it are one gap
            class MovieRoot
            {
            public:
                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

            private:
                unsigned char unknown000[0x160];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, the nested Error with its members ID and Message and its constructor, the error
            // enumerators, members StringManagerRef, MHeap and PublicNamespace, GetStringManager, GetMemoryHeap,
            // GetPublicNamespace, ThrowReferenceError); the members between are gaps
            class VM
            {
            public:
                enum ErrorID
                {
                    eWrongArgumentCountError = 0x427,
                    ePropertyNotFoundError = 0x42d
                };

                class Error
                {
                public:
                    Error(ErrorID, VM&);

                private:
                    ErrorID ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                void ThrowReferenceError(const Error&);
                // VM::ThrowArgumentError (src: PDB 1.10.155); the shared map has no name for it
                void AS3_VM_ThrowArgumentError(const Error&);

                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x18];
                MemoryHeap* const MHeap;
                unsigned char unknown038[0x170];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetMovieRoot, GetBuiltin)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                inline const ASString& GetBuiltin(BuiltinType type) const;

            private:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (function name)
            // the library defines GetBuiltin after the movie root's class
            inline const ASString& ASVM::GetBuiltin(BuiltinType type) const
            {
                return GetMovieRoot()->GetBuiltinsMgr().GetBuiltin(type);
            }

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, FindProperty); the members after it are
            // left out
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const;

                void FindProperty(PropRef&, const Multiname&, FindPropAttr = FindGet);

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (function name)
            // the library defines Object::GetVM after the traits class
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, formatToString); its members are left out
                    class Event : public fl::Object
                    {
                    public:
                        void formatToString(Value& result, unsigned int argc, const Value* const argv);
                    };

                    // written after the Scaleform GFx 4.3 source: the event's text form "[type name=value ...]" with
                    // each named property read from the event; a string value is quoted; a missing property throws a
                    // reference error
                    void Event::formatToString(Value& result, unsigned int argc, const Value* const argv)
                    {
                        if (argc < 1)
                        {
                            GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
                            return;
                        }
                        StringBuffer sb(GetVM().GetMemoryHeap());
                        char str[1024];

                        ASVM& avm = static_cast<ASVM&>(GetVM());
                        ASString asstr(avm.GetBuiltin(AS3Builtin_empty_));
                        argv[0].Convert2String(asstr).DoNotCheck();

                        SFsprintf(str, sizeof(str), "[%s", asstr.ToCStr());
                        sb.AppendString(str);

                        for (unsigned int argIndex = 1; argIndex < argc; ++argIndex)
                        {
                            argv[argIndex].Convert2String(asstr).DoNotCheck();
                            Multiname mn(avm.GetPublicNamespace(), asstr);
                            PropRef prop;

                            FindProperty(prop, mn);
                            if (!prop)
                            {
                                SFsprintf(str, sizeof(str), "Property %s not found on flash.events.Event and there is no default value.",
                                    asstr.ToCStr());

                                avm.ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, avm));
                                return;
                            }

                            Value asval;
                            if (!prop.GetSlotValueUnsafe(avm, asval))
                            {
                                return;
                            }

                            SFsprintf(str, sizeof(str), " %s=", asstr.ToCStr());
                            sb.AppendString(str);

                            bool quoted = asval.IsString();

                            asval.Convert2String(asstr).DoNotCheck();
                            if (quoted)
                                sb.AppendChar('"');
                            SFsprintf(str, sizeof(str), "%s", asstr.ToCStr());
                            sb.AppendString(str);
                            if (quoted)
                                sb.AppendChar('"');
                        }

                        sb.AppendString("]", 2);
                        result = avm.GetStringManager().CreateString(sb.ToCStr());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422273f0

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
