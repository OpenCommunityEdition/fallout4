#include "f4_common.h"
#include "NiObject.h"
#include <stddef.h>
#include <stdint.h>
#include <float.h>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141c5d3f0
// NiPSysEmitterCtlr::CreateObject   nipsysemitterctlr.cpp:911
namespace f4m_141c5d400 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class NiPSysModifierCtlr;
void NiPSysModifierCtlr_ctor(NiPSysModifierCtlr* controller) throw();

// The controller base.  src: Gamebryo naming
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiPSysModifierCtlr {
public:
    NiPSysModifierCtlr() throw() { NiPSysModifierCtlr_ctor(this); }
    virtual ~NiPSysModifierCtlr() throw();

    void* operator new(size_t size) throw() { return MemoryManager_Allocate(GetMemoryManager(), size, 0, false); }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// Counted pointer that starts out null.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    NiPointer() throw() : object(0) {}

    T* object;
};

class NiInterpolator;

// Controls when a particle emitter is active.  src: RTTI; member roles from Gamebryo naming
class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
public:
    NiPSysEmitterCtlr() throw()
        : lastBirthInterpolator(0), unk74(0), lastActive(false)
    {
        lastScaledTime = -FLT_MAX;
    }
    virtual ~NiPSysEmitterCtlr() throw();

    static NiPSysEmitterCtlr* NiPSysEmitterCtlr_CreateObject();

    NiPointer<NiInterpolator> activeInterpolator;
    void* lastBirthInterpolator;
    float lastScaledTime;
    uint32_t unk74;
    bool lastActive;
};

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// Creates a controller, with the thread's allocation context switched to 0x3E while it is allocated.
NiPSysEmitterCtlr* NiPSysEmitterCtlr::NiPSysEmitterCtlr_CreateObject()
{
    AllocationContextScope scope(0x3E);
    return new NiPSysEmitterCtlr;
}
}   // namespace f4m_141c5d400

// @f4 0x141c5def0
// NiPSysEmitterCtlr::ResetTimeExtrema   nipsysemitterctlr.cpp:737
namespace f4m_141c5df00 {
class NiInterpolator
{
public:
    void GetActiveTimeRange(float& fBegin, float& fEnd, bool bFlag) const;
};

class NiPSysModifierCtlr_Base
{
public:
    virtual void vf00();
    char data08[0x8];
    uint16_t m_uFlags;       // 0x10
    char data12[0xa];
    enum { MANAGERCONTROLLED_MASK = 0x0020 };
    bool GetBit(uint16_t uMask) const { return (m_uFlags & uMask) != 0; }
    float m_fLoKeyTime;        // 0x1c
    float m_fHiKeyTime;        // 0x20
    char data24[0x24];
    NiInterpolator* m_spInterpolator;  // 0x48
    char data50[0x10];
};

// src: RTTI
class NiPSysEmitterCtlr : public NiPSysModifierCtlr_Base
{
public:
    virtual void ResetTimeExtrema();

    NiInterpolator* m_spEmitterActiveInterpolator;  // 0x60
};

// src: PC_PDB_2019 0x141c5df00
void NiPSysEmitterCtlr::ResetTimeExtrema()
{
    if (!GetBit(MANAGERCONTROLLED_MASK)) {
        m_spInterpolator->GetActiveTimeRange(m_fLoKeyTime, m_fHiKeyTime, true);
        float fLoKeyTime, fHiKeyTime;
        m_spEmitterActiveInterpolator->GetActiveTimeRange(fLoKeyTime, fHiKeyTime, true);
        if (!(fLoKeyTime >= m_fLoKeyTime))
            m_fLoKeyTime = fLoKeyTime;
        if (fHiKeyTime > m_fHiKeyTime)
            m_fHiKeyTime = fHiKeyTime;
    }
}
}   // namespace f4m_141c5df00

// @f4 0x141c5e090
// NiPSysEmitterCtlr::CreatePoseInterpolator   nipsysemitterctlr.cpp:828
namespace f4m_141c5e0a0 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int NiFloatInterpolator_ctor(unsigned __int64, float);
unsigned int NiBoolInterpolator_ctor(unsigned __int64, unsigned int);

unsigned int NiPSysEmitterCtlr_CreatePoseInterpolator(void*, unsigned short auiArg1)
{
	if (!(unsigned short)auiArg1)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x30, 0, false);
	if (!r1)
	{
	return 0;
	}
	return NiFloatInterpolator_ctor(r1, 0.0f);

	}
	if ((unsigned short)auiArg1 == 1)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(0x30, 0, false);
	if (r4)
	{
	return NiBoolInterpolator_ctor(r4, 0);

	}
	}
	return 0;
}
}   // namespace f4m_141c5e0a0

// @f4 0x141c5e150
// NiPSysEmitterCtlr::CreateBlendInterpolator   nipsysemitterctlr.cpp:851
namespace f4m_141c5e160 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned int NiBlendFloatInterpolator_ctor(unsigned __int64, unsigned int, float, unsigned int);
unsigned int NiBlendBoolInterpolator_ctor(unsigned __int64, unsigned int, float, unsigned int);

unsigned int NiPSysEmitterCtlr_CreateBlendInterpolator(void*, unsigned short auiArg1, unsigned char auiArg2, void*, float afArg4, unsigned char auiArg5)
{
	if (!(unsigned short)auiArg1)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (!r1)
	{
	return 0;
	}
	return NiBlendFloatInterpolator_ctor(r1, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	if ((unsigned short)auiArg1 == 1)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (r4)
	{
	return NiBlendBoolInterpolator_ctor(r4, (unsigned char)((unsigned char)auiArg2), afArg4, (unsigned char)auiArg5);

	}
	}
	return 0;
}
}   // namespace f4m_141c5e160

// @f4 0x141c5e2a0
// NiPSysEmitterCtlr::InterpolatorIsCorrectType   nipsysemitterctlr.cpp:694
namespace f4m_141c5e2b0 {
struct RTTIBase_141c5e2b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    RTTIBase_141c5e2b0* unk08_next;
};

extern RTTIBase_141c5e2b0 NiFloatInterpolator_ms_RTTI;
extern RTTIBase_141c5e2b0 NiBlendFloatInterpolator_ms_RTTI;
extern RTTIBase_141c5e2b0 NiBoolInterpolator_ms_RTTI;
extern RTTIBase_141c5e2b0 NiBlendBoolInterpolator_ms_RTTI;

static bool HasRTTI_141c5e2b0(RTTIBase_141c5e2b0* object, RTTIBase_141c5e2b0* target)
{
    RTTIBase_141c5e2b0* rtti = (RTTIBase_141c5e2b0*)object->unk10();
    while (rtti != 0) {
        if (rtti == target)
            return true;
        rtti = rtti->unk08_next;
    }
    return false;
}

bool NiPSysEmitterCtlr_InterpolatorIsCorrectType(void* unused, RTTIBase_141c5e2b0* object, uint16_t kind)
{
    if (kind == 0) {
        if (object == 0)
            return false;
        if (HasRTTI_141c5e2b0(object, &NiFloatInterpolator_ms_RTTI))
            return true;
        if (HasRTTI_141c5e2b0(object, &NiBlendFloatInterpolator_ms_RTTI))
            return true;
        return false;
    }
    if (kind == 1) {
        if (object == 0)
            return false;
        if (HasRTTI_141c5e2b0(object, &NiBoolInterpolator_ms_RTTI))
            return true;
        if (HasRTTI_141c5e2b0(object, &NiBlendBoolInterpolator_ms_RTTI))
            return true;
        return false;
    }
    return false;
}
}   // namespace f4m_141c5e2b0

// @f4 0x141c5e370
// NiPSysEmitterCtlr::InterpTargetIsCorrectType   nipsysemitterctlr.cpp:713
namespace f4m_141c5e380 {
// NiPSysEmitterCtlr_InterpTargetIsCorrectType: NiPSysEmitterCtlr, virtual function slot 63 (TargetIsRequiredType): the base
// check must pass, and the target particle system must have a modifier with this
// controller's modifier name that is an NiPSysEmitter.

struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

extern NiRTTI NiPSysEmitter_ms_RTTI;

class PSysModifier
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual const NiRTTI* GetRTTI() const;

    unsigned char pad08[0x8];
    void* name;
};

struct ModifierListNode
{
    ModifierListNode* next;
    ModifierListNode* prev;
    PSysModifier* element;
};

struct ParticleSystemTarget
{
    unsigned char pad000[0x170];
    ModifierListNode* modifiersHead;
};

class NiPSysEmitterCtlr
{
public:
    bool NiPSysEmitterCtlr_InterpTargetIsCorrectType(ParticleSystemTarget* a_target);
    bool NiPSysModifierCtlr_InterpTargetIsCorrectType(ParticleSystemTarget* a_target);

    unsigned char pad00[0x50];
    void* modifierName;
};

inline bool IsKindOfEmitter(const PSysModifier* a_object)
{
    if (!a_object) {
        return false;
    }
    for (const NiRTTI* rtti = a_object->GetRTTI(); rtti; rtti = rtti->baseRTTI) {
        if (rtti == &NiPSysEmitter_ms_RTTI) {
            return true;
        }
    }
    return false;
}

bool NiPSysEmitterCtlr::NiPSysEmitterCtlr_InterpTargetIsCorrectType(ParticleSystemTarget* a_target)
{
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(a_target)) {
        return false;
    }
    for (ModifierListNode* node = a_target->modifiersHead; node; ) {
        PSysModifier* const* element = &node->element;
        node = node->next;
        PSysModifier* modifier = *element;
        if (modifier && modifier->name == modifierName) {
            const NiRTTI* rtti = modifier->GetRTTI();
            if (!rtti) {
                return false;
            }
            do {
                if (rtti == &NiPSysEmitter_ms_RTTI) {
                    return true;
                }
                rtti = rtti->baseRTTI;
            } while (rtti);
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c5e380

// @f4 0x141c5e410
// NiPSysEmitterCtlr::TargetIsRequiredType   nipsysemitterctlr.cpp:679
namespace f4m_141c5e420 {
// src: PC_PDB_2019 0x141c5e420
// NiPSysEmitterCtlr::TargetIsRequiredType (Gamebryo/CoreLibs/NiParticle/NiPSysEmitterCtlr.cpp): the target must be
// a particle system whose modifier of this controller's name is an emitter.

// src: Gamebryo (NiRTTI)
class NiRTTI
{
public:
    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

extern const NiRTTI NiPSysEmitter_ms_RTTI;   // NiPSysEmitter::ms_RTTI

// src: Gamebryo (NiFixedString: a pooled string handle, equal when the handles are)
class NiFixedString
{
public:
    bool operator==(const NiFixedString& akString) const { return m_kHandle == akString.m_kHandle; }

    const char* m_kHandle;
};

// src: Gamebryo (NiObject: GetRTTI is virtual slot 2)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->m_pkBaseRTTI;
        }
        return false;
    }

    unsigned int m_uiRefCount;   // 08
};

// src: Gamebryo (NiPSysModifier, reduced)
class NiPSysModifier : public NiObject
{
public:
    const NiFixedString& GetName() const { return m_kName; }

    NiFixedString m_kName;   // 10
};

typedef void* NiTListIterator;

// src: Gamebryo (NiTPointerList<T>, reduced: the walk)
template <class T>
class NiTPointerList
{
public:
    struct NiTListItem
    {
        NiTListItem* m_pkNext;   // 00
        NiTListItem* m_pkPrev;   // 08
        T m_element;             // 10
    };

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem*)kPos)->m_element;
        kPos = ((NiTListItem*)kPos)->m_pkNext;
        return element;
    }

    NiTListItem* m_pkHead;   // 00
};

// src: Gamebryo (NiParticleSystem, reduced)
class NiParticleSystem
{
public:
    NiPSysModifier* GetModifierByName(const NiFixedString& kName) const
    {
        NiTListIterator kIter = m_kModifierList.GetHeadPos();
        while (kIter)
        {
            NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
            if (pkModifier && pkModifier->GetName() == kName)
                return pkModifier;
        }
        return 0;
    }

    char m_pad00[0x170];
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 170
};

// src: Gamebryo (NiTimeController, reduced)
class NiTimeController : public NiObject
{
public:
    char m_pad10[0x38 - 0x10];
    NiObject* m_pkTarget;   // 38
};

// src: Gamebryo (NiSingleInterpController)
class NiSingleInterpController : public NiTimeController
{
protected:
    virtual bool TargetIsRequiredType() const;
};

// src: Gamebryo (NiPSysModifierCtlr, reduced)
class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    char m_pad40[0x50 - 0x40];
    NiFixedString m_kModifierName;   // 50
};

// src: PC_PDB_2019 (NiPSysEmitterCtlr)
class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
protected:
    virtual bool TargetIsRequiredType() const;
};

bool NiPSysEmitterCtlr::TargetIsRequiredType() const
{
    if (!NiPSysModifierCtlr::TargetIsRequiredType())
        return false;

    NiPSysModifier* pkModifier = ((NiParticleSystem*)m_pkTarget)->GetModifierByName(m_kModifierName);
    if (!pkModifier)
        return false;
    return pkModifier->IsKindOf(&NiPSysEmitter_ms_RTTI);
}
}   // namespace f4m_141c5e420

// @f4 0x142af24d0
// `dynamic initializer for 'NiPSysEmitterCtlr::ms_RTTI''   nipsysemitterctlr.cpp:28
namespace f4m_142af24e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterCtlr type by name.  src: STRING "NiPSysEmitterCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterCtlr_ms_RTTI, "NiPSysEmitterCtlr", &NiPSysModifierCtlr_ms_RTTI);
}
}   // namespace f4m_142af24e0
