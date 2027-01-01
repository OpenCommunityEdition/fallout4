#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c1b5e0
// NiInterpController::CopyMembers   niinterpcontroller.cpp:126
namespace f4m_141c1b5f0 {
void NiTimeController_CopyMembers();

void NiInterpController_CopyMembers(void)
{
    NiTimeController_CopyMembers();
    return;
}
}   // namespace f4m_141c1b5f0

// @f4 0x141c1b5f0
// NiInterpController::LoadBinary   niinterpcontroller.cpp:135
namespace f4m_141c1b600 {
void NiTimeController_LoadBinary();

void NiInterpController_LoadBinary(void)
{
    NiTimeController_LoadBinary();
    return;
}
}   // namespace f4m_141c1b600

// @f4 0x141c1b600
// NiInterpController::LinkObject   niinterpcontroller.cpp:140
namespace f4m_141c1b610 {
void NiTimeController_LinkObject();

void NiInterpController_LinkObject(void)
{
    NiTimeController_LinkObject();
    return;
}
}   // namespace f4m_141c1b610

// @f4 0x141c1b610
// NiInterpController::RegisterStreamables   niinterpcontroller.cpp:145
namespace f4m_141c1b620 {
void NiTimeController_RegisterStreamables();

void NiInterpController_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c1b620

// @f4 0x141c1b620
// NiInterpController::SaveBinary   niinterpcontroller.cpp:150
namespace f4m_141c1b630 {
void NiTimeController_SaveBinary();

void NiInterpController_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}
}   // namespace f4m_141c1b630

// @f4 0x141c1b630
// NiInterpController::IsEqual   niinterpcontroller.cpp:155
namespace f4m_141c1b640 {
void NiTimeController_IsEqual();

void NiInterpController_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}
}   // namespace f4m_141c1b640

// @f4 0x141c1b640
// NiInterpController::ResetTimeExtrema   niinterpcontroller.cpp:41
namespace f4m_141c1b650 {
// Resets the controller's key time range to zero, unless a controller manager controls it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    uint32_t refCount;   // 008
};

// CommonLibF4 NiFlags.h's flag holder, with a bit test of our own.
template <class Integral, class Owner>
class NiTFlags
{
public:
    bool IsSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    Integral flags;
};

class NiObjectNET;

// src: RTTI (NiTimeController); fields after CommonLibF4 NiTimeController.h and NiFlags.h; the flag bit as the NIF format
// names it (src: nif.xml (NifTools), TimeControllerFlags: Manager Controlled, bit 5)
class NiTimeController : public NiObject
{
public:
    enum
    {
        kManagerControlled = 5
    };

    NiTFlags<uint16_t, NiTimeController> flags;   // 010
    unsigned char unknown012[0xA];
    float loKeyTime;    // 01C
    float hiKeyTime;    // 020
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiTimeController
{
public:
    void NiInterpController_ResetTimeExtrema();
};

void NiInterpController::NiInterpController_ResetTimeExtrema()
{
    if (!flags.IsSet(kManagerControlled))
    {
        loKeyTime = 0.0f;
        hiKeyTime = 0.0f;
    }
}
}   // namespace f4m_141c1b650

// @f4 0x141c1b660
// NiInterpController::GetCtlrID   niinterpcontroller.cpp:36
namespace f4m_141c1b670 {
// NiMultiTargetTransformController is not in the shared headers yet;
// declare only what virtual slot 57 needs.
class NiMultiTargetTransformController {
public:
    virtual int NiInterpController_GetCtlrID();
};

// Virtual slot 57: unconditionally reports zero.
int NiMultiTargetTransformController::NiInterpController_GetCtlrID()
{
    return 0;
}
}   // namespace f4m_141c1b670

// @f4 0x141c1b670
// NiInterpController::GuaranteeTimeRange   niinterpcontroller.cpp:54
namespace f4m_141c1b680 {
class NiNode;
class BSGeometry;
class NiTimeController;

// Run-time type information: a name and the base class's record.  src: PC_PDB_2019 (class and member names)
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PC_PDB_2019 (class name).  Reasoned: GetRTTI slot 2, the node and geometry casts at slots 4 and 8.
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class and member names)
inline bool NiIsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
{
    if (!pkObject) {
        return false;
    }
    const NiRTTI* pkObjRTTI = pkObject->GetRTTI();
    while (pkObjRTTI) {
        if (pkObjRTTI == pkRTTI) {
            return true;
        }
        pkObjRTTI = pkObjRTTI->GetBaseRTTI();
    }
    return false;
}

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class and member names)
class NiObjectNET : public NiObject {
public:
    NiTimeController* GetControllers() const { return m_spControllers; }

    void* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    void* pExtra;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiObjectNET {
};

// src: PC_PDB_2019 (class name)
class NiProperty : public NiObjectNET {
};

// src: PC_PDB_2019 (class and member names)
class NiTimeController : public NiObject {
public:
    NiTimeController* GetNext() const { return m_spNext; }

    uint8_t unk10[0x40 - 0x10];
    NiPointer<NiTimeController> m_spNext;
};

// NiInterpController::ms_RTTI (unnamed data)
extern const NiRTTI NiInterpController_ms_RTTI;

// src: PC_PDB_2019 (class and member names)
class NiInterpController : public NiTimeController {
public:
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
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction60();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);   // slot 61

    static void GuaranteeTimeRange(NiAVObject* pkObject, float fStartTime, float fEndTime);
};

// src: PC_PDB_2019 (class name).  Reasoned: the two property pointers at +0x130.
class BSGeometry : public NiAVObject {
public:
    uint8_t unk28[0x130 - 0x28];
    NiPointer<NiProperty> m_spProperties[2];
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

// src: PC_PDB_2019 (class and member names)
class NiNode : public NiAVObject {
public:
    uint8_t unk28[0x120 - 0x28];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

// src: PC_PDB_2019 0x141c1b680
void NiInterpController::GuaranteeTimeRange(NiAVObject* pkObject, float fStartTime, float fEndTime)
{
    for (NiTimeController* pkControl = pkObject->GetControllers(); pkControl; pkControl = pkControl->GetNext()) {
        NiInterpController* pkInterpCtlr =
            NiIsKindOf(&NiInterpController_ms_RTTI, pkControl) ? static_cast<NiInterpController*>(pkControl) : nullptr;
        if (pkInterpCtlr) {
            pkInterpCtlr->GuaranteeTimeRange(fStartTime, fEndTime);
        }
    }

    BSGeometry* pkGeometry = pkObject->IsGeometry();
    if (pkGeometry) {
        for (int i = 0; i < 2; ++i) {
            NiProperty* pkProperty = pkGeometry->m_spProperties[i];
            if (pkProperty) {
                for (NiTimeController* pkControl = pkProperty->GetControllers(); pkControl;
                     pkControl = pkControl->GetNext()) {
                    NiInterpController* pkInterpCtlr =
                        NiIsKindOf(&NiInterpController_ms_RTTI, pkControl) ? static_cast<NiInterpController*>(pkControl) : nullptr;
                    if (pkInterpCtlr) {
                        pkInterpCtlr->GuaranteeTimeRange(fStartTime, fEndTime);
                    }
                }
            }
        }
    }

    NiNode* pkNode = pkObject->IsNode();
    if (pkNode) {
        for (unsigned int i = 0; i < pkNode->m_kChildren.GetSize(); i++) {
            NiAVObject* pkChild = pkNode->m_kChildren.GetAt(i);
            if (pkChild) {
                GuaranteeTimeRange(pkChild, fStartTime, fEndTime);
            }
        }
    }
}
}   // namespace f4m_141c1b680

// @f4 0x141c1b810
// NiInterpController::NiInterpController   niinterpcontroller.cpp:31
namespace f4m_141c1b820 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned short u10;
};

extern void* DAT_142e1cc38[];
void NiTimeController_ctor();

Object* NiInterpController_ctor(Object* apThis)
{
	NiTimeController_ctor();
	apThis->pVtable = DAT_142e1cc38;
	apThis->u10 = apThis->u10 & 0xffdf;
	return apThis;
}
}   // namespace f4m_141c1b820

// @f4 0x141c1b840
// NiInterpController::`scalar deleting destructor'
namespace f4m_141c1b850 {
// NiInterpController::`scalar deleting destructor'  // src: RTTI (NiInterpController vtable slot 0)
// Destroys the controller and, when the low flag bit is set, returns its
// memory to the shared memory manager pool.

struct NiInterpController;

void NiTimeController_dtor(NiInterpController* self);
void MemoryManager_UpdateInitState(void* manager, unsigned int* initFence);
void MemoryManager_Deallocate(void* manager, void* block, bool freeMemory);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void* NiInterpController_scalar_deleting_destructor(NiInterpController* self, unsigned int flags)
{
    NiTimeController_dtor(self);

    if ((flags & 1) != 0)
    {
        // The pool must be fully initialized before it can take a block back.
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_141c1b850

// @f4 0x141c1b8b0
// NiInterpController::GetRTTI   niinterpcontroller.h:30
namespace f4m_141c1b8c0 {
struct NiRTTI;
extern const NiRTTI NiInterpController_ms_RTTI;

class NiInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiInterpController::GetRTTI() const
{
    return &NiInterpController_ms_RTTI;
}
}   // namespace f4m_141c1b8c0

// @f4 0x141c1b8c0
// BSGeometry::QProperty   bsgeometry.h:119
namespace f4m_141c1b8d0 {
unsigned __int64 BSGeometry_QProperty(const unsigned __int64* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 38];
}
}   // namespace f4m_141c1b8d0

// @f4 0x142af08b0
// `dynamic initializer for 'NiInterpController::ms_RTTI''   niinterpcontroller.cpp:24
namespace f4m_142af08c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiInterpController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiInterpController type by name.  src: STRING "NiInterpController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiInterpController_ms_RTTI, "NiInterpController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142af08c0
