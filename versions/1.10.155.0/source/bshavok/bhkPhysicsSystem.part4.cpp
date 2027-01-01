#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"

// @f4 0x141d839d0
// bhkPhysicsSystem::CopyMembers   bhkphysicssystem.cpp:400
namespace f4m_141d839e0 {
class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpPhysicsSystem;

struct NiCloningProcess
{
    unsigned char m_kCloneMap[48];
    unsigned char m_kProcessMap[48];
    int m_eCopyType;
    char m_cAppendChar;
    char padding[3];
    NiPoint3 Scale;
};

class bhkPhysicsSystem
{
public:
    unsigned char NiObjectBase[16];
    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;

    void CopyMembers(bhkPhysicsSystem* apDest, NiCloningProcess& arCloning);
};

extern "C" {
extern const float DAT_142c48d60;
void NiObject_CopyMembers(void* source, void* destination, NiCloningProcess* cloning);
hknpPhysicsSystemData* hknpPhysicsSystemData_ctor(hknpPhysicsSystemData* data);
hknpPhysicsSystemData* ScaleSystem(hknpPhysicsSystemData* destination, hknpPhysicsSystemData* source, const __m128* scale);
}

// src: PC_PDB_2019 0x141d839e0
void bhkPhysicsSystem::CopyMembers(bhkPhysicsSystem* apDest, NiCloningProcess& arCloning)
{
    NiObject_CopyMembers(this, apDest, &arCloning);

    float scale = arCloning.Scale.x;
    if (scale == DAT_142c48d60 || this->spSystemData.val() == nullptr)
    {
        apDest->spSystemData = this->spSystemData;
    }
    else
    {
        hknpPhysicsSystemData* newData = static_cast<hknpPhysicsSystemData*>(hkMemoryRouter::getInstance().heap().blockAlloc(120));
        if (newData != nullptr)
        {
            newData = hknpPhysicsSystemData_ctor(newData);
        }

        __m128 scaleVector = _mm_shuffle_ps(_mm_load_ss(&scale), _mm_load_ss(&scale), 0);
        newData = ScaleSystem(newData, this->spSystemData.val(), &scaleVector);
        apDest->spSystemData.setAndDontIncrementRefCount(newData);
    }
}
}   // namespace f4m_141d839e0
