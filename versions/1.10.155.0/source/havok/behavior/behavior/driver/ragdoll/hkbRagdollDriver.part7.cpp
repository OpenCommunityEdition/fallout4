#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <Windows.h>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1416fd8f0
// hkbRagdollDriver::hkbRagdollDriver   hkbragdolldriver.cpp:168
namespace f4m_1416fd900 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hkbRagdollDriver@@QEAA@PEAVhkbCharacter@@_N@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Driver/Ragdoll/hkbRagdollDriver.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0, class T1> class hkCachedHashMap;
template<class T0> class hkQueue;
template<class T0, class T1> class hkStorageStringMap;
template<class T0, class T1> class hkStringMap;
class hkBitField;
class hkCriticalSection;
class hkPseudoRandomGenerator;
struct hkStringMapOperations;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaRaycastInterface;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbAssetBundle;
class hkbAssetLoader;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbCharacter;
class hkbCharacterController;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbDockingDriver;
class hkbDockingTarget;
class hkbEvent;
class hkbEventBase;
class hkbEventPayload;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbProjectStringData;
class hkbRagdollController;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSceneModifier;
class hkbScriptAssetLoader;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbTransitionEffect;
class hkbUnloadedAnimationListener;
class hkbVariableBindingSet;
class hkbVariableValueSet;
class hkbWorld;
struct hkbWorldEnums;
struct hkbWorldFromModelModeData;
class hkbWorldListener;
enum hkbNodeType {};
struct hkbWorldFromModelModeData
{
	enum WorldFromModelMode {};
	short m_poseMatchingBone0;
	short m_poseMatchingBone1;
	short m_poseMatchingBone2;
	hkEnum<hkbWorldFromModelModeData::WorldFromModelMode,signed char> m_mode;
};
class hkbRagdollDriver : public hkReferencedObject
{
public:
	hkbRagdollDriver(hkbCharacter * owner, bool autoAddRemoveRagdoll);
	float m_ragdollBlendOutTime;
	hkbWorldFromModelModeData m_worldFromModelModeData;
	hkBool m_autoAddRemoveRagdollToWorld;
	hkBool m_useAsynchronousStepping;
	hkBool m_wroteTransformToCharacter;
	hkQsTransformf m_lastWorldFromModel;
	hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
	hkPointerMap<hkReferencedObject *,unsigned int,hkContainerHeapAllocator> m_attachedRigidBodyToIndexMap;
	hkbCharacter* m_character;
	hkbRagdollInterface* m_ragdollInterface;
	hkQsTransformf* m_ragdollPoseWS;
	hkbRagdollController* m_ragdollPoweredController;
	hkbRagdollController* m_ragdollRigidBodyController;
	hkQsTransformf* m_ragdollPoseHiResLocal;
	hkQsTransformf* m_lastPoseLocal;
	int m_lastNumPoseLocal;
	float m_lastFrameRigidBodyOnFraction;
	float m_lastFramePoweredOnFraction;
	float m_timeRigidBodyControllerActive;
	float m_ragdollBlendOutTimeElapsed;
	hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
	hkBool m_firstGenerateAfterRigidBodyControllerActive;
	hkBool m_firstGenerateAfterPoweredControllerActive;
	hkBool m_isEnabled;
	hkBool m_isPoweredControllerEnabled;
	hkBool m_isRigidBodyControllerEnabled;
	hkBool m_ragdollPoseWasUsed;
	hkBool m_allBonesKeyframed;
	hkBool m_lastDriveHadPoweredRagdoll;
};
class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned __int64 m_userData;
	short m_currentLod;
	short m_numTracksInLod;
	hkbGeneratorOutput* m_generatorOutput;
	hkStringPtr m_name;
	hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
	hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
	hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
	hkRefPtr<hkbFootIkDriver> m_footIkDriver;
	hkRefPtr<hkbHandIkDriver> m_handIkDriver;
	hkRefPtr<hkbDockingDriver> m_dockingDriver;
	hkRefPtr<hkReferencedObject> m_aiControlDriver;
	hkRefPtr<hkbCharacterSetup> m_setup;
	hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
	hkRefPtr<hkbProjectData> m_projectData;
	hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
	hkbSpatialQueryInterface* m_spatialQueryInterface;
	hkbWorld* m_world;
	hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;
	hkbEventQueue* m_eventQueue;
	void* m_characterLuaState;
	hkbProjectAssetManager* m_assetManager;
	int m_capabilities;
	int m_effectiveCapabilities;
};
class hkbRagdollInterface : public hkReferencedObject
{
public:
};
class hkbRagdollController : public hkReferencedObject
{
public:
};
hkbRagdollDriver::hkbRagdollDriver(hkbCharacter * owner, bool autoAddRemoveRagdoll) throw()
    : hkReferencedObject(),
      m_ragdollBlendOutTime(0.0f),
      m_autoAddRemoveRagdollToWorld(autoAddRemoveRagdoll),
      m_useAsynchronousStepping(false),
      m_wroteTransformToCharacter(false),
      m_lastWorldFromModel(hkQsTransformf::IDENTITY),
      m_attachedRigidBodyToIndexMap(),
      m_character(owner),
      m_ragdollInterface(0),
      m_ragdollPoseWS(0),
      m_ragdollPoweredController(0),
      m_ragdollRigidBodyController(0),
      m_ragdollPoseHiResLocal(0),
      m_lastPoseLocal(0),
      m_lastNumPoseLocal(0),
      m_lastFrameRigidBodyOnFraction(0.0f),
      m_lastFramePoweredOnFraction(0.0f),
      m_timeRigidBodyControllerActive(0.0f),
      m_firstGenerateAfterRagdollIsAddedToWorld(true),
      m_firstGenerateAfterRigidBodyControllerActive(false),
      m_firstGenerateAfterPoweredControllerActive(false),
      m_isEnabled(true),
      m_isPoweredControllerEnabled(false),
      m_isRigidBodyControllerEnabled(false),
      m_ragdollPoseWasUsed(false),
      m_allBonesKeyframed(false),
      m_lastDriveHadPoweredRagdoll(false)
{
    m_ragdollBlendOutTimeElapsed = m_ragdollBlendOutTime;
    m_worldFromModelModeData.m_poseMatchingBone0 = -1;
    m_worldFromModelModeData.m_poseMatchingBone1 = -1;
    m_worldFromModelModeData.m_poseMatchingBone2 = -1;
    m_worldFromModelModeData.m_mode = (hkbWorldFromModelModeData::WorldFromModelMode)0;
    m_worldFromModelModeDataInternal = m_worldFromModelModeData;
}
}   // namespace f4m_1416fd900

// @f4 0x1416fd9b0
// hkbRagdollDriver::~hkbRagdollDriver   hkbragdolldriver.cpp:183
namespace f4m_1416fd9c0 {
struct Object;
struct Result1;
class Type2_58;
struct Result3;

struct Member58_Object
{
	char data[0x38];
};

struct Object
{
	void** pVtable;
	char pad08[0x50];
	Member58_Object k58;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned int ua0;
};

struct Result1
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

struct Result3
{
	char pad00[0x58];
	unsigned __int64 u58;
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
extern void* DAT_142dc1a88[];
extern void* DAT_142c4a7c0[];
void hkbRagdollDriver_setRagdollInterface(Object*, unsigned int);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void hkMemoryRouter_easyFree(unsigned __int64, unsigned __int64);
void hkMapBase_clearAndDeallocate(void*, void*);
void hkMapBase_dtor(void*);

void hkbRagdollDriver_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142dc1a88;
	hkbRagdollDriver_setRagdollInterface(apThis, 0);
	unsigned __int64 v0 = apThis->u98;
	if (v0)
	{
	unsigned int v1 = apThis->ua0;
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(v0, (v1 * 3) << 4);
	apThis->u98 = 0;
	}
	unsigned __int64 v2 = apThis->u90;
	if (v2)
	{
	Result3* r3 = (Result3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_easyFree(r3->u58, v2);
	apThis->u90 = 0;
	}
	hkMapBase_clearAndDeallocate(&apThis->k58, hkContainerHeapAllocator_s_alloc);
	hkMapBase_dtor(&apThis->k58);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_1416fd9c0

// @f4 0x1416fda80
// hkbRagdollDriver::setRagdollInterface   hkbragdolldriver.cpp:202
namespace f4m_1416fda90 {
class hkbRagdollController : public hkReferencedObject
{
};

struct hkbRagdollSkeleton
{
    char m_pad[0x30];
    unsigned short m_numBones;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const;
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual const hkbRagdollSkeleton* getSkeleton() const;
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void removeFromWorld();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void setNumBones(int numBones);
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    void setRagdollInterface(hkbRagdollInterface* ragdollInterface);

protected:
    void discardRagdollPoseWS();

    float m_ragdollBlendOutTime;
    char m_worldFromModelModeData[8];
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    char m_worldFromModelModeDataInternal[8];
    char m_attachedRigidBodyToIndexMap[16];
    void* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
    hkBool m_firstGenerateAfterRigidBodyControllerActive;
    hkBool m_firstGenerateAfterPoweredControllerActive;
};

extern void hkMapBase_clear(void* self);

// src: PC_PDB_2019 0x1416fda90
void hkbRagdollDriver::setRagdollInterface(hkbRagdollInterface* ragdollInterface)
{
    if (ragdollInterface)
    {
        ragdollInterface->addReference();
    }
    if (m_ragdollPoweredController)
    {
        m_ragdollPoweredController->removeReference();
        m_ragdollPoweredController = 0;
    }
    if (m_ragdollRigidBodyController)
    {
        m_ragdollRigidBodyController->removeReference();
        m_ragdollRigidBodyController = 0;
    }
    m_firstGenerateAfterRigidBodyControllerActive = true;
    m_firstGenerateAfterPoweredControllerActive = true;

    if (m_ragdollInterface)
    {
        if (m_autoAddRemoveRagdollToWorld && m_ragdollInterface->isInWorld())
        {
            m_ragdollInterface->removeFromWorld();
        }
        discardRagdollPoseWS();
        m_ragdollInterface->removeReference();
        m_ragdollInterface = 0;
    }

    if (ragdollInterface)
    {
        const bool changed = ragdollInterface != m_ragdollInterface;
        m_ragdollInterface = ragdollInterface;
        m_firstGenerateAfterRagdollIsAddedToWorld = true;
        if (changed)
        {
            hkMapBase_clear(m_attachedRigidBodyToIndexMap);
            const hkbRagdollSkeleton* skeleton = m_ragdollInterface->getSkeleton();
            m_ragdollInterface->setNumBones(skeleton->m_numBones);
        }
    }
}
}   // namespace f4m_1416fda90

// @f4 0x1416fdc20
// hkbRagdollDriver::setRagdollPoseFromHighResLocal   hkbragdolldriver.cpp:268
namespace f4m_1416fdc30 {
class hkbRagdollController;

struct hkbWorldFromModelModeData
{
    short m_poseMatchingBone0;
    short m_poseMatchingBone1;
    short m_poseMatchingBone2;
    char m_mode;
};

struct hkbCharacterScaleData
{
    char m_pad[0x20];
    float m_scale;
};

struct hkbCharacterScaleHeader
{
    char m_pad[0x14];
    short m_dataOffset;
};

class hkbCharacter
{
public:
    char m_pad[0x30];
    hkbCharacterScaleHeader** m_header;
};

class hkbRagdollInterface
{
public:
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
    virtual void setPoseWorldSpace(const hkQsTransformf* poseWS);
};

class hkaSampleAndCombineUtils
{
public:
    static void scaleTranslations(float scaleR, hkQsTransformf* poseInOut, int numTransforms);
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    void setRagdollPoseFromHighResLocal(const hkQsTransformf* highResPoseLocal, int numTransforms);
    static void scalePose(bool abToPhysics, int aiNumTransf, const hkQsTransformf* apUnscaledTransfAC, hkQsTransformf* apScaleTransfA, float afCharacterScale);

protected:
    void mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf* highResPoseLocal, const hkQsTransformf& worldFromModel, hkQsTransformf* lowResPoseWorld) const;

    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    char m_attachedRigidBodyToIndexMap[16];
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
};

extern void hkString_memCpy(void* dst, const void* src, int numBytes);
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x1416fdc30
void hkbRagdollDriver::setRagdollPoseFromHighResLocal(const hkQsTransformf* highResPoseLocal, int numTransforms)
{
    if (m_ragdollInterface)
    {
        hkQsTransformf* scaledPose = hkAllocateStack<hkQsTransformf>(numTransforms);
        const hkbCharacterScaleHeader* header = *m_character->m_header;
        const hkbCharacterScaleData* data = reinterpret_cast<const hkbCharacterScaleData*>(reinterpret_cast<const char*>(header) + header->m_dataOffset);
        hkString_memCpy(scaledPose, highResPoseLocal, numTransforms * sizeof(hkQsTransformf));
        hkaSampleAndCombineUtils::scaleTranslations(data->m_scale, scaledPose, numTransforms);

        hkQsTransformf* lowResPoseWorld = hkAllocateStack<hkQsTransformf>(numTransforms);
        mapHighResPoseLocalToLowResPoseWorld(highResPoseLocal, m_lastWorldFromModel, lowResPoseWorld);

        hkQsTransformf* ragdollPose = hkAllocateStack<hkQsTransformf>(numTransforms);
        scalePose(true, numTransforms, lowResPoseWorld, ragdollPose, DAT_142c48d60);

        m_ragdollInterface->setPoseWorldSpace(ragdollPose);

        hkDeallocateStack(ragdollPose, numTransforms);
        hkDeallocateStack(lowResPoseWorld, numTransforms);
        hkDeallocateStack(scaledPose, numTransforms);
    }
}
}   // namespace f4m_1416fdc30

// @f4 0x1416fde50
// hkbRagdollDriver::preGenerate   hkbragdolldriver.cpp:561
namespace f4m_1416fde60 {
struct Obj {
    char m_pad_0x0[0x70];
    void* m_guard;
    char m_pad_0x78[0x40];
    int m_value;
};

void hkbRagdollDriver_preGenerate(Obj* self) { if (self->m_guard) self->m_value = 0; }
}   // namespace f4m_1416fde60

// @f4 0x1416ff390
// hkbRagdollDriver::postPhysics   hkbragdolldriver.cpp:1355
namespace f4m_1416ff3a0 {
// src: PC_PDB_2019 0x1416ff3a0
// hkbRagdollDriver::postPhysics

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkMemoryAllocator;
class hkQsTransformf;
class hkbContext;
class hkbCharacter;
class hkbRagdollInterface;
class hkbRagdollController;

class hkMemoryRouter
{
public:
    static void easyFree(hkMemoryAllocator& allocator, void* data);

    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;
};

inline hkMemoryRouter& getMemoryRouter()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkaSkeletonUtils
{
public:
    static void blendPoses(unsigned int numBones, const hkQsTransformf* __restrict poseA, const hkQsTransformf* poseB, float weight, hkQsTransformf* poseOut);
};

class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_POSE = 2,
        TRACK_RIGID_BODY_RAGDOLL_CONTROLS = 13,
        TRACK_POWERED_RAGDOLL_CONTROLS = 15
    };

    struct TrackHeader
    {
        int16_t m_capacity;
        int16_t m_numData;
        int16_t m_dataOffset;
        int16_t m_elementSizeBytes;
        float m_onFraction;
        int8_t m_flags;
        int8_t m_type;
    };

    struct TrackMasterHeader
    {
        int32_t m_numBytes;
        int32_t m_numTracks;
        int8_t m_unused[8];
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track && !(m_tracks->m_trackHeaders[track].m_flags & 0x10);
    }

    int getNumPoseLocal() const
    {
        return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    }

    hkQsTransformf* accessPoseLocal() const
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    bool isActive(int track, float& onFraction) const
    {
        bool active = false;
        if (isValid(track))
        {
            onFraction = m_tracks->m_trackHeaders[track].m_onFraction;
            active = onFraction > 0.0f;
        }
        return active;
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

struct hkbWorldFromModelModeData
{
    int16_t m_poseMatchingBone0;
    int16_t m_poseMatchingBone1;
    int16_t m_poseMatchingBone2;
    int8_t m_mode;
};

class hkbRagdollDriver
{
public:
    virtual ~hkbRagdollDriver();

    void postPhysics(const hkbContext& context, float timeRemainder, hkbGeneratorOutput& inOut);

protected:
    void saveRagdollPoseHiResLocal(const hkbContext& context, hkbGeneratorOutput& inOut);
    void discardRagdollPoseWS();
    void updateRagdollPoseWS(const hkbContext& context, float timestep);

private:
    void extractRagdollPoseInternal(const hkbContext& context, hkbGeneratorOutput& inOut, float rigidBodyOnFraction, float poweredOnFraction, bool computeWorldFromModel, bool useCharacterWorldFromModel, int poseMatchingBone0, int poseMatchingBone1, int poseMatchingBone2);

public:
    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    bool m_autoAddRemoveRagdollToWorld;
    bool m_useAsynchronousStepping;
    bool m_wroteTransformToCharacter;
    float m_lastWorldFromModel[12];
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    void* m_attachedRigidBodyMapElements;
    uint64_t m_attachedRigidBodyMapState;
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    bool m_firstGenerateAfterRagdollIsAddedToWorld;
    bool m_firstGenerateAfterRigidBodyControllerActive;
    bool m_firstGenerateAfterPoweredControllerActive;
    bool m_isEnabled;
    bool m_isPoweredControllerEnabled;
    bool m_isRigidBodyControllerEnabled;
    bool m_ragdollPoseWasUsed;
    bool m_allBonesKeyframed;
    bool m_lastDriveHadPoweredRagdoll;
};

void hkbRagdollDriver::postPhysics(const hkbContext& context, float timeRemainder, hkbGeneratorOutput& inOut)
{
    if (inOut.isValid(hkbGeneratorOutput::TRACK_POSE) && m_ragdollInterface && m_isEnabled)
    {
        if (!m_isRigidBodyControllerEnabled && !m_isPoweredControllerEnabled)
        {
            saveRagdollPoseHiResLocal(context, inOut);
            if (m_ragdollBlendOutTime > m_ragdollBlendOutTimeElapsed)
            {
                discardRagdollPoseWS();
                if (m_ragdollPoseHiResLocal)
                {
                    const float weight = m_ragdollBlendOutTimeElapsed / m_ragdollBlendOutTime;
                    const int numPoseLocal = inOut.isValid(hkbGeneratorOutput::TRACK_POSE) ? inOut.getNumPoseLocal() : 0;
                    hkaSkeletonUtils::blendPoses(numPoseLocal, m_ragdollPoseHiResLocal, inOut.accessPoseLocal(), weight, inOut.accessPoseLocal());
                }
            }
            m_lastFrameRigidBodyOnFraction = 0.0f;
            m_lastFramePoweredOnFraction = 0.0f;
        }
        else
        {
            hkQsTransformf* hiResPose = m_ragdollPoseHiResLocal;
            if (hiResPose)
            {
                hkMemoryRouter::easyFree(getMemoryRouter().heap(), hiResPose);
                m_ragdollPoseHiResLocal = 0;
            }
            updateRagdollPoseWS(context, timeRemainder);

            float rigidBodyOnFraction = 0.0f;
            float poweredOnFraction = 0.0f;
            float onFraction;
            if (inOut.isActive(hkbGeneratorOutput::TRACK_RIGID_BODY_RAGDOLL_CONTROLS, onFraction))
                rigidBodyOnFraction = onFraction;
            if (inOut.isActive(hkbGeneratorOutput::TRACK_POWERED_RAGDOLL_CONTROLS, onFraction))
                poweredOnFraction = onFraction;

            if (!m_ragdollPoseWasUsed && !m_allBonesKeyframed)
            {
                extractRagdollPoseInternal(context, inOut, rigidBodyOnFraction, poweredOnFraction, true,
                    m_worldFromModelModeDataInternal.m_mode == 2, -1, -1, -1);
            }
            m_lastFrameRigidBodyOnFraction = rigidBodyOnFraction;
            m_lastFramePoweredOnFraction = poweredOnFraction;
        }
    }
}
}   // namespace f4m_1416ff3a0

// @f4 0x1416ff590
// hkbRagdollDriver::reset   hkbragdolldriver.cpp:1466
namespace f4m_1416ff5a0 {
class hkbRagdollInterface;
class hkbRagdollController;
class hkbCharacter;

struct hkbWorldFromModelModeData
{
    short m_poseMatchingBone0;
    short m_poseMatchingBone1;
    short m_poseMatchingBone2;
    char m_mode;
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    void reset();
    void setRagdollInterface(hkbRagdollInterface* ragdollInterface);

protected:
    void discardRagdollPoseWS();

    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    char m_attachedRigidBodyToIndexMap[16];
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
    hkBool m_firstGenerateAfterRigidBodyControllerActive;
    hkBool m_firstGenerateAfterPoweredControllerActive;
    hkBool m_isEnabled;
    hkBool m_isPoweredControllerEnabled;
    hkBool m_isRigidBodyControllerEnabled;
    hkBool m_ragdollPoseWasUsed;
    hkBool m_allBonesKeyframed;
    hkBool m_lastDriveHadPoweredRagdoll;
};

extern hkFloat32 hkQsTransformf_identityStorage_f[];

// src: PC_PDB_2019 0x1416ff5a0
void hkbRagdollDriver::reset()
{
    setRagdollInterface(m_ragdollInterface);

    if (m_lastPoseLocal != 0)
    {
        hkDeallocateChunk(m_lastPoseLocal, m_lastNumPoseLocal, HK_MEMORY_CLASS_BEHAVIOR);
        m_lastPoseLocal = 0;
        m_lastNumPoseLocal = 0;
    }

    discardRagdollPoseWS();

    if (m_ragdollPoseHiResLocal != 0)
    {
        hkDeallocate(m_ragdollPoseHiResLocal);
        m_ragdollPoseHiResLocal = 0;
    }

    m_timeRigidBodyControllerActive = 0.0f;
    m_ragdollBlendOutTimeElapsed = m_ragdollBlendOutTime;
    union { const hkFloat32* r; const hkQsTransformf* q; } identity;
    identity.r = hkQsTransformf_identityStorage_f;
    m_lastWorldFromModel = *identity.q;
    m_lastFrameRigidBodyOnFraction = 0.0f;
    m_lastFramePoweredOnFraction = 0.0f;
    m_firstGenerateAfterRagdollIsAddedToWorld = true;
    m_isPoweredControllerEnabled = false;
    m_ragdollPoseWasUsed = false;
}
}   // namespace f4m_1416ff5a0

// @f4 0x1416ff690
// hkbRagdollDriver::addAttachedRigidBody   hkbragdolldriver.cpp:1500
namespace f4m_1416ff6a0 {
// hkbRagdollDriver::addAttachedRigidBody
// src: PC_PDB_2019 0x1416ff6a0

class hkaSkeleton {
public:
    char pad00[0x28];          // 00
    hkArray<void*> m_bones;    // 28
};

class hkbRagdollInterface {
public:
    virtual ~hkbRagdollInterface();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;
    virtual void unk40();
    virtual void unk48();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
    void addAttachedRigidBody(hkReferencedObject* rb);

    char pad10[0x48];                                              // 10
    hkPointerMap<hkReferencedObject*, int> m_attachedRigidBodies;  // 58
    char pad68[0x08];                                              // 68
    hkbRagdollInterface* m_ragdollInterface;                       // 70
};

void hkbRagdollDriver::addAttachedRigidBody(hkReferencedObject* rb)
{
    hkbRagdollInterface* ragdoll = m_ragdollInterface;
    if (ragdoll != 0) {
        int boneIndex = -1;
        if (rb != 0) {
            for (int i = 0; i < hkInt16(ragdoll->getSkeleton()->m_bones.getSize()); ++i) {
                if (rb == ragdoll->getRigidBodyOfBone(i)) {
                    boneIndex = i;
                    break;
                }
            }
        }
        if (boneIndex != -1) {
            m_attachedRigidBodies.insert(rb, 1);
        }
    }
}
}   // namespace f4m_1416ff6a0

// @f4 0x1416ff730
// hkbRagdollDriver::removeAttachedRigidBody   hkbragdolldriver.cpp:1516
namespace f4m_1416ff740 {
struct Object;
struct Local8;

struct Member58_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x58];
	Member58_Object k58;
	unsigned __int64 u70;
};

struct Local8
{
	char pad00[0x8];
};

void hkMapBase_remove(void*, void*, unsigned __int64);

void hkbRagdollDriver_removeAttachedRigidBody(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	if (apThis->u70)
	{
	hkMapBase_remove(&apThis->k58, &kLocal8, auiArg1);
	}
}
}   // namespace f4m_1416ff740

// @f4 0x1416ff790
// hkbRagdollDriver::scalePose   hkbragdolldriver.cpp:108
namespace f4m_1416ff7a0 {
extern "C" {
  extern float hkbRagdollDriver_m_fAnimationToPhysicsScaleS;
  extern float hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
  void hkString_memCpy(void* dst, const void* src, uint32_t n);
  void hkaSampleAndCombineUtils_scaleTranslations(float scale, void* arr, uint32_t n);
}

// hkbRagdollDriver_scalePose: copy an array of stride-48 records, then scale them by a factor.
void hkbRagdollDriver_scalePose(bool cond, uint32_t count, void* src, void* dst, float factor)
{
    if (!dst) return;
    if (!src) return;
    float scale = cond ? hkbRagdollDriver_m_fAnimationToPhysicsScaleS : hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
    hkString_memCpy(dst, src, count * 48);
    scale *= factor;
    hkaSampleAndCombineUtils_scaleTranslations(scale, dst, count);
}
}   // namespace f4m_1416ff7a0

// @f4 0x1416ff810
// hkbRagdollDriver::scaleTransf   hkbragdolldriver.cpp:126
namespace f4m_1416ff820 {
extern const float hkbRagdollDriver_m_fAnimationToPhysicsScaleS;
extern const float hkbRagdollDriver_m_fPhysicsToAnimationScaleS;

void hkbRagdollDriver_scaleTransf(uint8_t enabled, __m128* source, __m128* destination)
{
    float scale = enabled != 0 ? hkbRagdollDriver_m_fAnimationToPhysicsScaleS : hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
    destination[0] = source[0];
    destination[1] = source[1];
    __m128 third = source[2];
    __m128 scaled = _mm_mul_ps(_mm_set1_ps(scale), destination[0]);
    destination[2] = third;
    destination[0] = scaled;
}
}   // namespace f4m_1416ff820

// @f4 0x1416ff860
// hkbRagdollDriver::mapHighResPoseLocalToLowResPoseLocal   hkbragdolldriver.cpp:1560
namespace f4m_1416ff870 {
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<char *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
  enum ConstraintSource { NO_CONSTRAINTS, REFERENCE_POSE, CURRENT_POSE };
  void mapPose(const hkQsTransformf *poseAModelSpace, const hkQsTransformf *originalPoseBLocalSpace,
               hkQsTransformf *poseBModelSpace, ConstraintSource source) const;
  hkaSkeleton *m_skeletonA;
  hkaSkeleton *m_skeletonB;
};

class hkaSkeletonUtils {
public:
  static void transformLocalPoseToModelPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseLocal,
                                            hkQsTransformf *__restrict poseModelOut);
  static void transformModelPoseToLocalPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseModel,
                                            hkQsTransformf *__restrict poseLocalOut);
};

class hkbCharacterSetup {
public:
  char m_pad[0x30];
  hkaSkeletonMapper *m_animationToRagdollSkeletonMapper;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
  void mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *highResPoseLocal, int numBonesHighResPose,
                                            hkQsTransformf *lowResPoseLocal, int numBonesLowResPose) const;

protected:
  char m_pad[0x58];
  hkbCharacter *m_character;
};

// src: PC_PDB_2019 0x1416ff870
void hkbRagdollDriver::mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *highResPoseLocal,
                                                            int numBonesHighResPose,
                                                            hkQsTransformf *lowResPoseLocal,
                                                            int numBonesLowResPose) const {
  const hkaSkeletonMapper *mapper = m_character->m_setup->m_animationToRagdollSkeletonMapper;
  const hkaSkeleton *highSkeleton = mapper->m_skeletonA;
  const hkaSkeleton *lowSkeleton = mapper->m_skeletonB;
  const int numLow = lowSkeleton->m_bones.getSize();
  const int numHigh = highSkeleton->m_bones.getSize();

  hkQsTransformf *highResPoseModel = hkAllocateStack<hkQsTransformf>(numHigh);
  hkQsTransformf *lowResPoseModel = hkAllocateStack<hkQsTransformf>(numLow);

  hkaSkeletonUtils::transformLocalPoseToModelPose(numHigh, highSkeleton->m_parentIndices.begin(), highResPoseLocal,
                                                  highResPoseModel);
  hkaSkeletonUtils::transformLocalPoseToModelPose(numLow, lowSkeleton->m_parentIndices.begin(),
                                                  lowSkeleton->m_referencePose.begin(), lowResPoseModel);
  mapper->mapPose(highResPoseModel, lowSkeleton->m_referencePose.begin(), lowResPoseModel,
                  hkaSkeletonMapper::CURRENT_POSE);
  hkaSkeletonUtils::transformModelPoseToLocalPose(numLow, lowSkeleton->m_parentIndices.begin(), lowResPoseModel,
                                                  lowResPoseLocal);

  hkDeallocateStack(lowResPoseModel, numLow);
  hkDeallocateStack(highResPoseModel, numHigh);
}
}   // namespace f4m_1416ff870

// @f4 0x1416ffa20
// hkbRagdollDriver::mapHighResPoseLocalToLowResPoseWorld   hkbragdolldriver.cpp:1608
namespace f4m_1416ffa30 {
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<char *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
  enum ConstraintSource { NO_CONSTRAINTS, REFERENCE_POSE, CURRENT_POSE };
  void mapPose(const hkQsTransformf *poseAModelSpace, const hkQsTransformf *originalPoseBLocalSpace,
               hkQsTransformf *poseBModelSpace, ConstraintSource source) const;
  hkaSkeleton *m_skeletonA;
  hkaSkeleton *m_skeletonB;
};

class hkaSkeletonUtils {
public:
  static void transformLocalPoseToModelPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseLocal,
                                            hkQsTransformf *__restrict poseModelOut);
  static void transformModelPoseToWorldPose(int numTransforms, const hkQsTransformf &worldFromModel,
                                            const hkQsTransformf *__restrict poseModel,
                                            hkQsTransformf *__restrict poseWorldOut);
  static void transformModelPoseToLocalPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseModel,
                                            hkQsTransformf *__restrict poseLocalOut);
};

class hkbCharacterSetup {
public:
  char m_pad[0x30];
  hkaSkeletonMapper *m_animationToRagdollSkeletonMapper;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
  void mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *highResPoseLocal, int numBonesHighResPose,
                                            hkQsTransformf *lowResPoseLocal, int numBonesLowResPose) const;
  void mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf *highResPoseLocal,
                                            const hkQsTransformf &worldFromModel,
                                            hkQsTransformf *lowResPoseWorld) const;

protected:
  char m_pad[0x58];
  hkbCharacter *m_character;
};

// src: PC_PDB_2019 0x1416ffa30
void hkbRagdollDriver::mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf *highResPoseLocal,
                                                            const hkQsTransformf &worldFromModel,
                                                            hkQsTransformf *lowResPoseWorld) const {
  const hkaSkeletonMapper *mapper = m_character->m_setup->m_animationToRagdollSkeletonMapper;
  const hkaSkeleton *highSkeleton = mapper->m_skeletonA;
  const hkaSkeleton *lowSkeleton = mapper->m_skeletonB;
  const int numLow = lowSkeleton->m_bones.getSize();
  const int numHigh = highSkeleton->m_bones.getSize();

  hkQsTransformf *highResPoseModel = hkAllocateStack<hkQsTransformf>(numHigh);
  hkQsTransformf *lowResPoseModel = hkAllocateStack<hkQsTransformf>(numLow);

  hkaSkeletonUtils::transformLocalPoseToModelPose(numHigh, highSkeleton->m_parentIndices.begin(), highResPoseLocal,
                                                  highResPoseModel);
  hkaSkeletonUtils::transformLocalPoseToModelPose(numLow, lowSkeleton->m_parentIndices.begin(),
                                                  lowSkeleton->m_referencePose.begin(), lowResPoseModel);
  mapper->mapPose(highResPoseModel, lowSkeleton->m_referencePose.begin(), lowResPoseModel,
                  hkaSkeletonMapper::CURRENT_POSE);
  hkaSkeletonUtils::transformModelPoseToWorldPose(numLow, worldFromModel, lowResPoseModel, lowResPoseWorld);

  hkDeallocateStack(lowResPoseModel, numLow);
  hkDeallocateStack(highResPoseModel, numHigh);
}
}   // namespace f4m_1416ffa30

// @f4 0x141700d90
// hkbRagdollDriver::discardRagdollPoseWS   hkbragdolldriver.cpp:1933
namespace f4m_141700da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void hkMemoryRouter_easyFree(void* self, void* ptr);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct FUN_141700da0_Struct {
    uint64_t unk00[15];
    void* unk78;
};

extern "C" void hkbRagdollDriver_discardRagdollPoseWS(FUN_141700da0_Struct* self)
{
    void* ptr = self->unk78;
    if (ptr != nullptr) {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter_easyFree(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58), ptr);
        self->unk78 = nullptr;
    }
}
}   // namespace f4m_141700da0

// @f4 0x141700de0
// hkbRagdollDriver::addRagdollToWorld   hkbragdolldriver.cpp:1531
namespace f4m_141700df0 {
extern "C" void hkbContext_markPhysicsForWrite(void* self);
extern "C" void* hkbContext_getPhysicsInterface(void* self);
extern "C" void hkbContext_unmarkPhysicsForWrite(void* self);

struct Cls_141700df0 {
    uint8_t unk00[0x1c];
    uint8_t unk1c;
    uint8_t unk1d[0x53];
    void* unk70;
    uint8_t unk78[0x3c];
    uint8_t unk_b4;
};

extern "C" void hkbRagdollDriver_addRagdollToWorld(Cls_141700df0* self, void* arg)
{
    if (self->unk_b4 != 0) {
        if (self->unk1c != 0) {
            void** vtbl = *reinterpret_cast<void***>(self->unk70);
            if (!reinterpret_cast<bool(*)(void*)>(vtbl[4])(self->unk70)) {
                hkbContext_markPhysicsForWrite(arg);
                void* r = hkbContext_getPhysicsInterface(arg);
                void** vtbl2 = *reinterpret_cast<void***>(self->unk70);
                void* out;
                reinterpret_cast<void(*)(void*, void**, void*)>(vtbl2[0x14])(self->unk70, &out, r);
                hkbContext_unmarkPhysicsForWrite(arg);
            }
        }
        self->unk_b4 = 0;
    }
}
}   // namespace f4m_141700df0

// @f4 0x141701a30
// BSIRagdollDriverSingleton::BSIRagdollDriverSingleton   hkbragdolldriver.cpp:46
namespace f4m_141701a40 {
struct DispatchObject141701a40 { const void* dispatch; };
extern const char DAT_142dc1ab0[];

DispatchObject141701a40* BSIRagdollDriverSingleton_ctor(DispatchObject141701a40* self)
{
    self->dispatch = DAT_142dc1ab0;
    return self;
}
}   // namespace f4m_141701a40

// @f4 0x141701a50
// BSIRagdollDriverSingleton::~BSIRagdollDriverSingleton   hkbragdolldriver.cpp:47
namespace f4m_141701a60 {
// src: RTTI
class BSIRagdollDriverSingleton
{
public:
    BSIRagdollDriverSingleton() {}
    virtual ~BSIRagdollDriverSingleton();

    void BSIRagdollDriverSingleton_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSIRagdollDriverSingleton::BSIRagdollDriverSingleton_dtor()
{
    this->BSIRagdollDriverSingleton::BSIRagdollDriverSingleton();
}
}   // namespace f4m_141701a60

// @f4 0x141701a70
// hkMath::min2<int,int>   hkssemathfuncs.inl:856
namespace f4m_141701a80 {
// Returns the smaller of two signed integers.
int hkMath_min2(int a_left, int a_right)
{
	return a_left < a_right ? a_left : a_right;
}
}   // namespace f4m_141701a80

// @f4 0x1417023a0
// hkaPoseMatchingUtility::~hkaPoseMatchingUtility
namespace f4m_1417023b0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkaPoseMatchingUtility_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417023b0

// @f4 0x141702580
// BSIRagdollDriverSingleton::`scalar deleting destructor'
namespace f4m_141702590 {
void BSIRagdollDriverSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIRagdollDriverSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSIRagdollDriverSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141702590

// @f4 0x1417025b0
// hkbRagdollDriver::`scalar deleting destructor'
namespace f4m_1417025c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbRagdollDriver_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1417025c0(hkObj* self, uint32_t flags) {
    hkbRagdollDriver_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417025c0

// @f4 0x141702800
// hkbRagdollInterface::getBoneIndexOfRigidBody   hkbragdollinterface.inl:16
namespace f4m_141702810 {
// hkbRagdollInterface::getBoneIndexOfRigidBody
// src: PC_PDB_2019 0x141702810

class hkaSkeleton {
public:
    char pad00[0x28];          // 00
    hkArray<void*> m_bones;    // 28
};

class hkbRagdollInterface {
public:
    virtual ~hkbRagdollInterface();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;
    virtual void unk40();
    virtual void unk48();
    virtual const hkaSkeleton* getSkeleton() const;

    int getBoneIndexOfRigidBody(hkReferencedObject* rb) const;
};

int hkbRagdollInterface::getBoneIndexOfRigidBody(hkReferencedObject* rb) const
{
    if (rb != 0) {
        for (int i = 0; i < hkInt16(getSkeleton()->m_bones.getSize()); ++i) {
            if (rb == getRigidBodyOfBone(i)) {
                return i;
            }
        }
    }
    return -1;
}
}   // namespace f4m_141702810

// @f4 0x141702ac0
// hkbRagdollInterface::setPoseModelSpace   hkbragdollinterface.inl:52
namespace f4m_141702ad0 {
struct hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(hkReal scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
    virtual void setSkeleton(hkaSkeleton* skeleton) = 0;
    virtual void getPoseWorldSpace(hkQsTransformf* poseWorldSpaceOut) const = 0;
    virtual void setPoseWorldSpace(const hkQsTransformf* poseWorldSpaceIn) = 0;

    void setPoseModelSpace(hkQsTransformf* poseModelSpaceIn, const hkQsTransformf& worldFromModel);
};

// src: PC_PDB_2019 0x141702ad0
void hkbRagdollInterface::setPoseModelSpace(hkQsTransformf* poseModelSpaceIn,
                                            const hkQsTransformf& worldFromModel)
{
    const int numBones = static_cast<hkInt16>(getSkeleton()->m_bones.getSize());
    hkQsTransformf* poseWorldSpace = hkAllocateStack<hkQsTransformf>(numBones);

    for (int boneIndex = 0; boneIndex < numBones; ++boneIndex)
    {
        poseWorldSpace[boneIndex].setMul(worldFromModel, poseModelSpaceIn[boneIndex]);
        poseWorldSpace[boneIndex].m_rotation.normalize();
    }

    setPoseWorldSpace(poseWorldSpace);
    hkDeallocateStack(poseWorldSpace, numBones);
}
}   // namespace f4m_141702ad0

// @f4 0x142ae1000
// `dynamic initializer for 'hkbRagdollDriver::m_fAnimationToPhysicsScaleS''   hkbragdolldriver.cpp:62
namespace f4m_142ae1010 {
extern float hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
extern float hkbRagdollDriver_m_fAnimationToPhysicsScaleS;

// Derives one global setting from another at startup.
void init_m_fAnimationToPhysicsScaleS()
{
    hkbRagdollDriver_m_fAnimationToPhysicsScaleS = 1.0f / hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
}
}   // namespace f4m_142ae1010
