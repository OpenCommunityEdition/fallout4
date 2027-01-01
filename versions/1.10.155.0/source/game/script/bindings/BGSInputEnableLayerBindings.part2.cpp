#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1413cfe10
// GameScript::`anonymous namespace'::st_InputEnableLayer_Create   bgsinputenablelayerbindings.cpp:26
namespace f4m_1413cfe20 {
namespace BSScript { class IVirtualMachine; }

class BSInputEnableLayer {
public:
    unsigned int DecRef();
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern const char DAT_142d9fe00;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* address, bool aligned);

template <class T>
class IntrusivePointer {
public:
    IntrusivePointer() : object(0) {}

    ~IntrusivePointer() {
        T* current = object;
        if (current && current->DecRef() == 0) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, current, false);
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

struct StackNameCapture {
    const unsigned int& stackID;
};

struct StackNameFunctor {
    explicit StackNameFunctor(const StackNameCapture& capture)
        : dispatchTable(&DAT_142d9fe00), capture(capture) {}

    const void* dispatchTable;
    const StackNameCapture& capture;
};

class BSInputEnableManager {
public:
    bool BSInputEnableManager_AllocateNewLayerImpl(IntrusivePointer<BSInputEnableLayer>& layer, const StackNameFunctor& name);
};

extern BSInputEnableManager* DAT_1458d0780;

namespace GameScript {
class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual void Release();
    virtual void GetHandleType();
    virtual void IsHandleType();
    virtual void IsHandleObjectAvailable();
    virtual void EmptyHandle();
    virtual void ResolveHandle();
    virtual uint64_t GetHandleForObject(uint32_t type, BSInputEnableLayer* layer);

    void TemporaryPersistHandle(uint64_t handle);
};

struct VirtualMachine {
    uint8_t scriptState[0x1e0];
    HandlePolicy handlePolicy;
};

extern VirtualMachine* DAT_1458d3308;

namespace {
// src: PC_PDB_2019 0x1413cfe20
BSInputEnableLayer* st_InputEnableLayer_Create(BSScript::IVirtualMachine* virtualMachine, unsigned int auiStackID, void* scriptContext)
{
    StackNameCapture capture = { auiStackID };
    StackNameFunctor name(capture);
    IntrusivePointer<BSInputEnableLayer> layer;
    DAT_1458d0780->BSInputEnableManager_AllocateNewLayerImpl(layer, name);

    if (layer.get()) {
        VirtualMachine* machine = DAT_1458d3308;
        const uint64_t handle = machine->handlePolicy.GetHandleForObject(0xa4, layer.get());
        machine->handlePolicy.TemporaryPersistHandle(handle);
    }
    return layer.get();
}
}
}
}   // namespace f4m_1413cfe20

// @f4 0x1413d3400
// BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper *>::QTypeInfo   bsscripttypetraitsobject.inl:287
namespace f4m_1413d3410 {
struct _1413d3410_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413d3410_TypePtr {
    _1413d3410_TypeInfo* ptr;
    _1413d3410_TypePtr() : ptr(0) {}
    ~_1413d3410_TypePtr() {
        _1413d3410_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413d3410_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413d3410_TypeInfo** out);
};

struct _1413d3410_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1413d3410_VarType* BSScript_TypeInfo_ctor(_1413d3410_VarType* out, _1413d3410_TypePtr* ptr, bool arr);

// Resolves script object type 0xa4 with fallback to raw type 1.
// src: reasoned name
_1413d3410_VarType* ResolveScriptVarType_1413d3410(_1413d3410_VarType* out, _1413d3410_VM* vm) {
    _1413d3410_TypePtr tp;
    _1413d3410_VarType tmp;
    _1413d3410_VarType def;
    _1413d3410_VarType* p;
    if (vm->ResolveType(0xa4, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace f4m_1413d3410

// @f4 0x1413d34a0
// BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_1413d34b0 {
struct _1413d34b0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413d34b0_TypePtr {
    _1413d34b0_TypeInfo* ptr;
    _1413d34b0_TypePtr() : ptr(0) {}
    ~_1413d34b0_TypePtr() {
        _1413d34b0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413d34b0_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413d34b0_TypeInfo** out);
};

struct _1413d34b0_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1413d34b0_VarType* BSScript_TypeInfo_ctor(_1413d34b0_VarType* out, _1413d34b0_TypePtr* ptr, bool arr);

// Resolves script object type 0xa4 with fallback to raw type 1.
// src: reasoned name
_1413d34b0_VarType* ResolveScriptVarType_1413d34b0(_1413d34b0_VarType* out, _1413d34b0_VM* vm) {
    _1413d34b0_TypePtr tp;
    _1413d34b0_VarType tmp;
    _1413d34b0_VarType def;
    _1413d34b0_VarType* p;
    if (vm->ResolveType(0xa4, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace f4m_1413d34b0
