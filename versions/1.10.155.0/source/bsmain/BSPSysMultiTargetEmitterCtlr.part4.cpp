#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141ce5210
// BSPSysMultiTargetEmitterCtlr::LoadBinary   bspsysmultitargetemitterctlr.cpp:341
namespace f4m_141ce5220 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

void* NiStream_ResolveLinkID(PairStream& stream);  // NiStream::ReadLinkID

// src: RTTI (.?AVBSPSysMultiTargetEmitterCtlr@@, a NiPSysEmitterCtlr); fields from this function
struct MultiTargetEmitterCtlrLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* masterLink;       // 80 (a link ID until links are resolved)
    uint16_t maxEmitters;   // 88
};

void NiPSysEmitterCtlr_LoadBinary(MultiTargetEmitterCtlrLoadView* controller, PairStream& stream);  // NiPSysEmitterCtlr::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSPSysMultiTargetEmitterCtlr) and RTTI. Loads
// the base controller, the emitter count (at least 1) and the link to its master particle system.
void LoadBinary(MultiTargetEmitterCtlrLoadView* controller, PairStream& stream)
{
    NiPSysEmitterCtlr_LoadBinary(controller, stream);
    PairLoadBinary(stream, controller->maxEmitters);
    if (controller->maxEmitters < 1) {
        controller->maxEmitters = 1;
    }
    controller->masterLink = NiStream_ResolveLinkID(stream);
}
}   // namespace f4m_141ce5220

// @f4 0x141ce52a0
// BSPSysMultiTargetEmitterCtlr::RegisterStreamables   bspsysmultitargetemitterctlr.cpp:361
namespace f4m_141ce52b0 {
unsigned char NiPSysEmitterCtlr_RegisterStreamables();

bool BSPSysMultiTargetEmitterCtlr_RegisterStreamables()
{
    unsigned char result = NiPSysEmitterCtlr_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141ce52b0

// @f4 0x141ce52c0
// BSPSysMultiTargetEmitterCtlr::SaveBinary   bspsysmultitargetemitterctlr.cpp:371
namespace f4m_141ce52d0 {
// BSPSysMultiTargetEmitterCtlr_SaveBinary: BSPSysMultiTargetEmitterCtlr virtual slot 30 (src: RTTI/owner).
// Types are minimal stand-ins with fields at their observed offsets.

void NiPSysEmitterCtlr_SaveBinary(void* a1, void* a2);

struct TgtCtlrArg {
    char pad0[0x80];
    void* field_80;
    char field_88[8];
};

struct EmitterNode {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual __int64 v6(void* p, int n) = 0;
    __int64 field_8;
};

struct MultiTargetCtlr {
    virtual void w0() = 0;
    virtual void w1() = 0;
    virtual void w2() = 0;
    virtual void w3() = 0;
    virtual void w4() = 0;
    virtual void w5() = 0;
    virtual void w6() = 0;
    virtual void w7() = 0;
    virtual void w8() = 0;
    virtual void w9() = 0;
    virtual void w10() = 0;
    virtual void w11(void* a) = 0;
    char pad[0x398];
    EmitterNode* field_3a0;
};

void BSPSysMultiTargetEmitterCtlr_SaveBinary(TgtCtlrArg* a1, MultiTargetCtlr* a2)
{
    NiPSysEmitterCtlr_SaveBinary(a1, a2);
    EmitterNode* node = a2->field_3a0;
    __int64 r = node->v6(&a1->field_88, 2);
    node->field_8 += r;
    a2->w11(a1->field_80);
}
}   // namespace f4m_141ce52d0

// @f4 0x141ce54a0
// BSPSysMultiTargetEmitterCtlr::~BSPSysMultiTargetEmitterCtlr   bspsysmultitargetemitterctlr.cpp:54
namespace f4m_141ce54b0 {
struct ControllerDispatch;
struct ParticleTarget
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct EmitterTargetController
{
    const ControllerDispatch* dispatch;
    uint32_t referenceCount;
    uint32_t flags;
    float frequency;
    float phase;
    float startTime;
    float stopTime;
    uint64_t timing[3];
    void* controllerTarget;
    void* nextController;
    void* interpolator;
    const char* modifierName;
    void* parentSystem;
    ParticleTarget* emitterTarget;
    float emissionRate;
    float lastUpdate;
    void* targetList;
    void* activeTarget;
    void* currentEmitter;
};

extern const ControllerDispatch DAT_142e32e58;
void NiPSysModifierCtlr_dtor(EmitterTargetController* controller);

void BSPSysMultiTargetEmitterCtlr_dtor(EmitterTargetController* controller)
{
    controller->dispatch = &DAT_142e32e58;
    controller->currentEmitter = 0;
    ParticleTarget* target = controller->emitterTarget;
    if (target && !_InterlockedDecrement(&target->references))
    {
        target->DeleteThis();
    }
    return NiPSysModifierCtlr_dtor(controller);
}
}   // namespace f4m_141ce54b0

// @f4 0x141ce54f0
// BSPSysMultiTargetEmitterCtlr::ProcessClone   bspsysmultitargetemitterctlr.cpp:321
namespace f4m_141ce5500 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSMasterParticleSystem;

// src: PC_PDB_2019 (class name)
class NiPSysEmitterCtlr : public NiObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr {
public:
    void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk10[0x80 - 0x10];
    BSMasterParticleSystem* pMasterParticleSystem;
    unsigned short usMaxFullEmitters;
};

// src: PC_PDB_2019 0x141ce5500
void BSPSysMultiTargetEmitterCtlr::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysEmitterCtlr::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    kCloning.m_kCloneMap.GetAt(this, pkClone);
    BSPSysMultiTargetEmitterCtlr* pkDest = static_cast<BSPSysMultiTargetEmitterCtlr*>(pkClone);

    // The clone keeps the master system's clone; when the master was not cloned, pkClone still holds the controller.
    kCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(pMasterParticleSystem), pkClone);
    pkDest->pMasterParticleSystem = reinterpret_cast<BSMasterParticleSystem*>(pkClone);
}
}   // namespace f4m_141ce5500

// @f4 0x141ce5af0
// BSPSysMultiTargetEmitterCtlr::`scalar deleting destructor'
namespace f4m_141ce5b00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x58];
	NiRefObject* p60;
	char pad68[0x18];
	unsigned __int64 u80;
};
extern void* DAT_142e32e58[];
void NiPSysModifierCtlr_dtor(Object* apThis);

Object* BSPSysMultiTargetEmitterCtlr_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->u80 = 0;
	apThis->pVtable = DAT_142e32e58;
	if (NiRefObject* p60 = apThis->p60)
	{
		if (_InterlockedDecrement(&p60->m_uiRefCount) == 0)
			p60->DeleteThis();
	}
	NiPSysModifierCtlr_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141ce5b00

// @f4 0x142af5440
// `dynamic initializer for 'BSPSysMultiTargetEmitterCtlr::ms_RTTI''   bspsysmultitargetemitterctlr.cpp:15
namespace f4m_142af5450 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysMultiTargetEmitterCtlr_ms_RTTI;
extern TypeInfo NiPSysEmitterCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysMultiTargetEmitterCtlr type by name.  src: STRING "BSPSysMultiTargetEmitterCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysMultiTargetEmitterCtlr_ms_RTTI, "BSPSysMultiTargetEmitterCtlr", &NiPSysEmitterCtlr_ms_RTTI);
}
}   // namespace f4m_142af5450
