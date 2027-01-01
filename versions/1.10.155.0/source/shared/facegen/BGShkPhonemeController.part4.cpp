#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include <atomic>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x140666930
// BGShkPhonemeController::FindTarget   bgshkphonemecontroller.cpp:185
namespace f4m_140666940 {
extern const char DAT_142c5f408[];   // "F"
extern const char DAT_142ce9b18[];   // "BSFaceGenNiNodeSkinned"

// NiRefObject.h is layout-only for the reference count; BSFixedString.h has no members yet, so the
// string handle is declared here with the members this controller uses.
class BSFixedString  // src: CommonLibF4
{
public:
    BSFixedString(const char* apString) throw();                 // Q14: nothrow callees
    BSFixedString& operator=(BSFixedString&& arString) throw();  // Q14: nothrow callees
    ~BSFixedString() throw();                                    // Q14: nothrow callees
    const char* pData;
};

class NiRTTI;
extern const NiRTTI BSFaceGenNiNode_ms_RTTI;   // BSFaceGenNiNode::ms_RTTI

// The engine's runtime type record; IsKindOf walks the base chain.
class NiRTTI  // src: CommonLibF4
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject  // src: CommonLibF4
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        for (const NiRTTI* pRTTI = GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
        {
            if (pRTTI == apRTTI)
                return true;
        }
        return false;
    }

    static bool IsKindOf(const NiRTTI* apRTTI, const NiObject* apObject)
    {
        if (!apObject)
            return false;
        return apObject->IsKindOf(apRTTI);
    }
};

class NiAVObject : public NiObject  // src: PDB 1.10.155
{
public:
};

template <class T>
class NiPointer  // src: CommonLibF4
{
public:
    T* m_pObject;

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class BShkNonTransformController  // src: PDB 1.10.155
{
public:
    virtual ~BShkNonTransformController();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual bool FindTarget(const char* apName, NiAVObject* apRoot);

    unsigned int uiSource;              // 0x8
    unsigned char pad_000c[0x4];
    NiPointer<NiAVObject> spTarget;     // 0x10 (the base declares NiPointer<NiRefObject>)
};

class BShkFloatController : public BShkNonTransformController  // src: PDB 1.10.155
{
public:
};

class BGShkPhonemeController : public BShkFloatController  // src: PDB 1.10.155
{
public:
    virtual bool FindTarget(const char* apName, NiAVObject* apRoot);

    BSFixedString TargetName;
    unsigned short nTarget;
    short iTargetState;
};

// Moves the phoneme controller onto apRoot (or onto the face gen node when apName is "F") and keeps
// the target string and the countdown state in step with the base controller's lookup.
// src: PC_PDB_2019 0x140666940
bool BGShkPhonemeController::FindTarget(const char* apName, NiAVObject* apRoot)
{
    if (_stricmp(apName, DAT_142c5f408) == 0)
        apName = DAT_142ce9b18;

    // The base looks the name up; a phoneme target has to be a BSFaceGenNiNode to stay attached.

    bool bResult = BShkNonTransformController::FindTarget(apName, apRoot);
    if (bResult)
    {
        iTargetState = -1;
        bResult = NiObject::IsKindOf(&BSFaceGenNiNode_ms_RTTI, spTarget.m_pObject);
        if (!bResult)
            spTarget = 0;
    }
    else
    {
        // Nothing found yet: hold the countdown and keep the current root as a provisional target.
        iTargetState--;
        if (iTargetState >= 1)
        {
            spTarget = apRoot;
            TargetName = BSFixedString(apName);
        }
        else
        {
            spTarget = 0;
            iTargetState = 0;
        }
    }
    return bResult;
}
}   // namespace f4m_140666940

// @f4 0x140666ff0
// BGShkPhonemeController::BGShkPhonemeController   bgshkphonemecontroller.cpp:53
namespace f4m_140667000 {
struct Object;

struct Member18_Object
{
	char data[0xa];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	Member18_Object k18;
	unsigned short u22;
};

extern void* DAT_142ce9a68[];
void BSFixedString_ctor_2(void*);

Object* BGShkPhonemeController_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->pVtable = DAT_142ce9a68;
	BSFixedString_ctor_2(&apThis->k18);
	apThis->u22 = 6;
	return apThis;
}
}   // namespace f4m_140667000

// @f4 0x1406671f0
// BGShkPhonemeController::~BGShkPhonemeController
namespace f4m_140667200 {
uint64_t BSFixedString_dtor(uint64_t);
class DispatchInterface140667200_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142ce9a18[];

void BGShkPhonemeController_dtor(uint64_t arg1)
{
    BSFixedString_dtor((arg1 + 0x18));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ce9a18);
    if (value2 == 0) {
        return;
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface140667200_33*>(value2)->Invoke();
    return;
}
}   // namespace f4m_140667200

// @f4 0x140667480
// BGShkPhonemeController::`scalar deleting destructor'
namespace f4m_140667490 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

// Destroys the interned string at +0x18.  src: reasoned name
extern "C" void BSFixedString_dtor(void* string);

// The base class's vtable, restored by the destructor.  src: RTTI
extern "C" char DAT_142ce9a18[];  // ??_7BShkNonTransformController@@6B@

// One reference-counted object held by the controller.  src: reasoned name
class RefCounted {
public:
    virtual void Slot0();
    virtual void Release();  // vtable slot 1

    long m_count;  // +0x08
};

// The controller: a reference-counted object and an interned name.  src: RTTI
struct BGShkPhonemeController {
    void** m_vtable;    // +0x00
    uint8_t m_pad08[8];
    RefCounted* m_ref;  // +0x10
    void* m_name;       // +0x18
};

// Destroys the controller and frees its storage when the deleting flag is set.
// src: RTTI (BGShkPhonemeController scalar deleting destructor)
void* DestroyPhonemeController(BGShkPhonemeController* self, unsigned int flags)
{
    BSFixedString_dtor(&self->m_name);
    self->m_vtable = reinterpret_cast<void**>(DAT_142ce9a18);

    RefCounted* ref = self->m_ref;
    if (ref != NULL && _InterlockedDecrement(&ref->m_count) == 0)
        ref->Release();

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_140667490

// @f4 0x140667640
// BSTDerivedCreator<BGShkPhonemeController,BShkNonTransformController>::Create   bstcreatefactory.h:110
namespace f4m_140667650 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void BSFixedString_ctor_2(void* self) throw();

// src: RTTI (BShkNonTransformController base of BGShkPhonemeController)
class BShkNonTransformController
{
public:
    BShkNonTransformController() throw() : field08(0), field10(0) {}
    virtual ~BShkNonTransformController();
    uint32_t field08;
    uint64_t field10;
};

// src: RTTI
class BGShkPhonemeController : public BShkNonTransformController
{
public:
    BGShkPhonemeController() throw()
    {
        BSFixedString_ctor_2(&sub);
        flags = 6;
    }
    virtual ~BGShkPhonemeController();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    uint8_t sub[0x8];       // 0x18
    uint8_t pad20[2];
    uint16_t flags;         // 0x22
    uint8_t pad24[4];
};

BShkNonTransformController* BSTDerivedCreator_Create()
{
    return new BGShkPhonemeController;
}
}   // namespace f4m_140667650

// @f4 0x140667820
// BGShkPhonemeController::QFaceGenNiNodeTarget   bgshkphonemecontroller.cpp:63
namespace f4m_140667830 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BGShkPhonemeController_QFaceGenNiNodeTarget(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140667830

// @f4 0x142bb6190
// `dynamic atexit destructor for 'registerPhonemeController''
namespace f4m_142bb61a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ce9a90;
extern void* registerPhonemeController_f;

void destroy_registerPhonemeController()
{
    registerPhonemeController_f = &DAT_142ce9a90;
}
}   // namespace f4m_142bb61a0
