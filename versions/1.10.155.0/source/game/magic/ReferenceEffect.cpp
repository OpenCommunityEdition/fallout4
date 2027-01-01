#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include "NiObject.h"
#include <float.h>

// @f4 0x140c7b950
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7b960 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7b960

// @f4 0x140c7b9a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7b9b0 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_op_call(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kindStep = 0x10000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (((kind - kindStep) & ~kindStep) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140c7b9b0

// @f4 0x140c7b9f0
// ReferenceEffect::ReferenceEffect   referenceeffect.cpp:64
namespace f4m_140c7ba00 {
struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t m10;
    uint8_t pad14[0x1c];
    void* pController;
    uint32_t hTarget;
    uint32_t hAimAtTarget;
    bool bFinished;
    bool bOwnController;
};

extern unsigned char DAT_142d31608[];
void BSTempEffect_ctor(void*, void*, float);

void* ReferenceEffect_ctor(Object* apArg1)
{
    BSTempEffect_ctor(apArg1, 0, 0.0f);
    apArg1->m0 = DAT_142d31608;
    apArg1->pController = 0;
    (&apArg1->hTarget)[0] = 0;
    apArg1->hAimAtTarget = 0;
    apArg1->bFinished = false;
    apArg1->bOwnController = false;
    apArg1->m10 = 0x7f7fffff;
    return apArg1;
}
}   // namespace f4m_140c7ba00

// @f4 0x140c7bb30
// ReferenceEffect::~ReferenceEffect   referenceeffect.cpp:85
namespace f4m_140c7bb40 {
uint64_t BSTempEffect_dtor(uint64_t);
class DispatchInterface140c7bb40_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140c7bb40_4e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d31608[];
extern uint32_t BSUntypedPointerHandle_hNull;

uint64_t ReferenceEffect_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d31608);
    const uint32_t value2 = BSUntypedPointerHandle_hNull;
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value2;
    const uint32_t value4 = BSUntypedPointerHandle_hNull;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
        return BSTempEffect_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface140c7bb40_34*>(value6)->Invoke(arg1);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg1 + 0x41);
    if (value9 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
        return BSTempEffect_dtor(arg1);
    }
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value10 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
        return BSTempEffect_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface140c7bb40_4e*>(value10)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
    return BSTempEffect_dtor(arg1);
}
}   // namespace f4m_140c7bb40

// @f4 0x140c7be60
// ReferenceEffect::InitializeTransientHitEffect   referenceeffect.cpp:418
namespace f4m_140c7be70 {
extern "C" void* DAT_1458cee98;
extern "C" void ProcessLists_AddTempEffect(void* a, void* b);

struct Cls_140c7be70 {
    void** vtable;
    uint8_t unk08[8];
    float f10;
    uint8_t unk14[0x2d];
    uint8_t b41;
};

extern "C" void ReferenceEffect_InitializeTransientHitEffect(Cls_140c7be70* self, float value, uint8_t flag)
{
    void** vtbl = self->vtable;
    self->f10 = value;
    self->b41 = 1;
    reinterpret_cast<void(__fastcall*)(Cls_140c7be70*, uint8_t)>(vtbl[0x34])(self, flag);
    vtbl = self->vtable;
    if (reinterpret_cast<bool(__fastcall*)(Cls_140c7be70*)>(vtbl[0x3a])(self)) {
        ProcessLists_AddTempEffect(DAT_1458cee98, self);
        return;
    }
    vtbl = self->vtable;
    reinterpret_cast<void(__fastcall*)(Cls_140c7be70*, int)>(vtbl[0])(self, 1);
}
}   // namespace f4m_140c7be70

// @f4 0x140c7bec0
// ReferenceEffect::InitializeBipedAnimHitEffect   referenceeffect.cpp:437
namespace f4m_140c7bed0 {
void ProcessLists_AddTempEffect(char*, char*);
extern char* DAT_1458cee98;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ReferenceEffect_InitializeBipedAnimHitEffect(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0xBF800000;
    *reinterpret_cast<uint8_t*>((arg0 + 0x41)) = 1;
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[58](arg0);
    if (result2 != 0) {
        char* value3 = DAT_1458cee98;
        ProcessLists_AddTempEffect(value3, arg0);
        return true;
    }
    return false;
}
}   // namespace f4m_140c7bed0

// @f4 0x140c7c0e0
// ReferenceEffect::Suspend   referenceeffect.cpp:133
namespace f4m_140c7c0f0 {
class ModelReferenceEffect;

// src: RTTI (slot 59 of ModelReferenceEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect_Suspend(ModelReferenceEffect* object)
{
}
}   // namespace f4m_140c7c0f0

// @f4 0x140c7c0f0
// ReferenceEffect::Resume   referenceeffect.cpp:134
namespace f4m_140c7c100 {
class ModelReferenceEffect;

// src: RTTI (slot 60 of ModelReferenceEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect_Resume(ModelReferenceEffect* object)
{
}
}   // namespace f4m_140c7c100

// @f4 0x140c7c100
// ReferenceEffect::Update3D   referenceeffect.cpp:137
namespace f4m_140c7c110 {
class ModelReferenceEffect;

// src: RTTI (slot 61 of ModelReferenceEffect's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect_Update3D(ModelReferenceEffect* object)
{
}
}   // namespace f4m_140c7c110

// @f4 0x140c7c110
// ReferenceEffect::ClearTarget   referenceeffect.cpp:203
namespace f4m_140c7c120 {
// Clears the effect's target: sets the handle at +0x38 to the null handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Handles after CommonLibF4 BSPointerHandle.h.
class TESObjectREFR;

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_hNull;   // the null handle

// src: RTTI (NiObject)
// src: RTTI (ReferenceEffect; base BSTempEffect)
class ReferenceEffect : public NiObject
{
public:
    void ReferenceEffect_ClearTarget();

    unsigned char unknown010[0x28];
    ObjectRefHandle unknown038;   // 038
};

void ReferenceEffect::ReferenceEffect_ClearTarget()
{
    unknown038 = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140c7c120

// @f4 0x140c7c270
// ReferenceEffect::SaveGame   referenceeffect.cpp:283
namespace f4m_140c7c280 {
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
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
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

// src: PC_PDB_2019 (vtable slots from the code)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void vc01();
    virtual void vc02();
    virtual void vc03();
    virtual void vc04();
    virtual void vc05();
    virtual void vc06();
    virtual void vc07();
    virtual void vc08();
    virtual void vc09();
    virtual void vc10();
    virtual void vc11();
    virtual void vc12();
    virtual void vc13();
    virtual void vc14();
    virtual void vc15();
    virtual void vc16();
    virtual void vc17();
    virtual void vc18();
    virtual void vc19();
    virtual void vc20();
    virtual void vc21();
    virtual void vc22();
    virtual void vc23();
    virtual void vc24();
    virtual void vc25();
    virtual bool GetIsOwnedType();     // slot 26 (reasoned name)
    virtual void vc27();
    virtual void vc28();
    virtual void vc29();
    virtual void vc30();
    virtual void vc31();
    virtual void vc32();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 33
};

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ReferenceEffectController* pController;     // 30
    ObjectRefHandle hTarget;                    // 38
    ObjectRefHandle hAimAtTarget;               // 3c
    bool bFinished;                             // 40
    bool bOwnController;                        // 41
};

// src: PC_PDB_2019 0x140c7c280
void ReferenceEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSTempEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bFinished);
    HandlePointer<TESObjectREFR> sptarget = LookupHandle(hTarget);
    apSaveGameBuffer->SaveFormID(sptarget.m_pointer, 0);
    if (sptarget.m_pointer)
        sptarget.m_pointer->DecRefHandle();
    bool bsaveController;
    char cownedControllerType;
    if (bOwnController && pController) {
        bsaveController = true;
        cownedControllerType = pController->GetIsOwnedType() ? 2 : 1;
    } else {
        bsaveController = false;
        cownedControllerType = 0;
    }
    apSaveGameBuffer->Write(cownedControllerType);
    if (bsaveController)
        pController->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140c7c280

// @f4 0x140c7c380
// ReferenceEffect::LoadGame   referenceeffect.cpp:303
namespace f4m_140c7c390 {
// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    uint32_t m_uiRefCount;      // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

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
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }

    Handle m_handle;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// src: PC_PDB_2019 (vtable slots from the code)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void vc01();
    virtual void vc02();
    virtual void vc03();
    virtual void vc04();
    virtual void vc05();
    virtual void vc06();
    virtual void vc07();
    virtual void vc08();
    virtual void vc09();
    virtual void vc10();
    virtual void vc11();
    virtual void vc12();
    virtual void vc13();
    virtual void vc14();
    virtual void vc15();
    virtual void vc16();
    virtual void vc17();
    virtual void vc18();
    virtual void vc19();
    virtual void vc20();
    virtual void vc21();
    virtual void vc22();
    virtual bool GetUseAimAtTarget();                 // slot 23 (reasoned name)
    virtual TESObjectREFR* GetAimAtTarget();          // slot 24 (reasoned name)
    virtual void vc25();
    virtual void vc26();
    virtual void vc27();
    virtual void vc28();
    virtual void vc29();
    virtual void vc30();
    virtual void vc31();
    virtual void vc32();
    virtual void vc33();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);    // slot 34
};

// src: PC_PDB_2019 (`anonymous namespace'::CreateOwnedController)
ReferenceEffectController* CreateOwnedController_f(uint32_t acType);

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(void*);                     // slot 48
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);    // slot 49

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    ReferenceEffectController* pController;     // 30
    ObjectRefHandle hTarget;                    // 38
    ObjectRefHandle hAimAtTarget;               // 3c
    bool bFinished;                             // 40
    bool bOwnController;                        // 41
};

// src: PC_PDB_2019 0x140c7c390
void ReferenceEffect::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSTempEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&bFinished, sizeof(bFinished), sizeof(bFinished));
    apLoadGameBuffer->LoadFormID(hTarget);
    uint8_t cownedControllerType;
    apLoadGameBuffer->LoadDataEndian(&cownedControllerType, sizeof(cownedControllerType), sizeof(cownedControllerType));
    if (cownedControllerType) {
        bOwnController = true;
        pController = CreateOwnedController_f(cownedControllerType);
        if (pController) {
            pController->LoadGame(apLoadGameBuffer);
            if (pController->GetUseAimAtTarget())
                hAimAtTarget = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pController->GetAimAtTarget());
        }
    } else {
        bOwnController = false;
    }
}
}   // namespace f4m_140c7c390

// @f4 0x140c7c6f0
// ReferenceEffect::GetAttached   referenceeffect.cpp:409
namespace f4m_140c7c700 {
class ReferenceEffect;

bool ReferenceEffect_GetAttached(const ReferenceEffect*)
{
    return true;
}
}   // namespace f4m_140c7c700

// @f4 0x140c7c700
// ReferenceEffect::GetAimVectorEndpoint   referenceeffect.cpp:385
namespace f4m_140c7c710 {
// src: PC_PDB_2019 0x140c7c710
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
};

extern const float DAT_142c4b1a0; // 0.5f

class NiAVObject
{
public:
    char pad[0xb0];
    NiPoint3 m_kWorldTranslate; // +0xb0
};

class TESObjectREFR
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual NiAVObject* Get3D() const;     // slot 140 (+0x460)
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual bool IsSlot192(bool abFlag);   // slot 192 (+0x600)
    char pad08[0x12];
    unsigned char cFormType;               // +0x1a
    char pad1b[0xd0 - 0x1b];
    NiPoint3 kPosition;                    // +0xd0
};

class Actor : public TESObjectREFR
{
public:
    float GetHeight() const;
};

class ReferenceEffect
{
public:
    static void GetAimVectorEndpoint(TESObjectREFR* apReference, NiPoint3& arEndPointOut);
};

void ReferenceEffect::GetAimVectorEndpoint(TESObjectREFR* apReference, NiPoint3& arEndPointOut)
{
    if (apReference)
    {
        arEndPointOut = apReference->kPosition;
        Actor* pActor = apReference->cFormType == 0x41 ? (Actor*)apReference : 0;
        if (!pActor)
        {
            NiAVObject* p3D = apReference->Get3D();
            if (p3D)
                arEndPointOut = p3D->m_kWorldTranslate;
        }
        else if (!pActor->IsSlot192(false))
        {
            arEndPointOut.z += pActor->GetHeight() * DAT_142c4b1a0;
        }
    }
}
}   // namespace f4m_140c7c710

// @f4 0x140c7c7b0
// ReferenceEffect::DetachImpl   referenceeffect.cpp:130
namespace f4m_140c7c7c0 {
class ReferenceEffect;

// src: RTTI (slot 67 of ReferenceEffect's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect_DetachImpl(ReferenceEffect* object)
{
}
}   // namespace f4m_140c7c7c0

// @f4 0x140c7c7c0
// ReferenceEffect::HandleDeferredDeleteImpl   referenceeffect.cpp:458
namespace f4m_140c7c7d0 {
struct Owner140c7c7d0;

struct Listener140c7c7d0 {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void OnOwnerChanged(Owner140c7c7d0* owner);
};

struct Owner140c7c7d0 {
    uint8_t unk00[0x30];
    Listener140c7c7d0* listener;
};

// Tells the owner's listener, if it has one, that the owner changed.
void ReferenceEffect_HandleDeferredDeleteImpl(Owner140c7c7d0* owner)
{
    if (owner->listener)
        owner->listener->OnOwnerChanged(owner);
}
}   // namespace f4m_140c7c7d0

// @f4 0x140c7c7e0
// ReferenceEffect::ClearController   referenceeffect.cpp:48
namespace f4m_140c7c7f0 {
struct FUN_140c7c7f0_Sub {
    virtual void FUN_140c7c7f0_vt00(int flag);
    virtual void FUN_140c7c7f0_vt08();
    virtual void FUN_140c7c7f0_vt10();
    virtual void FUN_140c7c7f0_vt18();
    virtual void FUN_140c7c7f0_vt20();
    virtual void FUN_140c7c7f0_vt28();
    virtual void FUN_140c7c7f0_vt30();
    virtual void FUN_140c7c7f0_vt38();
    virtual void FUN_140c7c7f0_vt40();
    virtual void FUN_140c7c7f0_vt48();
    virtual void FUN_140c7c7f0_vt50(void* obj);
};

struct FUN_140c7c7f0_Struct {
    uint64_t unk00[6];
    FUN_140c7c7f0_Sub* unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
};

extern "C" void ReferenceEffect_ClearController(FUN_140c7c7f0_Struct* self)
{
    FUN_140c7c7f0_Sub* sub = self->unk30;
    if (sub != nullptr) {
        sub->FUN_140c7c7f0_vt50(self);
        if (self->unk41 != 0) {
            FUN_140c7c7f0_Sub* sub2 = self->unk30;
            if (sub2 != nullptr) {
                sub2->FUN_140c7c7f0_vt00(1);
            }
        }
    }
    self->unk30 = nullptr;
}
}   // namespace f4m_140c7c7f0

// @f4 0x140c7c950
// <lambda_04bd39df0045bf2220ca886f5b009357>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7c960 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_04bd39df_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7c960

// @f4 0x140c7c9d0
// <lambda_e572e50018bbcc0d3813749e8f9f2cd0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7c9e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e572e500_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7c9e0

// @f4 0x140c7ca60
// <lambda_96173b6d1dacae5b8352ccf24b850cfc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7ca70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_96173b6d_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7ca70

// @f4 0x140c7cab0
// <lambda_96173b6d1dacae5b8352ccf24b850cfc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7cac0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_96173b6d(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c7cac0

// @f4 0x140c7cb30
// <lambda_c47f962d12ae16fe99d39ec7a237a1ea>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7cb40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c47f962d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7cb40

// @f4 0x140c7cb50
// <lambda_c47f962d12ae16fe99d39ec7a237a1ea>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7cb60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_c47f962d(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7cb60

// @f4 0x140c7cbc0
// ConcreteTempEffectFactory<ReferenceEffect,8>::ConcreteTempEffectFactory<ReferenceEffect,8>   bstempeffect.h:89
namespace f4m_140c7cbd0 {
void ITempEffectFactory_RegisterFactory(uint8_t kind, void* object);
extern char DAT_142d31840[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d31840, then registers the object with
// ITempEffectFactory_RegisterFactory under kind 8).
void** ConcreteTempEffectFactory_ctor(void** object)
{
    object[0] = DAT_142d31840;
    ITempEffectFactory_RegisterFactory(8, object);
    return object;
}
}   // namespace f4m_140c7cbd0

// @f4 0x140c7cc30
// ConcreteTempEffectFactory<ReferenceEffect,8>::~ConcreteTempEffectFactory<ReferenceEffect,8>   bstempeffect.h:96
namespace f4m_140c7cc40 {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char DAT_142d31840[];
extern unsigned char DAT_142c5afb8[];

uint64_t ConcreteTempEffectFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d31840);
    ITempEffectFactory_UnregisterFactory(8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140c7cc40

// @f4 0x140c7cc60
// ConcreteTempEffectFactory<ReferenceEffect,8>::`scalar deleting destructor'
namespace f4m_140c7cc70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();
void ITempEffectFactory_UnregisterFactory(uint8_t id) throw();

class ITempEffectFactory
{
public:
    virtual ~ITempEffectFactory() throw() {}

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

class ReferenceEffect;

template <class T, int Id>
class ConcreteTempEffectFactory : public ITempEffectFactory
{
public:
    virtual ~ConcreteTempEffectFactory() throw() { ITempEffectFactory_UnregisterFactory(Id); }
    void* ConcreteTempEffectFactory_scalar_deleting_destructor(uint32_t flags);
};

template <class T, int Id>
void* ConcreteTempEffectFactory<T, Id>::ConcreteTempEffectFactory_scalar_deleting_destructor(uint32_t flags)
{
    this->ConcreteTempEffectFactory<T, Id>::~ConcreteTempEffectFactory();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class ConcreteTempEffectFactory<ReferenceEffect, 8>;
}   // namespace f4m_140c7cc70

// @f4 0x140c7ccd0
// ReferenceEffect::`scalar deleting destructor'
namespace f4m_140c7cce0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ReferenceEffect;

void ReferenceEffect_dtor(ReferenceEffect* object);  // ReferenceEffect's destructor

// src: RTTI (slot 0 of ReferenceEffect's vtable, .?AVReferenceEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ReferenceEffect* object, unsigned int flags)
{
    ReferenceEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c7cce0

// @f4 0x140c7cd30
// ConcreteTempEffectFactory<ReferenceEffect,8>::Create   bstempeffect.h:104
namespace f4m_140c7cd40 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);


class TESObjectCELL;
class BSTempEffect;
extern void BSTempEffect_ctor(BSTempEffect*, TESObjectCELL*, float) throw();

class __declspec(novtable) NiRefObject {
    unsigned refCount;
public:
    virtual ~NiRefObject();
};
class __declspec(novtable) NiObject : public NiRefObject {};

class __declspec(novtable) BSTempEffect : public NiObject {
public:
    float lifetime;
    TESObjectCELL* cell;
    float age;
    bool initialized;
    unsigned effectID;
public:
    virtual ~BSTempEffect();
    BSTempEffect(TESObjectCELL* parent, float duration) { BSTempEffect_ctor(this, parent, duration); }
};

class TESObjectREFR;
template <class T>
class BSPointerHandle {
    unsigned handle;
public:
    BSPointerHandle() : handle(0) {}
};
class ReferenceEffectController;
class ReferenceEffect : public BSTempEffect {
    ReferenceEffectController* controller;
    BSPointerHandle<TESObjectREFR> target, aimAtTarget;
    bool finished, ownController;
public:
    ReferenceEffect() : BSTempEffect(0, 0.0f), controller(0),
                        finished(false), ownController(false) { lifetime = FLT_MAX; }
    virtual ~ReferenceEffect();
};
class ITempEffectFactory {
public:
    virtual BSTempEffect* Create() = 0;
};

template <class Effect, int Type>
class ConcreteTempEffectFactory : public ITempEffectFactory {
public:
    virtual BSTempEffect* Create();
};

template <>
// src: PC_PDB_2019 0x140c7cd40
BSTempEffect* ConcreteTempEffectFactory<ReferenceEffect, 8>::Create() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ReferenceEffect), 0, false);
    return new (storage) ReferenceEffect;
}
}   // namespace f4m_140c7cd40

// @f4 0x140c7cdb0
// ReferenceEffect::GetRTTI   referenceeffect.h:42
namespace f4m_140c7cdc0 {
struct NiRTTI;
extern const NiRTTI ReferenceEffect_ms_RTTI;

class ReferenceEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* ReferenceEffect::GetRTTI() const
{
    return &ReferenceEffect_ms_RTTI;
}
}   // namespace f4m_140c7cdc0

// @f4 0x140c7cdc0
// ReferenceEffect::GetType   referenceeffect.h:133
namespace f4m_140c7cdd0 {
class ReferenceEffect;

unsigned int ReferenceEffect_GetType(const ReferenceEffect*)
{
    return 0x8u;
}
}   // namespace f4m_140c7cdd0

// @f4 0x140c7cdd0
// ReferenceEffect::Init   referenceeffect.h:102
namespace f4m_140c7cde0 {
class ReferenceEffect;

bool ReferenceEffect_Init(const ReferenceEffect*)
{
    return false;
}
}   // namespace f4m_140c7cde0

// @f4 0x140c7cde0
// ReferenceEffect::QOwnController   referenceeffect.h:151
namespace f4m_140c7cdf0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
};

unsigned int ReferenceEffect_QOwnController(UnkObject* self) {
    return self->unk41;
}
}   // namespace f4m_140c7cdf0

// @f4 0x140c7cdf0
// ReferenceEffect::SetOwnController   referenceeffect.h:150
namespace f4m_140c7ce00 {
// Stand-in for the object whose flag byte this setter writes.
struct FlagObject
{
    void *unk00;
    void *unk08;
    void *unk10;
    void *unk18;
    void *unk20;
    void *unk28;
    void *unk30;
    void *unk38;
    unsigned char unk40;
    unsigned char unk41;
};

void ReferenceEffect_SetOwnController(FlagObject *self, unsigned char value)
{
    self->unk41 = value;
}
}   // namespace f4m_140c7ce00

// @f4 0x140c7ce00
// ReferenceEffect::UpdatePosition   referenceeffect.h:127
namespace f4m_140c7ce10 {
class ReferenceEffect;

// src: RTTI (slot 64 of ReferenceEffect's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ReferenceEffect_UpdatePosition(ReferenceEffect* object)
{
}
}   // namespace f4m_140c7ce10

// @f4 0x142a97cb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a97cc0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a97cc0

// @f4 0x142a97ce0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a97cf0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a97cf0

// @f4 0x142a97cf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a97d00 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a97d00

// @f4 0x142a97d00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a97d10 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a97d10

// @f4 0x142a97d10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a97d20 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a97d20

// @f4 0x142a97d20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a97d30 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a97d30

// @f4 0x142a97d30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a97d40 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a97d40

// @f4 0x142a97d40
// `dynamic initializer for 'ReferenceEffect::ms_RTTI''   referenceeffect.cpp:36
namespace f4m_142a97d50 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t ReferenceEffect_ms_RTTI;
extern uint8_t BSTempEffect_ms_RTTI;
}

// src: string ReferenceEffect; registers this Gamebryo type.
void RegisterType_ReferenceEffect()
{
    NiRTTI_ctor(&ReferenceEffect_ms_RTTI, "ReferenceEffect", &BSTempEffect_ms_RTTI);
}
}   // namespace f4m_142a97d50

// @f4 0x142a97d60
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142a97d70 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142a97d70

// @f4 0x142a97d70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a97d80 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a97d80

// @f4 0x142a97d90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a97da0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a97da0

// @f4 0x142a97db0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a97dc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a97dc0

// @f4 0x142a97dc0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a97dd0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a97dd0

// @f4 0x142a97de0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a97df0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a97df0

// @f4 0x142a97e00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a97e10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a97e10

// @f4 0x142a97e20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a97e30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a97e30

// @f4 0x142a97e40
// `anonymous namespace'::`dynamic initializer for 'sDefaultMagicEffectFactory''   referenceeffect.cpp:43
namespace f4m_142a97e50 {
extern unsigned char sDefaultMagicEffectFactory_f[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sDefaultMagicEffectFactory();

void init_sDefaultMagicEffectFactory()
{
    ITempEffectFactory_RegisterFactory(8, sDefaultMagicEffectFactory_f);
    atexit_f(destroy_sDefaultMagicEffectFactory);
}
}   // namespace f4m_142a97e50

// @f4 0x142a97e70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a97e80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6acc4;
extern float DAT_145a6acc8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6acc4 = fBS2HkScaleSC_f;
	DAT_145a6acc8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a97e80

// @f4 0x142a97ea0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a97eb0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6acb4;
extern float DAT_145a6acb8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6acb4 = fHk2BSScaleSC;
	DAT_145a6acb8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a97eb0

// @f4 0x142bd5cd0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5ce0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd5ce0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd5ce0

// @f4 0x142bd5d30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5d40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5d40

// @f4 0x142bd5d40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd5d50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5d50

// @f4 0x142bd5d50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5d60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5d60

// @f4 0x142bd5d60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd5d70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd5d70

// @f4 0x142bd5d70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd5d80

// @f4 0x142bd5d80
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bd5d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437874a0;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_1437874a0); }
}   // namespace f4m_142bd5d90

// @f4 0x142bd5d90
// `anonymous namespace'::`dynamic atexit destructor for 'sDefaultMagicEffectFactory''
namespace f4m_142bd5da0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d31840[];
extern void* sDefaultMagicEffectFactory_f;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* destroy_sDefaultMagicEffectFactory()
{
    sDefaultMagicEffectFactory_f = DAT_142d31840;
    ITempEffectFactory_UnregisterFactory(8);
    sDefaultMagicEffectFactory_f = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bd5da0
