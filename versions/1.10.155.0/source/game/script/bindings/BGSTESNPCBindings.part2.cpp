#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include <utility>

// @f4 0x1413f4200
// GameScript::BindTESNPCToScript   bgstesnpcbindings.cpp:90
namespace f4m_1413f4210 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
};

extern __declspec(thread) unsigned etMemContextS;

// Private stand-ins for the Papyrus native-function family (none is in the kit).
namespace BSScript {
class IVirtualMachine;

struct ObjectTypeInfo {
  virtual ~ObjectTypeInfo();
  volatile long references;
};

struct TypeInfo {
  union Data {
    uintptr_t value;
    unsigned raw;
    ObjectTypeInfo *object;
  } data;
  TypeInfo() {}
  TypeInfo(unsigned type) {
    data.value = 0;
    data.raw = type;
  }
  TypeInfo &operator=(const TypeInfo &type) {
    data = type.data;
    return *this;
  }
};

struct ObjectTypePtr {
  ObjectTypeInfo *ptr;
  ObjectTypePtr() : ptr(0) {}
  void release() {
    ObjectTypeInfo *object = ptr;
    if (object && !_InterlockedDecrement(&object->references))
      delete object;
  }
};

// TypeInfo::TypeInfo(const BSTSmartPointer<ObjectTypeInfo>&, bool)
extern TypeInfo BSScript_TypeInfo_ctor(const ObjectTypePtr &, bool);

// The listing calls slot 9 (+0x48), slot 27 (+0xd8) and slot 29 (+0xe8) of the
// virtual machine's vtable; the pads put them at the game's offsets.
struct VMMethods {
  void (*pad0[9])();
  bool (*getType)(IVirtualMachine *, unsigned, ObjectTypePtr &);
  void (*pad1[17])();
  void (*registerFunction)(IVirtualMachine *, void *);
  void (*pad2)();
  void (*setFunctionFlags)(IVirtualMachine *, const char *, const char *, bool);
};
class IVirtualMachine {
public:
  VMMethods *methods;
};

struct NativeDispatch;
struct Parameter {
  const char *name;
  TypeInfo type;
};
typedef void (*Callback)();

struct NativeFunction {
  const NativeDispatch *dispatch;
  unsigned references;
  const char *name;
  const char *objectName;
  const char *stateName;
  TypeInfo result;
  struct ParameterTable {
    Parameter *entries;
    unsigned short count, total;
  } parameters;
  bool isStatic;
  unsigned char flags[2];
  unsigned userFlags;
  const char *documentation;
  Callback callback;
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
// NF_util::NativeFunctionBase::NativeFunctionBase(const char *, const char *, bool, unsigned)
extern void NF_util_NativeFunctionBase_ctor(NativeFunction *, const char *, const char *, bool, unsigned);

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};

inline TypeInfo formType(IVirtualMachine *vm, unsigned id) {
  TypeInfo resolved;
  ObjectTypePtr handle;
  resolved.data = (vm->methods->getType(vm, id, handle) ? BSScript_TypeInfo_ctor(handle, false)
                                                         : TypeInfo(1)).data;
  handle.release();
  return resolved;
}

// NativeFunction0<TESNPC, form pointer>: the result is the script type of a form.
struct NativeFunction0Form : NativeFunction {
  NativeFunction0Form(const char *asName, const char *asObjName, Callback apStub,
                      const NativeDispatch *vtable, unsigned formId,
                      const BSTSmartPointer<IVirtualMachine> &apVM) {
    NF_util_NativeFunctionBase_ctor(this, asName, asObjName, false, 0);
    dispatch = vtable;
    callback = apStub;
    MemoryContext context(0x12);
    result = formType(apVM.ptr, formId);
    context.restore();
  }
};

// NativeFunction0<TESNPC, int / unsigned / bool>: a plain result type.
struct NativeFunction0Plain : NativeFunction {
  NativeFunction0Plain(const char *asName, const char *asObjName, Callback apStub,
                       const NativeDispatch *vtable, unsigned type) {
    NF_util_NativeFunctionBase_ctor(this, asName, asObjName, false, 0);
    dispatch = vtable;
    callback = apStub;
    MemoryContext context(0x12);
    result = TypeInfo(type);
    context.restore();
  }
};

// NativeFunction1<TESNPC, void, bool>: no result, one bool parameter.
struct NativeFunction1VoidBool : NativeFunction {
  NativeFunction1VoidBool(const char *asName, const char *asObjName, Callback apStub,
                          const NativeDispatch *vtable) {
    NF_util_NativeFunctionBase_ctor(this, asName, asObjName, false, 1);
    dispatch = vtable;
    callback = apStub;
    MemoryContext context(0x12);
    result = TypeInfo(0);
    parameters.entries[0].type = TypeInfo(5);
    context.restore();
  }
};
} // namespace BSScript

using namespace BSScript;

// The vtables of NativeFunction0<TESNPC, ...> and NativeFunction1<TESNPC, void, bool>.
extern const NativeDispatch DAT_142da5a48; // NativeFunction0<TESNPC, TESClass *>
extern const NativeDispatch DAT_142da5b18; // NativeFunction0<TESNPC, int>
extern const NativeDispatch DAT_142da5bd8; // NativeFunction0<TESNPC, BGSListForm *>
extern const NativeDispatch DAT_142da5ca8; // NativeFunction0<TESNPC, TESRace *>
extern const NativeDispatch DAT_142da5d68; // NativeFunction0<TESNPC, unsigned>
extern const NativeDispatch DAT_142da5f18; // NativeFunction0<TESNPC, bool>
extern const NativeDispatch DAT_142da5fd8; // NativeFunction1<TESNPC, void, bool>

// Script callbacks (mem_ActorBase_*): only their addresses are stored, so the
// (IVirtualMachine *, unsigned, TESNPC *) signatures are elided.
extern void f_2_mem_ActorBase_GetClass_ActorBase_GetClass();
extern void GameScript_mem_ActorBase_GetDeadCount();
extern void f_3_mem_ActorBase_GetGiftFilter_ActorBase_GetGiftFilter();
extern void f_4_mem_ActorBase_GetRace_ActorBase_GetRace();
extern void f_5_mem_ActorBase_GetLevel_ActorBase_GetLevel();
extern void f_6_mem_ActorBase_GetLevelExact_ActorBase_GetLevelExact();
extern void f_7_mem_ActorBase_GetSex_ActorBase_GetSex();
extern void GameScript_mem_ActorBase_GetUniqueActor();
extern void f_8_mem_ActorBase_IsEssential_ActorBase_IsEssential();
extern void f_9_mem_ActorBase_IsInvulnerable_ActorBase_IsInvulnerable();
extern void f_10_mem_ActorBase_IsProtected_ActorBase_IsProtected();
extern void f_11_mem_ActorBase_IsUnique_ActorBase_IsUnique();
extern void f_12_mem_ActorBase_SetEssential_ActorBase_SetEssential();
extern void f_13_mem_ActorBase_SetInvulnerable_ActorBase_SetInvulnerable();
extern void f_14_mem_ActorBase_SetProtected_ActorBase_SetProtected();
extern void GameScript_mem_ActorBase_SetOutfit();

// Constructors the listing calls out of line: NativeFunction0<TESNPC, Actor *>
// and NativeFunction2<TESNPC, void, BGSOutfit *, bool>.
extern NativeFunction *BSScript_NativeFunction0_ctor(NativeFunction *, const char *, const char *, Callback,
                                     const BSTSmartPointer<IVirtualMachine> &);
extern NativeFunction *BSScript_NativeFunction2_ctor(NativeFunction *, const char *, const char *, Callback,
                                     const BSTSmartPointer<IVirtualMachine> &);

namespace GameScript {
// src: PC_PDB_2019 0x1413f4210
void BindTESNPCToScript(const BSTSmartPointer<IVirtualMachine> &apVM) {
  MemoryContext context(0x17);
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Form("GetClass", "ActorBase", f_2_mem_ActorBase_GetClass_ActorBase_GetClass, &DAT_142da5a48, 0xd, apVM));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("GetDeadCount", "ActorBase", GameScript_mem_ActorBase_GetDeadCount, &DAT_142da5b18, 3));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Form("GetGiftFilter", "ActorBase", f_3_mem_ActorBase_GetGiftFilter_ActorBase_GetGiftFilter, &DAT_142da5bd8, 0x5e, apVM));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Form("GetRace", "ActorBase", f_4_mem_ActorBase_GetRace_ActorBase_GetRace, &DAT_142da5ca8, 0x11, apVM));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("GetLevel", "ActorBase", f_5_mem_ActorBase_GetLevel_ActorBase_GetLevel, &DAT_142da5d68, 3));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("GetLevelExact", "ActorBase", f_6_mem_ActorBase_GetLevelExact_ActorBase_GetLevelExact, &DAT_142da5d68, 3));
  apVM.ptr->methods->setFunctionFlags(apVM.ptr, "ActorBase", "GetLevelExact", true);
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("GetSex", "ActorBase", f_7_mem_ActorBase_GetSex_ActorBase_GetSex, &DAT_142da5b18, 3));
  {
    NativeFunction *p = new NativeFunction;
    apVM.ptr->methods->registerFunction(apVM.ptr, p ? BSScript_NativeFunction0_ctor(p, "GetUniqueActor", "ActorBase", GameScript_mem_ActorBase_GetUniqueActor, apVM) : 0);
  }
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("IsEssential", "ActorBase", f_8_mem_ActorBase_IsEssential_ActorBase_IsEssential, &DAT_142da5f18, 5));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("IsInvulnerable", "ActorBase", f_9_mem_ActorBase_IsInvulnerable_ActorBase_IsInvulnerable, &DAT_142da5f18, 5));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("IsProtected", "ActorBase", f_10_mem_ActorBase_IsProtected_ActorBase_IsProtected, &DAT_142da5f18, 5));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction0Plain("IsUnique", "ActorBase", f_11_mem_ActorBase_IsUnique_ActorBase_IsUnique, &DAT_142da5f18, 5));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction1VoidBool("SetEssential", "ActorBase", f_12_mem_ActorBase_SetEssential_ActorBase_SetEssential, &DAT_142da5fd8));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction1VoidBool("SetInvulnerable", "ActorBase", f_13_mem_ActorBase_SetInvulnerable_ActorBase_SetInvulnerable, &DAT_142da5fd8));
  apVM.ptr->methods->registerFunction(apVM.ptr, new NativeFunction1VoidBool("SetProtected", "ActorBase", f_14_mem_ActorBase_SetProtected_ActorBase_SetProtected, &DAT_142da5fd8));
  {
    NativeFunction *p = new NativeFunction;
    apVM.ptr->methods->registerFunction(apVM.ptr, p ? BSScript_NativeFunction2_ctor(p, "SetOutfit", "ActorBase", GameScript_mem_ActorBase_SetOutfit, apVM) : 0);
  }
  context.restore();
}
} // namespace GameScript
}   // namespace f4m_1413f4210

// @f4 0x1413f5300
// BSScript::Internal::CreateVarFromValue<BGSListForm>   bsscripttypetraitsobject.inl:44
namespace f4m_1413f5310 {
struct _1413f5310_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413f5310_TypePtr {
    _1413f5310_TypeInfo* ptr;
    _1413f5310_TypePtr() : ptr(0) {}
    ~_1413f5310_TypePtr() {
        _1413f5310_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413f5310_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1413f5310_Variable {
    _1413f5310_VarType type;
    uint64_t value;
};

struct _1413f5310_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1413f5310_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413f5310_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1413f5310_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1413f5310_VarType* BSScript_TypeInfo_ctor(_1413f5310_VarType* out, _1413f5310_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1413f5310_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject(void** objPtr, void* obj, _1413f5310_Policy* pol, _1413f5310_VM* vm);
_1413f5310_VarType* BSScript_TypeInfo_ctor_2(_1413f5310_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1413f5310_Variable* v);
void BSScript_Variable_FromObject(_1413f5310_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1413f5310() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1413f5310_ObjPtr {
    void* ptr;
    _1413f5310_ObjPtr() : ptr(0) {}
    ~_1413f5310_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_1413f5310(), p, false);
        }
    }
};

static inline void InitType_1413f5310(_1413f5310_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1413f5310(_1413f5310_Variable* v, const _1413f5310_VarType& t) {
    _1413f5310_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x5e and stores it in the output variable.
// src: reasoned name
_1413f5310_Variable* BindScriptObject_1413f5310(_1413f5310_Variable* out, void* obj, _1413f5310_VM* vm) {
    InitType_1413f5310(&out->type);
    out->value = 0;
    if (obj) {
        _1413f5310_VarType vt;
        {
            _1413f5310_TypePtr tp;
            _1413f5310_VarType tmp;
            _1413f5310_VarType def;
            _1413f5310_VarType* p;
            if (vm->ResolveType(0x5e, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _1413f5310_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x5e, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1413f5310_VarType tmp2;
            ResetVar_1413f5310(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1413f5310

// @f4 0x1413f5760
// BSScript::Internal::CreateVarFromValue<Actor>   bsscripttypetraitsobject.inl:44
namespace f4m_1413f5770 {
struct _1413f5770_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413f5770_TypePtr {
    _1413f5770_TypeInfo* ptr;
    _1413f5770_TypePtr() : ptr(0) {}
    ~_1413f5770_TypePtr() {
        _1413f5770_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413f5770_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1413f5770_Variable {
    _1413f5770_VarType type;
    uint64_t value;
};

struct _1413f5770_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1413f5770_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413f5770_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1413f5770_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1413f5770_VarType* BSScript_TypeInfo_ctor(_1413f5770_VarType* out, _1413f5770_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_1413f5770_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_2(void** objPtr, void* obj, _1413f5770_Policy* pol, _1413f5770_VM* vm);
_1413f5770_VarType* BSScript_TypeInfo_ctor_2(_1413f5770_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_1413f5770_Variable* v);
void BSScript_Variable_FromObject(_1413f5770_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1413f5770() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1413f5770_ObjPtr {
    void* ptr;
    _1413f5770_ObjPtr() : ptr(0) {}
    ~_1413f5770_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_1413f5770(), p, false);
        }
    }
};

static inline void InitType_1413f5770(_1413f5770_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1413f5770(_1413f5770_Variable* v, const _1413f5770_VarType& t) {
    _1413f5770_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x41 and stores it in the output variable.
// src: reasoned name
_1413f5770_Variable* BindScriptObject_1413f5770(_1413f5770_Variable* out, void* obj, _1413f5770_VM* vm) {
    InitType_1413f5770(&out->type);
    out->value = 0;
    if (obj) {
        _1413f5770_VarType vt;
        {
            _1413f5770_TypePtr tp;
            _1413f5770_VarType tmp;
            _1413f5770_VarType def;
            _1413f5770_VarType* p;
            if (vm->ResolveType(0x41, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _1413f5770_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x41, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_2(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1413f5770_VarType tmp2;
            ResetVar_1413f5770(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1413f5770

// @f4 0x1413f6270
// BSScript::NativeFunction2<TESNPC,void,BGSOutfit *,bool>::NativeFunction2<TESNPC,void,BGSOutfit *,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413f6280 {
// src: PC_PDB_2019 0x1413f6280

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<TESNPC, void, BGSOutfit*, bool>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, TESNPC*, BGSOutfit*, bool),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413f6280

// @f4 0x1413f6780
// BSScript::NativeFunction0<TESNPC,int>::StubHandler<int,0,BSScript::NativeFunction0<TESNPC,int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413f6790 {
// src: PC_PDB_2019 0x1413f6790

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class D>
    struct StubHandler<R, true, D> {
        static bool CallStub(Variable&, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0), *apVM);
            return true;
        }
    };
};

template bool NativeFunction0<TESNPC, int>::StubHandler<int, false, NativeFunction0<TESNPC, int>::DummyStruct>::CallStub(Variable&, int (*)(IVirtualMachine*, unsigned int, TESNPC*), Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413f6790

// @f4 0x1413f6840
// BSScript::NativeFunction0<TESNPC,unsigned int>::StubHandler<unsigned int,0,BSScript::NativeFunction0<TESNPC,unsigned int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413f6850 {
// src: PC_PDB_2019 0x1413f6850

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class D>
    struct StubHandler<R, true, D> {
        static bool CallStub(Variable&, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0), *apVM);
            return true;
        }
    };
};

template bool NativeFunction0<TESNPC, unsigned int>::StubHandler<unsigned int, false, NativeFunction0<TESNPC, unsigned int>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, TESNPC*), Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413f6850

// @f4 0x1413f6900
// BSScript::NativeFunction0<TESNPC,Actor *>::StubHandler<Actor *,0,BSScript::NativeFunction0<TESNPC,Actor *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413f6910 {
// The object the native function is bound to.
struct Self_1413f6910;
// The object the native function returns.
struct Return_1413f6910;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413f6910;
struct VirtualMachine_1413f6910;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413f6910
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413f6910
{
	~Variable_1413f6910() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413f6910& operator=(Variable_1413f6910&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413f6910 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_9(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_6(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub(Variable_1413f6910& arSelf,
	Return_1413f6910* (*apStub)(IVirtualMachine_1413f6910*, unsigned int, Self_1413f6910*), VirtualMachine_1413f6910* apVM,
	unsigned int auiStackID, Variable_1413f6910& arRetValue)
{
	Self_1413f6910* pSelf = reinterpret_cast<Self_1413f6910*>(BSScript_TypeTraits_ExtractFromVariable_9(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413f6910 kResult;
		BSScript_Internal_CreateVarFromValue_6(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413f6910*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413f6910

// @f4 0x1413f69a0
// BSScript::NativeFunction0<TESNPC,BGSListForm *>::StubHandler<BGSListForm *,0,BSScript::NativeFunction0<TESNPC,BGSListForm *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413f69b0 {
// The object the native function is bound to.
struct Self_1413f69b0;
// The object the native function returns.
struct Return_1413f69b0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413f69b0;
struct VirtualMachine_1413f69b0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413f69b0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413f69b0
{
	~Variable_1413f69b0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413f69b0& operator=(Variable_1413f69b0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413f69b0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_9(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_7(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_2(Variable_1413f69b0& arSelf,
	Return_1413f69b0* (*apStub)(IVirtualMachine_1413f69b0*, unsigned int, Self_1413f69b0*), VirtualMachine_1413f69b0* apVM,
	unsigned int auiStackID, Variable_1413f69b0& arRetValue)
{
	Self_1413f69b0* pSelf = reinterpret_cast<Self_1413f69b0*>(BSScript_TypeTraits_ExtractFromVariable_9(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413f69b0 kResult;
		BSScript_Internal_CreateVarFromValue_7(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413f69b0*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413f69b0

// @f4 0x1413f6a40
// BSScript::NativeFunction0<TESNPC,TESClass *>::StubHandler<TESClass *,0,BSScript::NativeFunction0<TESNPC,TESClass *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413f6a50 {
// The object the native function is bound to.
struct Self_1413f6a50;
// The object the native function returns.
struct Return_1413f6a50;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413f6a50;
struct VirtualMachine_1413f6a50;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413f6a50
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413f6a50
{
	~Variable_1413f6a50() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413f6a50& operator=(Variable_1413f6a50&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413f6a50 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_9(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_8(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_3(Variable_1413f6a50& arSelf,
	Return_1413f6a50* (*apStub)(IVirtualMachine_1413f6a50*, unsigned int, Self_1413f6a50*), VirtualMachine_1413f6a50* apVM,
	unsigned int auiStackID, Variable_1413f6a50& arRetValue)
{
	Self_1413f6a50* pSelf = reinterpret_cast<Self_1413f6a50*>(BSScript_TypeTraits_ExtractFromVariable_9(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413f6a50 kResult;
		BSScript_Internal_CreateVarFromValue_8(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413f6a50*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413f6a50

// @f4 0x1413f6ae0
// BSScript::NativeFunction0<TESNPC,TESRace *>::StubHandler<TESRace *,0,BSScript::NativeFunction0<TESNPC,TESRace *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413f6af0 {
// The object the native function is bound to.
struct Self_1413f6af0;
// The object the native function returns.
struct Return_1413f6af0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413f6af0;
struct VirtualMachine_1413f6af0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413f6af0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413f6af0
{
	~Variable_1413f6af0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413f6af0& operator=(Variable_1413f6af0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413f6af0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_9(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_9(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_4(Variable_1413f6af0& arSelf,
	Return_1413f6af0* (*apStub)(IVirtualMachine_1413f6af0*, unsigned int, Self_1413f6af0*), VirtualMachine_1413f6af0* apVM,
	unsigned int auiStackID, Variable_1413f6af0& arRetValue)
{
	Self_1413f6af0* pSelf = reinterpret_cast<Self_1413f6af0*>(BSScript_TypeTraits_ExtractFromVariable_9(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413f6af0 kResult;
		BSScript_Internal_CreateVarFromValue_9(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413f6af0*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413f6af0
