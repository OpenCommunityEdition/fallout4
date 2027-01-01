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
