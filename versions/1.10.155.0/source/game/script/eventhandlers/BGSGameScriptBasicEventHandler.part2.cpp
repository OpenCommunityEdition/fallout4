#include "f4_common.h"
#include <intrin.h>
#include <memory>
#include <new>
#include <functional>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include <utility>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14145b010
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:789
namespace f4m_14145b020 {
struct FuncBase_14145b020 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145b020 {
    void* storage[3];
    FuncBase_14145b020* impl;

    ScrapFunc_14145b020() : impl(0) {}
    ~ScrapFunc_14145b020() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b020*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145b020 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145b020;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnDeferredKill;
    extern SingleArg_14145b020* GameScript_SingleActorArgument_ctor(SingleArg_14145b020* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_14145b020 BSCore_CreateThreadScrapFunction(SingleArg_14145b020* arg);

// src: reasoned name
struct MemoryContextTracker_14145b020 {
    uint32_t prev;
    MemoryContextTracker_14145b020(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145b020() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145b020 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145b020 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145b020() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145b020* rc = reinterpret_cast<RefTarget_14145b020*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145b020 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b020 {
    CallbackObj_14145b020* ptr;
    SmartPtr_14145b020() : ptr(0) {}
    ~SmartPtr_14145b020() {
        CallbackObj_14145b020* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b020 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b020 {
    Form_14145b020* form;
    void* arg;
};
struct BasicEventHandler_14145b020 {
    uint8_t pad00[0x128];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b020* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145b020
    uint32_t ProcessEvent(const Event_14145b020& ev, void* source);
};

// src: PC_PDB_2019 0x14145b020
uint32_t BasicEventHandler_14145b020::ProcessEvent(const Event_14145b020& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b020 tracker(0x12);
    Form_14145b020* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b020 filterFunc;
    SingleArg_14145b020 arg;
    ScrapFunc_14145b020 argFunc = BSCore_CreateThreadScrapFunction(GameScript_SingleActorArgument_ctor(&arg, &ev.arg, ivm));
    SmartPtr_14145b020 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnDeferredKill, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b020

// @f4 0x14145b300
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:825
namespace f4m_14145b310 {
struct FuncBase_14145b310 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145b310 {
    ~SmallBufGuard_14145b310() {}
};

struct ScrapFunc_14145b310 {
    void* storage[3];
    FuncBase_14145b310* impl;

    ScrapFunc_14145b310() : impl(0) {}
    ScrapFunc_14145b310(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145b310() : SmallBufGuard_14145b310());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145b310*>(storage);
    }
    ~ScrapFunc_14145b310() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b310*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnEnterBleedoutEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145b310 {
    uint32_t prev;
    MemoryContextTracker_14145b310(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145b310() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145b310 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145b310 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b310 {
    CallbackObj_14145b310* ptr;
    SmartPtr_14145b310() : ptr(0) {}
    ~SmartPtr_14145b310() {
        CallbackObj_14145b310* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b310 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b310 {
    Form_14145b310* form;
};

struct BasicEventHandler_14145b310 {
    uint8_t pad00[0x118];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b310* handlePolicy;

    uint32_t ProcessEvent(const Event_14145b310& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b310
uint32_t BasicEventHandler_14145b310::ProcessEvent(const Event_14145b310& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b310 tracker(0x12);
    Form_14145b310* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b310 filterFunc;
    ScrapFunc_14145b310 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145b310 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEnterBleedoutEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b310

// @f4 0x14145b430
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:837
namespace f4m_14145b440 {
struct FuncBase_14145b440 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145b440 {
    ~SmallBufGuard_14145b440() {}
};

struct ScrapFunc_14145b440 {
    void* storage[3];
    FuncBase_14145b440* impl;

    ScrapFunc_14145b440() : impl(0) {}
    ScrapFunc_14145b440(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145b440() : SmallBufGuard_14145b440());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145b440*>(storage);
    }
    ~ScrapFunc_14145b440() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b440*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnEnterSneakingEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145b440 {
    uint32_t prev;
    MemoryContextTracker_14145b440(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145b440() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145b440 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145b440 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b440 {
    CallbackObj_14145b440* ptr;
    SmartPtr_14145b440() : ptr(0) {}
    ~SmartPtr_14145b440() {
        CallbackObj_14145b440* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b440 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b440 {
    Form_14145b440* form;
};

struct BasicEventHandler_14145b440 {
    uint8_t pad00[0x110];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b440* handlePolicy;

    uint32_t ProcessEvent(const Event_14145b440& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b440
uint32_t BasicEventHandler_14145b440::ProcessEvent(const Event_14145b440& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b440 tracker(0x12);
    Form_14145b440* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b440 filterFunc;
    ScrapFunc_14145b440 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145b440 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEnterSneakingEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b440

// @f4 0x14145b560
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:849
namespace f4m_14145b570 {
struct FuncBase_14145b570 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145b570 {
    ~SmallBufGuard_14145b570() {}
};

struct ScrapFunc_14145b570 {
    void* storage[3];
    FuncBase_14145b570* impl;

    ScrapFunc_14145b570() : impl(0) {}
    ScrapFunc_14145b570(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145b570() : SmallBufGuard_14145b570());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145b570*>(storage);
    }
    ~ScrapFunc_14145b570() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b570*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnEscortWaitStartEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145b570 {
    uint32_t prev;
    MemoryContextTracker_14145b570(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145b570() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145b570 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145b570 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b570 {
    CallbackObj_14145b570* ptr;
    SmartPtr_14145b570() : ptr(0) {}
    ~SmartPtr_14145b570() {
        CallbackObj_14145b570* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b570 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b570 {
    Form_14145b570* form;
};

struct BasicEventHandler_14145b570 {
    uint8_t pad00[0x108];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b570* handlePolicy;

    uint32_t ProcessEvent(const Event_14145b570& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b570
uint32_t BasicEventHandler_14145b570::ProcessEvent(const Event_14145b570& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b570 tracker(0x12);
    Form_14145b570* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b570 filterFunc;
    ScrapFunc_14145b570 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145b570 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEscortWaitStartEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b570

// @f4 0x14145b690
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:861
namespace f4m_14145b6a0 {
struct FuncBase_14145b6a0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145b6a0 {
    ~SmallBufGuard_14145b6a0() {}
};

struct ScrapFunc_14145b6a0 {
    void* storage[3];
    FuncBase_14145b6a0* impl;

    ScrapFunc_14145b6a0() : impl(0) {}
    ScrapFunc_14145b6a0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145b6a0() : SmallBufGuard_14145b6a0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145b6a0*>(storage);
    }
    ~ScrapFunc_14145b6a0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b6a0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnEscortWaitStopEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145b6a0 {
    uint32_t prev;
    MemoryContextTracker_14145b6a0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145b6a0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145b6a0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145b6a0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b6a0 {
    CallbackObj_14145b6a0* ptr;
    SmartPtr_14145b6a0() : ptr(0) {}
    ~SmartPtr_14145b6a0() {
        CallbackObj_14145b6a0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b6a0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b6a0 {
    Form_14145b6a0* form;
};

struct BasicEventHandler_14145b6a0 {
    uint8_t pad00[0x100];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b6a0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145b6a0& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145b6a0
uint32_t BasicEventHandler_14145b6a0::ProcessEvent(const Event_14145b6a0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b6a0 tracker(0x12);
    Form_14145b6a0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b6a0 filterFunc;
    ScrapFunc_14145b6a0 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145b6a0 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnEscortWaitStopEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b6a0

// @f4 0x14145b7c0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:499
namespace f4m_14145b7d0 {
struct FuncBase_14145b7d0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145b7d0 {
    void* storage[3];
    FuncBase_14145b7d0* impl;

    ScrapFunc_14145b7d0() : impl(0) {}
    ~ScrapFunc_14145b7d0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b7d0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145b7d0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145b7d0;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnExitFurnitureEventC;
    extern SingleArg_14145b7d0* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_14145b7d0* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_14145b7d0 BSCore_CreateThreadScrapFunction_2(SingleArg_14145b7d0* arg);

// src: reasoned name
struct MemoryContextTracker_14145b7d0 {
    uint32_t prev;
    MemoryContextTracker_14145b7d0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145b7d0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145b7d0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145b7d0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145b7d0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145b7d0* rc = reinterpret_cast<RefTarget_14145b7d0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145b7d0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b7d0 {
    CallbackObj_14145b7d0* ptr;
    SmartPtr_14145b7d0() : ptr(0) {}
    ~SmartPtr_14145b7d0() {
        CallbackObj_14145b7d0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145b7d0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b7d0 {
    Form_14145b7d0* form;
    void* arg;
};
struct BasicEventHandler_14145b7d0 {
    uint8_t pad00[0xf8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b7d0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145b7d0
    uint32_t ProcessEvent(const Event_14145b7d0& ev, void* source);
};

// src: PC_PDB_2019 0x14145b7d0
uint32_t BasicEventHandler_14145b7d0::ProcessEvent(const Event_14145b7d0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b7d0 tracker(0x12);
    Form_14145b7d0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145b7d0 filterFunc;
    SingleArg_14145b7d0 arg;
    ScrapFunc_14145b7d0 argFunc = BSCore_CreateThreadScrapFunction_2(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, &ev.arg, ivm));
    SmartPtr_14145b7d0 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnExitFurnitureEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145b7d0

// @f4 0x14145b930
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:873
namespace f4m_14145b940 {
struct FuncBase_14145b940 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145b940 {
    void* storage[3];
    FuncBase_14145b940* impl;

    ScrapFunc_14145b940() : impl(0) {}
    ~ScrapFunc_14145b940() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145b940*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145b940 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145b940;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint64_t sOnSitEventC;
    extern uint64_t sOnGetUpEventC;
    extern void GameScript_HandlePolicy_UpdatePersistence(void* policy);
    extern SingleArg_14145b940* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_14145b940* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc_14145b940 BSCore_CreateThreadScrapFunction_2(SingleArg_14145b940* arg);

struct MemoryContextTracker_14145b940 {
    uint32_t prev;
    MemoryContextTracker_14145b940(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145b940() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145b940 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145b940 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145b940() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145b940* rc = reinterpret_cast<RefTarget_14145b940*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145b940 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145b940 {
    CallbackObj_14145b940* ptr;
    SmartPtr_14145b940() : ptr(0) {}
    ~SmartPtr_14145b940() {
        CallbackObj_14145b940* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Form_14145b940 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145b940 {
    Form_14145b940* form;
    void* arg;
    uint32_t evType;
};

struct BasicEventHandler_14145b940 {
    uint8_t pad00[0xf0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145b940* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const Event_14145b940& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler_14145b940::ProcessEvent(const Event_14145b940& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145b940 tracker(0x12);
    {
        Form_14145b940* obj = ev.form;
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc_14145b940 filterFunc;
        SingleArg_14145b940 arg;
        ScrapFunc_14145b940 argFunc = BSCore_CreateThreadScrapFunction_2(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, &ev.arg, ivm));
        SmartPtr_14145b940 callback;
        const uint64_t* evName = (ev.evType == 0) ? &sOnSitEventC : &sOnGetUpEventC;
        GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
    }
    if (ev.evType == 1) {
        GameScript_HandlePolicy_UpdatePersistence(handlePolicy);
    }
    return 0;
}
}   // namespace f4m_14145b940

// @f4 0x14145bac0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:892
namespace f4m_14145bad0 {
struct FuncBase_14145bad0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145bad0 {
    ~SmallBufGuard_14145bad0() {}
};

struct ScrapFunc_14145bad0 {
    void* storage[3];
    FuncBase_14145bad0* impl;

    ScrapFunc_14145bad0() : impl(0) {}
    ScrapFunc_14145bad0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145bad0() : SmallBufGuard_14145bad0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145bad0*>(storage);
    }
    ~ScrapFunc_14145bad0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145bad0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnReleaseEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern void* sOnGrabEventC;
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145bad0 {
    uint32_t prev;
    MemoryContextTracker_14145bad0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145bad0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145bad0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145bad0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145bad0 {
    CallbackObj_14145bad0* ptr;
    SmartPtr_14145bad0() : ptr(0) {}
    ~SmartPtr_14145bad0() {
        CallbackObj_14145bad0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145bad0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145bad0 {
    Form_14145bad0* form;
    uint8_t flag;
};

struct BasicEventHandler_14145bad0 {
    uint8_t pad00[0xe8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145bad0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145bad0& ev, void* source);
};

// Dispatches a conditional Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145bad0
uint32_t BasicEventHandler_14145bad0::ProcessEvent(const Event_14145bad0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145bad0 tracker(0x12);
    Form_14145bad0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    const void* evName = ev.flag ? &sOnGrabEventC : &sOnReleaseEventC;
    ScrapFunc_14145bad0 filterFunc;
    ScrapFunc_14145bad0 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145bad0 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145bad0

// @f4 0x14145bd90
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:924
namespace f4m_14145bda0 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct TESLimbCrippleEvent {
  TESForm *pActor;
  void *pLimbValue;
  unsigned char eLimb;
  bool bCrippled;
};

struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

class ScrapHeap;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void *, int *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);

struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142db5278;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <> class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

namespace GameScript {
class BasicEventHandler;
}
struct CrippleCaptures {
  const TESLimbCrippleEvent *pEvt;
  GameScript::BasicEventHandler *pHandler;
};
static inline FunctionMethods *tableOf(const CrippleCaptures &) { return &DAT_142db5278; }

template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc) : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A> BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) { reset(fn, alloc); }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn) : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
};
}  // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class BSTSmartPointer;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)> Arguments;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object> &)> Filter;
struct Callback {
  BSScript::IStackCallbackFunctor *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    BSScript::IStackCallbackFunctor *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &, const Arguments &, const Filter &,
                          const Callback &);
extern BSFixedString sOnPartialCrippleEventC, sOnCrippleEventC;

struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[0x118];
};
struct LaterEventSinks {
  virtual ~LaterEventSinks();
  char sinks[0xc0];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<TESLimbCrippleEvent>,
                          public LaterEventSinks {
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  void *pVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const TESLimbCrippleEvent &arEvt,
                                            BSTEventSource<TESLimbCrippleEvent> *);
};

// src: PC_PDB_2019 0x14145bda0
BSEventNotifyControl BasicEventHandler::ProcessEvent(const TESLimbCrippleEvent &arEvt,
                                                     BSTEventSource<TESLimbCrippleEvent> *) {
  ScriptContext context;
  VMHandle handle = rHandlePolicy.GetHandle(arEvt.pActor->formType, arEvt.pActor);
  {
    Filter filter;
    CrippleCaptures captures = {&arEvt, this};
    Arguments args(captures);
    GameVM_SendEventToObjectAndRelated(&rGameVM, handle, arEvt.bCrippled ? sOnPartialCrippleEventC : sOnCrippleEventC, args, filter, Callback());
  }
  return kContinue;
}
}  // namespace GameScript
}   // namespace f4m_14145bda0

// @f4 0x14145bf20
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:947
namespace f4m_14145bf30 {
struct FuncBase_14145bf30 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145bf30 {
    ~SmallBufGuard_14145bf30() {}
};

struct ScrapFunc_14145bf30 {
    void* storage[3];
    FuncBase_14145bf30* impl;

    ScrapFunc_14145bf30() : impl(0) {}
    ScrapFunc_14145bf30(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145bf30() : SmallBufGuard_14145bf30());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145bf30*>(storage);
    }
    ~ScrapFunc_14145bf30() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145bf30*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnPlayerLoadGameEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
    extern void* pPlayer;
}

struct MemoryContextTracker_14145bf30 {
    uint32_t prev;
    MemoryContextTracker_14145bf30(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145bf30() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145bf30 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145bf30 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145bf30 {
    CallbackObj_14145bf30* ptr;
    SmartPtr_14145bf30() : ptr(0) {}
    ~SmartPtr_14145bf30() {
        CallbackObj_14145bf30* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145bf30 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145bf30 {
    Form_14145bf30* form;
};

struct BasicEventHandler_14145bf30 {
    uint8_t pad00[0xd0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145bf30* handlePolicy;

    uint32_t ProcessEvent(const Event_14145bf30& ev, void* source);
};

// Dispatches a player Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145bf30
uint32_t BasicEventHandler_14145bf30::ProcessEvent(const Event_14145bf30& ev, void* source) {
    (void)source;
    (void)ev;
    MemoryContextTracker_14145bf30 tracker(0x12);
    Form_14145bf30* obj = static_cast<Form_14145bf30*>(pPlayer);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145bf30 filterFunc;
    ScrapFunc_14145bf30 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145bf30 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerLoadGameEventC, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145bf30

// @f4 0x14145e220
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1366
namespace f4m_14145e230 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction_2(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction_2(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectGrabbedEventC;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemPlacedEvent;
struct ItemRepairedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemGrabbedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145e230
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
                                BSTEventSource<Workshop::ItemGrabbedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectGrabbedEventC,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectGrabbedEventC,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145e230

// @f4 0x14145e460
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1385
namespace f4m_14145e470 {
struct FuncBase_14145e470 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145e470 {
    ~SmallBufGuard_14145e470() {}
};

struct ScrapFunc_14145e470 {
    void* storage[3];
    FuncBase_14145e470* impl;

    ScrapFunc_14145e470() : impl(0) {}
    ScrapFunc_14145e470(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145e470() : SmallBufGuard_14145e470());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145e470*>(storage);
    }
    ~ScrapFunc_14145e470() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145e470*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnPowerOffEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145e470 {
    uint32_t prev;
    MemoryContextTracker_14145e470(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145e470() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145e470 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145e470 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145e470 {
    CallbackObj_14145e470* ptr;
    SmartPtr_14145e470() : ptr(0) {}
    ~SmartPtr_14145e470() {
        CallbackObj_14145e470* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145e470 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145e470 {
    Form_14145e470* form;
};

struct BasicEventHandler_14145e470 {
    uint8_t pad00[0x28];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145e470* handlePolicy;

    uint32_t ProcessEvent(const Event_14145e470& ev, void* source);
};

// Dispatches a Papyrus basic event when the target form is non-null.
// src: PC_PDB_2019 0x14145e470
uint32_t BasicEventHandler_14145e470::ProcessEvent(const Event_14145e470& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145e470 tracker(0x12);
    Form_14145e470* obj = ev.form;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc_14145e470 filterFunc;
        ScrapFunc_14145e470 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
        SmartPtr_14145e470 callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPowerOffEventC, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace f4m_14145e470

// @f4 0x14145e5a0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1400
namespace f4m_14145e5b0 {
struct FuncBase_14145e5b0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145e5b0 {
    void* storage[3];
    FuncBase_14145e5b0* impl;

    ScrapFunc_14145e5b0() : impl(0) {}
    ~ScrapFunc_14145e5b0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145e5b0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145e5b0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145e5b0;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint64_t sOnPowerOnEventC;
    extern SingleArg_14145e5b0* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_14145e5b0* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc_14145e5b0 BSCore_CreateThreadScrapFunction_2(SingleArg_14145e5b0* arg);

struct MemoryContextTracker_14145e5b0 {
    uint32_t prev;
    MemoryContextTracker_14145e5b0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145e5b0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145e5b0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145e5b0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145e5b0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145e5b0* rc = reinterpret_cast<RefTarget_14145e5b0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145e5b0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145e5b0 {
    CallbackObj_14145e5b0* ptr;
    SmartPtr_14145e5b0() : ptr(0) {}
    ~SmartPtr_14145e5b0() {
        CallbackObj_14145e5b0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Form_14145e5b0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145e5b0 {
    Form_14145e5b0* form;
    void* arg;
};

struct BasicEventHandler_14145e5b0 {
    uint8_t pad00[0x20];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145e5b0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const Event_14145e5b0& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler_14145e5b0::ProcessEvent(const Event_14145e5b0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145e5b0 tracker(0x12);
    Form_14145e5b0* obj = ev.form;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc_14145e5b0 filterFunc;
        SingleArg_14145e5b0 arg;
        ScrapFunc_14145e5b0 argFunc = BSCore_CreateThreadScrapFunction_2(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, &ev.arg, ivm));
        SmartPtr_14145e5b0 callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPowerOnEventC, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace f4m_14145e5b0

// @f4 0x14145e890
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1439
namespace f4m_14145e8a0 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
namespace Workshop {
struct WorkshopModeEvent {
  TESForm *pWorkshop;
  bool bStarting;
};
}

struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

class ScrapHeap;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void *, int *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(void *);
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);

struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_142db5078;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T *>(ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <> class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

namespace GameScript {
class BasicEventHandler;
}
struct BoolArgument {
  BoolArgument(bool v, void *machine) : value(v), pVM(machine) {}
  BoolArgument(const BoolArgument &other) : value(other.value), pVM(other.pVM) {}
  bool value;
  void *pVM;
};
static inline FunctionMethods *tableOf(const BoolArgument &) { return &DAT_142db5078; }

template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc) : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> __forceinline void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A> BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) { reset(fn, alloc); }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn) : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
};
}  // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class BSTSmartPointer;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)> Arguments;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object> &)> Filter;
struct Callback {
  BSScript::IStackCallbackFunctor *ptr;
  Callback() : ptr(0) {}
  ~Callback() {
    BSScript::IStackCallbackFunctor *held = ptr;
    if (held && !_InterlockedDecrement(&held->refs))
      delete held;
  }
};
extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &, const Arguments &, const Filter &,
                          const Callback &);
extern BSFixedString sOnWorkshopModeEvent;

struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[480];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks, public BSTEventSink<Workshop::WorkshopModeEvent> {
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  void *pVM;

public:
  virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent &arEvt,
                                            BSTEventSource<Workshop::WorkshopModeEvent> *);
};

// src: PC_PDB_2019 0x14145e8a0
BSEventNotifyControl BasicEventHandler::ProcessEvent(const Workshop::WorkshopModeEvent &arEvt,
                                                     BSTEventSource<Workshop::WorkshopModeEvent> *) {
  ScriptContext context;
  if (arEvt.pWorkshop) {
    VMHandle handle = rHandlePolicy.GetHandle(arEvt.pWorkshop->formType, arEvt.pWorkshop);
    {
      Filter filter;
      BoolArgument captures(arEvt.bStarting, pVM);
      Arguments args(captures);
      GameVM_SendEventToObjectAndRelated(&rGameVM, handle, sOnWorkshopModeEvent, args, filter, Callback());
    }
  }
  return kContinue;
}
}  // namespace GameScript
}   // namespace f4m_14145e8a0

// @f4 0x14145eb80
// <lambda_20bd48cc4695620b1b9bf55287c67586>::operator()   bgsgamescriptbasiceventhandler.cpp:340
namespace f4m_14145eb90 {
extern __declspec(thread) int etMemContextS;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker
{
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = savedContext; }

    int savedContext;
};

class BSScrapArrayAllocator;

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetFloat(float afValue)
    {
        if (varType.GetRawType() == TypeInfo::kFloat)
            value.u = *reinterpret_cast<const unsigned int*>(&afValue);
    }

    Variable& operator=(Variable& arRHS)
    {
        TypeInfo kType = arRHS.varType;
        arRHS.varType = varType;
        varType = kType;
        unsigned __int64 uiValue = arRHS.value.u;
        arRHS.value.u = value.u;
        value.u = uiValue;
        return *this;
    }

    TypeInfo varType;
    union
    {
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};
} // namespace BSScript

// src: PC_PDB_2019 (BSTArray<BSScript::Variable,BSScrapArrayAllocator>)
template <class T, class Allocator> class BSTArray
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    void* pAllocator;
    T* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

// Packs one float argument for a script event.  src: reasoned (lambda in BGSGameScriptBasicEventHandler.cpp)
struct PackFloatArgFunctor
{
    bool lambda_20bd48cc_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const float* pfValue;
};

// src: PC_PDB_2019 0x14145eb90
bool PackFloatArgFunctor::lambda_20bd48cc_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    MemoryContextTracker tracker(0x12);
    arArgs.SetSize(1);
    float fValue = *pfValue;
    BSScript::Variable kArg(BSScript::TypeInfo::kFloat);
    kArg.SetFloat(fValue);
    arArgs[0] = kArg;
    return true;
}
}   // namespace f4m_14145eb90

// @f4 0x14145ee90
// <lambda_a7f34831f1a4f8719fb3c49ce8627133>::operator()   bgsgamescriptbasiceventhandler.cpp:413
namespace f4m_14145eea0 {
extern __declspec(thread) int etMemContextS;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        // move assignment swaps type and value with the temporary, whose destructor (Cleanup) then releases the old value
        Variable& operator=(Variable&& arOther)
        {
            std::swap(arOther.kType, kType);
            std::swap(arOther.kValue.p, kValue.p);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);
        void Cleanup();

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

// TESForm::As<Actor>() as the image inlines it (form type 0x41 = ACHR)
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// BSScript::Internal::CreateVarFromValue<Actor> / <BGSMod::Attachment::Mod> (no decorated names in the shared symbol map)
BSScript::Variable BSScript_Internal_CreateVarFromValue(Actor* apValue, BSScript::IVirtualMachine& arVM);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(BGSMod::Attachment::Mod* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void QNoneValue_2_destroy_noneVar();

inline const BSScript::Variable& GetNoneVar()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

// stand-in for the event the handler forwards (the actor and the mod)
struct ModEvent_14145eea0
{
    TESObjectREFR* pActor;              // 00
    BGSMod::Attachment::Mod* pMod;      // 08
};

// stand-in for BGSGameScriptBasicEventHandler (only the VM it keeps)
struct Handler_14145eea0
{
    uint8_t pad00[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// closure of <lambda_a7f34831f1a4f8719fb3c49ce8627133> (captures &aEvent, this)
struct Closure_14145eea0
{
    const ModEvent_14145eea0* pEvent;
    Handler_14145eea0* pThis;
};

// src: PC_PDB_2019 0x14145eea0
// <lambda_a7f34831f1a4f8719fb3c49ce8627133>::operator()(BSScrapArray<BSScript::Variable>& arArgs)
bool lambda_a7f34831_op_call(const Closure_14145eea0* apClosure, BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs)
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);
    TESObjectREFR* pRef = apClosure->pEvent->pActor;
    if (pRef && AsActor(pRef))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue(static_cast<Actor*>(pRef), *apClosure->pThis->pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        arArgs[0] = GetNoneVar();
    }
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_2(apClosure->pEvent->pMod, *apClosure->pThis->pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    return true;
}
}   // namespace f4m_14145eea0

// @f4 0x14145f020
// <lambda_0bc91e0ed7f0805edf36c7aa85993e84>::operator()   bgsgamescriptbasiceventhandler.cpp:523
namespace f4m_14145f030 {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }

// BSScript::Internal::CreateVarFromValue<Actor>
BSScript::Variable BSScript_Internal_CreateVarFromValue(Actor* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void QNoneValue_2_destroy_noneVar();

// stand-in for the event the handler forwards (two references)
struct ActorPairEvent_14145f030
{
    TESObjectREFR* pRef00;   // 00
    TESObjectREFR* pRef08;   // 08
};

// stand-in for the owner whose virtual machine the lambda uses
struct EventHandlerOwner_14145f030
{
    uint8_t pad000[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// the lambda's closure: captures the event and the owner by reference
struct EventArgsLambda_14145f030
{
    bool lambda_0bc91e0e_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const ActorPairEvent_14145f030& rEvent;
    EventHandlerOwner_14145f030& rOwner;
};

// src: PC_PDB_2019 0x14145f030 (lambda in BGSGameScriptBasicEventHandler.cpp)
bool EventArgsLambda_14145f030::lambda_0bc91e0e_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);

    TESObjectREFR* pRef0 = rEvent.pRef08;
    if (pRef0 && AsActor(pRef0))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue(static_cast<Actor*>(pRef0), *rOwner.pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(DAT_145a69260 & 1))
        {
            DAT_145a69260 |= 1;
            ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
            atexit(QNoneValue_2_destroy_noneVar);
        }
        arArgs[0] = DAT_145a69250;
    }

    TESObjectREFR* pRef1 = rEvent.pRef00;
    if (pRef1 && AsActor(pRef1))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue(static_cast<Actor*>(pRef1), *rOwner.pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(DAT_145a69260 & 1))
        {
            DAT_145a69260 |= 1;
            ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
            atexit(QNoneValue_2_destroy_noneVar);
        }
        arArgs[1] = DAT_145a69250;
    }
    return true;
}
}   // namespace f4m_14145f030

// @f4 0x14145f210
// <lambda_2111e863258cf77e7ca2cbf1665b88c4>::operator()   bgsgamescriptbasiceventhandler.cpp:575
namespace f4m_14145f220 {
struct _14145f220_VM;
struct Variable;

struct TypeInfo_14145f220
{
    union
    {
        uint32_t rawType;
        uint64_t data;
    };
};

struct _14145f220_Variable_14145f220
{
    void Swap(_14145f220_Variable_14145f220& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }

    TypeInfo_14145f220 type;    // 0x00
    uint64_t value;   // 0x08
};

struct ResultSlots_14145f220
{
    _14145f220_Variable_14145f220 first;    // 0x00
    _14145f220_Variable_14145f220 second;   // 0x10
};

struct ResultBuffer_14145f220
{
    uint64_t unk00;
    ResultSlots_14145f220* slots;   // 0x08
};

struct VMOwner_14145f220
{
    uint8_t pad00[0x218];
    _14145f220_VM* vm;              // 0x218
};

struct Sources_14145f220
{
    uint64_t unk00;
    void* firstObject;              // 0x08
    void* secondObject;             // 0x10
};

struct Functor_14145f220
{
    Sources_14145f220* sources;     // 0x00
    VMOwner_14145f220* owner;       // 0x08
};

extern __declspec(thread) int32_t etMemContextS;  // this thread's allocation context

void BSTArray_SetSize(ResultBuffer_14145f220* results, int32_t count);
void BSScript_Variable_Cleanup(Variable* variable);
_14145f220_Variable_14145f220* BSScript_Internal_CreateVarFromValue_3(_14145f220_Variable_14145f220* out, void* object, _14145f220_VM* vm);

struct ContextScope_14145f220
{
    ContextScope_14145f220(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~ContextScope_14145f220() { etMemContextS = previous; }

    int32_t previous;
};

bool lambda_2111e863_op_call(Functor_14145f220* functor, ResultBuffer_14145f220* results)
{
    ContextScope_14145f220 scope(0x12);
    BSTArray_SetSize(results, 2);

    _14145f220_Variable_14145f220 bound;
    BSScript_Internal_CreateVarFromValue_3(&bound, functor->sources->firstObject, functor->owner->vm);
    bound.Swap(results->slots->first);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    BSScript_Internal_CreateVarFromValue_3(&bound, functor->sources->secondObject, functor->owner->vm);
    bound.Swap(results->slots->second);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    return true;
}
}   // namespace f4m_14145f220

// @f4 0x14145f330
// <lambda_cf63525a3d929db565d47aa54373a8f5>::operator()   bgsgamescriptbasiceventhandler.cpp:642
namespace f4m_14145f340 {
struct FuncBase_14145f340 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145f340 {
    ~SmallBufGuard_14145f340() {}
};

struct ScrapFunc_14145f340 {
    void* storage[3];
    FuncBase_14145f340* impl;

    ScrapFunc_14145f340() : impl(0) {}
    ScrapFunc_14145f340(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145f340() : SmallBufGuard_14145f340());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145f340*>(storage);
    }
    ~ScrapFunc_14145f340() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145f340*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern void* sOnCellLoadEventC;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct HandlePolicy_14145f340 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145f340 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145f340 {
    CallbackObj_14145f340* ptr;
    SmartPtr_14145f340() : ptr(0) {}
    ~SmartPtr_14145f340() {
        CallbackObj_14145f340* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145f340 {
    uint8_t pad00[0x10];
    uint32_t formFlags;
    uint8_t pad14[0x06];
    uint8_t formType;
};

struct Inner_14145f340 {
    uint8_t pad00[0x1f8];
    void* vm;
    uint8_t pad200[0x08];
    HandlePolicy_14145f340* handlePolicy;
};

struct Visitor_14145f340 {
    Inner_14145f340* owner;

    uint32_t Visit(Form_14145f340* form);
};

// Dispatches a Papyrus event for non-deleted forms visited during iteration.
// src: PC_PDB_2019 0x14145f340
uint32_t Visitor_14145f340::Visit(Form_14145f340* form) {
    if (form && !((uint8_t)(form->formFlags >> 5) & 1)) {
        uint64_t handle = owner->handlePolicy->GetHandleForObject(form->formType, form);
        ScrapFunc_14145f340 filterFunc;
        ScrapFunc_14145f340 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
        SmartPtr_14145f340 callback;
        GameVM_SendEventToObjectAndRelated(owner->vm, handle, &sOnCellLoadEventC, &argFunc, &filterFunc, &callback);
    }
    return 1;
}
}   // namespace f4m_14145f340

// @f4 0x14145feb0
// <lambda_ebb4163806b7c3891829b7867c6fae15>::operator()   bgsgamescriptbasiceventhandler.cpp:1159
#pragma push_macro("EVENT_STATE_SLOTS")
namespace f4m_14145fec0 {
namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (class), reasoned name (raw type field)
class TypeInfo
{
    uint64_t rawType;
};

// src: PC_PDB_2019 (class and Cleanup), reasoned names (fields)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    Variable& operator=(Variable&& other)
    {
        std::swap(other.type, type);
        std::swap(other.data, data);
        return *this;
    }

private:
    void Cleanup();

    TypeInfo type;
    uint64_t data;
};
}

// src: PC_PDB_2019 (class and SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: RTTI
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: RTTI (form factory types and their numeric IDs)
enum FormType : uint8_t
{
    kEnchantment = 24,
    kSpell = 25,
    kIngredient = 33,
    kAlchemyItem = 48
};

// src: modding community (form layout), PC_PDB_2019 (lookup)
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t formID);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    FormType formType;
};

class TESObjectREFR;

// src: RTTI (event type), reasoned names (fields)
struct TESSpellCastEvent
{
    TESObjectREFR* caster;
    uint32_t spellFormID;
};

// src: RTTI (class), reasoned name (script virtual machine field)
class GameVM
{
#define EVENT_STATE_SLOTS uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
#undef EVENT_STATE_SLOTS
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    BSScript::IVirtualMachine* virtualMachine;
};

BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESForm* form, BSScript::IVirtualMachine& vm);

// src: PC_PDB_2019 (class), reasoned name (saved context field)
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: RTTI (closure class), reasoned names (captures)
class lambda_ebb4163806b7c3891829b7867c6fae15
{
public:
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

private:
    const TESSpellCastEvent& event;
    GameVM* gameVM;
};

// src: PC_PDB_2019 0x14145fec0
bool lambda_ebb4163806b7c3891829b7867c6fae15::operator()(
    BSScrapArray<BSScript::Variable>& arArgs) const
{
    AutoMemContext context(18);

    TESForm* spell = nullptr;
    if (event.spellFormID != 0)
    {
        spell = TESForm::GetFormByNumericID(event.spellFormID);
        switch (spell->formType)
        {
        case kEnchantment:
        case kSpell:
        case kIngredient:
        case kAlchemyItem:
            break;
        default:
            spell = nullptr;
            break;
        }
    }

    arArgs.SetSize(1);
    BSScript::Variable argument = BSScript_Internal_CreateVarFromValue_4(spell, *gameVM->virtualMachine);
    arArgs[0] = std::move(argument);

    return true;
}
}   // namespace f4m_14145fec0
#pragma pop_macro("EVENT_STATE_SLOTS")
