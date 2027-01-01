#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <cstdint>
#include <float.h>
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonImplicit.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <xlocale>

// @f4 0x1424c1f40
// BSPathingRequest::BSPathingRequest   bspathingrequest.cpp:140
namespace f4m_1424c1f50 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

class BSPathingLocation {
public:
  BSPathingLocation() throw();
  NiPoint3 Location;
  const void *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
  void ClearClientData() throw() { uiClientData &= ~3; }
};

class BSPathingStart {
public:
  BSPathingStart() throw() : Tangent(FLT_MAX) { Location.ClearClientData(); }
  BSPathingLocation Location;
  float Tangent;
};

class BSPathingGoal {
public:
  BSPathingGoal() throw()
      : TargetPoint(NiPoint3_ZERO), fTargetAngleTolerance(FLT_MAX), fZDelta(FLT_MAX),
        fGoalRadius(FLT_MAX), fNormalizedSpeedAtGoal(0) {
    Location.uiClientData = 0;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta;
  float fGoalRadius;
  float fNormalizedSpeedAtGoal;
};

class AvoidNodeArray;
class BSPathingLockData;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pObject(0) {}
  T *pObject;
};

class BSPathingRestrictions {
public:
  BSPathingRestrictions() throw() : AreaCenter(NiPoint3_INFINITY_POINT3), fAreaRadius(FLT_MAX) {}
  BSTSmartPointer<AvoidNodeArray> spAvoidNodeArray;
  NiPoint3 AreaCenter;
  float fAreaRadius;
};

class BSPathingSearchParameters {
public:
  BSPathingSearchParameters() throw();
  float fPreferredCostFactor;
  float fTangentSmoothingFactor;
  unsigned short uiRetryCount;
  unsigned short uiFlags;
  void AddFlags(unsigned short ausFlags) throw() { uiFlags |= ausFlags; }
};

class BSPathingActorAttributes {
public:
  BSPathingActorAttributes() throw()
      : fRadius(FLT_MAX), fHeight(FLT_MAX), fFloatHeight(0), uiData(4),
        ucTraversalFlags(3) {}
  void SetFlag(unsigned auiFlag, bool abSet) throw() {
    if (abSet)
      uiData |= auiFlag;
    else
      uiData &= ~auiFlag;
  }
  void SetRadius(float afRadius) throw() { fRadius = afRadius; }
  void SetHeight(float afHeight) throw() { fHeight = afHeight; }
  void AddTraversalFlags(unsigned char aucFlags) throw() { ucTraversalFlags |= aucFlags; }
  float fRadius;
  float fHeight;
  float fFloatHeight;
  BSTSmartPointer<BSPathingLockData> spLockData;
  unsigned uiData;
  unsigned char ucTraversalFlags;
};

class MovementActorAvoidanceParameters {
public:
  MovementActorAvoidanceParameters() throw();
  void *pAvoidanceData[4];
};

class MeanderSettingsData {
public:
  MeanderSettingsData() throw() : eMeanderType(0) {}
  unsigned eMeanderType;
  float fMeanderValues[5];
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
template <class T> class BSTArray {
public:
  BSTArray() throw() {
    BSTArrayHeapAllocator_ctor(&block);
    BSTArrayBase_ctor(&count);
  }
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
};

class IMovementParameters;

class BSIntrusiveRefCounted {
public:
  BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
  long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  BSPathingRequest();
  virtual ~BSPathingRequest();
  BSPathingStart Start;
  BSPathingGoal Goal;
  BSPathingRestrictions Restrictions;
  BSPathingSearchParameters SearchParameters;
  BSPathingActorAttributes ActorAttributes;
  MovementActorAvoidanceParameters ActorAvoidanceParameters;
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  MeanderSettingsData MeanderSettings;
  BSTArray<BSPathingStart> OptionalStartArray;
  bool bShouldMotionCorrectStartIdle;
  bool bRequiresPathStartIdle;
  bool bDisablePathEndIdle;
};

// src: PC_PDB_2019 0x1424c1f50
BSPathingRequest::BSPathingRequest()
    : bShouldMotionCorrectStartIdle(true), bRequiresPathStartIdle(false), bDisablePathEndIdle(false) {
  Goal.fGoalRadius = 35.0f;
  Goal.fZDelta = 180.0f;
  ActorAttributes.SetFlag(2, false);
  ActorAttributes.SetFlag(1, true);
  ActorAttributes.SetRadius(35.0f);
  ActorAttributes.SetHeight(128.0f);
  ActorAttributes.AddTraversalFlags(3);
  SearchParameters.AddFlags(9);
  ActorAttributes.SetFlag(0x400, true);
}
}   // namespace f4m_1424c1f50

// @f4 0x1424c2100
// BSPathingRequest::~BSPathingRequest   bspathingrequest.cpp:176
namespace f4m_1424c2110 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct BSPathingRequest;
struct Object2_1424c2110;
struct Object3_1424c2110;
struct Object4_1424c2110;

struct BSPathingRequest
{
    ~BSPathingRequest();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x47];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3f];
    void* m98; // +0x98
    uint8_t pada0[0x30];
    Object4_1424c2110* md0; // +0xd0
    uint8_t padd8[0x8];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x1f];
    Object3_1424c2110* m100; // +0x100
    uint8_t pad108[0x18];
    unsigned char m120; // +0x120
};

struct Object2_1424c2110
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3_1424c2110
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object4_1424c2110
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern unsigned char DAT_14302e5c8[];
void* BSTArrayRefCounted_DecRefCount(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2_1424c2110*);
void* BSTArrayHeapAllocator_dtor(Object2_1424c2110*);
void* BSPathingLocation_dtor(void*);
void* MovementActorAvoidanceParameters_dtor(void*);

// src: PC_PDB_2019 0x1424c2110
BSPathingRequest::~BSPathingRequest()
{
    this->m0 = DAT_14302e5c8;
    Object2_1424c2110* sub = (Object2_1424c2110*)&this->m120;
    void* value9 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            int value2 = sub->m10;
            void* value3 = sub->m0;
            void* cur = value3;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                BSPathingLocation_dtor(cur);
                cur = (uint8_t*)cur + 0x38;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value9 = value7;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    if (this->m100 != 0)
    {
        Object3_1424c2110* value12 = this->m100;
        if (_InterlockedDecrement((long*)&this->m100->m8) == 0)
        {
            value12->vf0(1);
        }
    }
    MovementActorAvoidanceParameters_dtor(&this->me0);
    if (this->md0 != 0)
    {
        Object4_1424c2110* value15 = this->md0;
        if (_InterlockedDecrement((long*)&this->md0->m8) == 0)
        {
            value15->vf0(1);
        }
    }
    if (this->m98 != 0)
    {
        BSTArrayRefCounted_DecRefCount(this->m98);
    }
    BSPathingLocation_dtor(&this->m58);
    BSPathingLocation_dtor(&this->m10);
}
}   // namespace f4m_1424c2110

// @f4 0x1424c2200
// BSPathingRequest::InitSDM   bspathingrequest.cpp:126
namespace f4m_1424c2210 {
// Does nothing (an empty override or callback).
void BSPathingRequest_InitSDM()
{
}
}   // namespace f4m_1424c2210

// @f4 0x1424c2210
// BSPathingRequest::KillSDM   bspathingrequest.cpp:129
namespace f4m_1424c2220 {
// Does nothing (an empty override or callback).
void BSPathingRequest_KillSDM()
{
}
}   // namespace f4m_1424c2220

// @f4 0x1424c2220
// BSPathingRequest::GetType   bspathingrequest.cpp:205
namespace f4m_1424c2230 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingRequest_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "BSPathingRequest", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1424c2230

// @f4 0x1424c2260
// BSPathingRequest::GetClassType   bspathingrequest.cpp:212
namespace f4m_1424c2270 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingRequest_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "BSPathingRequest", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1424c2270

// @f4 0x1424c22a0
// BSPathingRequest::CopyTo   bspathingrequest.cpp:181
namespace f4m_1424c22b0 {
class BSPathingLocation {
public:
  NiPoint3 Location;
  const void *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
  BSPathingLocation &operator=(const BSPathingLocation &arLoc);
};

class BSPathingStart {
public:
  BSPathingLocation StartLocation;
  float fStartDirection;
};

class BSPathingGoal {
public:
  NiPoint3 GoalPoint;
  float fGoalDirection;
  BSPathingLocation GoalLocation;
  float fGoalRadius;
  float fGoalHeight;
  unsigned uiGoalFlags;
  BSPathingGoal &operator=(const BSPathingGoal &arGoal) {
    GoalLocation = arGoal.GoalLocation;
    fGoalRadius = arGoal.fGoalRadius;
    fGoalHeight = arGoal.fGoalHeight;
    GoalPoint = arGoal.GoalPoint;
    fGoalDirection = arGoal.fGoalDirection;
    uiGoalFlags = arGoal.uiGoalFlags;
    return *this;
  }
};

class BSPathingAvoidNode;
template <class T, class Allocator> class BSTArrayRefCounted {
public:
  char arrayData[0x18];
  volatile long iRefCount;
  void IncRefCount() { _InterlockedIncrement(&iRefCount); }
  void DecRefCount();
};
typedef BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> AvoidNodeArray;

template <class T> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer &operator=(const BSTSmartPointer &arRhs) {
    T *pOld = pObject;
    T *pNew = arRhs.pObject;
    if (pOld != pNew) {
      if (pNew)
        pNew->IncRefCount();
      pObject = pNew;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  BSTSmartPointer &operator=(T *apRhs) {
    T *pOld = pObject;
    if (apRhs != pOld) {
      if (apRhs)
        apRhs->IncRefCount();
      pObject = apRhs;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *get() const { return pObject; }
};

class BSPathingRestrictions {
public:
  BSTSmartPointer<AvoidNodeArray> spAvoidNodeArray;
  float fRestrictionValues[4];
};

class BSPathingSearchParameters {
public:
  float fSearchValues[2];
  unsigned short usSearchLimitA;
  unsigned short usSearchLimitB;
  BSPathingSearchParameters &operator=(const BSPathingSearchParameters &arRhs) {
    fSearchValues[0] = arRhs.fSearchValues[0];
    fSearchValues[1] = arRhs.fSearchValues[1];
    usSearchLimitA = arRhs.usSearchLimitA;
    usSearchLimitB = arRhs.usSearchLimitB;
    return *this;
  }

};

class BSPathingActorAttributes {
public:
  void *pAttributeData[4];
  const BSPathingActorAttributes &operator=(const BSPathingActorAttributes &arAttributes);
};

class MovementActorAvoidanceParameters {
public:
  void *pAvoidanceData[4];
  void CopyTo(MovementActorAvoidanceParameters &arOther) const;
};

class BSIntrusiveRefCounted {
public:
  volatile long uiRefCount;
};

class IMovementParameters {
public:
  virtual ~IMovementParameters();
  BSIntrusiveRefCounted kRefCount;
  void IncRefCount() { _InterlockedIncrement(&kRefCount.uiRefCount); }
  void DecRefCount() {
    if (_InterlockedDecrement(&kRefCount.uiRefCount) == 0)
      delete this;
  }
};

extern bool BSTArray_CopyTo(const void *self, void *arDestArray);

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  BSIntrusiveRefCounted kRefCount;
  BSPathingStart Start;
  BSPathingGoal Goal;
  BSPathingRestrictions Restrictions;
  BSPathingSearchParameters SearchParameters;
  BSPathingActorAttributes ActorAttributes;
  MovementActorAvoidanceParameters ActorAvoidanceParameters;
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  void *MeanderSettings[3];
  void *OptionalStartArray[3];
  bool bShouldMotionCorrectStartIdle;
  bool bRequiresPathStartIdle;
  bool bDisablePathEndIdle;
  virtual void CopyTo(BSPathingRequest *apDest) const;
};

// src: PC_PDB_2019 0x1424c22b0
void BSPathingRequest::CopyTo(BSPathingRequest *apDest) const {
  if (apDest) {
    apDest->Start = Start;
    apDest->Goal = Goal;
    apDest->Restrictions = Restrictions;
    apDest->SearchParameters = SearchParameters;
    apDest->ActorAttributes = ActorAttributes;
    ActorAvoidanceParameters.CopyTo(apDest->ActorAvoidanceParameters);
    apDest->spDefaultParameters = spDefaultParameters.get();
    BSTArray_CopyTo(OptionalStartArray, apDest->OptionalStartArray);
    apDest->bShouldMotionCorrectStartIdle = bShouldMotionCorrectStartIdle;
    apDest->bRequiresPathStartIdle = bRequiresPathStartIdle;
    apDest->bDisablePathEndIdle = bDisablePathEndIdle;
  }
}
}   // namespace f4m_1424c22b0

// @f4 0x1424c2470
// BSPathingRequest::Write   bspathingrequest.cpp:223
namespace f4m_1424c2480 {
class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite {
public:
    virtual bool WriteFixedString(const BSFixedString&) = 0;
    virtual bool WriteFloat(float) = 0;
    virtual bool WriteUnsigned64(uint64_t) = 0;
    virtual bool WriteSigned64(int64_t) = 0;
    virtual bool WriteUnsigned32(unsigned int) = 0;
    virtual bool WriteSigned32(int) = 0;
    virtual bool WriteUnsigned16(unsigned short) = 0;
    virtual bool WriteSigned16(short) = 0;
    virtual bool WriteUnsigned8(unsigned char) = 0;
    virtual bool WriteSigned8(char) = 0;
    virtual bool WriteBool(bool) = 0;
};

struct BSIntrusiveRefCounted {
    uint32_t refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
    NiPoint3 position;
    const BSNavmeshInfo* navmeshInfo;
    const BSTArray<const BSNavmeshInfo*>* navmeshInfos;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangleIndex;
    uint8_t flags;
    uint8_t userData;
};

class BSPathingStart {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    BSPathingLocation location;
    float angle;
};

class BSPathingGoal {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    NiPoint3 faceTarget;
    float facingTolerance;
    BSPathingLocation location;
    float angleTolerance;
    float radius;
    float endSpeed;
};

class BSPathingAvoidNodeArray;
class BSPathingRestrictions {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodes;
    NiPoint3 center;
    float radius;
};

class BSPathingSearchParameters {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    float preferredFactor;
    float tangentSmoothingFactor;
    uint16_t retryCount;
    uint16_t flags;
};

class BSPathingLockData;
class BSPathingActorAttributes {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    float radius;
    float height;
    float floatHeight;
    BSTSmartPointer<BSPathingLockData> lockData;
    uint32_t flags;
    uint8_t traversalFlags;
};

class MovementActorAvoidanceParameters {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4> > actorIDs;
    unsigned int avoidanceMode;
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters();
    virtual float GetStartSpeed() const = 0;
    virtual float GetDeceleration() const = 0;
    virtual float GetAcceleration() const = 0;
    virtual float GetTurnSpeed() const = 0;
    virtual void GetMovementSpeeds(NiPoint3& speeds) const = 0;
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite& stream) const = 0;
    virtual void Read(BSPathingStreamRead& stream) = 0;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);

private:
    BSPathingStart start;
    BSPathingGoal goal;
    BSPathingRestrictions restrictions;
    BSPathingSearchParameters search;
    BSPathingActorAttributes actor;
    MovementActorAvoidanceParameters avoidance;
    BSTSmartPointer<IMovementParameters> movementParameters;
    uint32_t requestState;
    unsigned char unmodeledState[0x14];
    BSTArray<BSPathingStart> optionalStarts;
    bool useStartIdleCorrection;
    bool straightLinePath;
    bool useEndSpeed;
};

// src: PC_PDB_2019 0x1424c2480
void BSPathingRequest::Write(BSPathingStreamWrite& stream) const
{
    start.Write(stream);
    goal.Write(stream);
    restrictions.Write(stream);
    search.Write(stream);
    actor.Write(stream);
    if (movementParameters) {
        const unsigned int type = movementParameters->GetType();
        stream.WriteUnsigned32(type);
        movementParameters->Write(stream);
    } else {
        stream.WriteUnsigned32(0);
    }
    avoidance.Write(stream);
    const unsigned int count = optionalStarts.size;
    stream.WriteUnsigned32(count);
    for (unsigned int index = 0; index < count; ++index)
        optionalStarts[index].Write(stream);
    stream.WriteBool(useStartIdleCorrection);
    stream.WriteBool(straightLinePath);
    stream.WriteBool(useEndSpeed);
}
}   // namespace f4m_1424c2480

// @f4 0x1424c25a0
// BSPathingRequest::Read   bspathingrequest.cpp:246
namespace f4m_1424c25b0 {
// src: PC_PDB_2019 0x1424c25b0

class BSPathingStreamRead {
public:
    virtual void ReadU8(unsigned char& value) = 0;
    virtual void ReadU16(unsigned short& value) = 0;
    virtual void ReadU32(unsigned int& value) = 0;
    virtual void ReadI64(long long& value) = 0;
    virtual void ReadU32At4(uint32_t& value) = 0;
    virtual void ReadF32(float& value) = 0;
    virtual void ReadF64(double& value) = 0;
    virtual void ReadText() = 0;
    virtual void Align() = 0;
    virtual void Skip() = 0;
    virtual void ReadBool(bool& value) = 0;
};

struct BSPathingStart {
    unsigned char data[0x38];
};

struct BSPathingGoal {
    unsigned char data[0x50];
};

struct BSPathingRestrictions {
    unsigned char data[0x18];
};

struct BSPathingSearchParameters {
    unsigned char data[0x10];
};

struct BSPathingActorAttributes {
    unsigned char data[0x20];
};

struct MovementActorAvoidanceParameters {
    unsigned char data[0x20];
};

struct MeanderSettingsData {
    unsigned char data[0x18];
};

struct IMovementParameters {
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class P>
class BSTSmartPointer {
    void* ptr;
};

template <class T, class A>
class BSTArray {
public:
    T* data;
    uint32_t capacity;
    uint32_t size;
    uint64_t reserved;
    uint32_t Add();
};

class BSPathingRequest {
public:
    unsigned char refCountBase[0x10];
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

void BSPathingStart_Read(BSPathingStart& start, BSPathingStreamRead& stream);
void BSPathingGoal_Read(BSPathingGoal& goal, BSPathingStreamRead& stream);
void BSPathingRestrictions_Read(BSPathingRestrictions& restrictions, BSPathingStreamRead& stream);
void BSPathingSearchParameters_Read(BSPathingSearchParameters& parameters, BSPathingStreamRead& stream);
void BSPathingActorAttributes_Read(BSPathingActorAttributes& attributes, BSPathingStreamRead& stream);
void BSTPathingFactoryManager_Read(BSPathingStreamRead& stream, BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& params);
void MovementActorAvoidanceParameters_Read(MovementActorAvoidanceParameters& parameters, BSPathingStreamRead& stream);
uint32_t BSTArray_Add(BSTArray<BSPathingStart, BSTArrayHeapAllocator>& array);

void BSPathingRequest_Read(BSPathingRequest* pThis, BSPathingStreamRead& arStream)
{
    BSPathingStart_Read(pThis->Start, arStream);
    BSPathingGoal_Read(pThis->Goal, arStream);
    BSPathingRestrictions_Read(pThis->Restrictions, arStream);
    BSPathingSearchParameters_Read(pThis->SearchParameters, arStream);
    BSPathingActorAttributes_Read(pThis->ActorAttributes, arStream);
    BSTPathingFactoryManager_Read(arStream, pThis->spDefaultParameters);
    MovementActorAvoidanceParameters_Read(pThis->ActorAvoidanceParameters, arStream);

    uint32_t inumOptionalStarts = 0;
    arStream.ReadU32At4(inumOptionalStarts);
    for (uint32_t i = 0; i < inumOptionalStarts; ++i)
    {
        BSTArray_Add(pThis->OptionalStartArray);
        BSPathingStart_Read(pThis->OptionalStartArray.data[i], arStream);
    }

    arStream.ReadBool(pThis->bShouldMotionCorrectStartIdle);
    arStream.ReadBool(pThis->bRequiresPathStartIdle);
    arStream.ReadBool(pThis->bDisablePathEndIdle);
}
}   // namespace f4m_1424c25b0

// @f4 0x1424c26b0
// BSPathingRequest::CheckValid   bspathingrequest.cpp:324
namespace f4m_1424c26c0 {
class QuestPathingRequest;

// src: RTTI (slot 5 of QuestPathingRequest's vtable, shared with 45 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void BSPathingRequest_CheckValid(QuestPathingRequest* object)
{
}
}   // namespace f4m_1424c26c0

// @f4 0x1424c26c0
// BSPathingRequest::SetActorLockData   bspathingrequest.cpp:273
namespace f4m_1424c26d0 {
// Stores a reference-counted object at +0xd0 and records in the flags at +0xd8 whether one was given.

// src: Gamebryo NiRefObject (vtable, interlocked reference count at +8)
class NiRefObject
{
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&m_uiRefCount) == 0)
            delete this;
    }

    uint32_t m_uiRefCount;   // 08
};

// src: Gamebryo NiPointer<T>
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* old = m_pObject;
        if (pObject != old)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& ptr) { return *this = ptr.m_pObject; }

    T* m_pObject;
};

class Owner1424c26d0
{
public:
    void BSPathingRequest_SetActorLockData(const NiPointer<NiRefObject>& object);

    char pad[0xd0];
    NiPointer<NiRefObject> m_object;   // d0
    uint32_t m_flags;                  // d8
};

void Owner1424c26d0::BSPathingRequest_SetActorLockData(const NiPointer<NiRefObject>& object)
{
    if (object.m_pObject)
    {
        m_flags |= 0xC;
        m_object = object;
    }
    else
    {
        m_flags &= ~4u;
        m_flags |= 8;
    }
}
}   // namespace f4m_1424c26d0

// @f4 0x1424c2890
// BSPathingRequest::QActorAvoidanceParameters   bspathingrequest.cpp:294
namespace f4m_1424c28a0 {
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_QActorAvoidanceParameters(Obj* self) { return (Obj*)((char*)self + 0xe0); }
}   // namespace f4m_1424c28a0

// @f4 0x1424c28a0
// BSPathingRequest::SetActorAvoidanceParametersAllActors   bspathingrequest.cpp:301
namespace f4m_1424c28b0 {
int MovementActorAvoidanceParameters_SetActorAvoidanceType(void* self, unsigned int value);

// src: reasoned - advances self by 0xe0 and tail-calls MovementActorAvoidanceParameters_SetActorAvoidanceType with 0
int BSPathingRequest_SetActorAvoidanceParametersAllActors(void* self)
{
    return MovementActorAvoidanceParameters_SetActorAvoidanceType((char*)self + 0xe0, 0);
}
}   // namespace f4m_1424c28b0

// @f4 0x1424c28c0
// BSPathingRequest::SetActorAvoidanceParametersNoActor   bspathingrequest.cpp:308
namespace f4m_1424c28d0 {
void MovementActorAvoidanceParameters_SetActorAvoidanceType(void* member, int mode);

// Calls MovementActorAvoidanceParameters_SetActorAvoidanceType on the object's member at offset 0xE0 with mode 1.
void BSPathingRequest_SetActorAvoidanceParametersNoActor(char* object)
{
    MovementActorAvoidanceParameters_SetActorAvoidanceType(object + 0xE0, 1);
}
}   // namespace f4m_1424c28d0

// @f4 0x1424c28e0
// BSPathingRequest::SetActorAvoidanceParametersIgnoreOneActor   bspathingrequest.cpp:316
namespace f4m_1424c28f0 {
void MovementActorAvoidanceParameters_SetActorAvoidanceType(void* member, int mode);
void MovementActorAvoidanceParameters_AddActor(void* member, uint32_t value);

// Switches the object's member at +0xE0 to mode 3 (MovementActorAvoidanceParameters_SetActorAvoidanceType), then hands it the value (MovementActorAvoidanceParameters_AddActor).
void BSPathingRequest_SetActorAvoidanceParametersIgnoreOneActor(char* object, uint32_t value)
{
    char* member = object + 0xE0;
    MovementActorAvoidanceParameters_SetActorAvoidanceType(member, 3);
    MovementActorAvoidanceParameters_AddActor(member, value);
}
}   // namespace f4m_1424c28f0

// @f4 0x1424c2920
// BSPathingRequest::PrintDebugText   bspathingrequest.cpp:330
namespace f4m_1424c2930 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_14302e6f0[];
extern uint8_t DAT_14302e700[];
void BSPathingLocation_PrintDebugText(uint64_t, uint64_t, uint64_t);

void BSPathingRequest_PrintDebugText(int64_t argument1,int64_t *argument2)

{
  uint8_t value1 [272];
  
  BSPathingLocation_PrintDebugText((uint64_t)(argument1 + 0x10),(uint64_t)(value1),(uint64_t)(0x104));
  (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x30)))((uint64_t)(argument2), (uint64_t)(0), (uint64_t)(1), (uint64_t)(DAT_14302e6f0), (uint64_t)(value1));
  BSPathingLocation_PrintDebugText((uint64_t)(argument1 + 0x58),(uint64_t)(value1),(uint64_t)(0x104));
  (*reinterpret_cast<const StoredCallback2*>((*argument2 + 0x30)))((uint64_t)(argument2), (uint64_t)(0), (uint64_t)(1), (uint64_t)(DAT_14302e700), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1424c2930

// @f4 0x1424c29c0
// BSPathingRequest::GetSmoothingParameters   bspathingrequest.cpp:361
namespace f4m_1424c29d0 {
// Intrusively counted object (NiRefObject): deleted through its virtual destructor on the last release.
class RefObject
{
public:
    virtual ~RefObject();

    volatile long refCount;  // 0x08
};

// Counted pointer (NiPointer): assignment takes the new reference before dropping the old one.
struct RefPointer
{
    RefPointer& operator=(RefObject* object)
    {
        RefObject* old = pointer;
        if (object != old)
        {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    RefObject* pointer;
};

// Snapshot of a source's state.
struct SourceState
{
    uint32_t id;
    uint32_t pad04;
    RefPointer object;  // 0x08
    bool enabled;       // 0x10
    bool pending;       // 0x11
};

// The source whose state is copied out.
struct StateSource
{
    uint8_t headerData[0xb0];
    uint32_t id;          // 0xb0
    uint8_t padb4[0x1c];
    RefObject* object;    // 0xd0
    uint32_t flags;       // 0xd8
    bool enabled;         // 0xdc
};

// Fills state from the source; pending is set when the two-bit mode in bits 2-3 is 1.
void BSPathingRequest_GetSmoothingParameters(StateSource* source, SourceState* state)
{
    state->id = source->id;
    state->object = source->object;
    state->enabled = source->enabled;
    state->pending = (source->flags & 0xc) == 4;
}
}   // namespace f4m_1424c29d0

// @f4 0x1424c2a50
// BSPathingRequest::GetPathBuilderTracker   bspathingrequest.cpp:380
namespace f4m_1424c2a60 {
// src: PC_PDB_2019 0x1424c2a60
class IPathBuilderTracker
{
public:
    virtual ~IPathBuilderTracker();
};

class NullPathBuilderTracker : public IPathBuilderTracker, public BSTSingletonImplicit<NullPathBuilderTracker>
{
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    IPathBuilderTracker& GetPathBuilderTracker() const;
};

// src: PC_PDB_2019 0x1424c2a60
IPathBuilderTracker& BSPathingRequest::GetPathBuilderTracker() const
{
    return NullPathBuilderTracker::QInstance();
}
}   // namespace f4m_1424c2a60

// @f4 0x1424c2a60
// BSPathingRequest::IsValid   bspathingrequest.cpp:393
namespace f4m_1424c2a70 {
class BSTArrayHeapAllocator;

class BSNavmeshInfo;
template <class T, class Allocator> class BSTArray;

// src: PC_PDB_2019 (BSPathingLocation, 0x30 bytes; the shared layout with its GetCell)
class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;                                                          // 0x00
    const BSNavmeshInfo* pNavMesh;                                              // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;    // 0x18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;    // 0x20
    unsigned short usTriangle;                                                  // 0x28
    unsigned char uiFlags;                                                      // 0x2a (bit 1: no goal cell needed)
    unsigned char uiClientData;                                                 // 0x2b
};

// src: PC_PDB_2019 (BSPathingStart, 0x38 bytes; the location first, member name assumed)
struct BSPathingStart
{
    BSPathingLocation Location;   // 0x00
    char cData30[0x8];
};

// src: PC_PDB_2019 (BSPathingGoal, 0x50 bytes; its location at 0x10, member name assumed)
struct BSPathingGoal
{
    char cData00[0x10];
    BSPathingLocation Location;   // 0x10
    char cData40[0x10];
};

// src: PC_PDB_2019 (BSPathingActorAttributes, 0x20 bytes; three flag bits at 0x1c, their names unknown)
struct BSPathingActorAttributes
{
    char cData00[0x1C];
    bool bAttribute0 : 1;  // 0x1c
    bool bAttribute1 : 1;
    bool bAttribute2 : 1;
};

// src: PC_PDB_2019 (BSPathingRequest: Start 0x10, Goal 0x48, ActorAttributes 0xc0)
class BSPathingRequest
{
public:
    bool IsValid() const;

    char cData00[0x10];
    BSPathingStart Start;                          // 0x10
    BSPathingGoal Goal;                            // 0x48
    char cData98[0x28];                            // Restrictions, SearchParameters
    BSPathingActorAttributes ActorAttributes;      // 0xc0
};

// Whether the request has a start cell, a goal cell unless the goal does not need one, and one of the three attribute bits set.
// src: PC_PDB_2019 0x1424c2a70
bool BSPathingRequest::IsValid() const
{
    return !Start.Location.GetCell().pPtr ? false : (!((Goal.Location.uiFlags & 2) > 0) && !Goal.Location.GetCell().pPtr) ? false : (ActorAttributes.bAttribute0 || ActorAttributes.bAttribute1 || ActorAttributes.bAttribute2) ? true : false;
}
}   // namespace f4m_1424c2a70

// @f4 0x1424c2ac0
// BSPathingRequest::GetLargeCreature   bspathingrequest.cpp:421
namespace f4m_1424c2ad0 {
extern const float DAT_1438a6a28;  // a float setting

// Answers true when flag 0x10 of the byte at +0xDC is set, or when the value at +0xC0 reaches DAT_1438a6a28.
bool BSPathingRequest_GetLargeCreature(const char* object)
{
    if ((object[0xDC] & 0x10) || !(DAT_1438a6a28 > *reinterpret_cast<const float*>(object + 0xC0))) {
        return true;
    }
    return false;
}
}   // namespace f4m_1424c2ad0

// @f4 0x1424c2af0
// BSPathingRequest::AddOptionalStart   bspathingrequest.cpp:346
namespace f4m_1424c2b00 {
extern "C" uint32_t BSTArray_Add(void* array);
extern "C" void BSPathingLocation_op_assign(void* entry, const void* source);

// One element of the value array, 0x38 bytes.  src: reasoned name
struct Elem {
    int32_t value00;        // +0x00
    int32_t value04;        // +0x04
    int32_t value08;        // +0x08
    void* data10;           // +0x10
    void* data18;           // +0x18
    void* ref20;            // +0x20
    uint16_t flags28;       // +0x28
    uint8_t flags2a;        // +0x2a
    uint8_t flags;          // +0x2b
    char pad2c[0x04];
    float value30;          // +0x30

    // Clears the pending bit and marks the element as in use.
    void MarkUsed() { flags &= ~2u; flags |= 1; }
    // Sets or clears the flagged bit.
    void MarkFlagged(bool on) { flags &= ~8u; flags |= on ? 8 : 0; }
};

// The owning object and its growable array at +0x120.  src: reasoned name
struct Owner {
    char pad00[0x120];
    Elem* items;            // +0x120
    uint32_t capacity;      // +0x128
    uint32_t pad12c;        // +0x12c
    uint32_t size;          // +0x130
};

// The most recently appended element.  src: reasoned name
static inline Elem& Last(Owner* self)
{
    return self->items[self->size - 1];
}

// Appends a copy of a value and marks the new element.  src: reasoned name
void BSPathingRequest_AddOptionalStart(Owner* self, const void* source, bool active, float value, bool flagged)
{
    BSTArray_Add(&self->items);

    Elem& entry = Last(self);
    uint8_t saved = entry.flags;
    BSPathingLocation_op_assign(&entry, source);
    entry.flags = saved;

    if (active) {
        Last(self).value30 = value;
        Last(self).MarkUsed();
        Last(self).MarkFlagged(flagged);
    }
}
}   // namespace f4m_1424c2b00

// @f4 0x1424c2bd0
// BSPathingRequest::UpdateRequest   bspathingrequest.cpp:447
namespace f4m_1424c2be0 {
class QuestPathingRequest;

// src: RTTI (slot 7 of QuestPathingRequest's vtable, shared with 22 other vtables); the function's name is not known. It returns true.
bool BSPathingRequest_UpdateRequest(QuestPathingRequest* object)
{
    return true;
}
}   // namespace f4m_1424c2be0

// @f4 0x1424c2be0
// <lambda_6dea40ebe2a50bbfd9f32aa12563b9ac>::<lambda_6dea40ebe2a50bbfd9f32aa12563b9ac>   bspathingrequest.cpp:436
namespace f4m_1424c2bf0 {
void* lambda_6dea40eb_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1424c2bf0

// @f4 0x1424c2bf0
// <lambda_6dea40ebe2a50bbfd9f32aa12563b9ac>::operator()   bspathingrequest.cpp:433
namespace f4m_1424c2c00 {
// Stores into *result whether the 32-bit id at +0x20 of the entry equals the id the key points to; always returns 1.
unsigned int lambda_6dea40eb_op_call(const unsigned int** key, const char* entry, bool* result)
{
    *result = *reinterpret_cast<const unsigned int*>(entry + 0x20) == **key;
    return 1;
}
}   // namespace f4m_1424c2c00

// @f4 0x1424c2da0
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::ConstructItems<BSPathingStart const &>   bstarray.inl:1352
namespace f4m_1424c2db0 {
class BSPathingLocation;
extern void BSPathingLocation_ctor(BSPathingLocation* destination, const BSPathingLocation& source) throw();

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other) { BSPathingLocation_ctor(this, other); }
private:
    __declspec(align(8)) unsigned char locationData[48];
};

class BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1424c2db0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSPathingStart, BSTArrayHeapAllocator>::ConstructItems<const BSPathingStart&>(
    unsigned, unsigned, const BSPathingStart&);
}   // namespace f4m_1424c2db0

// @f4 0x1424c2e00
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::CopyTo<BSPathingStart,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1424c2e10 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BSPathingStart
{
public:
    BSPathingLocation kLocation;
    uint32_t unk30;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1424c2e10
template <>
template <>
bool BSTArray<BSPathingStart, BSTArrayHeapAllocator>::CopyTo<BSPathingStart, BSTArrayHeapAllocator>(BSTArray<BSPathingStart, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingStart)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1424c2e10

// @f4 0x1424c2f50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<un   bstscattertable.h:342
namespace f4m_1424c2f60 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1424c2f60

// @f4 0x1424c2fc0
// AutoRegisterCreator<BSPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<BSPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >   bstcreatefactory.h:124
namespace f4m_1424c2fd0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<BSPathingRequest, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1424c2fd0

// @f4 0x1424c3010
// AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest,BSPathingRe   bstfactory.h:205
namespace f4m_1424c3020 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1424c3020

// @f4 0x1424c3060
// AutoRegisterPathing<BSPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterPathing<BSPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >   bstpathingfactory.h:116
namespace f4m_1424c3070 {
extern const uint8_t DAT_14302e680;
extern const uint8_t DAT_14302e6c0;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_14302e680;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_14302e6c0;
    return factory;
}
}   // namespace f4m_1424c3070

// @f4 0x1424c3120
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::BSTArray<BSPathingStart,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1424c3130 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1424c3130

// @f4 0x1424c3280
// BSPathingStart::BSPathingStart   bspathingstart.h:64
namespace f4m_1424c3290 {
extern "C" {
    void BSPathingLocation_ctor(void* param1);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint32_t unk_field_0x30;
};

TargetObject* BSPathingStart_ctor(TargetObject* self, TargetObject* source) {
    BSPathingLocation_ctor(self);
    uint32_t val = source->unk_field_0x30;
    self->unk_field_0x30 = val;
    return self;
}
}   // namespace f4m_1424c3290

// @f4 0x1424c32b0
// BSPathingStart::BSPathingStart   bspathingstart.h:43
namespace f4m_1424c32c0 {
void BSPathingLocation_ctor_2(void* object);

// Sets up the common part (BSPathingLocation_ctor_2), stores the value at +0x30 and the two low flag bits of the byte at +0x2B;
// returns the object.
char* BSPathingStart_ctor_2(char* object, uint32_t flags, float value)
{
    BSPathingLocation_ctor_2(object);
    *reinterpret_cast<float*>(object + 0x30) = value;
    object[0x2B] &= ~3;
    object[0x2B] |= static_cast<char>(flags);
    return object;
}
}   // namespace f4m_1424c32c0

// @f4 0x1424c3350
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::~BSTArray<BSPathingStart,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1424c3360 {
extern void BSPathingLocation_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x38;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1424c3360

// @f4 0x1424c3450
// BSTSmartPointer<BSPathingLockData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1424c3460 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1424c3460 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1424c3460 {
    RefCounted1424c3460* object;

    SmartPointer1424c3460* BSTSmartPointer_op_assign(const SmartPointer1424c3460& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1424c3460* SmartPointer1424c3460::BSTSmartPointer_op_assign(const SmartPointer1424c3460& other)
{
    RefCounted1424c3460* newObject = other.object;
    RefCounted1424c3460* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1424c3460

// @f4 0x1424c3490
// BSPathingActorAttributes::operator=   bspathingactorattributes.h:124
namespace f4m_1424c34a0 {
struct SharedRefCount_1424c34a0 {
    virtual void unk00(int flags);

    long refCount;     
};

struct ValueRecord_1424c34a0 {
    uint32_t x;            
    uint32_t y;            
    uint32_t z;            
    uint32_t unk0C;        
    uint32_t unk10_pad;    
    uint32_t unk14;        
    uint32_t unk18;        
    uint8_t flag;          
};

ValueRecord_1424c34a0* BSPathingActorAttributes_op_assign(ValueRecord_1424c34a0* dest, ValueRecord_1424c34a0* src)
{
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;

    SharedRefCount_1424c34a0* incoming = *(SharedRefCount_1424c34a0**)&src->unk10_pad;
    SharedRefCount_1424c34a0* current = *(SharedRefCount_1424c34a0**)&dest->unk10_pad;
    if (incoming != current) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *(SharedRefCount_1424c34a0**)&dest->unk10_pad = incoming;
        if (current != 0) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->unk00(1);
            }
        }
    }

    dest->unk18 = src->unk18;
    dest->flag = src->flag;
    return dest;
}
}   // namespace f4m_1424c34a0

// @f4 0x1424c3500
// BSPathingRestrictions::operator=   bspathingrestrictions.h:50
namespace f4m_1424c3510 {
extern "C" void BSTArrayRefCounted_DecRefCount(void* ptr);

struct RefCounted_1424c3510 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

struct Cls_1424c3510 {
    void* ptr;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Cls_1424c3510* BSPathingRestrictions_op_assign(Cls_1424c3510* self, Cls_1424c3510* other)
{
    RefCounted_1424c3510* rax = static_cast<RefCounted_1424c3510*>(other->ptr);
    void* rcx = self->ptr;
    if (rcx != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rcx != nullptr) {
            BSTArrayRefCounted_DecRefCount(rcx);
        }
    }
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk10 = other->unk10;
    self->unk14 = other->unk14;
    return self;
}
}   // namespace f4m_1424c3510

// @f4 0x1424c3580
// BSPathingStart::operator=   bspathingstart.h:69
namespace f4m_1424c3590 {
extern "C" {
    void BSPathingLocation_op_assign(void* param1);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint32_t unk_field_0x30;
};

TargetObject* BSPathingStart_op_assign(TargetObject* self, TargetObject* source) {
    BSPathingLocation_op_assign(self);
    uint32_t val = source->unk_field_0x30;
    self->unk_field_0x30 = val;
    return self;
}
}   // namespace f4m_1424c3590

// @f4 0x1424c3610
// AutoRegisterCreator<BSPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1424c3620 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424c3620

// @f4 0x1424c3660
// AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1424c3670 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class BSPathingRequest;

// Interface for objects that create instances of T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() const = 0;
};

// Factory registered for pathing requests.
class PathingRequestFactory : public IBSTCreator<BSPathingRequest>
{
public:
    virtual BSPathingRequest* Create() const;

    PathingRequestFactory* AutoRegisterFactory_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: destroys the factory and frees it when asked to.
PathingRequestFactory* PathingRequestFactory::AutoRegisterFactory_scalar_deleting_destructor(uint32_t flags)
{
    this->PathingRequestFactory::~PathingRequestFactory();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1424c3670

// @f4 0x1424c36b0
// AutoRegisterPathing<BSPathingRequest,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1424c36c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424c36c0

// @f4 0x1424c3700
// BSTDerivedCreator<BSPathingRequest,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_1424c3710 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BSPathingRequest, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424c3710

// @f4 0x1424c3750
// BSPathingRequest::`scalar deleting destructor'
namespace f4m_1424c3760 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingRequest_dtor(void*, int);

void* BSPathingRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathingRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424c3760

// @f4 0x1424c37b0
// IPathBuilderTracker::`scalar deleting destructor'
namespace f4m_1424c37c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPathBuilderTracker_dtor(void*, int);

void* IPathBuilderTracker_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IPathBuilderTracker_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424c37c0

// @f4 0x1424c3810
// NullPathBuilderTracker::`scalar deleting destructor'
namespace f4m_1424c3820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NullPathBuilderTracker_dtor(void*, int);

void* NullPathBuilderTracker_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NullPathBuilderTracker_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424c3820

// @f4 0x1424c3870
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1424c3880 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BSPathingLocation_ctor(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_1424c3880 {
    void* vftable;
    void* m_pArray;
};

struct Elem_1424c3880 {
    uint8_t m_o0[0x30];
    uint32_t m_o30;
    uint8_t m_o34[0x4];
};

struct Array_1424c3880 {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t BSTArray_Add_2(Array_1424c3880* pThis, const Elem_1424c3880* pSrc) {
    BSTArrayAllocatorFunctor_1424c3880 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o8, 0x38);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        Elem_1424c3880* pElem = reinterpret_cast<Elem_1424c3880*>(
            reinterpret_cast<uint8_t*>(pThis->m_o0) + static_cast<size_t>(idx) * 0x38);
        if (pElem != nullptr) {
            BSPathingLocation_ctor(pElem, pSrc);
            pElem->m_o30 = pSrc->m_o30;
        }
    }

    return idx;
}
}   // namespace f4m_1424c3880

// @f4 0x1424c3910
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1424c3920 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1424c3920Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown1424c3920NavmeshInfo;
class Unknown1424c3920Navmeshes;
class Unknown1424c3920Cell;

// A point on the navmesh.  src: PC_PDB_2019 BSPathingLocation, f4decomp_symbols.json (constructor)
class BSPathingLocation {
public:
    BSPathingLocation() throw();

    void SetClientData(uint8_t value) { uiClientData = (uiClientData & 0xfc) | value; }

    float x;
    float y;
    float z;
    const Unknown1424c3920NavmeshInfo* pNavMesh;
    const Unknown1424c3920Navmeshes* pNavMeshes;
    Unknown1424c3920Cell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// The start of a path: a location and a tangent.  src: PC_PDB_2019 BSPathingStart
class Unknown1424c3920Start {
public:
    Unknown1424c3920Start()
    {
        tangent = FLT_MAX;
        location.SetClientData(0);
    }

    BSPathingLocation location;
    float tangent;
};

// A BSTArray of path starts on the heap allocator.
class Unknown1424c3920Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default-constructed start and returns its index.
    // src: PC_PDB_2019 0x1424c3920 (BSTArray<BSPathingStart,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_Add();
};

uint32_t Unknown1424c3920Array::BSTArray_Add()
{
    Unknown1424c3920Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1424c3920Start));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1424c3920Start*>(data) + index) Unknown1424c3920Start();
    }
    return index;
}
}   // namespace f4m_1424c3920

// @f4 0x1424c39a0
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424c39b0 {
struct BSPathingStart;  // BSPathingStart

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingStartArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BSPathingStart) */);
}
}   // namespace f4m_1424c39b0

// @f4 0x1424c39e0
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1424c39f0 {
// An element of the start array occupies 0x38 bytes; only the fields written here need names.
struct BSPathingStartStub {
    char reserved0[0x2b];
    unsigned char flags;
    char reserved1[4];
    float distance;
    char reserved2[4];
};

// Default constructor of BSPathingLocation; bound to its address in the shared symbol map.
void BSPathingLocation_ctor_2(BSPathingStartStub* item);

struct PathArrayView {
    BSPathingStartStub* data;
};

void BSTArray_ConstructDefaultItems(PathArrayView* array, unsigned int start, unsigned int count) {
    BSPathingStartStub* item = array->data + start;
    for (unsigned int i = 0; i < count; ++i) {
        if (item) {
            BSPathingLocation_ctor_2(item);
            float* distance = &item->distance;
            unsigned char* flags = &item->flags;
            *distance = FLT_MAX;
            *flags = static_cast<unsigned char>(*flags & 0xfc);
        }
        ++item;
    }
}
}   // namespace f4m_1424c39f0

// @f4 0x1424c3a30
// BSTCreateFactoryManager<unsigned int,IMovementParameters,64>::Create   bstcreatefactory.h:79
namespace f4m_1424c3a40 {
class BSFixedString;
class FactoryManager_1424c3a40;

class FactoryCreator_1424c3a40
{
public:
    virtual ~FactoryCreator_1424c3a40();
    virtual void* Create();
};

FactoryManager_1424c3a40* BSTSingletonImplicit_QInstance_2();
FactoryCreator_1424c3a40* BSTFactoryManager_GetFactory(FactoryManager_1424c3a40* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1424c3a40(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1424c3a40* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance_2(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1424c3a40

// @f4 0x1424c3a70
// BSTDerivedCreator<BSPathingRequest,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_1424c3a80 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* BSPathingRequest_ctor(void* memory);  // BSPathingRequest's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<BSPathingRequest, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new BSPathingRequest on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<BSPathingRequest, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x140, 0, false);
    if (memory) {
        return BSPathingRequest_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_1424c3a80

// @f4 0x1424c3ac0
// BSTDerivedCreator<BSPathingRequest,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1424c3ad0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1424c3ad0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1424c3ae0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTStaticHashMapBase<unsigned int,IBSTCreator<IMovementParameters> const *,64,BSTScatterTableDefaultHashPolicy>::S   bsthashmap.h:211
namespace f4m_1424c3af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1424c3af0

// @f4 0x1424c3af0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<un   bstscattertable.h:301
namespace f4m_1424c3b00 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1424c3b00

// @f4 0x1424c3b50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<IMovementParameters> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:1133
namespace f4m_1424c3b60 {
struct HashEntry_1424c3b60
{
    uint32_t key;                     // 0x00
    uint32_t pad04;
    uint64_t value;                   // 0x08
    HashEntry_1424c3b60* next;        // 0x10
};

struct HashTable_1424c3b60
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    HashEntry_1424c3b60* sentinel;    // 0x10
    char pad18[0x600];
    HashEntry_1424c3b60* entries;     // 0x618
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_1424c3b60* Find_1424c3b60(HashTable_1424c3b60* table, HashEntry_1424c3b60* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_1424c3b60* result = 0;
    if (entries)
    {
        HashEntry_1424c3b60* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_GetAtImpl(HashTable_1424c3b60* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_1424c3b60* entry = Find_1424c3b60(table, table->entries, hash, key);
    bool found = entry ? true : false;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_1424c3b60

// @f4 0x1424c3c00
// BSTFactoryManager<unsigned int,IBSTCreator<IMovementParameters>,64,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_1424c3c10 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_1424c3c10 { uint32_t key; void* value; ScatterEntry_1424c3c10* next; };

struct ScatterTable_1424c3c10 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1424c3c10* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_1424c3c10* entries;

    __forceinline ScatterEntry_1424c3c10* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_1424c3c10* result = 0;
        if (entries) {
            ScatterEntry_1424c3c10* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1424c3c10 {
    uint8_t pad0[0x8];
    ScatterTable_1424c3c10 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1424c3c10(Owner_1424c3c10* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_1424c3c10* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1424c3c10

// @f4 0x1424c3ce0
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424c3cf0 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPathingAvoidNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 36  /* sizeof(BSPathingAvoidNode) */);
}
}   // namespace f4m_1424c3cf0

// @f4 0x1424c3d30
// BSTSingletonImplicit<NullPathBuilderTracker>::QInstance   bstsingleton.h:412
namespace f4m_1424c3d40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_146593ea4;
extern uint32_t DAT_146593eb0;
extern StaticObject DAT_146593ea8;
extern char DAT_14302e638;
extern void QInstance_10_destroy_instance();

void atexit_f(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_QInstance_3()
{
    int state = BeginInit(&DAT_146593ea4);
    if ((DAT_146593eb0 & 1) == 0) {
        DAT_146593eb0 |= 1;
        DAT_146593ea8.vtable = &DAT_14302e638;
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_146593ea4 = 2;
    }
    return &DAT_146593ea8;
}
}   // namespace f4m_1424c3d40

// @f4 0x1424c3df0
// BSTPathingFactoryManager<IMovementParameters,BSTSmartPointerIntrusiveRefCount,64>::Read   bstpathingfactory.h:42
namespace f4m_1424c3e00 {
struct BSStream_1424c3e00 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_1424c3e00*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_1424c3e00 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_1424c3e00* stream) {
        ((void (*)(PathingObj_1424c3e00*, BSStream_1424c3e00*))vtbl[8])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_1424c3e00*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_1424c3e00 {
    void (**vtbl)(void);
    __forceinline PathingObj_1424c3e00* Create() {
        return ((PathingObj_1424c3e00* (*)(Creator_1424c3e00*))vtbl[1])(this);
    }
};

struct FactoryEntry_1424c3e00 {
    uint32_t key;
    uint32_t unk04;
    Creator_1424c3e00* creator;
    FactoryEntry_1424c3e00* next;
};

struct FactoryManager_1424c3e00 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_1424c3e00* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_1424c3e00* entries;

    __forceinline FactoryEntry_1424c3e00* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_1424c3e00* found = 0;
        if (entries != 0) {
            FactoryEntry_1424c3e00* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr_1424c3e00 {
    PathingObj_1424c3e00* ptr;

    __forceinline void Assign(PathingObj_1424c3e00* p) {
        PathingObj_1424c3e00* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj_1424c3e00* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_1424c3e00& BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x1424c3e00
bool Read_1424c3e00(BSStream_1424c3e00* stream, SmartPtr_1424c3e00& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_1424c3e00* created = 0;
        FactoryManager_1424c3e00& mgr = BSTSingletonImplicit_QInstance_2();
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, typeId, 0);
        FactoryEntry_1424c3e00* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace f4m_1424c3e00

// @f4 0x1424c3f10
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1424c3f20 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 36);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1424c3f20

// @f4 0x1424c3f70
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1424c3f80 {
struct Node {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
    uint32_t g; // +0x18
    uint32_t h; // +0x1c
    uint32_t i; // +0x20
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    Node* ptr; // +0x0
    Iter(Node* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_RemoveAt(const VoltIter& it);
};

Iter NodeArray::BSTArray_RemoveAt(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(Node));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(Node));
        --size;
    }
    return Iter(size == 0 ? 0 : (Node*)data + index);
}
}   // namespace f4m_1424c3f80

// @f4 0x1424c4030
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1424c4040 {
struct Item_1424c4040 {
    uint8_t unk00[0x24];
};

struct Arr_1424c4040 {
    Item_1424c4040* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item_1424c4040** BSTArray_RemoveFast(Arr_1424c4040* arr, Item_1424c4040** out, Item_1424c4040** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item_1424c4040));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}
}   // namespace f4m_1424c4040

// @f4 0x1424c40e0
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1424c40f0 {
struct Record;
struct RecordArray
{
    Record* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int BSTArrayBase_MoveItems(uint32_t* count, Record* buffer, uint32_t destinationIndex,
                    uint32_t sourceIndex, uint32_t moveCount, uint32_t elementSize);

void BSTArray_RemoveFast_2(RecordArray* array, uint32_t first, uint32_t removeCount)
{
    const uint32_t count = array->count;
    const uint32_t trailing = count - first - removeCount;
    const uint32_t moveCount = trailing < removeCount ? trailing : removeCount;
    BSTArrayBase_MoveItems(&array->count, array->entries, first, count - moveCount, moveCount, 36);
    array->count -= removeCount;
}
}   // namespace f4m_1424c40f0

// @f4 0x1424c4140
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1424c4150 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 56);
}
}   // namespace f4m_1424c4150

// @f4 0x1424c41c0
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1424c41d0 {
// A place on the navmesh: 48 bytes with an out-of-line destructor (size and destructor from the PDB
// class facts). Its fields are left opaque here because their types are not in the shared headers.
// src: PC_PDB_2019 0x1424891c0
class BSPathingLocation {
public:
	~BSPathingLocation();

private:
	unsigned char pData[0x30];
};

// One start point of a path request: 56 bytes, a location at offset 0 followed by 8 more bytes (the
// element stride shows 56 bytes and that the location's destructor runs when an element is destroyed;
// what the last 8 bytes hold, and the member names, are inferred).
class BSPathingStart {
public:
	BSPathingLocation kLocation;
	unsigned char unknownTail[8];
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1424c41d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);

	// DestructItems(aiStartIndex, aiCount): runs the destructor of aiCount elements from aiStartIndex.
	// Its code is shared with an identical copy whose name is bound elsewhere, so it is called by
	// its placeholder name.
	void BSTArray_DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPathingStart, BSTArrayHeapAllocator> BSPathingStartArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x1424c41d0
template <>
bool BSPathingStartArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPathingStart* pItems = static_cast<BSPathingStart*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSPathingStart();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPathingStart));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPathingStart));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		BSTArray_DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_1424c41d0

// @f4 0x1424c42b0
// BSTPathingFactoryManager<IMovementParameters,BSTSmartPointerIntrusiveRefCount,64>::Write   bstpathingfactory.h:67
namespace f4m_1424c42c0 {
class Listener;

class Source {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint32_t GetID();
    virtual void Attach(Listener* listener);
};

class Listener {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void SetID(uint32_t id);

    bool BSTPathingFactoryManager_Write(Source** source);
};

// Binds to the source (or clears the id).
bool Listener::BSTPathingFactoryManager_Write(Source** source) {
    if (*source) {
        uint32_t id = (*source)->GetID();
        SetID(id);
        (*source)->Attach(this);
    } else {
        SetID(0);
    }
    return true;
}
}   // namespace f4m_1424c42c0

// @f4 0x142b38fe0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b38ff0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b38ff0

// @f4 0x142b39000
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b39010 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b39010

// @f4 0x142b39020
// `anonymous namespace'::`dynamic initializer for 'autoRegisterBSPathingRequest''   bspathingrequest.cpp:38
namespace f4m_142b39030 {
extern int icrc;
extern unsigned char DAT_146593e98[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterBSPathingRequest();

void init_autoRegisterBSPathingRequest()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "BSPathingRequest", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146593e98, icrc);
    atexit_f(destroy_autoRegisterBSPathingRequest);
}
}   // namespace f4m_142b39030

// @f4 0x142b39070
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b39080 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b39080

// @f4 0x142b39090
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b390a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b390a0

// @f4 0x142b390b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b390c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b390c0

// @f4 0x142c02190
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterBSPathingRequest''
namespace f4m_142c021a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_146593e98;

void destroy_autoRegisterBSPathingRequest()
{
    DAT_146593e98 = &DAT_142c69d18;
}
}   // namespace f4m_142c021a0

// @f4 0x142c021a0
// `BSTSingletonImplicit<NullPathBuilderTracker>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142c021b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146593ea8;
void NullPathBuilderTracker_dtor(void *object);

void QInstance_10_destroy_instance_2() { NullPathBuilderTracker_dtor(&DAT_146593ea8); }
}   // namespace f4m_142c021b0
