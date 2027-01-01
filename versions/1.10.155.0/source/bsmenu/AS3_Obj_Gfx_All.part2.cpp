#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>

// @f4 0x142406e50
// Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString c   as3_marshalling.h:2690
namespace f4m_142406e60 {
namespace Scaleform
{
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
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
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

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                bool Convert2Boolean() const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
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
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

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
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            template <typename T0, typename T1, typename T2, typename T3>
            struct DefArgs4 : public DefArgs3<T0, T1, T2>
            {
                DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : DefArgs3<T0, T1, T2>(a0, a1, a2), _3(a3) {}

                typename Clean<T3>::type _3;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class InteractiveObject;
                }
            }
        }
    }
}

// InteractiveObject's type description
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_InteractiveObjectTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::InteractiveObject>
            {
                static const TypeInfo& Get() { return AS3_fl_display_InteractiveObjectTI; }
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, unsigned long& to)
            {
                v.Convert2UInt32(to);
            }

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }
                ~UnboxArgV1();

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                template <typename DA>
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3>
            struct UnboxArgV4 : public UnboxArgV3<R, T0, T1, T2>
            {
                UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs4<T0, T1, T2, T3>& da)
                    : UnboxArgV3<R, T0, T1, T2>(vm, result, argc, argv, da)
                    , _3(da._3)
                {
                    if (!vm.IsException() && argc > 3)
                        ReadArg(vm, argv[3], _3);
                }

                typename Clean<T3>::type _3;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // stand-in for the second base
                    class FocusManagerBase2
                    {
                    public:
                        void* unk00;
                    };

                    class FocusManager : public Class, public FocusManagerBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2, typename A3>
            struct ThunkFunc4
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2, A3);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// FocusManager class method 3
extern "C" const Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager, 3, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>, const Scaleform::GFx::ASString&, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod AS3_ThunkFunc4_Method;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc4<Classes::fl_gfx::FocusManager, 3, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod& ThunkFunc4<Classes::fl_gfx::FocusManager, 3, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long>::GetMethod()
            {
                return AS3_ThunkFunc4_Method;
            }

            // src: PC_PDB_2019 0x142406e60
            template <>
            void ThunkFunc4<Classes::fl_gfx::FocusManager, 3, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_gfx::FocusManager* obj = static_cast<Classes::fl_gfx::FocusManager*>(_this.GetObject());
                DefArgs4<const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long> da(vm.GetStringManager().CreateEmptyString(), 0, false, 0);
                UnboxArgV4<SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2, args._3);
            }
        }
    }
}
}   // namespace f4m_142406e60

// @f4 0x142407360
// Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>,Scaleform::GFx::ASString c   as3_marshalling.h:2731
namespace f4m_142407370 {
namespace Scaleform
{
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
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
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

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                bool Convert2Boolean() const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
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
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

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
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            template <typename T0, typename T1, typename T2, typename T3>
            struct DefArgs4 : public DefArgs3<T0, T1, T2>
            {
                DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : DefArgs3<T0, T1, T2>(a0, a1, a2), _3(a3) {}

                typename Clean<T3>::type _3;
            };

            template <typename T0, typename T1, typename T2, typename T3, typename T4>
            struct DefArgs5 : public DefArgs4<T0, T1, T2, T3>
            {
                DefArgs5(T0 a0, T1 a1, T2 a2, T3 a3, T4 a4) : DefArgs4<T0, T1, T2, T3>(a0, a1, a2, a3), _4(a4) {}

                typename Clean<T4>::type _4;
            };

            template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
            struct DefArgs6 : public DefArgs5<T0, T1, T2, T3, T4>
            {
                DefArgs6(T0 a0, T1 a1, T2 a2, T3 a3, T4 a4, T5 a5) : DefArgs5<T0, T1, T2, T3, T4>(a0, a1, a2, a3, a4), _5(a5) {}

                typename Clean<T5>::type _5;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class InteractiveObject;
                    class DisplayObjectContainer;
                }
            }
        }
    }
}

// InteractiveObject's and DisplayObjectContainer's type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_InteractiveObjectTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_DisplayObjectContainerTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::InteractiveObject>
            {
                static const TypeInfo& Get() { return AS3_fl_display_InteractiveObjectTI; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_display::DisplayObjectContainer>
            {
                static const TypeInfo& Get() { return AS3_fl_display_DisplayObjectContainerTI; }
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, unsigned long& to)
            {
                v.Convert2UInt32(to);
            }

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }
                ~UnboxArgV1();

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                template <typename DA>
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3>
            struct UnboxArgV4 : public UnboxArgV3<R, T0, T1, T2>
            {
                template <typename DA>
                UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV3<R, T0, T1, T2>(vm, result, argc, argv, da)
                    , _3(da._3)
                {
                    if (!vm.IsException() && argc > 3)
                        ReadArg(vm, argv[3], _3);
                }

                typename Clean<T3>::type _3;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3, typename T4>
            struct UnboxArgV5 : public UnboxArgV4<R, T0, T1, T2, T3>
            {
                template <typename DA>
                UnboxArgV5(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV4<R, T0, T1, T2, T3>(vm, result, argc, argv, da)
                    , _4(da._4)
                {
                    if (!vm.IsException() && argc > 4)
                        ReadArg(vm, argv[4], _4);
                }

                typename Clean<T4>::type _4;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
            struct UnboxArgV6 : public UnboxArgV5<R, T0, T1, T2, T3, T4>
            {
                UnboxArgV6(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs6<T0, T1, T2, T3, T4, T5>& da)
                    : UnboxArgV5<R, T0, T1, T2, T3, T4>(vm, result, argc, argv, da)
                    , _5(da._5)
                {
                    if (!vm.IsException() && argc > 5)
                        ReadArg(vm, argv[5], _5);
                }

                typename Clean<T5>::type _5;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // stand-in for the second base
                    class FocusManagerBase2
                    {
                    public:
                        void* unk00;
                    };

                    class FocusManager : public Class, public FocusManagerBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5>
            struct ThunkFunc6
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2, A3, A4, A5);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// FocusManager class method 4
extern "C" const Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager, 4, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>, const Scaleform::GFx::ASString&, Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer*, bool, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod AS3_ThunkFunc6_Method;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc6<Classes::fl_gfx::FocusManager, 4, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod& ThunkFunc6<Classes::fl_gfx::FocusManager, 4, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>::GetMethod()
            {
                return AS3_ThunkFunc6_Method;
            }

            // src: PC_PDB_2019 0x142407370
            template <>
            void ThunkFunc6<Classes::fl_gfx::FocusManager, 4, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_gfx::FocusManager* obj = static_cast<Classes::fl_gfx::FocusManager*>(_this.GetObject());
                DefArgs6<const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long> da(vm.GetStringManager().CreateEmptyString(), 0, false, 0, false, 0);
                UnboxArgV6<SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2, args._3, args._4, args._5);
            }
        }
    }
}
}   // namespace f4m_142407370

// @f4 0x14240ad40
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx,2,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *,Scaleform::GFx::ASString const &,Sc   as3_marshalling.h:2671
namespace f4m_14240ad50 {
namespace Scaleform
{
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
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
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

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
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
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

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
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class Sprite;
                }
            }
        }
    }
}

// the argument classes' type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo AS3_fl_display_SpriteTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::Sprite>
            {
                static const TypeInfo& Get() { return AS3_fl_display_SpriteTI; }
            };

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T0, T1, T2>& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // stand-in for the second base
                    class IMEExBase2
                    {
                    public:
                        void* unk00;
                    };

                    class IMEEx : public Class, public IMEExBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2>
            struct ThunkFunc3
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// IMEEx method 1
extern "C" const Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx, 1, const Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_display::Sprite*, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&>::TMethod AS3_ThunkFunc3_Method_3;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc3<Classes::fl_gfx::IMEEx, 1, const Value, Instances::fl_display::Sprite*, const ASString&, const ASString&>::TMethod& ThunkFunc3<Classes::fl_gfx::IMEEx, 1, const Value, Instances::fl_display::Sprite*, const ASString&, const ASString&>::GetMethod()
            {
                return AS3_ThunkFunc3_Method_3;
            }

            // src: PC_PDB_2019 0x14240ad50
            template <>
            void ThunkFunc3<Classes::fl_gfx::IMEEx, 1, const Value, Instances::fl_display::Sprite*, const ASString&, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_gfx::IMEEx* obj = static_cast<Classes::fl_gfx::IMEEx*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs3<Instances::fl_display::Sprite*, const ASString&, const ASString&> da(0, sm.CreateEmptyString(), sm.CreateEmptyString());
                UnboxArgV3<const Value, Instances::fl_display::Sprite*, const ASString&, const ASString&> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1, args._2);
            }
        }
    }
}
}   // namespace f4m_14240ad50

// @f4 0x142412910
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::GetCompositionString   as3_obj_gfx_imeex.cpp:228
namespace f4m_142412920 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String(const wchar_t* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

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

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
        };

        class ASString
        {
        public:
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }

            ASStringNode* pNode;
        };

        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };
        };

        class StateBag
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual State* GetStateAddRef(State::StateType state) const;
        };

        class IMEManagerBase : public State
        {
        public:
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void vf40();
            virtual void vf48();
            virtual void vf50();
            virtual void vf58();
            virtual void vf60();
            virtual void vf68();
            virtual void vf70();
            virtual void vf78();
            virtual void vf80();
            virtual void vf88();
            virtual void vf90();
            virtual void vf98();
            virtual void vfa0();
            virtual void vfa8();
            virtual const wchar_t* GetCompositionString();
            virtual void vfb8();
            virtual void vfc0();
            virtual void vfc8();
            virtual void vfd0();
            virtual void vfd8();
            virtual void vfe0();
            virtual void vfe8();
            virtual void vff0();
            virtual void vff8();
            virtual void vf100();
            virtual String GetOSVersion();
        };

        // stand-in: the state bag sits at 0x10
        class MovieImpl
        {
        public:
            Ptr<IMEManagerBase> GetIMEManager() const { return *static_cast<IMEManagerBase*>(States.GetStateAddRef(State::State_IMEManager)); }

            void* unk00[2];
            StateBag States;
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                void* unk00[2];
                MovieImpl* pMovieImpl;
            };

            class VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                void* unk00[90];
                MovieRoot* pMovieRoot;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };
            }

            class Class
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    class IMEEx : public Class
                    {
                    public:
                        void GetCompositionString(ASString& result);
                        void GetOSVersion(ASString& result);
                    };

                    // src: PC_PDB_2019 0x142412920
                    void IMEEx::GetCompositionString(ASString& result)
                    {
                        MovieImpl* movie = GetVM().GetMovieRoot()->GetMovieImpl();
                        if (movie)
                        {
                            IMEManagerBase* pime = movie->GetIMEManager();
                            if (pime)
                            {
                                String str(pime->GetCompositionString());
                                result.AssignNode(result.GetManager()->CreateStringNode(str.ToCStr(), str.GetSize()));
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142412920

// @f4 0x142412b50
// Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx::GetOSVersion   as3_obj_gfx_imeex.cpp:207
namespace f4m_142412b60 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String(const wchar_t* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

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

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
        };

        class ASString
        {
        public:
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }

            ASStringNode* pNode;
        };

        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };
        };

        class StateBag
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual State* GetStateAddRef(State::StateType state) const;
        };

        class IMEManagerBase : public State
        {
        public:
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void vf40();
            virtual void vf48();
            virtual void vf50();
            virtual void vf58();
            virtual void vf60();
            virtual void vf68();
            virtual void vf70();
            virtual void vf78();
            virtual void vf80();
            virtual void vf88();
            virtual void vf90();
            virtual void vf98();
            virtual void vfa0();
            virtual void vfa8();
            virtual const wchar_t* GetCompositionString();
            virtual void vfb8();
            virtual void vfc0();
            virtual void vfc8();
            virtual void vfd0();
            virtual void vfd8();
            virtual void vfe0();
            virtual void vfe8();
            virtual void vff0();
            virtual void vff8();
            virtual void vf100();
            virtual String GetOSVersion();
        };

        // stand-in: the state bag sits at 0x10
        class MovieImpl
        {
        public:
            Ptr<IMEManagerBase> GetIMEManager() const { return *static_cast<IMEManagerBase*>(States.GetStateAddRef(State::State_IMEManager)); }

            void* unk00[2];
            StateBag States;
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                void* unk00[2];
                MovieImpl* pMovieImpl;
            };

            class VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                void* unk00[90];
                MovieRoot* pMovieRoot;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };
            }

            class Class
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    class IMEEx : public Class
                    {
                    public:
                        void GetCompositionString(ASString& result);
                        void GetOSVersion(ASString& result);
                    };

                    // src: PC_PDB_2019 0x142412b60
                    void IMEEx::GetOSVersion(ASString& result)
                    {
                        MovieImpl* movie = GetVM().GetMovieRoot()->GetMovieImpl();
                        if (movie)
                        {
                            IMEManagerBase* pime = movie->GetIMEManager();
                            if (pime)
                            {
                                String str = pime->GetOSVersion();
                                result.AssignNode(result.GetManager()->CreateStringNode(str.ToCStr(), str.GetSize()));
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142412b60

// @f4 0x142413280
// Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx::MakeInstance   as3_obj_gfx_mouseeventex.h:118
namespace f4m_142413290 {
// src: PC_PDB_2019 0x142413290

// MouseEventEx instance vtable.
extern "C" const char DAT_142f178e0[];

namespace Scaleform
{

template <class T>
class Pickable
{
    T* pV;
public:
    Pickable() : pV(0) { }
    explicit Pickable(T* p) : pV(p) { }
    Pickable(const Pickable& other) : pV(other.pV) { }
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

namespace Instances
{
namespace fl_gfx
{
class MouseEventEx;
}
}

namespace InstanceTraits
{

class Traits : public Scaleform::GFx::AS3::Traits
{
};

namespace fl_gfx
{
class MouseEventEx : public Traits
{
public:
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx> MakeInstance(MouseEventEx& t);
};
}

}

namespace Instances
{

namespace fl_events
{

class MouseEvent
{
protected:
    const void* vfptr;   // 0x00
    void* unk08;         // 0x08
    void* unk10;         // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
    void* unk30;         // 0x30
    void* unk38;         // 0x38
    void* unk40;         // 0x40
    void* unk48;         // 0x48
    void* unk50;         // 0x50
    void* unk58;         // 0x58
    void* unk60;         // 0x60
    void* unk68;         // 0x68
    void* unk70;         // 0x70
    void* unk78;         // 0x78
    void* unk80;         // 0x80

    explicit MouseEvent(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}

namespace fl_gfx
{

class MouseEventEx : public fl_events::MouseEvent
{
public:
    void* unk88;         // 0x88
    unsigned unk90;      // 0x90

    explicit MouseEventEx(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
        : fl_events::MouseEvent(t)
    {
        vfptr = DAT_142f178e0;
        unk88 = 0;
        unk90 = 0;
    }
};

}

}

}
}
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>
Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx::MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx& t)
{
    Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx* p =
        (Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx*)t.Alloc();
    if (p)
        new (p) Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx(t);
    return Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>(p);
}
}   // namespace f4m_142413290

// @f4 0x142414970
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getFocus   as3_obj_gfx_focusmanager.cpp:315
namespace f4m_142414980 {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { ++RefCount; }
    bool AddRef_NotZero() const
    {
        if (RefCount == 0)
            return false;
        ++RefCount;
        return true;
    }
    void Release() const;

    mutable uint32_t RefCount;
};

class WeakPtrProxy
{
public:
    bool IsAlive() const { return pObject != 0; }
    void* GetObject() const { return pObject; }

    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }

    int32_t RefCount;
    void* pObject;
};

template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p)
    {
        if (pObject)
            pObject->AddRef();
    }
    Ptr(const Ptr<T>& src) : pObject(src.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T>
class WeakPtr
{
public:
    Ptr<T> GetPtr() const
    {
        Ptr<T> res;
        if (pProxy) {
            if (pProxy->IsAlive()) {
                T* p = static_cast<T*>(pProxy->GetObject());
                if (p->AddRef_NotZero())
                    res.pObject = p;
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }

    mutable WeakPtrProxy* pProxy;
};

namespace GFx
{

namespace AS3
{

template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;
};

template <class T>
class SPtr
{
public:
    typedef SPtr<T> SelfType;

    SelfType& SetPtr(T* p);

    SelfType& operator=(T* p)
    {
        if (p)
            return SetPtr(p);
        if (pObject) {
            if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
        return *this;
    }

    T* pObject;
};

class Traits : public RefCountBaseGC<328>
{
public:
    int GetTraitsType() const { return TraitsType; }

    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* f70;
    int TraitsType;
    void* pVM;
};

class Object : public RefCountBaseGC<328>
{
public:
    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
    void* pDynAttrs;
    void* pExtra;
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
class DisplayObject : public fl::Object
{
};

class InteractiveObject : public DisplayObject
{
};
}
}

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmDisplayObjBase* GetAvmObjImpl();
};

class AvmDisplayObjPrefix
{
public:
    virtual ~AvmDisplayObjPrefix();

    Instances::fl_display::DisplayObject* pAS3RawPtr;
    Instances::fl_display::DisplayObject* pAS3Ptr;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
};

class AvmDisplayObj : public AvmDisplayObjPrefix, public AvmDisplayObjBase
{
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        Instances::fl_display::DisplayObject* p = pAS3Ptr ? pAS3Ptr : pAS3RawPtr;
        if ((reinterpret_cast<uintptr_t>(p) & 1) != 0)
            p = reinterpret_cast<Instances::fl_display::DisplayObject*>(reinterpret_cast<uintptr_t>(p) - 1);
        return p;
    }
};

}

class InteractiveObject : public RefCountNTSImpl
{
public:
    AS3::AvmDisplayObj* GetAvmObj()
    {
        AS3::AvmDisplayObjBase* base = reinterpret_cast<AS3::AvmDisplayObjBase*>(
            reinterpret_cast<uint32_t*>(this) + AvmObjOffset);
        return static_cast<AS3::AvmDisplayObj*>(base->GetAvmObjImpl());
    }

    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    uint32_t f68;
    uint8_t f6C;
    uint8_t AvmObjOffset;
};

struct Block64
{
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct Block512
{
    Block64 b0, b1, b2, b3, b4, b5, b6, b7;
};

struct FocusGroupDescr
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    WeakPtr<InteractiveObject> LastFocused;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
};

class MovieImpl
{
public:
    Ptr<InteractiveObject> GetFocusedCharacter(unsigned long controllerIdx) const
    {
        uint8_t groupIdx = FocusGroupIndexes[controllerIdx];
        return FocusGroups[groupIdx].LastFocused.GetPtr();
    }

    // 0x2940 = 10560 = 20 * 512 (10240) + 5 * 64 (320)
    Block512 p00, p01, p02, p03, p04, p05, p06, p07, p08, p09;
    Block512 p10, p11, p12, p13, p14, p15, p16, p17, p18, p19;
    Block64 q0, q1, q2, q3, q4;
    FocusGroupDescr FocusGroups[16];
    uint64_t s0, s1;
    uint32_t s2;
    uint8_t FocusGroupIndexes[16];
};

namespace AS3
{

class MovieRoot
{
public:
    void* f00;
    void* f08;
    MovieImpl* pMovieImpl;
};

class VM
{
public:
    // 0x2d0 = 720 = 1 * 512 + 3 * 64 (192) + 2 * 8 (16)
    Block512 v0;
    Block64 v1, v2, v3;
    uint64_t v4, v5;
    MovieRoot* pMovieRoot;
};

class Class : public Object
{
public:
    VM& GetVM() const { return *reinterpret_cast<VM*>(pTraits->pVM); }

    void* pClassData0;
    void* pClassData1;
};

namespace Classes
{
namespace fl_gfx
{

class FocusManager : public Class
{
public:
    void getFocus(
        SPtr<Instances::fl_display::InteractiveObject>& result,
        unsigned long controllerIdx);
};

}
}
}
}
}

// src: PC_PDB_2019 0x142414980
void Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getFocus(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>& result,
    unsigned long controllerIdx)
{
    MovieImpl* movieImpl = GetVM().pMovieRoot->pMovieImpl;
    Ptr<GFx::InteractiveObject> focused(movieImpl->GetFocusedCharacter(controllerIdx).GetPtr());
    if (focused) {
        AvmDisplayObj* avmObj = focused->GetAvmObj();
        Instances::fl_display::DisplayObject* as3Obj = avmObj->GetAS3Obj();
        if (as3Obj &&
            (as3Obj->GetTraits().GetTraitsType() == 0x12 ||
             as3Obj->GetTraits().GetTraitsType() >= 0x18)) {
            result.SetPtr(static_cast<Instances::fl_display::InteractiveObject*>(as3Obj));
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
}
}   // namespace f4m_142414980

// @f4 0x142414dd0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getInactiveSelectionTextColor   as3_obj_gfx_textfieldex.cpp:522
namespace f4m_142414de0 {
namespace Scaleform {
namespace GFx {
	class ASStringNode {
	public:
		char pad00[0x18];
		int RefCount;          // 0x18
		void ReleaseNode();
		void Release() { if (--RefCount == 0) ReleaseNode(); }
	};

	class ASString {
	public:
		ASString(const ASString&);
		~ASString() { pNode->Release(); }
		ASStringNode* pNode;
	};

	class EditorKit {
	public:
		char pad00[0x9c];
		unsigned long InactiveSelectionTextColor;   // 0x9c (name guessed)
	};

namespace AS3 {
	class VM {
	public:
		enum ErrorID { eNullArgumentError = 1507 };

		class Error {
		public:
			Error(ErrorID id, VM& vm);
			int ID;
			ASString Message;
		};

		char pad000[0x3c0];
		bool bTextFieldExEnabled;   // 0x3c0 (name guessed)
	};

	struct Traits_142414de0 {
		char pad00[0x80];
		VM* pVM;                    // 0x80
	};

	class Class {
	public:
		char pad00[0x28];
		Traits_142414de0* pTraits;  // 0x28
		char pad30[0x20];

		VM& GetVM() const { return *pTraits->pVM; }
	};

	struct TextFieldInfo2_142414de0 { char pad[0xd8]; EditorKit* pEditorKit; };
	struct TextFieldInfo1_142414de0 { char pad[0xe0]; TextFieldInfo2_142414de0* pTextField; };

namespace Instances {
namespace fl_text {
	class TextField {
	public:
		char pad00[0x60];
		TextFieldInfo1_142414de0* pDispObj;  // 0x60
	};
}
}

namespace Classes {
namespace fl_gfx {
	class TextFieldEx : public Class {
	public:
		const char* VALIGN_NONE;
		const char* VALIGN_TOP;
		const char* VALIGN_CENTER;
		const char* VALIGN_BOTTOM;
		const char* TEXTAUTOSZ_NONE;
		const char* TEXTAUTOSZ_SHRINK;
		const char* TEXTAUTOSZ_FIT;
		const char* VAUTOSIZE_NONE;
		const char* VAUTOSIZE_TOP;
		const char* VAUTOSIZE_CENTER;
		const char* VAUTOSIZE_BOTTOM;

		void getInactiveSelectionTextColor(unsigned long& result, Instances::fl_text::TextField* textField);
	};
}
}
}
}
}

void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& err); // VM::ThrowError

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl_gfx {
	// src: PC_PDB_2019 0x142414de0
	void TextFieldEx::getInactiveSelectionTextColor(unsigned long& result, Instances::fl_text::TextField* textField)
	{
		if (!textField) {
			VM& vm = GetVM();
			AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullArgumentError, vm));
			return;
		}
		if (GetVM().bTextFieldExEnabled) {
			EditorKit* pEditorKit = textField->pDispObj->pTextField->pEditorKit;
			if (pEditorKit)
				result = pEditorKit->InactiveSelectionTextColor;
		}
	}
}
}
}
}
}
}   // namespace f4m_142414de0

// @f4 0x1424152c0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::getTextAutoSize   as3_obj_gfx_textfieldex.cpp:222
namespace f4m_1424152d0 {
namespace Scaleform {
namespace GFx {
	class ASStringNode {
	public:
		char pad00[0x18];
		int RefCount;          // 0x18
		void ReleaseNode();
		void Release() { if (--RefCount == 0) ReleaseNode(); }
	};

	class ASString {
	public:
		ASString(const ASString&);
		~ASString() { pNode->Release(); }
		void operator=(const char* src);
		ASStringNode* pNode;
	};

namespace AS3 {
	class VM {
	public:
		enum ErrorID { eNullArgumentError = 1507 };

		class Error {
		public:
			Error(ErrorID id, VM& vm);
			int ID;
			ASString Message;
		};
	};

	struct Traits_1424152d0 {
		char pad00[0x80];
		VM* pVM;                    // 0x80
	};

	class Class {
	public:
		char pad00[0x28];
		Traits_1424152d0* pTraits;  // 0x28
		char pad30[0x20];

		VM& GetVM() const { return *pTraits->pVM; }
	};

	struct TextFormatInfo_1424152d0 { char pad[0x149]; unsigned char flags; };
	struct TextFieldInfo1_1424152d0 { char pad[0xe0]; TextFormatInfo_1424152d0* pInfo; };

namespace Instances {
namespace fl_text {
	class TextField {
	public:
		char pad00[0x60];
		TextFieldInfo1_1424152d0* pDispObj;  // 0x60
	};
}
}

namespace Classes {
namespace fl_gfx {
	class TextFieldEx : public Class {
	public:
		const char* VALIGN_NONE;
		const char* VALIGN_TOP;
		const char* VALIGN_CENTER;
		const char* VALIGN_BOTTOM;
		const char* TEXTAUTOSZ_NONE;
		const char* TEXTAUTOSZ_SHRINK;
		const char* TEXTAUTOSZ_FIT;
		const char* VAUTOSIZE_NONE;
		const char* VAUTOSIZE_TOP;
		const char* VAUTOSIZE_CENTER;
		const char* VAUTOSIZE_BOTTOM;

		void getTextAutoSize(ASString& result, Instances::fl_text::TextField* textField);
	};
}
}
}
}
}

void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& err); // VM::ThrowError

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl_gfx {
	// src: PC_PDB_2019 0x1424152d0
	void TextFieldEx::getTextAutoSize(ASString& result, Instances::fl_text::TextField* textField)
	{
		if (!textField) {
			VM& vm = GetVM();
			AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullArgumentError, vm));
			return;
		}
		switch ((textField->pDispObj->pInfo->flags >> 4) & 3) {
		case 1:
			result = "shrink";
			break;
		case 2:
			result = "fit";
			break;
		default:
			result = "none";
			break;
		}
	}
}
}
}
}
}
}   // namespace f4m_1424152d0

// @f4 0x142415d40
// Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::setFocus   as3_obj_gfx_focusmanager.cpp:300
namespace f4m_142415d50 {
namespace Scaleform {

class MemoryHeap {
public:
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
    virtual void Free(void* block);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountNTSImpl {
public:
    void* vftable;
    mutable int32_t RefCount;

    void AddRef() const {
        ++RefCount;
    }

    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }

    Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }

    operator T*() const { return pObject; }
};

struct WeakPtrProxy {
    int32_t RefCount;
    int32_t Pad04;
    RefCountNTSImpl* pObject;

    void Release() {
        if (--RefCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
};

template <class T>
class WeakPtr {
public:
    mutable WeakPtrProxy* pProxy;

    T* GetObjectAddRef() const {
        T* pobj = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                pobj = static_cast<T*>(pProxy->pObject);
                int32_t count = pobj->RefCount;
                if (count == 0) {
                    pobj = 0;
                } else {
                    pobj->RefCount = count + 1;
                }
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return pobj;
    }

    Ptr<T> GetPtr() const {
        T* pobj = GetObjectAddRef();
        Ptr<T> res(pobj);
        if (pobj) {
            pobj->Release();
        }
        return res;
    }
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
};

enum FocusMovedType {
    GFx_FocusMovedByAS = 3
};

struct FocusGroupDescr {
    WeakPtr<InteractiveObject> LastFocused;
    uint64_t f08, f10, f18, f20, f28, f30, f38, f40, f48, f50, f58;
};

class MovieImpl {
public:
    uint8_t headerData[0x2978];
    FocusGroupDescr FocusGroups[15];
    uint8_t postGroupData[0x3c];
    uint8_t FocusGroupsMap[256];

    Ptr<InteractiveObject> GetFocusedCharacter(unsigned int controllerIdx) {
        return FocusGroups[FocusGroupsMap[controllerIdx]].LastFocused.GetPtr();
    }

    void SetKeyboardFocusTo(InteractiveObject* pcharacter, unsigned int controllerIdx, FocusMovedType fmt);
};

namespace AS3 {

class Value;

class MovieRoot {
public:
    uint64_t f00;
    uint64_t f08;
    MovieImpl* pMovieImpl;
};

class ASVM {
public:
    uint8_t vmState[0x2d0];
    MovieRoot* pMovieRoot;

    MovieImpl* GetMovieImpl() const {
        return pMovieRoot->pMovieImpl;
    }
};

class Traits {
public:
    uint8_t traitsState[0x80];
    ASVM* pVM;
};

class Class {
public:
    uint64_t f00, f08, f10, f18, f20;
    Traits* pTraits;

    ASVM& GetVM() const {
        return *pTraits->pVM;
    }
};

namespace Instances {
namespace fl_display {

class InteractiveObject {
public:
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38, f40, f48, f50, f58;
    GFx::InteractiveObject* pDispObj;
};

} // namespace fl_display
} // namespace Instances

namespace Classes {
namespace fl_gfx {

class FocusManager : public Class {
public:
    void setFocus(const Value& result, Instances::fl_display::InteractiveObject* obj, unsigned long controllerIdx);
};

// src: PC_PDB_2019 0x142415d50
void FocusManager::setFocus(const Value&, Instances::fl_display::InteractiveObject* obj, unsigned long controllerIdx)
{
    ASVM& vm = GetVM();
    Ptr<GFx::InteractiveObject> pnewFocus;
    if (obj) {
        pnewFocus = obj->pDispObj;
    }
    Ptr<GFx::InteractiveObject> poldFocus = vm.GetMovieImpl()->GetFocusedCharacter(controllerIdx);
    if (poldFocus != pnewFocus) {
        vm.GetMovieImpl()->SetKeyboardFocusTo(pnewFocus, controllerIdx, GFx::GFx_FocusMovedByAS);
    }
}

} // namespace fl_gfx
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142415d50

// @f4 0x142416060
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setImageSubstitutions   as3_obj_gfx_textfieldex.cpp:256
namespace f4m_142416070 {
// Scaleform GFx ActionScript 3: TextFieldEx.setImageSubstitutions(textField, substInfo).

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void CreateArena(size_t arena, void* systemAllocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* description);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* AllocAligned(size_t size, size_t alignment, const void* info);
    virtual void* Realloc(void* oldPointer, size_t newSize);
    virtual void* AllocAutoHeap(const void* pointer, size_t size, const void* info);
    virtual void Free(void* pointer);
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {
namespace Text {

class DocView
{
public:
    // Replaces character sequences of the text with images.
    struct ImageSubstitutor
    {
        struct Element;

        // The element array (ArrayLH<Element>).
        struct ElementArray
        {
            ~ElementArray();

            Element* data;
            size_t size;
            size_t capacity;
        };

        void operator delete(void* pointer) { Scaleform_Memory_pGlobalHeap->Free(pointer); }

        ElementArray elements;
    };

    void SetCompleteReformatRequired() { reformatFlags |= 2; }

    void* vtable;
    void* documentFields[5];
    ImageSubstitutor* imageSubstitutor;
    uint8_t layoutFields[0x113];
    uint8_t reformatFlags;
};

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform

void Scaleform_ArrayDataBase_dtor(Scaleform::Render::Text::DocView::ImageSubstitutor::ElementArray* elements);

inline Scaleform::Render::Text::DocView::ImageSubstitutor::ElementArray::~ElementArray()
{
    Scaleform_ArrayDataBase_dtor(this);
}

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--refCount == 0)
            ReleaseNode();
    }

    const char* data;
    void* manager;
    ASStringNode* nextAlloc;
    uint32_t refCount;
    uint32_t hashFlags;
    size_t size;
};

class ASString
{
public:
    ~ASString() { node->Release(); }
    const char* ToCStr() const { return node->data; }

    ASStringNode* node;
};

class DisplayObjectBase;

template <class T>
class LogBase
{
public:
    void LogScriptWarning(const char* format, ...) const;

    void* vtable;
};

namespace AS3 {

class AvmTextFieldBase
{
public:
    virtual ~AvmTextFieldBase();
};

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

}  // namespace AS3

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();

    int32_t refCount;
    void* heap;
};

class DisplayObject : public RefCountNTSImpl, public LogBase<DisplayObjectBase>
{
public:
    ASString GetName() const;
};

class TextField : public DisplayObject
{
public:
    void ClearIdImageDescAssoc();
    void SetDirtyFlag();

    AS3::AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<AS3::AvmDisplayObjBase*>(
            reinterpret_cast<uint8_t*>(const_cast<TextField*>(this)) + static_cast<size_t>(avmObjOffset) * 4);
    }
    AS3::AvmTextFieldBase* GetAvmTextField() const { return GetAvmObjImpl()->ToAvmTextFieldBase(); }


    void* displayFields[9];
    uint8_t depthFields[5];
    uint8_t avmObjOffset;
    uint8_t flagFields[0x72];
    Render::Text::DocView* document;
};

namespace AS3 {

class VM;

namespace ClassTraits {
class Traits;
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
        kMethodInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction
    };

    KindType GetKind() const { return static_cast<KindType>(flags & 0x1f); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsObject() const { const KindType kind = GetKind(); return kind >= kObject && kind <= kThunkFunction; }
    bool IsString() const { return GetKind() == kString; }
    bool IsNull() const { return (IsObject() || IsString()) && object == 0; }
    bool IsNullOrUndefined() const { return IsNull() || IsUndefined(); }

    uint32_t flags;
    void* bonus;
    void* object;
};

namespace Impl {
class SparseArray
{
public:
    size_t GetSize() const { return length; }
    const Value& At(size_t index) const;

    size_t length;
};
}  // namespace Impl

namespace Instances {
namespace fl {
class Array
{
public:
    size_t GetSize() const { return elements.GetSize(); }
    const Value& At(size_t index) const { return elements.At(index); }

    void* objectFields[8];
    Impl::SparseArray elements;
};
}  // namespace fl

namespace fl_text {
class TextField
{
public:
    GFx::TextField* GetTextField() const { return displayObject; }

    void* objectFields[12];
    GFx::TextField* displayObject;
};
}  // namespace fl_text
}  // namespace Instances

class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID id;
        ASString message;
    };

    bool IsOfType(const Value& value, const ClassTraits::Traits& traits) const;
    const ClassTraits::Traits& GetClassTraitsArray() const { return *arrayTraits; }

    void* runtimeFields[67];
    ClassTraits::Traits* arrayTraits;
};

class AvmInteractiveObj : public AvmDisplayObjBase
{
public:
    void* displayFields[6];
};

class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
{
public:
    void ProceedImageSubstitution(VM& vm, int index, const Value& substitution);
};

namespace ClassTraits {
class Traits
{
public:
    void* traitsFields[16];
    VM* vm;
};
}  // namespace ClassTraits

namespace Classes {
namespace fl_gfx {

class TextFieldEx
{
public:
    VM& GetVM() const { return *traits->vm; }

    void setImageSubstitutions(const Value& result, Instances::fl_text::TextField* textField, const Value& substInfo);

    void* objectFields[5];
    ClassTraits::Traits* traits;
};

}  // namespace fl_gfx
}  // namespace Classes
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM& vm, const Scaleform::GFx::AS3::VM::Error& error);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl_gfx {

// src: RTTI (decorated name in the symbol map) 0x142416070
void TextFieldEx::setImageSubstitutions(const Value& result, Instances::fl_text::TextField* textField,
                                        const Value& substInfo)
{
    if (!textField)
    {
        AS3_VM_ThrowArgumentError(GetVM(), VM::Error(VM::eNullArgumentError, GetVM()));
        return;
    }

    GFx::TextField* display = textField->GetTextField();
    VM& vm = GetVM();
    if (substInfo.IsNullOrUndefined())
    {
        display->ClearIdImageDescAssoc();
        Render::Text::DocView* view = display->document;
        delete view->imageSubstitutor;
        view->imageSubstitutor = 0;
        display->document->SetCompleteReformatRequired();
        display->SetDirtyFlag();
        return;
    }

    if (substInfo.IsObject())
    {
        const Instances::fl::Array* substitutions = static_cast<const Instances::fl::Array*>(substInfo.object);
        if (vm.IsOfType(substInfo, vm.GetClassTraitsArray()))
        {
            for (size_t index = 0, count = substitutions->GetSize(); index < count; ++index)
            {
                const Value& element = substitutions->At(index);
                if (element.IsObject())
                {
                    AvmTextField* avmTextField = static_cast<AvmTextField*>(display->GetAvmTextField());
                    avmTextField->ProceedImageSubstitution(vm, static_cast<int>(index), element);
                }
            }
        }
        else if (substInfo.IsObject())
        {
            AvmTextField* avmTextField = static_cast<AvmTextField*>(display->GetAvmTextField());
            avmTextField->ProceedImageSubstitution(vm, 0, substInfo);
        }
    }
    else
    {
        display->LogScriptWarning(
            "%s.setImageSubstitutions() failed: parameter should be either 'null', object or array",
            display->GetName().ToCStr());
    }
}

}  // namespace fl_gfx
}  // namespace Classes
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142416070

// @f4 0x142416310
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setInactiveSelectionTextColor   as3_obj_gfx_textfieldex.cpp:503
namespace f4m_142416320 {
// src: PC_PDB_2019 0x142416320
// TextFieldEx.setInactiveSelectionTextColor: throws a null-argument error without a text field; with the VM's
// extensions on, sets the colour of an unfocused selection's text on the field's editor.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    char pad00[0x18];
    int RefCount;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace Text
{
class EditorKit
{
public:
    void SetInactiveSelectTextColor(unsigned long color)
    {
        InactiveSelectionTextColor = color;
        InvalidateSelectionColors();
    }

protected:
    void InvalidateSelectionColors();

public:
    char pad00[0x9c];
    unsigned long InactiveSelectionTextColor;
};

class DocView
{
public:
    EditorKit* GetEditorKit() const { return pEditorKit; }

    char pad00[0xd8];
    EditorKit* pEditorKit;
};
}

class TextField
{
public:
    Text::EditorKit* GetEditorKit() const { return pDocument->GetEditorKit(); }

    char pad00[0xe0];
    Text::DocView* pDocument;
};

namespace AS3
{
class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };


    char pad00[0x3c0];
    bool ExtensionsEnabled;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char pad00[0x80];
    VM* pVM;
};

class Value;

class Class
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char pad00[0x28];
    Traits* pTraits;
};

namespace Instances
{
namespace fl_text
{
class TextField
{
public:
    GFx::TextField* GetTextField() const { return pDispObj; }

    char pad00[0x60];
    GFx::TextField* pDispObj;
};
}
}

void AS3_VM_ThrowArgumentError(VM* apVM, const VM::Error& arError);  // VM::ThrowError

namespace Classes
{
namespace fl_gfx
{
class TextFieldEx : public Class
{
public:
    void setInactiveSelectionTextColor(const Value& result, Instances::fl_text::TextField* textField,
                                       unsigned long selColor);
};

void TextFieldEx::setInactiveSelectionTextColor(const Value& result, Instances::fl_text::TextField* textField,
                                                unsigned long selColor)
{
    if (!textField)
    {
        VM& vm = GetVM();
        AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    if (!GetVM().ExtensionsEnabled)
        return;
    GFx::TextField* ptf = textField->GetTextField();
    Text::EditorKit* peditor = ptf->GetEditorKit();
    if (peditor)
        peditor->SetInactiveSelectTextColor(selColor);
}
}
}
}
}
}
}   // namespace f4m_142416320

// @f4 0x1424165d0
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setTextAutoSize   as3_obj_gfx_textfieldex.cpp:193
namespace f4m_1424165e0 {
// src: PC_PDB_2019 0x1424165e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (member, operator->, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, ViewTextAutoSize, SetTextAutoSize, SetReformatReq)
            class DocView
            {
            public:
                enum ViewTextAutoSize
                {
                    TAS_None = 0,
                    TAS_Shrink = 1,
                    TAS_Fit = 2
                };

                // bit 0 of RTFlags asks for a reformat
                void SetReformatReq() { RTFlags |= 0x1; }

                // the auto-size mode sits in bits 4 and 5 of AlignProps
                void SetTextAutoSize(ViewTextAutoSize tas)
                {
                    AlignProps = (unsigned char)((AlignProps & ~(0x3 << 4)) | ((tas & 0x3) << 4));
                    SetReformatReq();
                }

                uint8_t unknown000[0x149];
                unsigned char AlignProps;
                unsigned char FlagsEx;
                unsigned char RTFlags;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor, operator==)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const char* str) const { return SFstrcmp(GetBuffer(), str) == 0; }
        };

        // src: PDB 1.10.155 (layout)
        class DisplayObject
        {
        public:
            uint8_t unknown000[0x90];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // src: PDB 1.10.155 (base, member, SetTextAutoSize, SetDirtyFlag)
        class TextField : public InteractiveObject
        {
        public:
            void SetTextAutoSize(Render::Text::DocView::ViewTextAutoSize va) { pDocument->SetTextAutoSize(va); }
            void SetDirtyFlag();

            uint8_t unknown0d8[0x8];
            Ptr<Render::Text::DocView> pDocument;
        };

        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (ErrorID value, Error with its members and constructor, ThrowArgumentError)
            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 0x5e3
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (base, member)
            class ASVM : public VM
            {
            public:
                uint8_t unknown000[0x3c0];
                bool ExtensionsEnabled;
            };

            namespace Instances
            {
                namespace fl_text
                {
                    // src: PDB 1.10.155 (member, GetTextField)
                    class TextField : public Object
                    {
                    public:
                        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }

                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }
            }
        }

        namespace AS3
        {
            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, setTextAutoSize)
                    class TextFieldEx : public Class
                    {
                    public:
                        void setTextAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& autoSize);
                    };

                    void TextFieldEx::setTextAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& autoSize)
                    {
                        if (!textField)
                        {
                            GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullArgumentError, GetVM()));
                            return;
                        }

                        // the gfx extensions must be on
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        if (vm.ExtensionsEnabled)
                        {
                            GFx::TextField* field = textField->GetTextField();
                            if (autoSize == "none")
                            {
                                field->SetTextAutoSize(Render::Text::DocView::TAS_None);
                            }
                            else
                            {
                                if (autoSize == "shrink")
                                {
                                    field->SetTextAutoSize(Render::Text::DocView::TAS_Shrink);
                                }
                                else if (autoSize == "fit")
                                {
                                    field->SetTextAutoSize(Render::Text::DocView::TAS_Fit);
                                }
                            }
                            field->SetDirtyFlag();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424165e0

// @f4 0x142416790
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setVerticalAlign   as3_obj_gfx_textfieldex.cpp:83
namespace f4m_1424167a0 {
namespace Scaleform
{
namespace GFx
{

struct ASStringNode
{
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
};

class ASConstString
{
public:
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }

    bool operator==(const char* str) const
    {
        return std::strcmp(pNode->pData, str) == 0;
    }
};

namespace Text
{

class DocView
{
public:
    enum VAlignment
    {
        VAlign_None = 0,
        VAlign_Top = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
    };

    void SetVAlignment(VAlignment a)
    {
        uint8_t v = static_cast<uint8_t>(a);
        Flags = static_cast<uint8_t>((Flags & ~0x0Cu) | ((v & 3u) << 2));
        RTFlags |= 1u;
    }

    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0A0;
    uint64_t field_0A8;
    uint64_t field_0B0;
    uint64_t field_0B8;
    uint64_t field_0C0;
    uint64_t field_0C8;
    uint64_t field_0D0;
    uint64_t field_0D8;
    uint64_t field_0E0;
    uint64_t field_0E8;
    uint64_t field_0F0;
    uint64_t field_0F8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    uint64_t field_138;
    uint64_t field_140;
    uint8_t f148;
    uint8_t Flags;
    uint8_t f14A;
    uint8_t RTFlags;
};

}

class TextField
{
public:
    void SetDirtyFlag();

    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0A0;
    uint64_t field_0A8;
    uint64_t field_0B0;
    uint64_t field_0B8;
    uint64_t field_0C0;
    uint64_t field_0C8;
    uint64_t field_0D0;
    uint64_t field_0D8;
    Text::DocView* pDocument;
};

namespace AS3
{

class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0A0;
    uint64_t field_0A8;
    uint64_t field_0B0;
    uint64_t field_0B8;
    uint64_t field_0C0;
    uint64_t field_0C8;
    uint64_t field_0D0;
    uint64_t field_0D8;
    uint64_t field_0E0;
    uint64_t field_0E8;
    uint64_t field_0F0;
    uint64_t field_0F8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    uint64_t field_138;
    uint64_t field_140;
    uint64_t field_148;
    uint64_t field_150;
    uint64_t field_158;
    uint64_t field_160;
    uint64_t field_168;
    uint64_t field_170;
    uint64_t field_178;
    uint64_t field_180;
    uint64_t field_188;
    uint64_t field_190;
    uint64_t field_198;
    uint64_t field_1A0;
    uint64_t field_1A8;
    uint64_t field_1B0;
    uint64_t field_1B8;
    uint64_t field_1C0;
    uint64_t field_1C8;
    uint64_t field_1D0;
    uint64_t field_1D8;
    uint64_t field_1E0;
    uint64_t field_1E8;
    uint64_t field_1F0;
    uint64_t field_1F8;
    uint64_t field_200;
    uint64_t field_208;
    uint64_t field_210;
    uint64_t field_218;
    uint64_t field_220;
    uint64_t field_228;
    uint64_t field_230;
    uint64_t field_238;
    uint64_t field_240;
    uint64_t field_248;
    uint64_t field_250;
    uint64_t field_258;
    uint64_t field_260;
    uint64_t field_268;
    uint64_t field_270;
    uint64_t field_278;
    uint64_t field_280;
    uint64_t field_288;
    uint64_t field_290;
    uint64_t field_298;
    uint64_t field_2A0;
    uint64_t field_2A8;
    uint64_t field_2B0;
    uint64_t field_2B8;
    uint64_t field_2C0;
    uint64_t field_2C8;
    uint64_t field_2D0;
    uint64_t field_2D8;
    uint64_t field_2E0;
    uint64_t field_2E8;
    uint64_t field_2F0;
    uint64_t field_2F8;
    uint64_t field_300;
    uint64_t field_308;
    uint64_t field_310;
    uint64_t field_318;
    uint64_t field_320;
    uint64_t field_328;
    uint64_t field_330;
    uint64_t field_338;
    uint64_t field_340;
    uint64_t field_348;
    uint64_t field_350;
    uint64_t field_358;
    uint64_t field_360;
    uint64_t field_368;
    uint64_t field_370;
    uint64_t field_378;
    uint64_t field_380;
    uint64_t field_388;
    uint64_t field_390;
    uint64_t field_398;
    uint64_t field_3A0;
    uint64_t field_3A8;
    uint64_t field_3B0;
    uint64_t field_3B8;
    bool ExtensionsEnabled;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    void* pVftable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    uint32_t RefCount;
    void* pFirstOwnSlotNum;
    void* pFixedMemSize;
    void* pMemSize;
    void* pFlags;
    void* pObjectType;
    void* pParent;
    void* pConstructor;
    void* pVTable;
    void* pTraitsSlots;
    void* pTraitsNames;
    void* pTraitsData;
    VM* pVM;
};

class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    void* pVftable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    uint32_t RefCount;
    Traits* pTraits;
    void* pDynAttrs;
    void* pExtra;
};

class Class : public Object
{
public:
    void* pClassData0;
    void* pClassData1;
};

class Value
{
public:
    struct Extra
    {
        void* pWeakProxy;
    };

    union VU
    {
        bool VBool;
        int32_t VInt;
        uint32_t VUInt;
        double VNumber;
        void* VPtr;
        struct
        {
            void* pObj;
            void* pAux;
        } VPair;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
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
class DisplayObject : public fl::Object
{
public:
    void* pLoaderInfo;
    void* pStage;
    void* pParent;
    void* pScale9Grid;
    GFx::TextField* pDispObj;
};

class InteractiveObject : public DisplayObject
{
};
}

namespace fl_text
{
class TextField : public fl_display::InteractiveObject
{
public:
    GFx::TextField* GetTextField() const { return pDispObj; }
};
}
}

namespace Classes
{
namespace fl_gfx
{

class TextFieldEx : public Class
{
public:
    void setVerticalAlign(
        const Value& result,
        Instances::fl_text::TextField* textField,
        const ASString& valign);

    const char* VALIGN_NONE;
    const char* VALIGN_TOP;
    const char* VALIGN_CENTER;
    const char* VALIGN_BOTTOM;
    const char* TEXTAUTOSZ_NONE;
    const char* TEXTAUTOSZ_SHRINK;
    const char* TEXTAUTOSZ_FIT;
    const char* VAUTOSIZE_NONE;
    const char* VAUTOSIZE_TOP;
    const char* VAUTOSIZE_CENTER;
    const char* VAUTOSIZE_BOTTOM;
};

}
}
}
}
}

void AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& e);

// src: PC_PDB_2019 0x1424167a0
void Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setVerticalAlign(
    const Scaleform::GFx::AS3::Value&,
    Scaleform::GFx::AS3::Instances::fl_text::TextField* textField,
    const Scaleform::GFx::ASString& valign)
{
    if (!textField) {
        VM& vm = GetVM();
        AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullArgumentError, vm));
        return;
    }

    if (!GetVM().ExtensionsEnabled)
        return;

    GFx::TextField* tf = textField->GetTextField();
    if (valign == "none")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_None);
    else if (valign == "top")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_Top);
    else if (valign == "bottom")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_Bottom);
    else if (valign == "center")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_Center);

    tf->SetDirtyFlag();
}
}   // namespace f4m_1424167a0

// @f4 0x142416930
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setVerticalAutoSize   as3_obj_gfx_textfieldex.cpp:134
namespace f4m_142416940 {
// src: PC_PDB_2019 0x142416940 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetPtr, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, ViewVAlignment, ClearAutoSizeY, SetAutoSizeY, SetVAlignment, SetReformatReq)
            class DocView
            {
            public:
                enum ViewVAlignment
                {
                    VAlign_None = 0,
                    VAlign_Top = 1,
                    VAlign_Bottom = 2,
                    VAlign_Center = 3
                };

                // the y auto-size bit is 0x2 of Flags
                void ClearAutoSizeY() { Flags &= ~0x2; }
                void Text_DocView_SetAutoSizeY();   // DocView::SetAutoSizeY (src: PDB 1.10.155)

                // the vertical alignment is the two bits above bit 1 of AlignProps
                void SetVAlignment(ViewVAlignment valign)
                {
                    AlignProps = static_cast<unsigned char>((AlignProps & ~(0x3 << 2)) | ((valign & 0x3) << 2));
                    SetReformatReq();
                }
                // the reformat request is bit 0x1 of RTFlags
                void SetReformatReq() { RTFlags |= 0x1; }

                uint8_t unknown000[0x148];
                unsigned char Flags;
                unsigned char AlignProps;
                unsigned char FlagsEx;
                unsigned char RTFlags;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release, operator==)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (operator==)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        class DisplayObject
        {
        };

        // src: PDB 1.10.155 (member, ClearAutoSizeY, SetAutoSizeY, SetVAlignment, SetDirtyFlag)
        class TextField : public DisplayObject
        {
        public:
            void ClearAutoSizeY() { pDocument->ClearAutoSizeY(); }
            void SetAutoSizeY() { pDocument->Text_DocView_SetAutoSizeY(); }
            void SetVAlignment(Render::Text::DocView::ViewVAlignment valign) { pDocument->SetVAlignment(valign); }
            void SetDirtyFlag();

            uint8_t unknown000[0xe0];
            Ptr<Render::Text::DocView> pDocument;
        };

        namespace AS3
        {
            class VM;

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator->)
            template <class T>
            class SPtr
            {
            public:
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Object
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (size)
            class Class : public Object
            {
            public:
                uint8_t unknown040[0x10];
            };

            class Value;

            // src: PDB 1.10.155 (ErrorID, Error)
            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 0x5e3
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void AS3_VM_ThrowArgumentError(const Error& e);   // VM::ThrowArgumentError (src: PDB 1.10.155)

                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (base, member)
            class ASVM : public VM
            {
            public:
                uint8_t unknown2d0[0xf0];
                bool ExtensionsEnabled;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (members)
                    class DisplayObject : public Object
                    {
                    public:
                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, GetTextField)
                    class TextField : public fl_display::DisplayObject
                    {
                    public:
                        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }
                    };
                }
            }

            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, setVerticalAutoSize)
                    class TextFieldEx : public Class
                    {
                    public:
                        void setVerticalAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& vautoSize);
                    };

                    // "none" clears the y auto-size and the alignment; otherwise auto-size and the named alignment
                    void TextFieldEx::setVerticalAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& vautoSize)
                    {
                        if (!textField)
                        {
                            GetVM().AS3_VM_ThrowArgumentError(VM::Error(VM::eNullArgumentError, GetVM()));
                            return;
                        }
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        if (!vm.ExtensionsEnabled)
                        {
                            return;
                        }
                        GFx::TextField* field = textField->GetTextField();
                        if (vautoSize == "none")
                        {
                            field->ClearAutoSizeY();
                            field->SetVAlignment(Render::Text::DocView::VAlign_None);
                        }
                        else
                        {
                            field->SetAutoSizeY();
                            if (vautoSize == "top")
                            {
                                field->SetVAlignment(Render::Text::DocView::VAlign_Top);
                            }
                            else if (vautoSize == "bottom")
                            {
                                field->SetVAlignment(Render::Text::DocView::VAlign_Bottom);
                            }
                            else if (vautoSize == "center")
                            {
                                field->SetVAlignment(Render::Text::DocView::VAlign_Center);
                            }
                        }
                        field->SetDirtyFlag();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142416940

