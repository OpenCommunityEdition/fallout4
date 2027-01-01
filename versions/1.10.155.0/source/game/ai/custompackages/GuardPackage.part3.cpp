#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <type_traits>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "NiPointer.h"

// @f4 0x140f568f0
// GuardActorPackageData::GuardActorPackageData   guardpackage.cpp:79
namespace f4m_140f56900 {
extern "C" uint8_t DAT_142d4ac18;
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" float DAT_143719450;

struct GuardActorPackageData_140f56900 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    float unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
};

extern "C" GuardActorPackageData_140f56900* GuardActorPackageData_ctor(GuardActorPackageData_140f56900* self)
{
    self->vtable = &DAT_142d4ac18;
    self->unk08 = 0;
    self->unk0c = BSUntypedPointerHandle_hNull;
    self->unk10 = 0;
    GuardActorPackageData_140f56900* result = self;
    float f = DAT_143719450;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk14 = f;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    return result;
}
}   // namespace f4m_140f56900

// @f4 0x140f56a00
// GuardActorPackageData::SaveGame   guardpackage.cpp:104
namespace f4m_140f56a10 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class IAIWorldLocation;

// src: symbol map (IAIWorldLocationSaveLoadUtils::SaveGame)
namespace IAIWorldLocationSaveLoadUtils
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const IAIWorldLocation* apLocation);
}

// src: PC_PDB_2019
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class GuardActorPackageData : public ActorPackageData
{
public:
    // src: PC_PDB_2019
    enum GUARD_STATE
    {
        GUARD_STATE_NONE = 0,
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    GUARD_STATE eState;                                 // 08
    ActorHandle hGuardWarnedActor;                      // 0c
    int32_t iWarningCount;                              // 10
    float fGuardTimer;                                  // 14
    const IAIWorldLocation* pWarnOnlyArea;              // 18
    const IAIWorldLocation* pWarnAndAttackArea;         // 20
    const IAIWorldLocation* pAttackImmediatelyArea;     // 28
    PackageTarget* pSuspiciousOf;                       // 30
    const IAIWorldLocation* pWarnFromLoc;               // 38
    bool bInterruptMode;                                // 40
    bool bWaitingForWarnAnimToFinish;                   // 41
};

// src: PC_PDB_2019 0x140f56a10
void GuardActorPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    const bool bspecificSuspicions = pSuspiciousOf != 0;
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->Write(fGuardTimer);
    apSaveGameBuffer->Write(iWarningCount);
    HandlePointer<Actor> spwarnedActor = LookupHandle(hGuardWarnedActor);
    apSaveGameBuffer->SaveFormID(spwarnedActor.m_pointer, 0);
    if (spwarnedActor.m_pointer)
        spwarnedActor.m_pointer->DecRefCount();
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnAndAttackArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pAttackImmediatelyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnFromLoc);
    apSaveGameBuffer->Write(bInterruptMode);
    apSaveGameBuffer->Write(bWaitingForWarnAnimToFinish);
    apSaveGameBuffer->Write(bspecificSuspicions);
    if (bspecificSuspicions)
        pSuspiciousOf->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140f56a10
