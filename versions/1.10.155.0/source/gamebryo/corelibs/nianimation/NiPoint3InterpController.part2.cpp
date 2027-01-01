#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c56190
// NiPoint3InterpController::CreatePoseInterpolator   nipoint3interpcontroller.cpp:32
namespace f4m_141c561a0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct NiPoint3 {
    __forceinline NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    __forceinline NiPoint3() {}

    float x;
    float y;
    float z;
};

class PositionedObject {
public:
    PositionedObject* NiPoint3Interpolator_ctor(NiPoint3 position);
};

__forceinline PositionedObject* NewPositionedObject(const NiPoint3& position) {
    void* memory = GetMemoryManager()->Allocate(0x38, 0, false);
    return memory ? static_cast<PositionedObject*>(memory)->NiPoint3Interpolator_ctor(position) : 0;
}

class Source {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual NiPoint3 GetPosition() const;

    PositionedObject* NiPoint3InterpController_CreatePoseInterpolator() const;
};

// Creates an object at this source's position.
PositionedObject* Source::NiPoint3InterpController_CreatePoseInterpolator() const {
    NiPoint3 position = GetPosition();
    return NewPositionedObject(position);
}
}   // namespace f4m_141c561a0

// @f4 0x141c56220
// NiPoint3InterpController::SynchronizePoseInterpolator   nipoint3interpcontroller.cpp:42
namespace f4m_141c56230 {
// src: PC_PDB_2019 0x141c56230 (function name)
// src: PDB 1.10.155 (class, method, parameter and local names, layouts, virtual slots)

// src: PDB 1.10.155 (members, GetBaseRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (virtual slots 0 to 2, IsKindOf and DynamicCast with their parameters); an object is of a kind
// when its class or one of its bases has that RTTI
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
        {
            if (rtti == pkRTTI)
            {
                return true;
            }
        }
        return false;
    }

    NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        return IsKindOf(pkRTTI) ? const_cast<NiObject*>(this) : 0;
    }

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
        {
            return 0;
        }
        return pkObject->DynamicCast(pkRTTI);
    }
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// NiPoint3Interpolator::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI NiPoint3Interpolator_ms_RTTI;

// src: PDB 1.10.155 (base, SetPoseValue and its parameter)
class NiPoint3Interpolator : public NiInterpolator
{
public:
    void SetPoseValue(NiPoint3 kPoseValue);
};

// src: PDB 1.10.155 (base, slot 64 GetTargetPoint3Value, SynchronizePoseInterpolator and its parameters); the slots this
// function does not call are named by their vtable offsets
class NiPoint3InterpController : public NiObject
{
public:
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void GetTargetPoint3Value(NiPoint3& kValue);

    void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// Sets the pose of the point interpolator pkInterp to the controller's present target value.
void NiPoint3InterpController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex)
{
    NiPoint3Interpolator* point3Interpolator =
        static_cast<NiPoint3Interpolator*>(NiObject::DynamicCast(&NiPoint3Interpolator_ms_RTTI, pkInterp));

    NiPoint3 kValue;
    GetTargetPoint3Value(kValue);
    point3Interpolator->SetPoseValue(kValue);
}
}   // namespace f4m_141c56230

// @f4 0x142af2320
// `dynamic initializer for 'NiPoint3InterpController::ms_RTTI''   nipoint3interpcontroller.cpp:23
namespace f4m_142af2330 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPoint3InterpController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPoint3InterpController type by name.  src: STRING "NiPoint3InterpController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPoint3InterpController_ms_RTTI, "NiPoint3InterpController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace f4m_142af2330
