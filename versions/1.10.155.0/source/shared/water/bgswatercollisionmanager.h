#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class BSTArrayHeapAllocator;
class TESWaterForm;
class bhkNPCollisionObject;
class bhkWorld;
class hknpBSWorld;
struct hknpBodyId;
struct hknpEvent;
struct hknpEventHandlerInput;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace BGSWaterCollisionManager { class BGSWaterUpdateI; class RefInWater; }
namespace BSCurrent { class ActionArray; }

namespace BGSWaterCollisionManager {

class BGSWaterUpdateI : public BSIntrusiveRefCounted {
public:
    enum Flags {
        Disabled = 1,
    };
    virtual ~BGSWaterUpdateI();
    virtual float GetWaterHeight() const = 0;
    virtual void RefreshCameraInWater();
    virtual bool IsEnabled() const;
#ifdef BETAVERSION
    virtual const char * QName() const = 0;
#endif
protected:
    virtual void Update(float afDeltaTime);
    virtual void ResetAllWaterRefData() const;
    virtual bool GetIsSwimmable() const;
public:
    BGSWaterUpdateI(bhkNPCollisionObject * apColObj);
    BGSWaterUpdateI();
    BGSWaterCollisionManager::BGSWaterUpdateI *QNext() const { return pNext; }
    void SetCurrent(BSCurrent::ActionArray * apCurrents);
    TESWaterForm *QWaterType() const { return pWaterType; }
    void SetWaterType(TESWaterForm *apType) { pWaterType = apType; }
    void SetDisabled(bool abDisabled);
    bool QDisabled() const { return uiFlags & 1; }
    void RemoveFromList();
    void onTriggerEvent(const hknpEventHandlerInput & arInput, const hknpEvent & arEvent);
    static void SetAllEnabled(bool abEnabled);
    static void UpdateAll(float afDeltaTime);
    static void UpdateCameraInWater();
protected:
    void AddToList();
    bool Add(hknpBodyId aBodyId, hknpBSWorld * apPhysicsWorld);
    bool Remove(hknpBodyId aBodyId, hknpBSWorld * apPhysicsWorld);
    static BGSWaterCollisionManager::BGSWaterUpdateI * pHead;
    unsigned int uiFlags;  // 0xc
    BSTArray<BGSWaterCollisionManager::RefInWater *, BSTArrayHeapAllocator> ObjectA;  // 0x10
    BGSWaterCollisionManager::BGSWaterUpdateI * pNext;  // 0x28
    TESWaterForm * pWaterType;  // 0x30
    BSCurrent::ActionArray * pCurrents;  // 0x38
    NiPointer<bhkNPCollisionObject> spColObj;  // 0x40
    BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> RemovePostUpdate;  // 0x48
};

class bhkPlaceableWater : public BGSWaterCollisionManager::BGSWaterUpdateI {
public:
    bhkPlaceableWater(bhkNPCollisionObject * apColObj);
    virtual ~bhkPlaceableWater();
    virtual float GetWaterHeight() const;
    virtual void RefreshCameraInWater();
#ifdef BETAVERSION
    virtual const char * QName() const;
#endif
};

class bhkWaterfall : public BGSWaterCollisionManager::BGSWaterUpdateI {
public:
    bhkWaterfall(bhkNPCollisionObject * apColObj);
    bhkWaterfall();
    virtual ~bhkWaterfall();
    virtual float GetWaterHeight() const;
    virtual void Update(float afDeltaTime);
#ifdef BETAVERSION
    virtual const char * QName() const;
#endif
protected:
    virtual void ResetAllWaterRefData() const;
    virtual bool GetIsSwimmable() const;
};

class AutoWater : public BGSWaterCollisionManager::BGSWaterUpdateI {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    AutoWater(const hkAabb & arAabb, bhkWorld & arPhysicsWorld);
    AutoWater();
    virtual ~AutoWater();
    virtual float GetWaterHeight() const;
    virtual bool IsEnabled() const;
#ifdef BETAVERSION
    virtual const char * QName() const;
#endif
    const hkAabb &QAabb() const { return Aabb; }
private:
    hkAabb Aabb;  // 0x80
};

}  // namespace BGSWaterCollisionManager
