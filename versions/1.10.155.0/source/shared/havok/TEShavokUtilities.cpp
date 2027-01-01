#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "havok_base.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14063b7b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14063b7c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14063b7c0

// @f4 0x14063b800
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14063b810 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14063b810

// @f4 0x14063b850
// TESHavokUtilities::GetSceneGraphMass   teshavokutilities.cpp:395
namespace f4m_14063b860 {
// Reads the value into the record.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphNPCollision(void* a1, void* aRecord);

// Reads the value and returns it.
// src: reasoned name
float TESHavokUtilities_GetSceneGraphMass(void* a1)
{
    float value = 0.0f;
    void* record = &value;
    BSVisit_TraverseScenegraphNPCollision(a1, &record);
    return value;
}
}   // namespace f4m_14063b860

// @f4 0x14063b890
// TESHavokUtilities::GetTotalBuoyancy   teshavokutilities.cpp:111
namespace f4m_14063b8a0 {
class hkAabb;
class hkcdVertex;
class hkVector4f;
class hkTransformf;
class hknpShapeSignals;
struct hknpShapeKeyMask;

struct hknpShapeType {
    enum Enum : unsigned char;
};

class hknpShape : public hkReferencedObject {
public:
    enum { IS_COMPOSITE = 4 };

    struct GetShapeKeysConfig {
        unsigned int m_key;
        int m_numKeyBits;
        const hknpShapeKeyMask* m_mask;
        unsigned int m_flags;

        GetShapeKeysConfig() : m_key(~0u), m_numKeyBits(0), m_mask(0), m_flags(0) {}
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, const GetShapeKeysConfig&) const;

    unsigned short m_flags;
};

template <int BatchSize>
class hknpShapeKeyIterator {
public:
    hknpShapeKeyIterator(const hknpShape& shape, const hknpShape::GetShapeKeysConfig& config)
        : m_shape(&shape), m_config(config)
    {
        fetch(~0u);
    }

    bool isValid() const { return m_index < m_count; }
    unsigned int getKey() const { return m_keys[m_index]; }

    void next()
    {
        ++m_index;
        if (m_count == BatchSize && m_index >= BatchSize)
            fetch(m_keys[BatchSize - 1]);
    }

private:
    void fetch(unsigned int previous)
    {
        m_keys[0] = ~0u;
        m_count = m_shape->getShapeKeys(m_keys, BatchSize, previous, m_config);
        m_index = 0;
    }

    const hknpShape* m_shape;
    hknpShape::GetShapeKeysConfig m_config;
    unsigned int m_keys[BatchSize];
    int m_count;
    int m_index;
};

class CFilter {
public:
    explicit CFilter(unsigned int filter) : m_filter(filter) {}

    int GetLayer() const { return m_filter & 0x7f; }
    int GetBipedPart() const { return (m_filter >> 8) & 0x1f; }

private:
    unsigned int m_filter;
};

class hknpBody {
public:
    unsigned char m_transformAndFlags[0x44];
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
};

class BGSMaterialType {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int id);

    unsigned char m_formAndMaterial[0x78];
    float fBuoyancy;
};

namespace bhkUtilFunctions {
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int key);
}

extern SettingT<GameSettingCollection> fBuoyancyMultBody;
extern SettingT<GameSettingCollection> fBuoyancyMultExtremity;
extern "C" const float DAT_142c48d60;

namespace TESHavokUtilities {

// src: PC_PDB_2019 0x14063b8a0
float GetTotalBuoyancy(const hknpBody& arBody)
{
    float buoyancy = 0.0f;
    if (arBody.m_shape->m_flags & hknpShape::IS_COMPOSITE) {
        int count = 0;
        for (hknpShapeKeyIterator<64> it(*arBody.m_shape, hknpShape::GetShapeKeysConfig());
             it.isValid(); it.next()) {
            const unsigned int materialId = bhkUtilFunctions::GetMaterialForShape(arBody.m_shape, it.getKey());
            float shapeBuoyancy = 0.0f;
            const BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialId);
            if (material)
                shapeBuoyancy = material->fBuoyancy;
            buoyancy += shapeBuoyancy;
            ++count;
        }
        if (count > 0)
            buoyancy /= static_cast<float>(count);
    } else {
        const unsigned int materialId = bhkUtilFunctions::GetMaterialForShape(arBody.m_shape, ~0u);
        buoyancy = 0.0f;
        const BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialId);
        if (material)
            buoyancy = material->fBuoyancy;
    }

    const CFilter filter(arBody.m_collisionFilterInfo);
    const int layer = filter.GetLayer();
    float multiplier = DAT_142c48d60;
    if (layer == 8 || layer == 32 || layer == 33) {
        if (buoyancy > 0.0f) {
            switch (filter.GetBipedPart()) {
            case 6: case 7: case 9: case 10: case 12:
            case 13: case 15: case 16: case 22:
                multiplier = fBuoyancyMultExtremity.uValue.f;
                break;
            case 17: case 18: case 19: case 20: case 21:
                multiplier = 0.0f;
                break;
            case 1: case 2: case 3: case 4: case 5:
            case 8: case 11: case 14:
                multiplier = fBuoyancyMultBody.uValue.f;
                break;
            }
        } else {
            multiplier = fBuoyancyMultBody.uValue.f;
        }
    }
    return multiplier * buoyancy;
}

}
}   // namespace f4m_14063b8a0

// @f4 0x14063bab0
// TESHavokUtilities::GetMaterialBuoyancy   teshavokutilities.cpp:100
namespace f4m_14063bac0 {
struct Result0;

struct Result0
{
	char pad00[0x78];
	float f78;
};

Result0* BGSMaterialType_GetMaterialFromID();

float TESHavokUtilities_GetMaterialBuoyancy()
{
	Result0* r0 = BGSMaterialType_GetMaterialFromID();
	Result0* v0 = r0;
	if (v0)
	{
	return v0->f78;
	}
	return 0.0f;
}
}   // namespace f4m_14063bac0

// @f4 0x14063bae0
// TESHavokUtilities::FindBodyIdRef   teshavokutilities.cpp:180
namespace f4m_14063baf0 {
// src: PC_PDB_2019 0x14063baf0
void* bhkNPCollisionObject_Getbhk(void* world, const void* bodyId);
void* TESObjectREFR_FindReferenceFor3D(void* obj);

struct BodyId { uint32_t value; };
struct BhkBody { uint8_t pad[0x10]; void* node; };
struct Ref { uint32_t pad; };

Ref* TESHavokUtilities_FindBodyIdRef(void* world, BodyId id)
{
    Ref* result = nullptr;
    BhkBody* body = (BhkBody*)bhkNPCollisionObject_Getbhk(world, &id);
    if (body)
        result = (Ref*)TESObjectREFR_FindReferenceFor3D(body->node);
    return result;
}
}   // namespace f4m_14063baf0

// @f4 0x14063bbd0
// TESHavokUtilities::NotifyReferenceOfDynamicMovement   teshavokutilities.cpp:689
namespace f4m_14063bbe0 {
class NiAVObject;
class Actor;

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return virtuals->Get3D(this); }

    const Actor* AsActor() const {
        const uint8_t kActorReference = 0x41;
        return formType == kActorReference ? reinterpret_cast<const Actor*>(this) : nullptr;
    }

private:
    struct Virtuals {
        void (*precedingSlots[140])();
        NiAVObject* (*Get3D)(const TESObjectREFR*);
    };
    const Virtuals* virtuals;
    unsigned char formState[0x12];
    uint8_t formType;
};

class NiRTTI {
public:
    const char* name;
    const NiRTTI* parent;

    bool DerivesFrom(const NiRTTI& base) const {
        for (const NiRTTI* type = this; type; type = type->parent) {
            if (type == &base) {
                return true;
            }
        }
        return false;
    }
};

extern "C" const NiRTTI bhkNPCollisionProxyObject_ms_RTTI;

class NiCollisionObject {
public:
    virtual ~NiCollisionObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject {
public:
    unsigned char sceneObjectState[0x100];
    NiCollisionObject* collisionObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
    bool IsDynamicMoving() const { return state.dynamicMoving != 0; }

    void SetDynamicMoving(bool moving) {
        if (moving) {
            state.dynamicMoving = 1;
        } else {
            state.dynamicMoving = 0;
        }
    }
    void MarkMovementChanged() { state.movementChanged = 1; }

private:
    unsigned char collisionState[0x10];
    struct {
        uint16_t : 2;
        uint16_t dynamicMoving : 1;
        uint16_t movementChanged : 1;
    } state;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* object);
};

class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase {};

namespace bhkUtilFunctions {
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
}

namespace TESHavokUtilities {
// src: PC_PDB_2019 0x14063bbe0
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& reference, bool moving) {
    bool updated = false;
    NiAVObject* object = reference.Get3D();
    bhkNPCollisionObjectBase* collision = nullptr;
    if (reference.AsActor()) {
        collision = bhkUtilFunctions::FindFirstCollisionObject(object);
    } else if (object && object->collisionObject) {
        collision = bhkNPCollisionObject::GetbhkNPCollisionObject(object);
        if (!collision) {
            NiCollisionObject* attached = object->collisionObject;
            if (attached) {
                const NiRTTI* type = attached->GetRTTI();
                if (type && type->DerivesFrom(bhkNPCollisionProxyObject_ms_RTTI)) {
                    collision = static_cast<bhkNPCollisionProxyObject*>(object->collisionObject);
                }
            }
        }
    }
    if (collision && collision->IsDynamicMoving() != moving) {
        updated = true;
        collision->SetDynamicMoving(moving);
        if (moving) {
            collision->MarkMovementChanged();
        }
    }
    return updated;
}
}
}   // namespace f4m_14063bbe0

// @f4 0x14063bcc0
// TESHavokUtilities::CheckTransChangeCallback   teshavokutilities.cpp:363
namespace f4m_14063bcd0 {
struct Task
{
    uint8_t unknown000[0x100];
    void* queue;
};

struct Info
{
    uint32_t state;
    uint32_t flags;
    uint32_t counter;
};

struct Wrapper
{
    Info* info;
};

bool BSVisit_TraverseScenegraphNPCollision_2(Task* task, Wrapper* wrapper);

bool TESHavokUtilities_CheckTransChangeCallback(Task* task)
{
    if (task == NULL || task->queue != NULL)
        return true;
    Info info = {};
    Wrapper wrapper = { &info };
    BSVisit_TraverseScenegraphNPCollision_2(task, &wrapper);
    if (info.state == 0 || info.counter != 0 || info.flags != 0)
        return true;
    return false;
}
}   // namespace f4m_14063bcd0

// @f4 0x14063bd20
// TESHavokUtilities::InspectHavokObjects   teshavokutilities.cpp:302
namespace f4m_14063bd30 {
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphNPCollision_3(void* owner, void* value);

void TESHavokUtilities_InspectHavokObjects(void* owner, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphNPCollision_3(owner, &saved);
}
}   // namespace f4m_14063bd30

// @f4 0x14063bdb0
// TESHavokUtilities::Should3DRagDoll   teshavokutilities.cpp:416
namespace f4m_14063bdc0 {
struct FORM;
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
struct BGSBehaviorRootData;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class BGSLocation;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class NiNode;
class DialogueResponse;
class ActorCause;
class BGSObjectInstance;
class BGSEquipSlot;
class BGSEquipIndex;
class TESBoundObject;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TESModel;
class BipedAnim;
class TESObjectWEAP;
class TESContainer;
class TESObjectCELL;
class NiAVObject;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BGSObjectInstanceT;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void UnknownVirtual558();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsKnockedOut() const;
};

class NiObjectNET {};
class NiAVObject : public NiObjectNET {};

class NiIntegerExtraData : public NiExtraData
{
public:
    int m_iValue;
};

class BSXFlags : public NiIntegerExtraData
{
public:
    static BSXFlags* Find(NiObjectNET*);
};

namespace TESHavokUtilities
{
// src: PC_PDB_2019 0x14063bdc0
bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* ap3D)
{
    enum { FORM_TYPE_ACTOR = 0x41 };
    bool bRagDoll = false;
    const Actor* pActor = 0;
    if (apRef)
        pActor = apRef->cFormType == FORM_TYPE_ACTOR ? static_cast<const Actor*>(apRef) : 0;
    if (pActor)
    {
        if (apRef->IsDead(false) || pActor->IsKnockedOut())
            bRagDoll = true;
    }
    else
    {
        const BSXFlags* pFlags = BSXFlags::Find(ap3D);
        const int ragDollMask = 0x48;
        const int ragDollFlags = pFlags ? (pFlags->m_iValue & ragDollMask) : 0;
        if (ragDollFlags == ragDollMask)
            bRagDoll = true;
    }
    return bRagDoll;
}
}
}   // namespace f4m_14063bdc0

// @f4 0x14063bf30
// TESHavokUtilities::AddExplosionImpulse   teshavokutilities.cpp:252
namespace f4m_14063bf40 {
struct Output_14063bf40
{
    void* result;                    
    uint32_t state;                  
};

struct CallArgs_14063bf40
{
    void** value4Addr;               
    float* value3Addr;               
    void* value2;                    
    Output_14063bf40* output;        
};

void BSVisit_TraverseScenegraphNPCollision_4(void* context, CallArgs_14063bf40* args);
void hknpBSWorld_unmarkForRead(void* result);
void hknpBSWorld_unmarkForWrite(void* result);

void TESHavokUtilities_AddExplosionImpulse(void* context, void* value2, float value3, void* value4)
{
    CallArgs_14063bf40 args;
    Output_14063bf40 output;

    args.value2 = value2;
    output.result = 0;
    args.value4Addr = &value4;
    args.value3Addr = &value3;
    output.state = 2;
    args.output = &output;

    BSVisit_TraverseScenegraphNPCollision_4(context, &args);

    if (output.result != 0)
    {
        if (output.state == 0)
            hknpBSWorld_unmarkForRead(output.result);
        else
            hknpBSWorld_unmarkForWrite(output.result);
    }
}
}   // namespace f4m_14063bf40

// @f4 0x14063c060
// TESHavokUtilities::ClearTelekinesisObject   teshavokutilities.cpp:490
namespace f4m_14063c070 {
uint8_t bhkNPCollisionObject_HasProperty(void*, uint32_t);
void bhkTelekinesisListener_UnsubscribeForContacts(void*);
void bhkNPCollisionObject_RemoveProperty(void*, uint32_t);

void TESHavokUtilities_ClearTelekinesisObject(void* object)
{
    if (object != 0) {
        if (bhkNPCollisionObject_HasProperty(object, 0xcb2f) != 0) {
            bhkNPCollisionObject_RemoveProperty(object, 0xcb2f);
            bhkTelekinesisListener_UnsubscribeForContacts(object);
        }
    }
}
}   // namespace f4m_14063c070

// @f4 0x14063c0a0
// TESHavokUtilities::IsTelekinesisObject   teshavokutilities.cpp:470
namespace f4m_14063c0b0 {
uint8_t bhkNPCollisionObject_HasProperty(void*, uint32_t);

bool TESHavokUtilities_IsTelekinesisObject(void* object)
{
    if (object != 0) {
        if (bhkNPCollisionObject_HasProperty(object, 0xcb2f) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14063c0b0

// @f4 0x14063c0d0
// TESHavokUtilities::GetTelekinesisValue   teshavokutilities.cpp:478
namespace f4m_14063c0e0 {
void bhkNPCollisionObject_GetProperty(void*, int, void*);
unsigned char bhkNPCollisionObject_HasProperty(void*, int);

float TESHavokUtilities_GetTelekinesisValue(void* apArg1)
{
    float tmp;
    __m128 zero = _mm_setzero_ps();
    tmp = _mm_cvtss_f32(zero);
    if (apArg1 != 0 && (bhkNPCollisionObject_HasProperty(apArg1, 0xcb2f)) != 0)
    {
        bhkNPCollisionObject_GetProperty(apArg1, 0xcb2f, &tmp);
        return tmp;
    }
    return _mm_cvtss_f32(zero);
}
}   // namespace f4m_14063c0e0

// @f4 0x14063c210
// TESHavokUtilities::PopTemporaryMass   teshavokutilities.cpp:556
namespace f4m_14063c220 {
class Actor_14063c220;

bool bhkNPCollisionObject_HasProperty(Actor_14063c220* actor, uint32_t avId);
void bhkNPCollisionObject_GetProperty(Actor_14063c220* actor, uint32_t avId, float* out);
void bhkNPCollisionObject_SetMass(Actor_14063c220* actor, float value);
void bhkNPCollisionObject_RemoveProperty(Actor_14063c220* actor, uint32_t avId);

void TESHavokUtilities_PopTemporaryMass(Actor_14063c220* actor)
{
    if (actor && bhkNPCollisionObject_HasProperty(actor, 0xcb30))
    {
        float value = 0.0f;
        bhkNPCollisionObject_GetProperty(actor, 0xcb30, &value);
        bhkNPCollisionObject_SetMass(actor, value);
        bhkNPCollisionObject_RemoveProperty(actor, 0xcb30);
    }
}
}   // namespace f4m_14063c220

// @f4 0x14063c310
// TESHavokUtilities::ClearNonSelfDamagingThrownObject   teshavokutilities.cpp:532
namespace f4m_14063c320 {
uint8_t bhkNPCollisionObject_HasProperty_2(void*, uint32_t);
void bhkNPCollisionObject_RemoveProperty(void*, uint32_t);

void TESHavokUtilities_ClearNonSelfDamagingThrownObject(void* object)
{
    if (object != 0) {
        if (bhkNPCollisionObject_HasProperty_2(object, 0xcb31) != 0) {
            bhkNPCollisionObject_RemoveProperty(object, 0xcb31);
        }
    }
}
}   // namespace f4m_14063c320

// @f4 0x14063c350
// TESHavokUtilities::IsNonSelfDamagingThrownObject   teshavokutilities.cpp:512
namespace f4m_14063c360 {
uint8_t bhkNPCollisionObject_HasProperty_2(void*, uint32_t);

bool TESHavokUtilities_IsNonSelfDamagingThrownObject(void* object)
{
    if (object != 0) {
        if (bhkNPCollisionObject_HasProperty_2(object, 0xcb31) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14063c360

// @f4 0x14063c380
// TESHavokUtilities::GetNonSelfDamagingThrownObjectSource   teshavokutilities.cpp:520
namespace f4m_14063c390 {
struct FUN_14063c390_Object;

bool bhkNPCollisionObject_HasProperty_2(FUN_14063c390_Object* object, uint32_t actorValue);
void bhkNPCollisionObject_GetProperty_2(FUN_14063c390_Object* object, uint32_t actorValue, uint32_t* result);

// Reads actor value 0xcb31 from the object when it has one, otherwise 0.
uint32_t TESHavokUtilities_GetNonSelfDamagingThrownObjectSource(FUN_14063c390_Object* object)
{
    uint32_t value = 0;
    if (object && bhkNPCollisionObject_HasProperty_2(object, 0xcb31)) {
        bhkNPCollisionObject_GetProperty_2(object, 0xcb31, &value);
        return value;
    }
    return 0;
}
}   // namespace f4m_14063c390

// @f4 0x14063c470
// TESHavokUtilities::ClearPlayerGrabThrownObject   teshavokutilities.cpp:594
namespace f4m_14063c480 {
uint8_t bhkNPCollisionObject_HasProperty_3(void*, uint32_t);
void bhkNPCollisionObject_RemoveProperty(void*, uint32_t);

void TESHavokUtilities_ClearPlayerGrabThrownObject(void* object)
{
    if (object != 0) {
        if (bhkNPCollisionObject_HasProperty_3(object, 0xcb32) != 0) {
            bhkNPCollisionObject_RemoveProperty(object, 0xcb32);
        }
    }
}
}   // namespace f4m_14063c480

// @f4 0x14063c4b0
// TESHavokUtilities::IsPlayerGrabThrownObject   teshavokutilities.cpp:585
namespace f4m_14063c4c0 {
uint8_t bhkNPCollisionObject_HasProperty_3(void*, uint32_t);

bool TESHavokUtilities_IsPlayerGrabThrownObject(void* object)
{
    if (object != 0) {
        if (bhkNPCollisionObject_HasProperty_3(object, 0xcb32) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14063c4c0

// @f4 0x14063c520
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_14063c530 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_14063c530 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x14063c530
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_14063c530
}   // namespace f4m_14063c530

// @f4 0x14063cf80
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_14063cf90 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_14063cf90
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_14063cf90
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_14063cf90
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_14063cf90* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_14063cf90
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_14063cf90
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_14063cf90
{
    Context_14063cf90(const Context_14063cf90& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_14063cf90 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_14063cf90
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_14063cf90
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_14063cf90* shape,
                         unsigned int key, ChildShape_14063cf90* child, void** queryData);
};

struct Walker_14063cf90
{
    void* dispatcher;                       // 0x00
    ChildListener_14063cf90* listener;      // 0x08
    ChildShape_14063cf90* childShape;       // 0x10
};

struct ChildData_14063cf90
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_14063cf90
{
    ChildData_14063cf90 lower;
    ChildData_14063cf90 upper;
};

void hknpTriangleShape_setVertices(ChildShape_14063cf90* child, ChildData_14063cf90* data, ChildData_14063cf90* out0,
                   ChildData_14063cf90* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_14063cf90* walker, Query_14063cf90* query, Context_14063cf90* context,
                   const Filter_14063cf90* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_14063cf90* walker, const Query_14063cf90* query, const Context_14063cf90* context,
                   const Filter_14063cf90* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_14063cf90* shape = (Shape_14063cf90*)query->shape;
    ChildCollection_14063cf90* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_14063cf90 data;
        children->GetChild(i, &data);
        ChildShape_14063cf90* child = walker->childShape;
        ChildBounds_14063cf90 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_14063cf90 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_14063cf90 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_14063cf90

// @f4 0x14063d1c0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_14063d1d0 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_14063d1d0

// @f4 0x14063d500
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_14063d510 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_14063d510

// @f4 0x14063e3f0
// <lambda_b390bd1ba3a0d0f4a3b2bcd590a8e724>::operator()   teshavokutilities.cpp:304
namespace f4m_14063e400 {
uint64_t bhkNPCollisionObject_GetShape(uint64_t);
uint64_t bhkUtilFunctions_GetTriangleCountOfShape(uint64_t);

uint32_t lambda_b390bd1b_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = bhkNPCollisionObject_GetShape(arg2);
    const uint64_t callResult2 = bhkUtilFunctions_GetTriangleCountOfShape(callResult1);
    *reinterpret_cast<uint32_t*>(value1) = (*reinterpret_cast<const uint32_t*>(value1) + static_cast<uint32_t>(callResult2));
    return 0;
}
}   // namespace f4m_14063e400

// @f4 0x14063e430
// <lambda_622235e126c53d08161d8a044f5cbbad>::operator()   teshavokutilities.cpp:369
namespace f4m_14063e440 {
struct Info_14063e440
{
	char pad00[0x40];
	uint32_t flags;             // 0x40
};

struct Counts_14063e440
{
	uint32_t a;     // 0x0
	uint32_t b;     // 0x4
	uint32_t c;     // 0x8
};

struct Obj_14063e440;
Info_14063e440* bhkNPCollisionObject_GetBody(Obj_14063e440* obj);
int* bhkNPCollisionObject_GetBodyId(Obj_14063e440* obj, int* out);

struct Holder_14063e440
{
	Counts_14063e440* counts;
	int lambda_622235e1_op_call(Obj_14063e440* obj);
};

int Holder_14063e440::lambda_622235e1_op_call(Obj_14063e440* obj)
{
	int value;
	if (*bhkNPCollisionObject_GetBodyId(obj, &value) != 0x7fffffff) {
		Info_14063e440* info = bhkNPCollisionObject_GetBody(obj);
		if (info) {
			uint32_t flags = info->flags;
			if (flags & 1)
				++counts->c;
			else if (flags & 4)
				++counts->b;
			else
				++counts->a;
		}
	}
	return 0;
}
}   // namespace f4m_14063e440

// @f4 0x14063e4c0
// <lambda_499c6ed87d954dd74f7438dfd3fff99b>::operator()   teshavokutilities.cpp:399
namespace f4m_14063e4d0 {
float bhkNPCollisionObject_GetMass(uint64_t);

uint32_t lambda_499c6ed8_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        if (!(value91 == 0)) {
            const uint8_t value181 = *reinterpret_cast<const uint8_t*>(value91 + 0x108);
            if (!((value181 & 1) != 0)) {
                const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1);
                const float callResult381 = bhkNPCollisionObject_GetMass(arg2);
                const float value431 = *reinterpret_cast<const float*>(value321);
                *reinterpret_cast<float*>(value321) = (callResult381 + value431);
            }
        }
    }
    return 0;
}
}   // namespace f4m_14063e4d0

// @f4 0x14063eaf0
// <lambda_dcd4d85f6c3aa5385f2cb37600196007>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14063eb00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_dcd4d85f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14063eb00

// @f4 0x14063eb70
// <lambda_16ae1485751268c3fc08b74bea287bf3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14063eb80 {
extern char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* registry, void* item, uint32_t value);

struct ItemRegisterVisitor14063eb80 {
    uint32_t value;

    bool operator()(void* const& item) const;
};

// src: reasoned name (visitor: registers each non-null item with the global registry; never stops the walk)
bool ItemRegisterVisitor14063eb80::operator()(void* const& item) const
{
    if (item)
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, item, value);
    return false;
}
}   // namespace f4m_14063eb80

// @f4 0x14063ec00
// <lambda_88ea4e13d009b76a32df27a881295bfd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14063ec10 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_88ea4e13_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14063ec10

// @f4 0x14063ec50
// <lambda_88ea4e13d009b76a32df27a881295bfd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14063ec60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_88ea4e13(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14063ec60

// @f4 0x14063ecd0
// <lambda_3a4f42760e0de217c1ef153d10d9c68b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14063ece0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_3a4f4276_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14063ece0

// @f4 0x14063ecf0
// <lambda_3a4f42760e0de217c1ef153d10d9c68b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14063ed00 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_3a4f4276(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14063ed00

// @f4 0x14063ed20
// bhkNPCollisionObject::GetProperty<unsigned int>   bhknpcollisionobject.h:292
namespace f4m_14063ed30 {
struct hknpBodyId_14063ed30
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    uint32_t m_value;
};

class hknpThreadSafetyCheck_14063ed30
{
public:
    // acquireReadAccess
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    // releaseReadAccess
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
};

namespace hknpBodyManager_14063ed30
{
struct PropertyBuffer_14063ed30
{
    char pad00[8];
    uint32_t* m_occupancy;          // 0x08
    char pad10[8];
    uint32_t m_numEntries;          // 0x18
    char pad1c[4];
    char* m_data;                   // 0x20

    bool isOccupied(uint32_t id) const { return (m_occupancy[(int)id >> 5] >> (id & 0x1f)) & 1; }
};
}

template <class K> struct hkMapOperations_14063ed30 {};

template <class K, class V, class Ops>
class hkMapBase_14063ed30
{
public:
    // getWithDefault
    V hkMapBase_getWithDefault(K key, V def) const throw();
    void* m_elem;
    uint32_t m_numElems;
    uint32_t m_hashMod;
};

class hknpBSWorld_14063ed30
{
public:
    char pad000[0x58];
    hkMapBase_14063ed30<unsigned short, hknpBodyManager_14063ed30::PropertyBuffer_14063ed30*, hkMapOperations_14063ed30<unsigned short> > m_propertyMap;   // 0x58
    char pad068[0x690 - 0x68];
    mutable hknpThreadSafetyCheck_14063ed30 m_threadSafetyCheck;      // 0x690

    struct ReadLock_14063ed30
    {
        ReadLock_14063ed30(hknpThreadSafetyCheck_14063ed30& c) : m_check(c) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
        ~ReadLock_14063ed30() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
        hknpThreadSafetyCheck_14063ed30& m_check;
    };
    template <class T>
    __forceinline T* getProp(hknpBodyId_14063ed30 id, unsigned short key) const
    {
        hknpBodyManager_14063ed30::PropertyBuffer_14063ed30* buffer = m_propertyMap.hkMapBase_getWithDefault(key, 0);
        if (buffer && buffer->m_numEntries > id.m_value && buffer->isOccupied(id.m_value))
            return (T*)buffer->m_data + id.m_value;
        return 0;
    }
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId_14063ed30 id, unsigned short key) const
    {
        ReadLock_14063ed30 lock(m_threadSafetyCheck);
        return getProp<T>(id, key);
    }
};

class bhkPhysicsSystem_14063ed30
{
public:
    const hknpBSWorld_14063ed30* bhkPhysicsSystem_getWorld() const throw();   // getWorld
};

template <class T>
class NiPointer_14063ed30 { public: T* m_pObject; };

class bhkNPCollisionObject_14063ed30
{
public:
    bool bhkNPCollisionObject_GetProperty_2(unsigned short key, unsigned int& arPropOut) const;
    hknpBodyId_14063ed30 bhkNPCollisionObject_GetBodyId() const throw();   // GetBodyId

    char pad00[0x20];
    NiPointer_14063ed30<bhkPhysicsSystem_14063ed30> spSystem;       // 0x20
    uint32_t uiSystemBodyIdx;                   // 0x28
};

// addr: 0x14063ed30
// src: public symbol name, PC_PDB_2019 0x14063ed30
// bhkNPCollisionObject::GetProperty<unsigned int>(key, arPropOut)
bool bhkNPCollisionObject_14063ed30::bhkNPCollisionObject_GetProperty_2(unsigned short key, unsigned int& arPropOut) const
{
    uint32_t* prop = 0;
    hknpBodyId_14063ed30 bodyId = bhkNPCollisionObject_GetBodyId();
    if (bodyId.isValid())
    {
        prop = spSystem.m_pObject->bhkPhysicsSystem_getWorld()->getBodyProperty<uint32_t>(bodyId, key);
        if (prop)
            arPropOut = *prop;
    }
    return prop != 0;
}
}   // namespace f4m_14063ed30

// @f4 0x14063edf0
// bhkNPCollisionObject::GetProperty<float>   bhknpcollisionobject.h:292
namespace f4m_14063ee00 {
struct hknpBodyId_14063ed30
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    uint32_t m_value;
};

class hknpThreadSafetyCheck_14063ed30
{
public:
    // acquireReadAccess
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    // releaseReadAccess
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
};

namespace hknpBodyManager_14063ed30
{
struct PropertyBuffer_14063ed30
{
    char pad00[8];
    uint32_t* m_occupancy;          // 0x08
    char pad10[8];
    uint32_t m_numEntries;          // 0x18
    char pad1c[4];
    char* m_data;                   // 0x20

    bool isOccupied(uint32_t id) const { return (m_occupancy[(int)id >> 5] >> (id & 0x1f)) & 1; }
};
}

template <class K> struct hkMapOperations_14063ed30 {};

template <class K, class V, class Ops>
class hkMapBase_14063ed30
{
public:
    // getWithDefault
    V hkMapBase_getWithDefault(K key, V def) const throw();
    void* m_elem;
    uint32_t m_numElems;
    uint32_t m_hashMod;
};

class hknpBSWorld_14063ed30
{
public:
    char pad000[0x58];
    hkMapBase_14063ed30<unsigned short, hknpBodyManager_14063ed30::PropertyBuffer_14063ed30*, hkMapOperations_14063ed30<unsigned short> > m_propertyMap;   // 0x58
    char pad068[0x690 - 0x68];
    mutable hknpThreadSafetyCheck_14063ed30 m_threadSafetyCheck;      // 0x690

    struct ReadLock_14063ed30
    {
        ReadLock_14063ed30(hknpThreadSafetyCheck_14063ed30& c) : m_check(c) { m_check.hknpThreadSafetyCheck_acquireReadAccess(); }
        ~ReadLock_14063ed30() { m_check.hknpThreadSafetyCheck_releaseReadAccess(); }
        hknpThreadSafetyCheck_14063ed30& m_check;
    };
    template <class T>
    __forceinline T* getProp(hknpBodyId_14063ed30 id, unsigned short key) const
    {
        hknpBodyManager_14063ed30::PropertyBuffer_14063ed30* buffer = m_propertyMap.hkMapBase_getWithDefault(key, 0);
        if (buffer && buffer->m_numEntries > id.m_value && buffer->isOccupied(id.m_value))
            return (T*)buffer->m_data + id.m_value;
        return 0;
    }
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId_14063ed30 id, unsigned short key) const
    {
        ReadLock_14063ed30 lock(m_threadSafetyCheck);
        return getProp<T>(id, key);
    }
};

class bhkPhysicsSystem_14063ed30
{
public:
    const hknpBSWorld_14063ed30* bhkPhysicsSystem_getWorld() const throw();   // getWorld
};

template <class T>
class NiPointer_14063ed30 { public: T* m_pObject; };

class bhkNPCollisionObject_14063ed30
{
public:
    bool bhkNPCollisionObject_GetProperty(unsigned short key, unsigned int& arPropOut) const;
    hknpBodyId_14063ed30 bhkNPCollisionObject_GetBodyId() const throw();   // GetBodyId

    char pad00[0x20];
    NiPointer_14063ed30<bhkPhysicsSystem_14063ed30> spSystem;       // 0x20
    uint32_t uiSystemBodyIdx;                   // 0x28
};

// addr: 0x14063ed30
// src: public symbol name, PC_PDB_2019 0x14063ed30
// bhkNPCollisionObject::GetProperty<unsigned int>(key, arPropOut)
bool bhkNPCollisionObject_14063ed30::bhkNPCollisionObject_GetProperty(unsigned short key, unsigned int& arPropOut) const
{
    uint32_t* prop = 0;
    hknpBodyId_14063ed30 bodyId = bhkNPCollisionObject_GetBodyId();
    if (bodyId.isValid())
    {
        prop = spSystem.m_pObject->bhkPhysicsSystem_getWorld()->getBodyProperty<uint32_t>(bodyId, key);
        if (prop)
            arPropOut = *prop;
    }
    return prop != 0;
}
}   // namespace f4m_14063ee00

// @f4 0x14063f100
// bhkNPCollisionObject::SetProperty<unsigned int>   bhknpcollisionobject.h:316
namespace f4m_14063f110 {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId_14063f190 {
    unsigned int value;
    BodyId_14063f190() {}
};

struct ThreadSafetyCheck_14063f190 {
    uint8_t unk00[8];
};

struct BodyManager_14063f190 {
    uint8_t unk00[0x680];
};

struct World_14063f190 {
    uint8_t unk00[0x10];
    BodyManager_14063f190 bodyManager;
    ThreadSafetyCheck_14063f190 threadSafety;
};

struct PhysicsSystem_14063f190;

struct CollisionObject_14063f190 {
    uint8_t unk00[0x20];
    PhysicsSystem_14063f190* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId_14063f190 bhkNPCollisionObject_GetBodyId() const throw();
    bool bhkNPCollisionObject_SetProperty(unsigned short key, const float& arProp);
};

World_14063f190* bhkPhysicsSystem_accessWorld(PhysicsSystem_14063f190* system) throw();
void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063f190* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063f190* check) throw();
void hknpBodyManager_setProperty(BodyManager_14063f190* manager, BodyId_14063f190 id, unsigned short key, const float& value) throw();

struct WriteGuard_14063f190 {
    ThreadSafetyCheck_14063f190& check;
    WriteGuard_14063f190(ThreadSafetyCheck_14063f190& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063f190() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

bool CollisionObject_14063f190::bhkNPCollisionObject_SetProperty(unsigned short key, const float& arProp)
{
    BodyId_14063f190 tmp = bhkNPCollisionObject_GetBodyId();
    BodyId_14063f190 bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World_14063f190* world = bhkPhysicsSystem_accessWorld(spSystem);
        WriteGuard_14063f190 guard(world->threadSafety);
        hknpBodyManager_setProperty(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace f4m_14063f110

// @f4 0x14063f180
// bhkNPCollisionObject::SetProperty<float>   bhknpcollisionobject.h:316
namespace f4m_14063f190 {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId_14063f190 {
    unsigned int value;
    BodyId_14063f190() {}
};

struct ThreadSafetyCheck_14063f190 {
    uint8_t unk00[8];
};

struct BodyManager_14063f190 {
    uint8_t unk00[0x680];
};

struct World_14063f190 {
    uint8_t unk00[0x10];
    BodyManager_14063f190 bodyManager;
    ThreadSafetyCheck_14063f190 threadSafety;
};

struct PhysicsSystem_14063f190;

struct CollisionObject_14063f190 {
    uint8_t unk00[0x20];
    PhysicsSystem_14063f190* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId_14063f190 bhkNPCollisionObject_GetBodyId() const throw();
    bool bhkNPCollisionObject_SetProperty_2(unsigned short key, const float& arProp);
};

World_14063f190* bhkPhysicsSystem_accessWorld(PhysicsSystem_14063f190* system) throw();
void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063f190* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063f190* check) throw();
void hknpBodyManager_setProperty_2(BodyManager_14063f190* manager, BodyId_14063f190 id, unsigned short key, const float& value) throw();

struct WriteGuard_14063f190 {
    ThreadSafetyCheck_14063f190& check;
    WriteGuard_14063f190(ThreadSafetyCheck_14063f190& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063f190() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

bool CollisionObject_14063f190::bhkNPCollisionObject_SetProperty_2(unsigned short key, const float& arProp)
{
    BodyId_14063f190 tmp = bhkNPCollisionObject_GetBodyId();
    BodyId_14063f190 bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World_14063f190* world = bhkPhysicsSystem_accessWorld(spSystem);
        WriteGuard_14063f190 guard(world->threadSafety);
        hknpBodyManager_setProperty_2(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace f4m_14063f190

// @f4 0x14063f200
// bhkNPCollisionObject::SetProperty<bool>   bhknpcollisionobject.h:316
namespace f4m_14063f210 {
// addr: 0x14063f190
// src: public symbol names, PC_PDB_2019 0x14063f190

struct BodyId_14063f190 {
    unsigned int value;
    BodyId_14063f190() {}
};

struct ThreadSafetyCheck_14063f190 {
    uint8_t unk00[8];
};

struct BodyManager_14063f190 {
    uint8_t unk00[0x680];
};

struct World_14063f190 {
    uint8_t unk00[0x10];
    BodyManager_14063f190 bodyManager;
    ThreadSafetyCheck_14063f190 threadSafety;
};

struct PhysicsSystem_14063f190;

struct CollisionObject_14063f190 {
    uint8_t unk00[0x20];
    PhysicsSystem_14063f190* spSystem;
    unsigned int uiSystemBodyIdx;
    BodyId_14063f190 bhkNPCollisionObject_GetBodyId() const throw();
    bool bhkNPCollisionObject_SetProperty_3(unsigned short key, const float& arProp);
};

World_14063f190* bhkPhysicsSystem_accessWorld(PhysicsSystem_14063f190* system) throw();
void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063f190* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063f190* check) throw();
void hknpBodyManager_setProperty_3(BodyManager_14063f190* manager, BodyId_14063f190 id, unsigned short key, const float& value) throw();

struct WriteGuard_14063f190 {
    ThreadSafetyCheck_14063f190& check;
    WriteGuard_14063f190(ThreadSafetyCheck_14063f190& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063f190() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

bool CollisionObject_14063f190::bhkNPCollisionObject_SetProperty_3(unsigned short key, const float& arProp)
{
    BodyId_14063f190 tmp = bhkNPCollisionObject_GetBodyId();
    BodyId_14063f190 bodyId = tmp;
    if (bodyId.value != 0x7fffffff) {
        World_14063f190* world = bhkPhysicsSystem_accessWorld(spSystem);
        WriteGuard_14063f190 guard(world->threadSafety);
        hknpBodyManager_setProperty_3(&world->bodyManager, bodyId, key, arProp);
    }
    return false;
}
}   // namespace f4m_14063f210

// @f4 0x14063f280
// BSVisit::TraverseScenegraphNPCollision<<lambda_499c6ed87d954dd74f7438dfd3fff99b> >   bsnodevisitation.h:241
namespace f4m_14063f290 {
struct Node_14063f290;
struct Leaf_14063f290;

class Object_14063f290 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14063f290* AsNode();
};

class SubObject_14063f290 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void* UnkC8();
};

struct Node_14063f290 {
    uint8_t unk00[0x100];
    SubObject_14063f290* sub;       
    uint8_t unk108[0x20];
    Object_14063f290** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct SubInner_14063f290 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct SubInner2_14063f290 {
    uint8_t unk00[0x108];
    uint8_t flags;                  
};

float bhkNPCollisionObject_GetMass(SubObject_14063f290* sub);

int BSVisit_TraverseScenegraphNPCollision(Object_14063f290* object, float** accumulator)
{
    int result = 0;
    if (object) {
        SubObject_14063f290* sub = ((Node_14063f290*)object)->sub;
        if (sub) {
            if (sub->UnkC8()) {
                SubInner_14063f290* inner = (SubInner_14063f290*)sub;
                if (inner->unk10) {
                    SubInner2_14063f290* inner2 = (SubInner2_14063f290*)inner->unk10;
                    if (!(inner2->flags & 1)) {
                        float* target = *accumulator;
                        float value = bhkNPCollisionObject_GetMass(sub);
                        *target = *target + value;
                    }
                }
                result = 0;
            }
        }

        Node_14063f290* node = object->AsNode();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14063f290* child = node->children[i];
                result = BSVisit_TraverseScenegraphNPCollision(child, accumulator);
            }
        }
    }
    return result;
}
}   // namespace f4m_14063f290

// @f4 0x14063f360
// BSVisit::TraverseScenegraphNPCollision<<lambda_4e443c26aab38b6b8e0f3e4d1c27e77f> >   bsnodevisitation.h:241
namespace f4m_14063f370 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_4e443c26_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_4(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_4e443c26_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_4(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14063f370

// @f4 0x14063f440
// BSVisit::TraverseScenegraphNPCollision<<lambda_622235e126c53d08161d8a044f5cbbad> >   bsnodevisitation.h:241
namespace f4m_14063f450 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_622235e1_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_622235e1_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14063f450

// @f4 0x14063f520
// BSVisit::TraverseScenegraphNPCollision<<lambda_b390bd1ba3a0d0f4a3b2bcd590a8e724> >   bsnodevisitation.h:241
namespace f4m_14063f530 {
extern "C" void* bhkNPCollisionObject_GetShape(void* c);
extern "C" uint32_t bhkUtilFunctions_GetTriangleCountOfShape(void* p);

struct NiNode_14063f530;
struct ColObj_14063f530 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void* Check();

};
struct NiAVObject_14063f530 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_14063f530* IsNode();
    uint8_t pad08[0xf8];
    ColObj_14063f530* colObj;
};
struct NiNode_14063f530 : public NiAVObject_14063f530 {
    uint8_t pad108[0x20];
    NiAVObject_14063f530** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_14063f530 {
    uint32_t* pTotal;
    uint32_t operator()(ColObj_14063f530* c) const {
        *pTotal += bhkUtilFunctions_GetTriangleCountOfShape(bhkNPCollisionObject_GetShape(c));
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x14063f530
uint32_t Traverse_14063f530(NiAVObject_14063f530* obj, Functor_14063f530& fn) {
    uint32_t res = 0;
    if (obj) {
        ColObj_14063f530* col = obj->colObj;
        if (col && col->Check()) {
            res = fn(col);
        }
        NiNode_14063f530* node = obj->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject_14063f530* child = node->children[i];
                res = Traverse_14063f530(child, fn);
            }
        }
    }
    return res;
}
}   // namespace f4m_14063f530

// @f4 0x14063f5f0
// BSVisit::TraverseScenegraphNPCollision<<lambda_f5df66dfe4da355a45664a0b453908c5> >   bsnodevisitation.h:241
namespace f4m_14063f600 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_f5df66df_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_5(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_f5df66df_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_5(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14063f600

// @f4 0x14063f8b0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_14063f8c0 {
struct hkVector4_14063f8c0
{
    __m128 m_quad;
};

struct hkTransform_14063f8c0
{
    hkVector4_14063f8c0 m_col0;
    hkVector4_14063f8c0 m_col1;
    hkVector4_14063f8c0 m_col2;
    hkVector4_14063f8c0 m_translation;
};

struct QueryFilterData_14063f8c0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_14063f8c0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_14063f8c0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_14063f8c0 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_14063f8c0* queryFilterData, void* targetShape, hkTransform_14063f8c0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_14063f8c0* targetFilterData, void* queryInfo, const hkTransform_14063f8c0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_14063f8c0 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_14063f8c0

// @f4 0x14063fa30
// hknpBodyManager::getProperty<unsigned int>   hknpbodymanager.inl:276
namespace f4m_14063fa40 {
// The lookup table that owns the bit set and its entries.  src: reasoned name
struct BitTable
{
    char pad0[8];
    unsigned int* m_pBits;      // +0x08
    char pad10[8];
    unsigned int m_uiCount;     // +0x18
    char pad1C[4];
    unsigned int* m_pEntries;   // +0x20
};

// Resolves the table for the id.  src: reasoned name
void* hkMapBase_getWithDefault(void* aOwner, unsigned int aId, unsigned int aFlags);

// The index the lookup uses.  src: reasoned name
struct IndexArg
{
    int m_iIndex;  // +0x00
};

// Returns the entry for the index when the table has it and its bit is set.
// src: reasoned name
unsigned int* hknpBodyManager_getProperty(void* aOwner, IndexArg aIndexArg, unsigned short aId)
{
    BitTable* table = (BitTable*)hkMapBase_getWithDefault((char*)aOwner + 0x48, aId, 0);
    unsigned int* result = NULL;
    unsigned int index = aIndexArg.m_iIndex;
    if (table && table->m_uiCount > index
        && ((table->m_pBits[(int)index >> 5] >> (index & 0x1F)) & 1) != 0)
        result = &table->m_pEntries[index];
    return result;
}
}   // namespace f4m_14063fa40

// @f4 0x14063fa90
// hknpBodyManager::getProperty<float>   hknpbodymanager.inl:276
namespace f4m_14063faa0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Returns body `id`'s value of property `key`, or null if it has none.
    // src: PC_PDB_2019 0x14063faa0
    template<typename T>
    T* getProperty(hknpBodyId id, hkUint16 key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && static_cast<unsigned int>(buffer->m_occupancy.m_numBits) > id.value() && buffer->m_occupancy.get(id.value()))
        {
            return &static_cast<T*>(buffer->m_properties)[id.value()];
        }
        return 0;
    }

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
        template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template float* hknpBodyManager::getProperty<float>(hknpBodyId id, hkUint16 key) const;
}   // namespace f4m_14063faa0

// @f4 0x14063faf0
// hknpBodyManager::getProperty<bool>   hknpbodymanager.inl:276
namespace f4m_14063fb00 {
struct hknpBodyId { unsigned m_value; };
template<class Key> struct hkMapOperations {};
template<class Key, class Value, class Ops> class hkMapBase {
public:
    Value getWithDefault(Key key, Value fallback) const;
};
struct BodyArray { void* data; int size; unsigned capacityAndFlags; };
// src: PC_PDB_2019 0x14063fb00
class hknpBodyManager {
public:
    struct PropertyBuffer {
        unsigned long long elementSize;
        unsigned* words;
        int wordCount;
        int capacity;
        unsigned bitCount;
        void* values;
        bool contains(int bit) const {
            return ((words[static_cast<intptr_t>(bit) >> 5] >> (bit & 31)) & 1) != 0;
        }
    };
    void* world;
    void* motionManager;
    BodyArray bodies;
    bool userOwned;
    hknpBodyId firstFree;
    BodyArray previousAabbs;
    BodyArray names;
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > propertyMap;

    template<class T> T* getProperty(hknpBodyId bodyId, unsigned short key) const {
        PropertyBuffer* buffer = propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->bitCount > bodyId.m_value && buffer->contains(bodyId.m_value))
            return static_cast<T*>(buffer->values) + bodyId.m_value;
        return 0;
    }
};
template bool* hknpBodyManager::getProperty<bool>(hknpBodyId, unsigned short) const;
}   // namespace f4m_14063fb00

// @f4 0x14063fb50
// hknpWorld::setBodyProperty<unsigned int>   hknpworld.inl:431
namespace f4m_14063fb60 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpBodyManager_setProperty(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063fbd0() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World_14063fbd0::hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    hknpBodyManager_setProperty(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_14063fb60

// @f4 0x14063fbc0
// hknpWorld::setBodyProperty<float>   hknpworld.inl:431
namespace f4m_14063fbd0 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpBodyManager_setProperty_2(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void hknpWorld_setBodyProperty_2(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063fbd0() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World_14063fbd0::hknpWorld_setBodyProperty_2(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    hknpBodyManager_setProperty_2(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_14063fbd0

// @f4 0x14063fc30
// hknpWorld::setBodyProperty<bool>   hknpworld.inl:431
namespace f4m_14063fc40 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpBodyManager_setProperty_3(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void hknpWorld_setBodyProperty_3(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063fbd0() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World_14063fbd0::hknpWorld_setBodyProperty_3(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    hknpBodyManager_setProperty_3(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_14063fc40

// @f4 0x14063fca0
// hknpBodyManager::setProperty<unsigned int>   hknpbodymanager.inl:244
namespace f4m_14063fcb0 {
struct Chunk_14063fcb0
{
    char pad00[8];
    uint32_t* bits;             // 0x08
    char pad10[8];
    uint32_t size;              // 0x18
    uint32_t* values;           // 0x20
};

struct Index_14063fcb0 { int value; };

struct Map_14063fcb0
{
    char pad00[0x1c];
    uint32_t capacityAndFlags;  // 0x1c
    char pad20[0x28];
    char entries[0x14];         // 0x48

    void hknpBodyManager_setProperty(Index_14063fcb0 index, uint16_t key, const uint32_t* value);
};

Chunk_14063fcb0* hkMapBase_getWithDefault(void* map, uint16_t key, void* extra) throw();
Chunk_14063fcb0* hknpBodyManager_PropertyBuffer_construct(int count, uint32_t capacity, Chunk_14063fcb0* old) throw();
void hknpBodyManager_PropertyBuffer_destruct(Chunk_14063fcb0* old) throw();
void hkMapBase_insert(void* map, void* table, uint16_t key, Chunk_14063fcb0* chunk) throw();
extern char hkContainerHeapAllocator_s_alloc;

void Map_14063fcb0::hknpBodyManager_setProperty(Index_14063fcb0 idx, uint16_t key, const uint32_t* value)
{
    Chunk_14063fcb0* chunk = hkMapBase_getWithDefault(&entries, key, 0);
    if (!chunk) {
        chunk = hknpBodyManager_PropertyBuffer_construct(4, capacityAndFlags & 0x3fffffff, 0);
        hkMapBase_insert(&entries, &hkContainerHeapAllocator_s_alloc, key, chunk);
    } else if ((uint32_t)idx.value >= chunk->size) {
        Chunk_14063fcb0* bigger = hknpBodyManager_PropertyBuffer_construct(4, capacityAndFlags & 0x3fffffff, chunk);
        hknpBodyManager_PropertyBuffer_destruct(chunk);
        chunk = bigger;
        hkMapBase_insert(&entries, &hkContainerHeapAllocator_s_alloc, key, chunk);
    }
    int64_t word = (int64_t)idx.value >> 5;
    uint32_t* bits = chunk->bits;
    uint32_t mask = 1 << (idx.value & 0x1f);
    bits[word] |= mask;
    chunk->values[(uint32_t)idx.value] = *value;
}
}   // namespace f4m_14063fcb0

// @f4 0x14063fd80
// hknpBodyManager::setProperty<float>   hknpbodymanager.inl:244
namespace f4m_14063fd90 {
class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

template <typename KEY>
struct hkMapOperations {};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    VAL getWithDefault(KEY key, VAL def) const;
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        unsigned char pad00[0x08];
        unsigned int* m_validBits;
        unsigned char pad10[0x08];
        unsigned int m_capacity;
        unsigned char pad1C[0x04];
        void* m_data;

        static PropertyBuffer* construct(int elementSize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);
    };

    unsigned char pad00[0x1C];
    int m_bodiesCapacityAndFlags;
    unsigned char pad20[0x28];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>> m_propertyMap;

    template <typename T>
    void setProperty(hknpBodyId bodyId, unsigned short key, const T& value);
};

// src: PC_PDB_2019 0x14063fd90
template <>
void hknpBodyManager::setProperty<float>(hknpBodyId bodyId, unsigned short key, const float& value) {
    PropertyBuffer* buf = m_propertyMap.getWithDefault(key, nullptr);
    if (!buf) {
        buf = PropertyBuffer::construct(sizeof(float), m_bodiesCapacityAndFlags & 0x3fffffff, nullptr);
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buf);
    } else if (bodyId.m_serialAndIndex >= buf->m_capacity) {
        PropertyBuffer* newBuf = PropertyBuffer::construct(sizeof(float), m_bodiesCapacityAndFlags & 0x3fffffff, buf);
        PropertyBuffer::destruct(buf);
        buf = newBuf;
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buf);
    }

    int idx = static_cast<int>(bodyId.m_serialAndIndex);
    buf->m_validBits[idx >> 5] |= (1u << (idx & 31));
    static_cast<float*>(buf->m_data)[bodyId.m_serialAndIndex] = value;
}
}   // namespace f4m_14063fd90

// @f4 0x14063fe60
// hknpBodyManager::setProperty<bool>   hknpbodymanager.inl:244
namespace f4m_14063fe70 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

        // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x14063fe70
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<bool>(hknpBodyId id, hkUint16 key, const bool& value);
}   // namespace f4m_14063fe70

// @f4 0x14063ff50
// hknpShapeKeyIterator<64>::hknpShapeKeyIterator<64>   hknpshapekeyiterator.inl:13
namespace f4m_14063ff60 {
struct Source_14063ff60
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual uint32_t Slot20(uint32_t* a, uint32_t b, uint32_t c, void* d);
};

struct Params_14063ff60
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Holder_14063ff60
{
    Source_14063ff60* source;   // 0x00
    Params_14063ff60 params;    // 0x08
    uint32_t id;                // 0x20
    char pad[0xfc];
    uint32_t result;            // 0x120
    uint32_t result2;           // 0x124
};

Holder_14063ff60* hknpShapeKeyIterator_ctor(Holder_14063ff60* self, Source_14063ff60* source, const Params_14063ff60* params)
{
    self->source = source;
    Params_14063ff60* p = &self->params;
    p->a = params->a;
    p->b = params->b;
    p->c = params->c;
    uint32_t* pid = &self->id;
    *pid = 0xffffffff;
    self->result = self->source->Slot20(pid, 0x40, 0xffffffff, p);
    self->result2 = 0;
    return self;
}
}   // namespace f4m_14063ff60

// @f4 0x140640070
// hknpShapeQueryInterface::getClosestPoints   hknpshapequeryinterface.inl:245
namespace f4m_140640080 {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;

class hknpShape : public hkReferencedObject
{
public:
    hkReal getConvexRadius() const { return m_convexRadius; }

private:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUlong m_userData;
};

struct hknpClosestPointsQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUlong m_reserved;
    const hknpShape* m_shape;
    hkReal m_maxDistance;

    hkReal getMaxDistance() const { return m_maxDistance; }
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeScaling
{
    hkPadSpu<hkReal> m_convexRadius;
    hkBool32 m_isScaled;
    hkBool32 m_isFlipped;
    hkVector4f m_scale;
    hkVector4f m_offset;

    hknpShapeScaling(const hknpShapeScaling& other)
        : m_isScaled(other.m_isScaled), m_isFlipped(other.m_isFlipped), m_scale(other.m_scale), m_offset(other.m_offset)
    {
        m_convexRadius = other.m_convexRadius;
    }
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hknpShapeScaling m_shapeScaling;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : m_body(other.m_body), m_rootShape(other.m_rootShape), m_parentShape(other.m_parentShape),
          m_shapeKeyPath(other.m_shapeKeyPath), m_shapeToWorld(other.m_shapeToWorld), m_shapeKeyMask(nullptr),
          m_shapeScaling(other.m_shapeScaling)
    {}
};

class hknpCollisionQueryCollector
{
public:
    const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
    void setEarlyOutThreshold(hkSimdFloat32Parameter threshold) { m_earlyOutThreshold = threshold; }

private:
    virtual ~hknpCollisionQueryCollector();
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
                          const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                          const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                          const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
                          hknpCollisionQueryCollector* collector) const;
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    bool memoryAvailable() const { return m_end < m_capacityMinusPadding; }
    TimerCommand* getEnd() const { return m_end; }
    void setEnd(TimerCommand* end) { m_end = end; }

    void addTimerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* command = getEnd();
            command->m_command = name;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            setEnd(command + 1);
        }
    }

private:
    TimerCommand* m_start;
    TimerCommand* m_end;
    TimerCommand* m_capacity;
    TimerCommand* m_capacityMinusPadding;
};

extern const char DAT_142c630d0[]; // Monitor timer end command.

inline void endQueryTimer(hkMonitorStream& monitor)
{
    monitor.addTimerCommand(DAT_142c630d0);
}

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

class hknpShapeQueryInterface
{
public:
    static void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape,
                                 const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                                 hknpCollisionQueryCollector* collector);
};

namespace
{
__forceinline hkVector4f inverseRotateQueryColumn(const hkMatrix3f& rotation, hkVector4fParameter column)
{
    hkVector4f x = rotation.getColumn<0>();
    hkVector4f y = rotation.getColumn<1>();
    hkVector4f z = rotation.getColumn<2>();
    const __m128 xyLow = _mm_unpacklo_ps(x.getQuad(), y.getQuad());
    const __m128 rowZ = _mm_shuffle_ps(_mm_unpackhi_ps(x.getQuad(), y.getQuad()), z.getQuad(), _MM_SHUFFLE(3, 2, 1, 0));
    x.getQuad() = _mm_movelh_ps(xyLow, z.getQuad());
    y.getQuad() = _mm_shuffle_ps(_mm_movehl_ps(x.getQuad(), xyLow), z.getQuad(), _MM_SHUFFLE(3, 1, 1, 0));
    z.getQuad() = rowZ;

    const __m128 columnX = _mm_shuffle_ps(column.getQuad(), column.getQuad(), _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 columnY = _mm_shuffle_ps(column.getQuad(), column.getQuad(), _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 columnZ = _mm_shuffle_ps(column.getQuad(), column.getQuad(), _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 productX = _mm_mul_ps(x.getQuad(), columnX);
    const __m128 productY = _mm_mul_ps(y.getQuad(), columnY);
    const __m128 productZ = _mm_mul_ps(columnZ, z.getQuad());
    hkVector4f result;
    result.getQuad() = _mm_add_ps(_mm_add_ps(productX, productY), productZ);
    return result;
}

__forceinline void setQueryToTarget(hkTransformf& result, const hkTransformf& targetToWorld, const hkTransformf& queryToWorld)
{
    int column = 3;
    do
    {
        result.getColumn(column) = inverseRotateQueryColumn(targetToWorld.getRotation(), queryToWorld.getColumn(column));
    } while (--column >= 0);

    hkVector4f translation;
    translation.setSub(queryToWorld.getTranslation(), targetToWorld.getTranslation());
    result.getTranslation()._setRotatedInverseDir(targetToWorld.getRotation(), translation);
}
}

// src: shared symbol map
void hknpShapeQueryInterface::getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
                                               const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape,
                                               const hknpQueryFilterData& targetFilterData,
                                               const hknpShapeQueryInfo& targetShapeInfo,
                                               hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* monitor = hkMonitorStream_m_instance.getData();
    monitor->addTimerCommand("TtGetClosestPoints");

    hknpShapeQueryInfo queryInfo(queryShapeInfo);
    queryInfo.m_shapeScaling.m_convexRadius = query.m_shape->getConvexRadius();
    hknpShapeQueryInfo targetInfo(targetShapeInfo);
    targetInfo.m_shapeScaling.m_convexRadius = targetShape.getConvexRadius();

    const hkTransformf& queryToWorld = *queryShapeInfo.m_shapeToWorld;
    const hkTransformf& targetToWorld = *targetShapeInfo.m_shapeToWorld;
    hkTransformf queryToTarget;
    setQueryToTarget(queryToTarget, targetToWorld, queryToWorld);

    hkSimdFloat32 threshold;
    threshold.setMin(collector->getEarlyOutThreshold(), hkSimdFloat32::fromFloat(query.getMaxDistance()));
    collector->setEarlyOutThreshold(threshold);
    context->m_dispatcher->getClosestPoints(context, query, queryInfo, &targetShape, targetFilterData, targetInfo,
                                            queryToTarget, false, collector);

    endQueryTimer(*monitor);
}
}   // namespace f4m_140640080

// @f4 0x140640310
// hknpShapeQueryInterface::getClosestPoints   hknpshapequeryinterface.inl:222
namespace f4m_140640320 {
extern unsigned long hkMonitorStream_m_instance;     // monitor stream thread-local slot

class hknpShape;
class hknpCollisionQueryCollector;
struct hknpBody;
struct hknpShapeKeyMask;
class hknpCollisionFilter;
struct hknpCollisionQueryContext;

class hkMonitorStream
{
public:
	struct TimerCommand
	{
		const char* pUnknown00; // meaning unknown
		unsigned int uiUnknown08; // meaning unknown
	};

	char* pUnknown00; // meaning unknown
	TimerCommand* pUnknown08; // meaning unknown
	char* pUnknown10; // meaning unknown
	TimerCommand* pUnknown18; // meaning unknown
};

// src: reasoned
struct hknpMaterialId
{
	unsigned short uiUnknown00; // meaning unknown
};

// src: PC_PDB_2019 0x140828ed0
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId.uiUnknown00 = 0xffff;
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;                    // 0x00
	hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x04
	hkPadSpu<unsigned __int64> m_userData;          // 0x08
};

// src: reasoned
struct hknpShapeKeyPath
{
	hknpShapeKeyPath()
	{
		uiUnknown00 = 0xffffffff;
		iUnknown04 = 0;
	}

	unsigned int uiUnknown00; // meaning unknown
	int iUnknown04; // meaning unknown
};

// src: PC_PDB_2019 0x140828ed0
struct hknpShapeQueryInfo
{
	hknpShapeQueryInfo()
	{
		m_body = 0;
		m_rootShape = 0;
		m_parentShape = 0;
		m_shapeToWorld = 0;
		m_shapeKeyMask = 0;
		m_shapeConvexRadius = 0.0f;
		m_shapeIsScaled = 0;
		m_shapeScaleMode = 0;
		m_shapeScale.set(1.0f, 1.0f, 1.0f, 1.0f);
		m_shapeScaleOffset.setZero();
	}

	hkPadSpu<const hknpBody*> m_body;                   // 0x00
	hkPadSpu<const hknpShape*> m_rootShape;             // 0x08
	hkPadSpu<const hknpShape*> m_parentShape;           // 0x10
	hknpShapeKeyPath m_shapeKeyPath;                    // 0x18
	hkPadSpu<const hkTransformf*> m_shapeToWorld;       // 0x20
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;   // 0x28
	hkPadSpu<float> m_shapeConvexRadius;                // 0x30
	hkPadSpu<unsigned int> m_shapeIsScaled;             // 0x34
	hkPadSpu<unsigned int> m_shapeScaleMode;            // 0x38
	hkVector4f m_shapeScale;                            // 0x40
	hkVector4f m_shapeScaleOffset;                      // 0x50
};

// src: reasoned
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> pUnknown00; // meaning unknown
	hknpQueryFilterData unknown08; // meaning unknown
	hkPadSpu<unsigned char> uiUnknown18; // meaning unknown
};

// src: PC_PDB_2019 0x140640320
struct hknpClosestPointsQuery : hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;     // 0x20
	hkPadSpu<float> m_maxDistance;          // 0x28
};

// src: PC_PDB_2019 0x140640320
class hknpShape : public hkReferencedObject
{
public:
	unsigned short m_flags;             // 0x10
	unsigned char m_numShapeKeyBits;    // 0x12
	unsigned char m_dispatchType;       // 0x13
	float m_convexRadius;               // 0x14
};

// src: PC_PDB_2019 0x140640320
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;                        // 0x08
	hkSimdFloat32 m_earlyOutThreshold;  // 0x10
};

// src: PC_PDB_2019 0x1415789e0
class hknpCollisionQueryDispatcherBase
{
public:
	void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
		const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
		const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
		const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector) const;
};

// src: PC_PDB_2019 0x140640320
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x00
};

// src: PC_PDB_2019 0x140640320
class hknpShapeQueryInterface
{
public:
	static void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
		const hkTransformf& queryShapeToWorld, const hknpShape& targetShape,
		const hkTransformf& targetShapeToWorld, hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x140640320
void hknpShapeQueryInterface::getClosestPoints(hknpCollisionQueryContext* queryContext,
	const hknpClosestPointsQuery& query, const hkTransformf& queryShapeToWorld, const hknpShape& targetShape,
	const hkTransformf& targetShapeToWorld, hknpCollisionQueryCollector* collector)
{
	hkMonitorStream* monitorStream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	if (monitorStream->pUnknown08 < monitorStream->pUnknown18)
	{
		hkMonitorStream::TimerCommand* command = monitorStream->pUnknown08;
		command->pUnknown00 = "TtGetClosestPoints";
		command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
		monitorStream->pUnknown08 = command + 1;
	}

	hknpShapeQueryInfo queryShapeInfo;
	queryShapeInfo.m_shapeToWorld = &queryShapeToWorld;
	queryShapeInfo.m_shapeConvexRadius = query.m_shape.val()->m_convexRadius;

	hknpQueryFilterData targetShapeFilterData;

	hknpShapeQueryInfo targetShapeInfo;
	targetShapeInfo.m_shapeToWorld = &targetShapeToWorld;

	{
		hkMonitorStream* dispatcherMonitorStream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
		if (dispatcherMonitorStream->pUnknown08 < dispatcherMonitorStream->pUnknown18)
		{
			hkMonitorStream::TimerCommand* command = dispatcherMonitorStream->pUnknown08;
			command->pUnknown00 = "TtGetClosestPoints";
			command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
			dispatcherMonitorStream->pUnknown08 = command + 1;
		}

		hknpShapeQueryInfo queryInfo;
		queryInfo = queryShapeInfo;
		queryInfo.m_shapeConvexRadius = query.m_shape.val()->m_convexRadius;
		hknpShapeQueryInfo targetInfo;
		targetInfo = targetShapeInfo;
		targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;

		const hkTransformf& targetTransform = *targetInfo.m_shapeToWorld.val();
		const hkTransformf& queryTransform = *queryInfo.m_shapeToWorld.val();
		// Transform from the query shape space into the target shape space.
		hkTransformf queryToTarget;
		int i = 3;
		do
		{
			queryToTarget.getColumn(i)._setRotatedInverseDir(targetTransform.getRotation(), queryTransform.getColumn(i));
		} while (--i >= 0);
		hkVector4f translationDifference;
		translationDifference.setSub(queryTransform.getTranslation(), targetTransform.getTranslation());
		queryToTarget.getColumn(3)._setRotatedInverseDir(targetTransform.getRotation(), translationDifference);

		collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
			hkSimdFloat32::fromFloat(query.m_maxDistance.val()));

		queryContext->m_dispatcher->getClosestPoints(queryContext, query, queryInfo, &targetShape,
			targetShapeFilterData, targetInfo, queryToTarget, false, collector);

		if (dispatcherMonitorStream->pUnknown08 < dispatcherMonitorStream->pUnknown18)
		{
			hkMonitorStream::TimerCommand* command = dispatcherMonitorStream->pUnknown08;
			command->pUnknown00 = "Et";
			command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
			dispatcherMonitorStream->pUnknown08 = command + 1;
		}
	}

	if (monitorStream->pUnknown08 < monitorStream->pUnknown18)
	{
		hkMonitorStream::TimerCommand* command = monitorStream->pUnknown08;
		command->pUnknown00 = "Et";
		command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
		monitorStream->pUnknown08 = command + 1;
	}
}
}   // namespace f4m_140640320

// @f4 0x1406406e0
// hknpShapeKeyIterator<64>::next   hknpshapekeyiterator.inl:35
namespace f4m_1406406f0 {
typedef unsigned int hknpShapeKey;

class hknpShape
{
public:
    struct GetShapeKeysConfig
    {
        char data[0x18];
    };

    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey startKey, const GetShapeKeysConfig& config) const;   // 0xA0
};

template <int N>
class hknpShapeKeyIterator
{
public:
    void next();

    const hknpShape& m_shape;                   // 0x000
    hknpShape::GetShapeKeysConfig m_config;     // 0x008
    hknpShapeKey m_keys[N];                     // 0x020
    int m_numKeys;                              // 0x120
    int m_index;                                // 0x124
};

// src: PC_PDB_2019 0x1406406f0
template <int N>
void hknpShapeKeyIterator<N>::next()
{
    m_index++;
    if (m_numKeys == N && m_index >= N)
    {
        m_keys[0] = hknpShapeKey(-1);
        m_numKeys = m_shape.getShapeKeys(m_keys, N, m_keys[N - 1], m_config);
        m_index = 0;
    }
}

template class hknpShapeKeyIterator<64>;
}   // namespace f4m_1406406f0

// @f4 0x1429d9bd0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d9be0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d9be0

// @f4 0x1429d9c00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d9c10 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d9c10

// @f4 0x1429d9c10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d9c20 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d9c20

// @f4 0x1429d9c20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d9c30 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d9c30

// @f4 0x1429d9c30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d9c40 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d9c40

// @f4 0x1429d9c40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d9c50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d9c50

// @f4 0x1429d9c60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d9c70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d9c70

// @f4 0x1429d9c80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d9c90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d9c90

// @f4 0x1429d9c90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d9ca0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d9ca0

// @f4 0x1429d9cb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d9cc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d9cc0

// @f4 0x1429d9cd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d9ce0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d9ce0

// @f4 0x1429d9cf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d9d00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d9d00

// @f4 0x1429d9d10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d9d20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db834;
extern float DAT_1459db838;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db834 = fBS2HkScaleSC_f;
	DAT_1459db838 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d9d20

// @f4 0x1429d9d40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d9d50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db824;
extern float DAT_1459db828;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db824 = fHk2BSScaleSC;
	DAT_1459db828 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d9d50

// @f4 0x142b705f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b70600 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b70600() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b70600

// @f4 0x142b70650
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b70660 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b70660

// @f4 0x142b70660
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b70670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b70670

// @f4 0x142b70670
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b70680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b70680
