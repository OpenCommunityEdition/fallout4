#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x14220c690
// Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher,0,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,   as3_marshalling.h:2710
namespace f4m_14220c6a0 {
struct ASStringNode_14220c6a0;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_14220c6a0* node);
struct CheckResult_14220c6a0 { bool result; };
struct Value_14220c6a0;
struct VM_14220c6a0;
struct ASString_14220c6a0;
extern CheckResult_14220c6a0* AS3_Value_Convert2Int32(const Value_14220c6a0* val, CheckResult_14220c6a0* cr, int32_t& out);
extern bool AS3_Value_Convert2Boolean(const Value_14220c6a0* val);
extern CheckResult_14220c6a0* AS3_Value_Convert2String(const Value_14220c6a0* val, CheckResult_14220c6a0* cr, ASString_14220c6a0& out);
extern const Value_14220c6a0& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_14220c6a0* v);
extern void AS3_Value_AddRefInternal(const Value_14220c6a0* v);
extern void AS3_Value_ReleaseWeakRef(Value_14220c6a0* val);
extern void AS3_Value_ReleaseInternal(Value_14220c6a0* val);

struct ASStringManager_14220c6a0;
struct ASStringNode_14220c6a0 {
    uint64_t unk00;
    ASStringManager_14220c6a0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14220c6a0 {
    uint8_t unk00[0x40];
    ASStringNode_14220c6a0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14220c6a0 nullNode;
};

struct ASString_14220c6a0 {
    ASStringNode_14220c6a0* pNode;

    __forceinline ASString_14220c6a0(ASStringNode_14220c6a0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_14220c6a0(ASStringNode_14220c6a0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14220c6a0(const ASString_14220c6a0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14220c6a0() {
        ASStringNode_14220c6a0* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14220c6a0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14220c6a0* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_14220c6a0 {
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
    __forceinline VU_14220c6a0() {}
};

struct Value_14220c6a0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14220c6a0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14220c6a0(const Value_14220c6a0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_14220c6a0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct StringMgrHolder_14220c6a0 {
    uint8_t unk00[0x208];
    ASStringManager_14220c6a0* stringMgr;
};
struct VM_14220c6a0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14220c6a0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs1_14220c6a0 {
    ASString_14220c6a0 d1;
    __forceinline DefArgs1_14220c6a0(const ASString_14220c6a0& p1) : d1(p1) {}
};
struct DefArgs2_14220c6a0 : DefArgs1_14220c6a0 {
    Value_14220c6a0 d2;
    __forceinline DefArgs2_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2) : DefArgs1_14220c6a0(p1), d2(p2) {}
};
struct DefArgs3_14220c6a0 : DefArgs2_14220c6a0 {
    bool d3;
    __forceinline DefArgs3_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2, bool p3) : DefArgs2_14220c6a0(p1, p2), d3(p3) {}
};
struct DefArgs4_14220c6a0 : DefArgs3_14220c6a0 {
    int32_t d4;
    __forceinline DefArgs4_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2, bool p3, int32_t p4) : DefArgs3_14220c6a0(p1, p2, p3), d4(p4) {}
};
struct DefArgs5_14220c6a0 : DefArgs4_14220c6a0 {
    bool d5;
    __forceinline DefArgs5_14220c6a0(const ASString_14220c6a0& p1, const Value_14220c6a0& p2, bool p3, int32_t p4, bool p5) : DefArgs4_14220c6a0(p1, p2, p3, p4), d5(p5) {}
};
typedef DefArgs5_14220c6a0 DefArgs_14220c6a0;

struct BaseA_14220c6a0 { uint64_t a; };
struct BaseB_14220c6a0 { uint64_t b; };
struct Target_14220c6a0 : BaseA_14220c6a0, BaseB_14220c6a0 {};

typedef void (Target_14220c6a0::*MethodPtr_14220c6a0)(Value_14220c6a0&, const ASString_14220c6a0&, const Value_14220c6a0&, bool, int32_t, bool);
extern MethodPtr_14220c6a0 AS3_ThunkFunc5_Method;

struct UnboxBase_14220c6a0 {
    VM_14220c6a0* vm;
    Value_14220c6a0* result;
    __forceinline UnboxBase_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_14220c6a0 : UnboxBase_14220c6a0 {
    ASString_14220c6a0 a1;

    __forceinline UnboxArgV1_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxBase_14220c6a0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_14220c6a0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_14220c6a0 : UnboxArgV1_14220c6a0 {
    const Value_14220c6a0* a2;

    __forceinline UnboxArgV2_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV1_14220c6a0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_14220c6a0 : UnboxArgV2_14220c6a0 {
    bool a3;

    __forceinline UnboxArgV3_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV2_14220c6a0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};
struct UnboxArgV4_14220c6a0 : UnboxArgV3_14220c6a0 {
    int32_t a4;

    __forceinline UnboxArgV4_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV3_14220c6a0(v, res, argc, argv, defs), a4(defs.d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_14220c6a0 cr; AS3_Value_Convert2Int32(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_14220c6a0 : UnboxArgV4_14220c6a0 {
    bool a5;

    __forceinline UnboxArgV5_14220c6a0(VM_14220c6a0& v, Value_14220c6a0& res, uint32_t argc, const Value_14220c6a0* argv, const DefArgs_14220c6a0& defs)
        : UnboxArgV4_14220c6a0(v, res, argc, argv, defs), a5(defs.d5) {
        if (!v.handleException && argc > 4) {
            a5 = AS3_Value_Convert2Boolean(&argv[4]);
        }
    }
};

struct ThunkInfo_14220c6a0 {};

struct ThunkFunc5_14220c6a0 {
    static void Func(const ThunkInfo_14220c6a0& ti, VM_14220c6a0& vm, const Value_14220c6a0& _this, Value_14220c6a0& result, uint32_t argc, const Value_14220c6a0* argv);
};

// src: PC_PDB_2019 0x14220c6a0
void ThunkFunc5_14220c6a0::Func(const ThunkInfo_14220c6a0& ti, VM_14220c6a0& vm, const Value_14220c6a0& _this, Value_14220c6a0& result, uint32_t argc, const Value_14220c6a0* argv) {
    Target_14220c6a0* obj = (Target_14220c6a0*)_this.value.vptr.p1;
    StringMgrHolder_14220c6a0& sm = *vm.strHolder;
    DefArgs_14220c6a0 defs(ASString_14220c6a0(&sm.stringMgr->emptyNode, 0), Value_14220c6a0(AS3_Value_GetUndefined()), false, 0, false);
    UnboxArgV5_14220c6a0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc5_Method)(*args.result, args.a1, *args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_14220c6a0

// @f4 0x14220d8e0
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>   as3_marshalling.h:2671
namespace f4m_14220d8f0 {
struct ASStringNode_14220d8f0;
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_14220d8f0* node);
struct CheckResult_14220d8f0 { bool result; };
struct Value_14220d8f0;
struct VM_14220d8f0;
struct ASString_14220d8f0;
extern bool AS3_Value_Convert2Boolean(const Value_14220d8f0* val);
extern CheckResult_14220d8f0* AS3_Value_Convert2String(const Value_14220d8f0* val, CheckResult_14220d8f0* cr, ASString_14220d8f0& out);
extern const Value_14220d8f0& AS3_Value_GetUndefined();
extern void AS3_Value_AddRefWeakRef(const Value_14220d8f0* v);
extern void AS3_Value_AddRefInternal(const Value_14220d8f0* v);
extern void AS3_Value_ReleaseWeakRef(Value_14220d8f0* val);
extern void AS3_Value_ReleaseInternal(Value_14220d8f0* val);

struct ASStringManager_14220d8f0;
struct ASStringNode_14220d8f0 {
    uint64_t unk00;
    ASStringManager_14220d8f0* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14220d8f0 {
    uint8_t unk00[0x40];
    ASStringNode_14220d8f0 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14220d8f0 nullNode;
};

struct ASString_14220d8f0 {
    ASStringNode_14220d8f0* pNode;

    __forceinline ASString_14220d8f0(ASStringNode_14220d8f0* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString_14220d8f0(ASStringNode_14220d8f0* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_14220d8f0(const ASString_14220d8f0& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14220d8f0() {
        ASStringNode_14220d8f0* n = pNode;
        if (--n->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14220d8f0* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14220d8f0* old = pNode;
        if (--old->refCount == 0) {
            GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

struct VU_14220d8f0 {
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
    __forceinline VU_14220d8f0() {}
};

struct Value_14220d8f0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14220d8f0 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_14220d8f0(const Value_14220d8f0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                AS3_Value_AddRefWeakRef(&o);
            } else {
                AS3_Value_AddRefInternal(&o);
            }
        }
    }
    __forceinline ~Value_14220d8f0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef(this);
            } else {
                AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct StringMgrHolder_14220d8f0 {
    uint8_t unk00[0x208];
    ASStringManager_14220d8f0* stringMgr;
};
struct VM_14220d8f0 {
    uint8_t unk00[0x10];
    StringMgrHolder_14220d8f0* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs_14220d8f0 {
    ASString_14220d8f0 d1;
    Value_14220d8f0 d2;
    bool d3;
    __forceinline DefArgs_14220d8f0(const ASString_14220d8f0& p1, const Value_14220d8f0& p2, bool p3) : d1(p1), d2(p2), d3(p3) {}
};

struct BaseA_14220d8f0 { uint64_t a; };
struct BaseB_14220d8f0 { uint64_t b; };
struct Target_14220d8f0 : BaseA_14220d8f0, BaseB_14220d8f0 {};

typedef void (Target_14220d8f0::*MethodPtr_14220d8f0)(Value_14220d8f0&, const ASString_14220d8f0&, const Value_14220d8f0&, bool);
extern MethodPtr_14220d8f0 AS3_ThunkFunc3_Method;

struct UnboxBase_14220d8f0 {
    VM_14220d8f0* vm;
    Value_14220d8f0* result;
    __forceinline UnboxBase_14220d8f0(VM_14220d8f0& v, Value_14220d8f0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_14220d8f0 : UnboxBase_14220d8f0 {
    ASString_14220d8f0 a1;

    __forceinline UnboxArgV1_14220d8f0(VM_14220d8f0& v, Value_14220d8f0& res, uint32_t argc, const Value_14220d8f0* argv, const DefArgs_14220d8f0& defs)
        : UnboxBase_14220d8f0(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_14220d8f0 cr;
                AS3_Value_Convert2String(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_14220d8f0 : UnboxArgV1_14220d8f0 {
    const Value_14220d8f0* a2;

    __forceinline UnboxArgV2_14220d8f0(VM_14220d8f0& v, Value_14220d8f0& res, uint32_t argc, const Value_14220d8f0* argv, const DefArgs_14220d8f0& defs)
        : UnboxArgV1_14220d8f0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};
struct UnboxArgV3_14220d8f0 : UnboxArgV2_14220d8f0 {
    bool a3;

    __forceinline UnboxArgV3_14220d8f0(VM_14220d8f0& v, Value_14220d8f0& res, uint32_t argc, const Value_14220d8f0* argv, const DefArgs_14220d8f0& defs)
        : UnboxArgV2_14220d8f0(v, res, argc, argv, defs), a3(defs.d3) {
        if (!v.handleException && argc > 2) {
            a3 = AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};

struct ThunkInfo_14220d8f0 {};

struct ThunkFunc3_14220d8f0 {
    static void Func(const ThunkInfo_14220d8f0& ti, VM_14220d8f0& vm, const Value_14220d8f0& _this, Value_14220d8f0& result, uint32_t argc, const Value_14220d8f0* argv);
};

// src: PC_PDB_2019 0x14220d8f0
void ThunkFunc3_14220d8f0::Func(const ThunkInfo_14220d8f0& ti, VM_14220d8f0& vm, const Value_14220d8f0& _this, Value_14220d8f0& result, uint32_t argc, const Value_14220d8f0* argv) {
    Target_14220d8f0* obj = (Target_14220d8f0*)_this.value.vptr.p1;
    StringMgrHolder_14220d8f0& sm = *vm.strHolder;
    DefArgs_14220d8f0 defs(ASString_14220d8f0(&sm.stringMgr->emptyNode, 0), Value_14220d8f0(AS3_Value_GetUndefined()), false);
    UnboxArgV3_14220d8f0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc3_Method)(*args.result, args.a1, *args.a2, args.a3);
    }
}
}   // namespace f4m_14220d8f0

// @f4 0x14221cd30
// Scaleform::GFx::AS3::Instances::fl_events::GestureEvent::AS3Constructor   as3_obj_events_gestureevent.cpp:289
namespace f4m_14221cd40 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

                typedef double Number;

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
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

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
                    ASStringNode* VStr;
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
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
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

                    class GestureEvent : public Event
                    {
                    public:
                        enum PhaseType
                        {
                            PhaseNone,
                            PhaseAll,
                            PhaseBegin,
                            PhaseEnd,
                            PhaseUpdate
                        };

                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        void phaseSet(const Value& result, const ASString& value)
                        {
                            if (value.IsNull())
                                Phase = PhaseNone;
                            else if (value == "all")
                                Phase = PhaseAll;
                            else if (value == "begin")
                                Phase = PhaseBegin;
                            else if (value == "end")
                                Phase = PhaseEnd;
                            else if (value == "update")
                                Phase = PhaseUpdate;
                            else
                                Phase = PhaseNone;
                        }
                        void localXSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(value);
                        }
                        void localYSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(value);
                        }

                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                        bool CommandKey;
                        bool ControlKey;
                        double LocalX;
                        double LocalY;
                        double StageX;
                        double StageY;
                        PhaseType Phase;
                        bool LocalInitialized;
                    };

                    // src: PC_PDB_2019 0x14221cd40
                    void GestureEvent::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        Event::AS3Constructor(argc, argv);

                        if (argc >= 4)
                        {
                            Value r;
                            phaseSet(r, argv[3].AsString());
                        }
                        if (argc >= 5)
                        {
                            Value::Number v;
                            argv[4].Convert2Number(v);
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(v);
                        }
                        if (argc >= 6)
                        {
                            Value::Number v;
                            argv[5].Convert2Number(v);
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(v);
                        }
                        if (argc >= 7)
                            CtrlKey = argv[6].Convert2Boolean();
                        if (argc >= 8)
                            AltKey = argv[7].Convert2Boolean();
                        if (argc >= 9)
                            ShiftKey = argv[8].Convert2Boolean();
                        if (argc >= 10)
                            CommandKey = argv[9].Convert2Boolean();
                        if (argc >= 11)
                            ControlKey = argv[10].Convert2Boolean();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221cd40

// @f4 0x14221d0f0
// Scaleform::GFx::AS3::Instances::fl_events::PressAndTapGestureEvent::AS3Constructor   as3_obj_events_pressandtapgestureevent.cpp:155
namespace f4m_14221d100 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

                typedef double Number;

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
                ASString AsString() const { return ASString(value.VStr); }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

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
                    ASStringNode* VStr;
                    double VNumber;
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
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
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

                    class GestureEvent : public Event
                    {
                    public:
                        enum PhaseType
                        {
                            PhaseNone,
                            PhaseAll,
                            PhaseBegin,
                            PhaseEnd,
                            PhaseUpdate
                        };

                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        void phaseSet(const Value& result, const ASString& value)
                        {
                            if (value.IsNull())
                                Phase = PhaseNone;
                            else if (value == "all")
                                Phase = PhaseAll;
                            else if (value == "begin")
                                Phase = PhaseBegin;
                            else if (value == "end")
                                Phase = PhaseEnd;
                            else if (value == "update")
                                Phase = PhaseUpdate;
                            else
                                Phase = PhaseNone;
                        }
                        void InitLocalCoords();
                        void localXSet(const Value& result, Value::Number value)
                        {
                            InitLocalCoords();
                            LocalX = PixelsToTwips(value);
                        }
                        void localYSet(const Value& result, Value::Number value)
                        {
                            InitLocalCoords();
                            LocalY = PixelsToTwips(value);
                        }

                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                        bool CommandKey;
                        bool ControlKey;
                        double LocalX;
                        double LocalY;
                        double StageX;
                        double StageY;
                        PhaseType Phase;
                        bool LocalInitialized;
                    };

                    class PressAndTapGestureEvent : public GestureEvent
                    {
                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        void InitLocalCoords();

                    public:
                        void tapLocalXSet(const Value& result, Value::Number value)
                        {
                            InitLocalCoords();
                            TapLocalX = PixelsToTwips(value);
                        }
                        void tapLocalYSet(const Value& result, Value::Number value)
                        {
                            InitLocalCoords();
                            TapLocalY = PixelsToTwips(value);
                        }

                        double TapLocalX;
                        double TapLocalY;
                        double TapStageX;
                        double TapStageY;
                        bool LocalInitialized;
                        bool TapStageSet;
                    };

                    // src: PC_PDB_2019 0x14221d100
                    void PressAndTapGestureEvent::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        Event::AS3Constructor(argc, argv);

                        if (argc >= 4)
                        {
                            Value r;
                            phaseSet(r, argv[3].AsString());
                        }
                        if (argc >= 5)
                        {
                            Value r;
                            localXSet(r, argv[4].AsNumber());
                        }
                        if (argc >= 6)
                        {
                            Value r;
                            localYSet(r, argv[5].AsNumber());
                        }
                        if (argc >= 7)
                        {
                            Value r;
                            tapLocalXSet(r, argv[6].AsNumber());
                        }
                        if (argc >= 8)
                        {
                            Value r;
                            tapLocalYSet(r, argv[7].AsNumber());
                        }
                        if (argc >= 9)
                            CtrlKey = argv[8].Convert2Boolean();
                        if (argc >= 10)
                            AltKey = argv[9].Convert2Boolean();
                        if (argc >= 11)
                            ShiftKey = argv[10].Convert2Boolean();
                        if (argc >= 12)
                            CommandKey = argv[11].Convert2Boolean();
                        if (argc >= 13)
                            ControlKey = argv[12].Convert2Boolean();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221d100

// @f4 0x14221d670
// Scaleform::GFx::AS3::Instances::fl_events::TransformGestureEvent::AS3Constructor   as3_obj_events_transformgestureevent.cpp:196
namespace f4m_14221d680 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

                typedef double Number;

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
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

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
                    ASStringNode* VStr;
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
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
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

                    class GestureEvent : public Event
                    {
                    public:
                        enum PhaseType
                        {
                            PhaseNone,
                            PhaseAll,
                            PhaseBegin,
                            PhaseEnd,
                            PhaseUpdate
                        };

                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        void phaseSet(const Value& result, const ASString& value)
                        {
                            if (value.IsNull())
                                Phase = PhaseNone;
                            else if (value == "all")
                                Phase = PhaseAll;
                            else if (value == "begin")
                                Phase = PhaseBegin;
                            else if (value == "end")
                                Phase = PhaseEnd;
                            else if (value == "update")
                                Phase = PhaseUpdate;
                            else
                                Phase = PhaseNone;
                        }
                        void localXSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(value);
                        }
                        void localYSet(const Value& result, Value::Number value)
                        {
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(value);
                        }

                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                        bool CommandKey;
                        bool ControlKey;
                        double LocalX;
                        double LocalY;
                        double StageX;
                        double StageY;
                        PhaseType Phase;
                        bool LocalInitialized;
                    };

                    class TransformGestureEvent : public GestureEvent
                    {
                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                    public:
                        double OffsetX;
                        double OffsetY;
                        double LocalOffsetX;
                        double LocalOffsetY;
                        double ScaleX;
                        double ScaleY;
                        double Rotation;
                        bool LocalInitialized;
                    };

                    // src: PC_PDB_2019 0x14221d680
                    void TransformGestureEvent::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        GestureEvent::AS3Constructor(argc, argv);

                        if (argc >= 4)
                        {
                            Value r;
                            phaseSet(r, argv[3].AsString());
                        }
                        if (argc >= 5)
                        {
                            Value::Number v;
                            argv[4].Convert2Number(v);
                            LocalInitialized = true;
                            LocalX = PixelsToTwips(v);
                        }
                        if (argc >= 6)
                        {
                            Value::Number v;
                            argv[5].Convert2Number(v);
                            LocalInitialized = true;
                            LocalY = PixelsToTwips(v);
                        }
                        if (argc >= 7)
                        {
                            Value::Number v;
                            argv[6].Convert2Number(v);
                            ScaleX = v;
                        }
                        if (argc >= 8)
                        {
                            Value::Number v;
                            argv[7].Convert2Number(v);
                            ScaleY = v;
                        }
                        if (argc >= 9)
                        {
                            Value::Number v;
                            argv[8].Convert2Number(v);
                            Rotation = v;
                        }
                        if (argc >= 10)
                        {
                            Value::Number v;
                            argv[9].Convert2Number(v);
                            OffsetX = PixelsToTwips(v);
                        }
                        if (argc >= 11)
                        {
                            Value::Number v;
                            argv[10].Convert2Number(v);
                            OffsetY = PixelsToTwips(v);
                        }
                        if (argc >= 12)
                            CtrlKey = argv[11].Convert2Boolean();
                        if (argc >= 13)
                            AltKey = argv[12].Convert2Boolean();
                        if (argc >= 14)
                            ShiftKey = argv[13].Convert2Boolean();
                        if (argc >= 15)
                            CommandKey = argv[14].Convert2Boolean();
                        if (argc >= 16)
                            ControlKey = argv[15].Convert2Boolean();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221d680

// @f4 0x14221dbd0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::CaptureEventFlow   as3_obj_events_eventdispatcher.cpp:811
namespace f4m_14221dbe0 {
// src: PC_PDB_2019 0x14221dbe0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and template argument names, layouts and virtual slots of the stand-in types; gaps
// are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template)
    template <int Tag>
    class NewOverrideBase
    {
    };

    template <class Picked>
    class Pickable;

    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Alloc are named by their offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so
        // that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, 0); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(oldPtr, newSize); }
    };

    // src: PDB 1.10.155 (function template ConstructArray), reduced to the one form PushBack uses
    template <class Elem>
    inline void ConstructArray(Elem* first, size_t count, const Elem& proto)
    {
        for (size_t n = 0; n < count; ++n)
        {
            new (first + n) Elem(proto);
        }
    }

    // src: PDB 1.10.155 (class template, members pHeap, Size, Reserved, Static and Data, PushBack)
    template <class Elem, int Count, int Tag>
    class ArrayStaticBuff
    {
    public:
        typedef Elem ValueType;

        // appends to the fixed buffer while it has room; when it is full the storage moves to the heap at twice the
        // size (the references are moved by a block copy and the rest filled with null pointers), and a full heap
        // array doubles through a realloc; then the value is stored at the end
        void PushBack(const Elem& val)
        {
            if (Size < Count)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == Count)
            {
                Reserved *= 2;
                Data = static_cast<Elem*>(pHeap ? pHeap->Alloc(Reserved * sizeof(Elem), 0)
                                                : Memory::AllocAutoHeap(this, Reserved * sizeof(Elem)));
                memcpy(Data, Static, sizeof(Static));
                ConstructArray(Data + Size, Reserved - Size, Elem());
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = static_cast<Elem*>(Memory::Realloc(Data, Reserved * sizeof(Elem)));
                ConstructArray(Data + Size, Reserved - Size, Elem());
            }
            Data[Size++] = val;
        }

        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        Elem Static[Count];
        Elem* Data;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class and its virtual destructor)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slots up to ToAvmInteractiveObjBase)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        class InteractiveObject;

        // src: PDB 1.10.155 (members pParent and AvmObjOffset, GetParent, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            InteractiveObject* GetParent() const { return pParent; }

            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

            uint8_t unknown000[0x38];
            InteractiveObject* pParent;
            uint8_t unknown040[0x2d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            template <class Pointee>
            class SPtr;

            template <class Pointee>
            class APtr;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap; the access and friend lines are the library's
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                {
                    return;
                }

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, operator=, Set, GetPtr,
            // AddRef, Release); a pointer with its lowest bit set is not counted
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr(Pointee* ptr = 0) : pObject(ptr) { AddRef(); }
                SPtr(const SPtr& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other) { return Set(other); }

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

                Pointee* GetPtr() const { return pObject; }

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
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, base, the gap after RefCount)
            class Object : public GASRefCountBase
            {
            public:
                uint8_t unknown028[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    public:
                        uint8_t unknown038[0x8];
                    };
                }

                namespace fl_display
                {
                    class DisplayObject;
                }
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CaptureEventFlow)
                    class EventDispatcher : public fl::Object
                    {
                    protected:
                        void CaptureEventFlow(GFx::DisplayObject* dispObject,
                                              ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray);

                    public:
                        uint8_t unknown040[0x8];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (members, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    union
                    {
                        unsigned __int64 v;
                        Instances::fl_display::DisplayObject* p;
                    } u;
                    u.p = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (u.v & 1)
                    {
                        u.v -= 1;
                    }
                    return u.p;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                unsigned char MouseOverCnt;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj)
            inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Instances
            {
                namespace fl_events
                {
                    void EventDispatcher::CaptureEventFlow(GFx::DisplayObject* dispObject,
                                                           ArrayStaticBuff<SPtr<fl_display::DisplayObject>, 32, 2>& evtFlowArray)
                    {
                        // the display objects taking part in the event flow; the last element is the topmost parent
                        for (InteractiveObject* ancestor = dispObject->GetParent(); ancestor; ancestor = ancestor->GetParent())
                        {
                            fl_display::DisplayObject* flowTarget = ToAvmInteractiveObj(ancestor)->GetAS3Obj();
                            if (flowTarget)
                            {
                                evtFlowArray.PushBack(flowTarget);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221dbe0

// @f4 0x14221f4c0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateGeolocationEventObject   as3_obj_events_eventdispatcher.cpp:1381
namespace f4m_14221f4d0 {
// src: PC_PDB_2019 0x14221f4d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base)
        class ASString : public ASConstString
        {
        };

        // src: PDB 1.10.155 (layout)
        class EventId
        {
        public:
            uint8_t unknown000[0x14];
        };

        // src: PDB 1.10.155 (base, members)
        class GeolocationEventId : public EventId
        {
        public:
            int IdGeo;
            double Latitude;
            double Longitude;
            double Altitude;
            double HAccuracy;
            double VAccuracy;
            double Speed;
            double Heading;
            double Timestamp;
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;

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

            // src: PDB 1.10.155 (members, KindType, constructor, destructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                explicit Value(const ASString& v);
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
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (layout)
            class VM
            {
            public:
                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Class>
            {
            public:
                operator Class*() const { return pObject; }

                Class* pObject;
            };

            // src: PDB 1.10.155 (base, member, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown2d0[0xb8];
                SPtr<Class> GeolocationEventClass;
                uint8_t unknown390[0x38];

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* p) { return SetPtr(p); }
                SPtr& SetPtr(Instances::fl::Object* p);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                    };

                    // src: PDB 1.10.155 (base, members)
                    class GeolocationEvent : public Event
                    {
                    public:
                        double latitude;
                        double longitude;
                        double altitude;
                        double hAccuracy;
                        double vAccuracy;
                        double speed;
                        double heading;
                        double timestamp;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->)
            template <>
            class SPtr<Instances::fl_events::GeolocationEvent>
            {
            public:
                SPtr() : pObject(0) {}

                Instances::fl_events::GeolocationEvent* operator->() const { return pObject; }

                Instances::fl_events::GeolocationEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateGeolocationEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::GeolocationEvent> CreateGeolocationEventObject(
                            const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                    };

                    // a geolocation event of the given type aimed at the target, with the reading copied from the id
                    SPtr<Instances::fl_events::GeolocationEvent> EventDispatcher::CreateGeolocationEventObject(
                        const EventId& evtId, const ASString& type, Instances::fl::Object* target)
                    {
                        SPtr<Instances::fl_events::GeolocationEvent> result;
                        const GeolocationEventId& reading = static_cast<const GeolocationEventId&>(evtId);
                        Value v(type);
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        vm.ConstructInstance(result, vm.GeolocationEventClass, 1, &v);
                        result->Target = target;
                        result->Bubbles = true;
                        result->Cancelable = false;
                        result->latitude = reading.Latitude;
                        result->longitude = reading.Longitude;
                        result->altitude = reading.Altitude;
                        result->hAccuracy = reading.HAccuracy;
                        result->vAccuracy = reading.VAccuracy;
                        result->speed = reading.Speed;
                        result->heading = reading.Heading;
                        result->timestamp = reading.Timestamp;
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221f4d0

// @f4 0x14221fac0
// Scaleform::GFx::AS3::Classes::fl_events::EventDispatcher::CreateMouseEventObject   as3_obj_events_eventdispatcher.cpp:1246
namespace f4m_14221fad0 {
// src: PC_PDB_2019 0x14221fad0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, IsShiftPressed, IsCtrlPressed, IsAltPressed)
    class KeyModifiers
    {
    public:
        // one bit each: shift, control, alt
        bool IsShiftPressed() const { return (States & 0x1) != 0; }
        bool IsCtrlPressed() const { return (States & 0x2) != 0; }
        bool IsAltPressed() const { return (States & 0x4) != 0; }

        unsigned char States;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, copy constructor)
        template <class T>
        class Point
        {
        public:
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x;
            T y;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, IdCode values)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_RollOver = 0x2000,
                Event_RollOut = 0x4000,
                Event_MouseOver = 0x100000a,
                Event_MouseOut = 0x100000b
            };

            unsigned long Id;
            uint8_t unknown004[0x8];
            unsigned char ButtonId;
            uint8_t unknown00d[0x3];
            unsigned char RollOverCnt;
            char MouseIndex;
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (members, GetLastPosition, GetButtonsState, GetPrevButtonsState)
        class MouseState
        {
        public:
            Render::Point<float> GetLastPosition() const { return LastPosition; }
            unsigned int GetButtonsState() const { return CurButtonsState; }
            unsigned int GetPrevButtonsState() const { return PrevButtonsState; }

            uint8_t unknown000[0x30];
            unsigned int CurButtonsState;
            unsigned int PrevButtonsState;
            Render::Point<float> LastPosition;
            uint8_t unknown040[0x10];
        };

        // src: PDB 1.10.155 (member, GetMouseState)
        class MovieImpl
        {
        public:
            const MouseState* GetMouseState(unsigned int mouseIndex) const
            {
                // only one mouse is supported
                if (mouseIndex >= 1)
                {
                    return 0;
                }
                return &mMouseState[mouseIndex];
            }

            uint8_t unknown000[0x21d0];
            MouseState mMouseState[1];
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            uint8_t unknown018[0x10];
        };

        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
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

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;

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

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Class>
            {
            public:
                operator Class*() const { return pObject; }

                Class* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, constructor, release helpers)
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

                explicit Value(const ASString& v);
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
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            class VM
            {
                uint8_t unknown000[0x2d0];
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, members, GetMovieRoot, GetMovieImpl, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); }

                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                MovieRoot* pMovieRoot;
                uint8_t unknown2d8[0x38];
                SPtr<Class> MouseEventClass;
                SPtr<Class> MouseEventExClass;
                uint8_t unknown320[0xa0];
                bool ExtensionsEnabled;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* object) { return SetPtr(object); }

                SPtr& SetPtr(Instances::fl::Object* object);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                    };

                    // src: PDB 1.10.155 (base, members, SetStageCoords)
                    class MouseEvent : public Event
                    {
                    public:
                        void SetStageCoords(const Render::Point<float>& p);

                        int Delta;
                        uint8_t unknown064[0x1c];
                        unsigned int ButtonsMask;
                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, members, SetMouseIdx, SetButtonIdx, SetNestingIdx)
                    class MouseEventEx : public fl_events::MouseEvent
                    {
                    public:
                        void SetMouseIdx(unsigned int index) { mouseIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }
                        void SetNestingIdx(unsigned int index) { nestingIdx = index; }

                        unsigned long mouseIdx;
                        unsigned long buttonIdx;
                        unsigned long nestingIdx;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->, GetPtr)
            template <>
            class SPtr<Instances::fl_events::MouseEvent>
            {
            public:
                SPtr(Instances::fl_events::MouseEvent* object = 0) : pObject(object) {}

                Instances::fl_events::MouseEvent* operator->() const { return pObject; }
                Instances::fl_events::MouseEvent* GetPtr() const { return pObject; }

                Instances::fl_events::MouseEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateMouseEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::MouseEvent> CreateMouseEventObject(const EventId& evtId, const ASString& type,
                                                                                      Instances::fl::Object* target);
                    };

                    SPtr<Instances::fl_events::MouseEvent> EventDispatcher::CreateMouseEventObject(const EventId& evtId,
                                                                                                   const ASString& type,
                                                                                                   Instances::fl::Object* target)
                    {
                        SPtr<Instances::fl_events::MouseEvent> mouseEvent;
                        Value v(type);
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        vm.ConstructInstance(mouseEvent, vm.ExtensionsEnabled ? vm.MouseEventExClass : vm.MouseEventClass, 1, &v);

                        mouseEvent->Target = target;
                        // roll-over and roll-out do not bubble
                        if (evtId.Id == EventId::Event_RollOver || evtId.Id == EventId::Event_RollOut)
                        {
                            mouseEvent->Bubbles = false;
                        }
                        else
                        {
                            mouseEvent->Bubbles = true;
                        }
                        mouseEvent->Cancelable = false;
                        mouseEvent->AltKey = evtId.KeysState.IsAltPressed();
                        mouseEvent->CtrlKey = evtId.KeysState.IsCtrlPressed();
                        mouseEvent->ShiftKey = evtId.KeysState.IsShiftPressed();
                        mouseEvent->Delta = evtId.MouseWheelDelta;

                        if (vm.ExtensionsEnabled)
                        {
                            Instances::fl_gfx::MouseEventEx* extended = static_cast<Instances::fl_gfx::MouseEventEx*>(mouseEvent.GetPtr());
                            extended->SetMouseIdx(evtId.MouseIndex);
                            extended->SetNestingIdx(evtId.RollOverCnt);
                            extended->SetButtonIdx(evtId.ButtonId);
                        }

                        const MouseState* state = static_cast<ASVM&>(GetVM()).GetMovieImpl()->GetMouseState(evtId.MouseIndex);
                        mouseEvent->SetStageCoords(state->GetLastPosition());

                        // entering or leaving an object reports the buttons as they were before this event
                        if (evtId.Id == EventId::Event_RollOver || evtId.Id == EventId::Event_RollOut ||
                            evtId.Id == EventId::Event_MouseOver || evtId.Id == EventId::Event_MouseOut)
                        {
                            mouseEvent->ButtonsMask = state->GetPrevButtonsState();
                        }
                        else
                        {
                            mouseEvent->ButtonsMask = state->GetButtonsState();
                        }

                        return mouseEvent;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221fad0

// @f4 0x142221240
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::DispatchToTarget   as3_obj_events_eventdispatcher.cpp:929
namespace f4m_142221250 {
// src: PC_PDB_2019 0x142221250 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (Release)
    class RefCountImpl
    {
    public:
        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    template <class T> class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (member, ToCStr)
        struct ASStringNode
        {
            const char* pData;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        class ASString : public ASConstString
        {
        };

        class LogState;

        template <class Owner>
        class LogBase;

        // src: PDB 1.10.155 (base)
        class State : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x18];
        };

        // src: PDB 1.10.155 (LogScriptError)
        template <>
        class LogBase<LogState>
        {
        public:
            void LogScriptError(const char* format, ...) const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class LogState : public State, public LogBase<LogState>
        {
        };
    }

    // src: PDB 1.10.155 (member, destructor, conversion)
    template <>
    class Ptr<GFx::LogState>
    {
    public:
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        operator GFx::LogState*() const { return pObject; }

        GFx::LogState* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (GetLogState)
        class StateBag
        {
        public:
            Ptr<LogState> GetLogState() const;

            uint8_t unknown000[0x10];
        };

        class Movie;

        template <class Owner, int HeapId>
        class RefCountBase;

        // src: PDB 1.10.155 (base)
        template <>
        class RefCountBase<Movie, 327> : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (member, Flags, SetExecutionAborted)
        class DisplayObject
        {
        public:
            // 0x20: execution stopped by a script exception
            void SetExecutionAborted() { Flags |= 0x20; }

            uint8_t unknown000[0x88];
            unsigned short Flags;
        };

        namespace AS3
        {
            class Class;

            // src: PDB 1.10.155 (member, IsException)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

                uint8_t unknown000[0xa8];
                bool HandleException;
                uint8_t unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                Class& AS3_Traits_GetConstructor();   // Traits::GetConstructor (src: PDB 1.10.155)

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

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetClass)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                Class& GetClass() const { return GetTraits().AS3_Traits_GetConstructor(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (member, GetMovieImpl, GetLogState)
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }
                LogState* GetLogState() const { return GetMovieImpl()->GetLogState(); }

                uint8_t unknown000[0x10];
                MovieImpl* pMovieImpl;
            };

            // src: PDB 1.10.155 (base, member, GetLogState)
            class ASVM : public VM
            {
            public:
                LogState* GetLogState() const { return pMovieRoot->GetLogState(); }

                MovieRoot* pMovieRoot;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* p) { return SetPtr(p); }
                SPtr& SetPtr(Instances::fl::Object* p);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, IsDefaultPrevented)
                    class Event : public fl::Object
                    {
                    public:
                        bool IsDefaultPrevented() const { return DefaultPrevented; }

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
                }
            }

            // src: PDB 1.10.155 (member, destructor, operator->, conversion)
            template <>
            class SPtr<Instances::fl_events::Event>
            {
            public:
                // a pointer with its lowest bit set is not counted
                ~SPtr()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_events::Event*>(
                                reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Instances::fl_events::Event* operator->() const { return pObject; }
                operator Instances::fl_events::Event*() const { return pObject; }

                Instances::fl_events::Event* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles,
                                                                           bool cancelable);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, DispatchSingleEvent, DispatchToTarget)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool DispatchToTarget(const ASString& type, fl::Object* target, bool useCapture,
                                              DisplayObject* dispObject);

                        VM& VMRef;
                        void* pImpl;

                    protected:
                        bool DispatchSingleEvent(Event* evtObj, bool useCapture);
                    };

                    bool EventDispatcher::DispatchToTarget(const ASString& type, fl::Object* target, bool useCapture,
                                                           DisplayObject* dispObject)
                    {
                        // nobody listens yet
                        if (!pImpl)
                        {
                            return true;
                        }

                        // a pending exception blocks dispatching; say so in the log
                        if (GetVM().IsException())
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            if (machine.GetLogState())
                            {
                                machine.GetLogState()->LogScriptError("Can't dispatch '%s' - exception is not cleared",
                                                                 type.ToCStr());
                            }
                            return true;
                        }

                        Classes::fl_events::EventDispatcher& dispatcherClass =
                            static_cast<Classes::fl_events::EventDispatcher&>(GetClass());
                        SPtr<Event> evtObj = dispatcherClass.CreateEventObject(type, false, false);
                        evtObj->Target = target;
                        evtObj->CurrentTarget = target;
                        if (!DispatchSingleEvent(evtObj, useCapture) && dispObject)
                        {
                            dispObject->SetExecutionAborted();
                        }
                        return !evtObj->IsDefaultPrevented();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142221250

// @f4 0x142224460
// Scaleform::GFx::AS3::Instances::fl_events::Event::NeedsCloning   as3_obj_events_event.cpp:313
namespace f4m_142224470 {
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
                        bool NeedsCloning() const;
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

                    // src: PC_PDB_2019 0x142224470
                    bool Event::NeedsCloning() const
                    {
                        if (WasDispatched)
                            return true;

                        if (GetTraits().IsUserDefined())
                        {
                            Multiname targetPropName(GetVM().GetPublicNamespace(), GetVM().GetStringManager().CreateConstString("target"));
                            Value targetProp;
                            if (const_cast<Event*>(this)->GetProperty(targetPropName, targetProp) && targetProp.IsObject())
                                return Target.GetPtr() != targetProp.GetObject();
                        }
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142224470

// @f4 0x1422278b0
// Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::hasEventListener   as3_obj_events_eventdispatcher.cpp:302
namespace f4m_1422278c0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }

        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

        template <class K>
        SPInt findIndexCore(const K& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Entry* e = &E(index);
            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;
            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;
                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;
                e = &E(index);
            }
            return -1;
        }

        template <class K>
        SPInt findIndexAlt(const K& key) const
        {
            if (!pTable)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        const C* GetAlt(const K& key) const
        {
            SPInt index = findIndexAlt(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        TableType* pTable;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
            UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
        };
        struct NodeAltHashF
        {
            template <class K>
            UPInt operator()(const K& data) const { return HashF()(data); }
        };

        template <class K>
        bool operator==(const K& key) const { return First == key; }

        C First;
        U Second;
    };

    template <class C, class U, class HashF>
    class HashLH
    {
    public:
        typedef HashNode<C, U, HashF> NodeType;
        typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, HashsetNodeEntry<NodeType, typename NodeType::NodeHashF> > ContainerType;

        const U* Get(const C& key) const
        {
            const NodeType* p = mHash.GetAlt(key);
            if (p)
                return &p->Second;
            return 0;
        }

        ContainerType mHash;
    };

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            void* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& str) const { return pNode == str.pNode; }
            UPInt GetHash() const { return pNode->HashFlags; }

            ASStringNode* pNode;
        };

        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.GetHash(); }
        };

        namespace AS3
        {
            class VM;
            class Traits;

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_events
                {
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        template <class T>
                        class ArrayLH
                        {
                        public:
                            UPInt GetSize() const { return Size; }

                            T* Data;
                            UPInt Size;
                            UPInt Policy;
                        };

                        typedef ArrayLH<void*> ListenerArr;
                        typedef HashLH<ASString, ListenerArr*, ASStringHashFunctor> ListenersHash;

                        struct EventDispatcherImpl
                        {
                            ListenersHash CaptureListeners;
                            ListenersHash Listeners;
                        };

                        bool HasEventHandler(const ASString& type, bool useCapture) const
                        {
                            if (!pImpl)
                                return false;
                            const ListenersHash& hash = useCapture ? pImpl->CaptureListeners : pImpl->Listeners;
                            ListenerArr* const* parr = hash.Get(type);
                            return parr && *parr && (*parr)->GetSize() > 0;
                        }
                        void hasEventListener(bool& result, const ASString& type);

                        VM* VMRef;
                        EventDispatcherImpl* pImpl;
                    };

                    // src: PC_PDB_2019 0x1422278c0
                    void EventDispatcher::hasEventListener(bool& result, const ASString& type)
                    {
                        result = HasEventHandler(ASString(type), false);
                        if (!result)
                            result = HasEventHandler(ASString(type), true);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422278c0

// @f4 0x142227c60
// Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent::infoSet   as3_obj_events_netstatusevent.cpp:64
namespace f4m_142227c70 {
extern void AS3_Value_ReleaseInternal(void* self);
extern void AS3_Value_ReleaseWeakRef(void* self);
extern void GFx_ASStringNode_ReleaseNode(void* self);
namespace Scaleform { namespace GFx {
struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};
class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char*);
};
class ASString {
    ASStringNode* pNode;
public:
    ASString(ASStringManager& manager, const char* name) : pNode(manager.CreateStringNode(name)) { ++pNode->RefCount; }
    ~ASString() { ASStringNode* node = pNode; if (!--node->RefCount) GFx_ASStringNode_ReleaseNode(node); }
};
namespace AS3 {
class CheckResult {
    bool Result;
public:
    CheckResult(bool b) : Result(b) {}
    operator bool() const { return Result; }
};
class Object;
extern void AS3_Value_ctor_2(void*, const ASString&);
class Value {
public:
    unsigned long Flags;
    void* Bonus;
    union { Object* object; void* words[2]; } value;
    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& name) { AS3_Value_ctor_2(this,name); }
    CheckResult Convert2String(ASString&) const;
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
    }
};
template<int Stat> class RefCountBaseGC {
    void* links[4];
    mutable unsigned RefCount;
    void ReleaseInternal() const;
public:
    void Release() const {
        if (RefCount & 0x3fffff) { --RefCount; ReleaseInternal(); }
    }
};
template<class T> struct SPtr {
    T* pObject;
    ~SPtr() {
        if (pObject) {
            uintptr_t addr = reinterpret_cast<uintptr_t>(pObject);
            if (addr & 1) pObject = reinterpret_cast<T*>(addr - 1);
            else pObject->Release();
        }
    }
};
namespace Instances { namespace fl { class Namespace; } }
class Multiname {
    unsigned Kind;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;
public:
    Multiname(Instances::fl::Namespace&, const Value&);
};
class Object {
public:
    virtual ~Object();
    virtual void AddRef();
    virtual void Release();
    virtual void SetProperty();
    virtual CheckResult GetProperty(const Multiname&, Value&);
};
struct StringManager { void* builtins[65]; ASStringManager* pStringManager; };
struct VM {
    void* runtimeHeader[2];
    StringManager& strings;
    char vmState[400];
    Instances::fl::Namespace* publicNamespace;
};
struct Traits { char traitState[128]; VM* pVM; };
namespace Instances { namespace fl_events {
class NetStatusEvent {
    char objectState[40];
    Traits* pTraits;
    char eventState[48];
    ASString Code, Level;
public:
    void infoSet(const Value& result, const Value& value);
};
// src: PC_PDB_2019 0x142227c70
void NetStatusEvent::infoSet(const Value& result, const Value& value)
{
    Object* object = value.value.object;
    StringManager& strings = pTraits->pVM->strings;
    Multiname mnCode(*pTraits->pVM->publicNamespace, Value(ASString(*strings.pStringManager, "code")));
    Multiname mnLevel(*pTraits->pVM->publicNamespace, Value(ASString(*strings.pStringManager, "level")));
    Value prop;
    if (object->GetProperty(mnCode, prop)) prop.Convert2String(Code);
    if (object->GetProperty(mnLevel, prop)) prop.Convert2String(Level);
}
}}}}}
}   // namespace f4m_142227c70
