#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x141c3d2e0
// NiLookAtController::CopyMembers   nilookatcontroller.cpp:129
namespace f4m_141c3d2f0 {
class NiAVObject;

// Clone context.  src: PC_PDB_2019 (NiCloningProcess, 120 bytes)
class NiCloningProcess
{
public:
    char m_pad000[0x78];
};

// Animation controller base (0x48 bytes).  src: PC_PDB_2019 (NiTimeController)
class NiTimeController
{
public:
    char m_pad000[0x48];

    void CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning);
};

// A typed flag word.  src: PC_PDB_2019 (NiTFlags<unsigned short, T>)
template <class FLAG_TYPE, class T>
class NiTFlags
{
public:
    FLAG_TYPE m_uFlags;

    bool GetBit(unsigned int auiIndex) const
    {
        return (m_uFlags & (FLAG_TYPE)(1u << auiIndex)) != 0;
    }

    void SetBit(unsigned int auiIndex, bool abValue)
    {
        if (abValue)
            m_uFlags = (FLAG_TYPE)(m_uFlags | (1u << auiIndex));
        else
            m_uFlags = (FLAG_TYPE)(m_uFlags & ~(1u << auiIndex));
    }

    void SetFlags(FLAG_TYPE uiFlags, FLAG_TYPE uiMask)
    {
        m_uFlags = (FLAG_TYPE)((m_uFlags & ~uiMask) | (uiFlags & uiMask));
    }

    FLAG_TYPE GetFlags(FLAG_TYPE uiMask) const
    {
        return (FLAG_TYPE)(m_uFlags & uiMask);
    }

};

// A look-at controller.  src: PC_PDB_2019 (NiLookAtController, 88 bytes)
class NiLookAtController : public NiTimeController
{
public:
    NiTFlags<unsigned short, NiLookAtController> m_uFlags;   // 0x48
    char m_pad04a[6];
    NiAVObject* m_pkLookAt;                                   // 0x50

    void CopyMembers(NiLookAtController* pkDest, NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141c3d2f0
void NiLookAtController::CopyMembers(NiLookAtController* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_uFlags.SetBit(0, m_uFlags.GetBit(0));
    pkDest->m_uFlags.SetFlags(m_uFlags.GetFlags(6), 6);
    pkDest->m_pkLookAt = m_pkLookAt;
}
}   // namespace f4m_141c3d2f0

// @f4 0x141c3d490
// NiLookAtController::IsEqual   nilookatcontroller.cpp:205
namespace f4m_141c3d4a0 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiLookAtTarget {
public:
    virtual ~NiLookAtTarget();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiLookAtTarget* other);
};

// src: RTTI (.?AVNiLookAtController@@); fields from this function, names from the modding community (Gamebryo)
class NiLookAtController {
public:
    virtual ~NiLookAtController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    NiLookAtTarget* lookAtTarget;  // 50
};

bool NiTimeController_IsEqual(NiLookAtController* controller, NiLookAtController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiLookAtController) and RTTI. Equal when the base is equal and
// both hold an equal look-at target, or neither holds one.
bool IsEqual(NiLookAtController* controller, NiLookAtController* other)
{
    if (!NiTimeController_IsEqual(controller, other)) {
        return false;
    }
    if ((controller->lookAtTarget && !other->lookAtTarget) || (!controller->lookAtTarget && other->lookAtTarget)) {
        return false;
    }
    if (controller->lookAtTarget && !controller->lookAtTarget->IsEqual(other->lookAtTarget)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c3d4a0

// @f4 0x141c3d500
// NiLookAtController::CreateObject   nilookatcontroller.cpp:167
namespace f4m_141c3d510 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kLookAtController = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiTimeController : public NiObject
{
public:
    __declspec(nothrow) NiTimeController();

    unsigned short m_controllerFlags;
    unsigned char m_pad[54];
};

class NiAVObject;

template <class T, class Owner>
class NiTFlags
{
public:
    NiTFlags() : flags(0) {}
    void ClearBits(T mask) { flags &= ~mask; }

private:
    T flags;
};

class NiLookAtController : public NiTimeController
{
public:
    static NiObject* CreateObject();
    virtual ~NiLookAtController();

private:
    NiLookAtController()
        : m_uFlags(), m_pkLookAt(nullptr)
    {
        m_uFlags.ClearBits(7);
        m_controllerFlags &= ~0x40;
    }

    NiTFlags<unsigned short, NiLookAtController> m_uFlags;
    unsigned char m_pad[6];
    NiAVObject* m_pkLookAt;
};

// src: PC_PDB_2019 0x141c3d510
NiObject* NiLookAtController::CreateObject()
{
    AutoMemContext context(kLookAtController);
    return new NiLookAtController;
}
}   // namespace f4m_141c3d510

// @f4 0x141c3dc10
// NiLookAtController::ProcessClone   nilookatcontroller.cpp:140
namespace f4m_141c3dc20 {
// NiLookAtController::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiTimeController_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiLookAtController {
    char pad00[0x50];
    NiObject* lookAt;   // +0x50
};

void NiLookAtController_ProcessClone(NiLookAtController* self, NiCloningProcess* cloning)
{
    NiTimeController_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiLookAtController* dest = (NiLookAtController*)clone;
    if (self->lookAt) {
        NiObject* lookAtClone;
        bool cloned = cloning->cloneMap.Lookup(self->lookAt, lookAtClone);
        dest->lookAt = cloned ? lookAtClone : self->lookAt;
    }
}
}   // namespace f4m_141c3dc20

// @f4 0x142af19c0
// `dynamic initializer for 'NiLookAtController::ms_RTTI''   nilookatcontroller.cpp:23
namespace f4m_142af19d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLookAtController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLookAtController type by name.  src: STRING "NiLookAtController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLookAtController_ms_RTTI, "NiLookAtController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af19d0
