#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d83ec0
// bhkPhysicsSystem::ChangeWorld   bhkphysicssystem.cpp:248
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d83ed0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class bhkWorld;

class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
public:
    unsigned char pad10[0x6C0];
    bhkWorld* pBhkWorld;

    bhkWorld* GetBhkWorld() const { return pBhkWorld; }
};

class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    unsigned char pad10[0x08];
    hknpWorld* m_world;

    void removeFromWorld();
};

class bhkWorld : public NiRefObject
{
public:
    unsigned char pad10[0x50];
    hkRefPtr<hknpBSWorld> spWorldNP;

    void RemovePhysicsSystem(hknpPhysicsSystem& arSystem);
};

class bhkPhysicsSystem : public NiRefObject
{
public:
    bool CreateInstance(bhkWorld& arWorld, const hkTransformf& arInitialTransf);
    bool ChangeWorld(bhkWorld& arWorld, const hkTransformf& arInitialTransf);

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d83ed0
bool bhkPhysicsSystem::ChangeWorld(bhkWorld& arWorld, const hkTransformf& arInitialTransf)
{
    bool bChanged = false;
    if (spSystemInstance)
    {
        hknpWorld* pOldNPWorld = spSystemInstance->m_world;
        if (pOldNPWorld != arWorld.spWorldNP)
        {
            bhkWorld* pOldWorld = pOldNPWorld ? static_cast<hknpBSWorld*>(pOldNPWorld)->GetBhkWorld() : 0;
            if (pOldWorld)
                pOldWorld->RemovePhysicsSystem(*spSystemInstance);
            else
                spSystemInstance->removeFromWorld();

            spSystemInstance = 0;
            CreateInstance(arWorld, arInitialTransf);
            bChanged = true;
        }
    }
    return bChanged;
}
}   // namespace f4m_141d83ed0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
