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
