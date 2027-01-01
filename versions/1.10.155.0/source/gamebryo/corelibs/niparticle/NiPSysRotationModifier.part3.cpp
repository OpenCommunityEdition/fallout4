#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x141c77f80
// NiPSysRotationModifier::CreateClone   nipsysrotationmodifier.cpp:150
namespace f4m_141c77f90 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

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
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& kPoint)
    {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// The point (1, 0, 0) in .data; likely the unit X axis constant (guess).
extern const NiPoint3 NiPoint3_UNIT_X;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf(); // inferred name

    long uiRefCount;
};

class NiNode;
class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;
class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    // Intervening virtual entries in the NiObject interface (not used here).
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
    BSStringPool::Entry* pData;
};
class NiParticleSystem;

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* pkDest, NiCloningProcess& kCloning);

protected:
    NiPSysModifier();

    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysRotationModifier : public NiPSysModifier
{
public:
    NiPSysRotationModifier()
        : m_fInitialRotSpeed(0.0f), m_fInitialRotSpeedVar(0.0f), m_fInitialRotAngle(0.0f),
          m_fInitialRotAngleVar(0.0f)
    {
        m_kInitialAxis = NiPoint3_UNIT_X;
        m_bRandomInitialAxis = true;
        m_bRandomRotSpeedSign = false;
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fInitialRotSpeed;
    float m_fInitialRotSpeedVar;
    float m_fInitialRotAngle;
    float m_fInitialRotAngleVar;
    NiPoint3 m_kInitialAxis;
    bool m_bRandomInitialAxis;
    bool m_bRandomRotSpeedSign;
};

// src: PC_PDB_2019 0x141c77f90
NiObject* NiPSysRotationModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3e), false, 0, 0);
    NiPSysRotationModifier* pkClone = new NiPSysRotationModifier;
    CopyMembers(pkClone, kCloning);
    pkClone->m_fInitialRotSpeed = m_fInitialRotSpeed;
    pkClone->m_fInitialRotSpeedVar = m_fInitialRotSpeedVar;
    pkClone->m_bRandomRotSpeedSign = m_bRandomRotSpeedSign;
    pkClone->m_fInitialRotAngle = m_fInitialRotAngle;
    pkClone->m_fInitialRotAngleVar = m_fInitialRotAngleVar;
    pkClone->m_bRandomInitialAxis = m_bRandomInitialAxis;
    pkClone->m_kInitialAxis = m_kInitialAxis;
    return pkClone;
}
}   // namespace f4m_141c77f90

// @f4 0x141c78410
// NiPSysRotationModifier::CreateObject   nipsysrotationmodifier.cpp:170
namespace f4m_141c78420 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

struct NiPSysRotationModifier {
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    void* initialAxis;
    void* randomAxis;
    float rotationSpeed;
    float rotationSpeedVariation;
    float rotationAngle;
    bool randomInitialAxis;
    bool hasInitialAxis;
};

struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142e2c3c8;
extern float NiPoint3_UNIT_X;
extern float DAT_1438487a4;
extern float DAT_1438487a8;
extern __declspec(thread) int etMemContextS;

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, size_t alignment, bool aligned);
void NiPSysModifier_ctor(void* object);

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() {
        etMemContextS = previous;
    }
};

// Allocates and constructs a particle-system rotation modifier under allocation tag 0x3e.
NiPSysRotationModifier* NiPSysRotationModifier_CreateObject() {
    AllocationTagScope tag(0x3e);
    if (DAT_1438cce00 != 2u) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    NiPSysRotationModifier* modifier;
    modifier = static_cast<NiPSysRotationModifier*>(MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, false));
    if (modifier) {
        NiPSysModifier_ctor(modifier);
        modifier->vtable = &DAT_142e2c3c8;
        modifier->initialAxis = 0;
        modifier->randomAxis = 0;
        modifier->rotationSpeed = NiPoint3_UNIT_X;
        (&modifier->rotationSpeedVariation)[0] = DAT_1438487a4;
        modifier->rotationAngle = DAT_1438487a8;
        (&modifier->randomInitialAxis)[0] = true;
        modifier->hasInitialAxis = false;
    }
    return modifier;
}




}   // namespace f4m_141c78420

// @f4 0x141c784f0
// NiPSysRotationModifier::NiPSysRotationModifier   nipsysrotationmodifier.cpp:35
namespace f4m_141c78500 {
struct Object;
struct Arg8;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	float f34;
	float f38;
	float f3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned char u4c;
	unsigned char u4d;
};

struct Arg8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* DAT_142e2c3c8[];
void NiPSysModifier_ctor_2(Object*, const BSFixedString&, unsigned int);

Object* NiPSysRotationModifier_ctor(Object* apThis, const char* apArg1, float afArg2, float afArg3, unsigned char auiArg4, float afArg5, float afArg6, unsigned char auiArg7, Arg8* apArg8)
{
	NiPSysModifier_ctor_2(apThis, BSFixedString(apArg1), 0xbb8);
	apThis->f30 = afArg2;
	apThis->pVtable = DAT_142e2c3c8;
	apThis->f34 = afArg3;
	apThis->f38 = afArg5;
	apThis->f3c = afArg6;
	apThis->u40 = apArg8->u0;
	apThis->u44 = apArg8->u4;
	apThis->u48 = apArg8->u8;
	apThis->u4c = (unsigned char)((unsigned char)auiArg7);
	apThis->u4d = (unsigned char)((unsigned char)auiArg4);
	return apThis;
}
}   // namespace f4m_141c78500
