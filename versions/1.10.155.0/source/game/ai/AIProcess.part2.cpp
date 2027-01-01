#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "ENUM_FORM_ID.h"

// @f4 0x140e28ae0
// AIProcess::VisitProcedureTree   aiprocess.cpp:444
namespace f4m_140e28af0 {
// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS;

class Actor;
class TESQuest;
class IVisitProcedures;
class IProcedureTreeExecState;
class BGSProcessContext;

class BGSPackageDataList
{
public:
    void* head;
};

class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();                                                // 00
    virtual void Copy(const IProcedureTreeItem* source, void* owner);              // 08
    virtual void InitItem();                                                      // 10
    virtual void Load(void* file);                                                // 18
    virtual void Process(BGSProcessContext& context) const = 0;                   // 20
    virtual void ValidateItem() const;                                            // 28
    virtual void GetChildren() const;                                             // 30
    virtual IProcedureTreeExecState* CreateExecState() const = 0;                 // 38
    virtual bool GetSucceedsPackage() const;                                      // 40
};

class TESCustomPackageData
{
public:
    const IProcedureTreeItem* GetProcedureTree() const;
};

class TESPackage
{
public:
    TESCustomPackageData* GetCustomPackageData() const;

    char pad00[0x70];
    TESQuest* ownerQuest;  // 70
};

class ActorPackageData
{
public:
    virtual ~ActorPackageData();
};

class CustomActorPackageData : public ActorPackageData
{
public:
    BGSPackageDataList packageData;  // 08
};

class ActorPackage
{
public:
    IProcedureTreeExecState* GetProcedureExecState() const;
    void ActorPackage_SetProcedureExecState(IProcedureTreeExecState* state);
    void ResetFlagsFromBasePackage();

    BSSpinLock packageLock;          // 00
    TESPackage* package;             // 08
    CustomActorPackageData* data;    // 10
};

class BGSProcessParams
{
public:
    BGSProcessParams(Actor& actor, ActorPackage& package, TESQuest* quest, BGSPackageDataList& packageData,
                     bool resetFlags, IVisitProcedures& visitor, float timeDelta, bool succeeded, bool initOnly);

    Actor* actor;                 // 00
    TESQuest* quest;              // 08
    BGSPackageDataList* data;     // 10
    ActorPackage* package;        // 18
    IVisitProcedures* visitor;    // 20
    float timeDelta;              // 28
    uint32_t level;               // 2c
    bool succeeded;               // 30
    bool resetFlags;              // 31
    bool reprocess;               // 32
    bool done;                    // 33
    bool initOnly;                // 34
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& params, IProcedureTreeExecState* execState, bool succeedsPackage) :
        params(&params), execState(execState), nodeDone(false), nodeSucceeded(false), succeedsPackage(succeedsPackage)
    {
    }

    BGSProcessParams* params;            // 00
    IProcedureTreeExecState* execState;  // 08
    bool nodeDone;                       // 10
    bool nodeSucceeded;                  // 11
    bool succeedsPackage;                // 12
};

class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};

class AIProcess
{
public:
    bool VisitProcedureTree(Actor& actor, ActorPackage& package, IVisitProcedures& visitor, float timeDelta,
                            bool resetFlags, bool succeeded, bool initOnly);
    ActorPackage* GetActorPackageThatIsRunning();
};

// src: PC_PDB_2019 0x140e28af0
bool AIProcess::VisitProcedureTree(Actor& actor, ActorPackage& package, IVisitProcedures& visitor, float timeDelta,
                                   bool resetFlags, bool succeeded, bool initOnly)
{
    MemoryContextScope scope(0x70);
    package.packageLock.Lock();
    bool result = false;
    TESPackage* basePackage = package.package;
    if (basePackage) {
        TESCustomPackageData* customData = basePackage->GetCustomPackageData();
        if (customData) {
            const IProcedureTreeItem* tree = customData->GetProcedureTree();
            if (tree && package.data) {
                BGSPackageDataList& packageData = package.data->packageData;
                IProcedureTreeExecState* execState = package.GetProcedureExecState();
                if (!execState) {
                    execState = tree->CreateExecState();
                    package.ActorPackage_SetProcedureExecState(execState);
                }
                if (resetFlags) {
                    package.ResetFlagsFromBasePackage();
                }
                BGSProcessParams params(actor, package, basePackage->ownerQuest, packageData, resetFlags, visitor,
                                        timeDelta, succeeded, initOnly);
                BGSProcessContext context(params, execState, tree->GetSucceedsPackage());
                uint32_t passes = 0;
                bool running;
                do {
                    params.reprocess = false;
                    tree->Process(context);
                    ++passes;
                    running = GetActorPackageThatIsRunning() == &package;
                } while (params.reprocess && passes < 20 && running);
                result = running && params.succeeded;
            }
        }
    }
    package.packageLock.Unlock();
    return result;
}
}   // namespace f4m_140e28af0

// @f4 0x140e28d00
// AIProcess::InitActorAnimPose   aiprocess.cpp:515
namespace f4m_140e28d10 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
	MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }

	uint32_t saved;
};

class NiAVObject;
class Actor;

// src: PC_PDB_2019 (FLY_STATE)
enum FLY_STATE
{
	FLY_STATE_NONE = 0,
	FLY_STATE_TAKEOFF = 1,
	FLY_STATE_CRUISING = 2
};

// src: PC_PDB_2019 (TESPackage; PACKAGE_DATA.cPackType at 0x24)
class TESPackage
{
public:
	char cFormHeader[0x24];  // TESForm part, not used here
	char cPackType;          // 24
};

// src: PC_PDB_2019 (class ActorPackage: lock, package, ..., the package flags copied from the base package)
class ActorPackage
{
public:
	BSSpinLock PackageLock;        // 00
	TESPackage* pPackage;          // 08
	char unk10[0x24 - 0x10];
	unsigned int uiPackageFlags;   // 24

	bool IsPackageFlagSet(unsigned int auiFlag) const { return (uiPackageFlags >> auiFlag) & 1; }
};

// src: PC_PDB_2019 (IVisitProcedures, BGSVisitProceduresInitActorAnimPose)
class IVisitProcedures
{
public:
	virtual bool VisitProcedure(void* apProcedure);
};

class BGSVisitProceduresInitActorAnimPose : public IVisitProcedures
{
public:
	virtual bool VisitProcedure(void* apProcedure);
};

// src: PC_PDB_2019 (ActorState; slot 34 sets the pose-state bits, reasoned name)
class ActorState
{
public:
	virtual ~ActorState();
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void VirtualSlot22();
		virtual void VirtualSlot23();
		virtual void VirtualSlot24();
		virtual void VirtualSlot25();
		virtual void VirtualSlot26();
		virtual void VirtualSlot27();
		virtual void VirtualSlot28();
		virtual void VirtualSlot29();
		virtual void VirtualSlot30();
		virtual void VirtualSlot31();
		virtual void VirtualSlot32();
		virtual void VirtualSlot33();
		virtual void SetPoseState(unsigned int auiState);

	unsigned int uiFlags1;            // 08
	unsigned int bFlag0 : 1;          // 0C
	unsigned int uiPoseState : 3;
};

// src: PC_PDB_2019 (Actor; vtable slots 140 = TESObjectREFR::Get3D, 206 = PutActorOnMountQuick)
class ActorBase
{
public:
	virtual ~ActorBase();
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void VirtualSlot22();
		virtual void VirtualSlot23();
		virtual void VirtualSlot24();
		virtual void VirtualSlot25();
		virtual void VirtualSlot26();
		virtual void VirtualSlot27();
		virtual void VirtualSlot28();
		virtual void VirtualSlot29();
		virtual void VirtualSlot30();
		virtual void VirtualSlot31();
		virtual void VirtualSlot32();
		virtual void VirtualSlot33();
		virtual void VirtualSlot34();
		virtual void VirtualSlot35();
		virtual void VirtualSlot36();
		virtual void VirtualSlot37();
		virtual void VirtualSlot38();
		virtual void VirtualSlot39();
		virtual void VirtualSlot40();
		virtual void VirtualSlot41();
		virtual void VirtualSlot42();
		virtual void VirtualSlot43();
		virtual void VirtualSlot44();
		virtual void VirtualSlot45();
		virtual void VirtualSlot46();
		virtual void VirtualSlot47();
		virtual void VirtualSlot48();
		virtual void VirtualSlot49();
		virtual void VirtualSlot50();
		virtual void VirtualSlot51();
		virtual void VirtualSlot52();
		virtual void VirtualSlot53();
		virtual void VirtualSlot54();
		virtual void VirtualSlot55();
		virtual void VirtualSlot56();
		virtual void VirtualSlot57();
		virtual void VirtualSlot58();
		virtual void VirtualSlot59();
		virtual void VirtualSlot60();
		virtual void VirtualSlot61();
		virtual void VirtualSlot62();
		virtual void VirtualSlot63();
		virtual void VirtualSlot64();
		virtual void VirtualSlot65();
		virtual void VirtualSlot66();
		virtual void VirtualSlot67();
		virtual void VirtualSlot68();
		virtual void VirtualSlot69();
		virtual void VirtualSlot70();
		virtual void VirtualSlot71();
		virtual void VirtualSlot72();
		virtual void VirtualSlot73();
		virtual void VirtualSlot74();
		virtual void VirtualSlot75();
		virtual void VirtualSlot76();
		virtual void VirtualSlot77();
		virtual void VirtualSlot78();
		virtual void VirtualSlot79();
		virtual void VirtualSlot80();
		virtual void VirtualSlot81();
		virtual void VirtualSlot82();
		virtual void VirtualSlot83();
		virtual void VirtualSlot84();
		virtual void VirtualSlot85();
		virtual void VirtualSlot86();
		virtual void VirtualSlot87();
		virtual void VirtualSlot88();
		virtual void VirtualSlot89();
		virtual void VirtualSlot90();
		virtual void VirtualSlot91();
		virtual void VirtualSlot92();
		virtual void VirtualSlot93();
		virtual void VirtualSlot94();
		virtual void VirtualSlot95();
		virtual void VirtualSlot96();
		virtual void VirtualSlot97();
		virtual void VirtualSlot98();
		virtual void VirtualSlot99();
		virtual void VirtualSlot100();
		virtual void VirtualSlot101();
		virtual void VirtualSlot102();
		virtual void VirtualSlot103();
		virtual void VirtualSlot104();
		virtual void VirtualSlot105();
		virtual void VirtualSlot106();
		virtual void VirtualSlot107();
		virtual void VirtualSlot108();
		virtual void VirtualSlot109();
		virtual void VirtualSlot110();
		virtual void VirtualSlot111();
		virtual void VirtualSlot112();
		virtual void VirtualSlot113();
		virtual void VirtualSlot114();
		virtual void VirtualSlot115();
		virtual void VirtualSlot116();
		virtual void VirtualSlot117();
		virtual void VirtualSlot118();
		virtual void VirtualSlot119();
		virtual void VirtualSlot120();
		virtual void VirtualSlot121();
		virtual void VirtualSlot122();
		virtual void VirtualSlot123();
		virtual void VirtualSlot124();
		virtual void VirtualSlot125();
		virtual void VirtualSlot126();
		virtual void VirtualSlot127();
		virtual void VirtualSlot128();
		virtual void VirtualSlot129();
		virtual void VirtualSlot130();
		virtual void VirtualSlot131();
		virtual void VirtualSlot132();
		virtual void VirtualSlot133();
		virtual void VirtualSlot134();
		virtual void VirtualSlot135();
		virtual void VirtualSlot136();
		virtual void VirtualSlot137();
		virtual void VirtualSlot138();
		virtual void VirtualSlot139();
		virtual NiAVObject* Get3D() const;
		virtual void VirtualSlot141();
		virtual void VirtualSlot142();
		virtual void VirtualSlot143();
		virtual void VirtualSlot144();
		virtual void VirtualSlot145();
		virtual void VirtualSlot146();
		virtual void VirtualSlot147();
		virtual void VirtualSlot148();
		virtual void VirtualSlot149();
		virtual void VirtualSlot150();
		virtual void VirtualSlot151();
		virtual void VirtualSlot152();
		virtual void VirtualSlot153();
		virtual void VirtualSlot154();
		virtual void VirtualSlot155();
		virtual void VirtualSlot156();
		virtual void VirtualSlot157();
		virtual void VirtualSlot158();
		virtual void VirtualSlot159();
		virtual void VirtualSlot160();
		virtual void VirtualSlot161();
		virtual void VirtualSlot162();
		virtual void VirtualSlot163();
		virtual void VirtualSlot164();
		virtual void VirtualSlot165();
		virtual void VirtualSlot166();
		virtual void VirtualSlot167();
		virtual void VirtualSlot168();
		virtual void VirtualSlot169();
		virtual void VirtualSlot170();
		virtual void VirtualSlot171();
		virtual void VirtualSlot172();
		virtual void VirtualSlot173();
		virtual void VirtualSlot174();
		virtual void VirtualSlot175();
		virtual void VirtualSlot176();
		virtual void VirtualSlot177();
		virtual void VirtualSlot178();
		virtual void VirtualSlot179();
		virtual void VirtualSlot180();
		virtual void VirtualSlot181();
		virtual void VirtualSlot182();
		virtual void VirtualSlot183();
		virtual void VirtualSlot184();
		virtual void VirtualSlot185();
		virtual void VirtualSlot186();
		virtual void VirtualSlot187();
		virtual void VirtualSlot188();
		virtual void VirtualSlot189();
		virtual void VirtualSlot190();
		virtual void VirtualSlot191();
		virtual void VirtualSlot192();
		virtual void VirtualSlot193();
		virtual void VirtualSlot194();
		virtual void VirtualSlot195();
		virtual void VirtualSlot196();
		virtual void VirtualSlot197();
		virtual void VirtualSlot198();
		virtual void VirtualSlot199();
		virtual void VirtualSlot200();
		virtual void VirtualSlot201();
		virtual void VirtualSlot202();
		virtual void VirtualSlot203();
		virtual void VirtualSlot204();
		virtual void VirtualSlot205();
		virtual bool PutActorOnMountQuick();

	char cRefrData[0x120];
};

class Actor : public ActorBase, public ActorState
{
public:
	bool ShouldBeRagdolled() const;
	bool Actor_DoesFly() const;  // Actor::DoesFly
	void StartFlight(FLY_STATE aeState);
	bool IsOnMount() const;
};

namespace BGSAnimationSystemUtils
{
	bool InitializeActorInstant(Actor& arActor, bool abForce);
}

// The game settings/flags block whose bit 1 at 0x360 blocks auto take-off.
struct FlightSettings
{
	char cUnknown[0x360];
	bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags >> auiFlag) & 1; }

	unsigned int uiFlags;  // 360
};
extern FlightSettings* pSaveLoadGame;
extern float DAT_145b5b6d0;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
	void InitActorAnimPose(Actor* apActor);

	TESPackage* AIProcess_GetRunOncePackage();  // AIProcess::GetRunOncePackage
	ActorPackage* GetActorPackageThatIsRunning();
	bool CanProcessPackage(Actor* apActor, TESPackage* apPackage) const;
	bool VisitProcedureTree(Actor& arActor, ActorPackage& arPackage, IVisitProcedures& arVisitor, float afTime, bool abFirst,
		bool abSecond, bool abThird);

	void* pMiddleLow;             // 00
	void* pMiddleHigh;            // 08
	void* pHigh;                  // 10
	ActorPackage CurrentPackage;  // 18
};

inline bool IsFlyingPackageType(int aiType)
{
	return aiType == 26 || aiType == 39;
}

// src: PC_PDB_2019 0x140e28d10
void AIProcess::InitActorAnimPose(Actor* apActor)
{
	if (pMiddleHigh && apActor && !apActor->ShouldBeRagdolled())
	{
		MemoryContextScope scope(0x70);
		TESPackage* pPackage = AIProcess_GetRunOncePackage();
		if (!pPackage)
		{
			pPackage = CurrentPackage.pPackage;
		}
		ActorPackage* pRunning = GetActorPackageThatIsRunning();
		if (pPackage && pRunning && CanProcessPackage(apActor, pPackage))
		{
			if (apActor->Actor_DoesFly() && IsFlyingPackageType(pPackage->cPackType) && apActor->Get3D() &&
				!pSaveLoadGame->IsFlagSet(1))
			{
				apActor->StartFlight(FLY_STATE_CRUISING);
			}
			BGSVisitProceduresInitActorAnimPose visitor;
			VisitProcedureTree(*apActor, *pRunning, visitor, DAT_145b5b6d0, true, false, !pRunning->IsPackageFlagSet(12));
		}
		if (apActor->IsOnMount())
		{
			apActor->PutActorOnMountQuick();
		}
		if (pRunning && pRunning->IsPackageFlagSet(23))
		{
			const unsigned int uiOldState = apActor->uiPoseState;
			apActor->SetPoseState(2);
			BGSAnimationSystemUtils::InitializeActorInstant(*apActor, true);
			if (apActor->uiPoseState != 3)
			{
				apActor->SetPoseState(uiOldState);
			}
		}
	}
}
}   // namespace f4m_140e28d10

// @f4 0x140e29f80
// AIProcess::CreateFollowforEscort   aiprocess.cpp:1228
namespace f4m_140e29f90 {
template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b[5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
    static BSPointerHandle<T> GetHandle(T* apObject);
};

enum PTYPE
{
    PTYPE_FOLLOW = 1
};

enum PACK_TARG_TYPE
{
    PACK_TARG_REFERENCE = 0
};

class PackageLocation
{
public:
    void SetRadius(uint32_t auiRadius);
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(TESObjectREFR* apRef);
    void SetTargValue(int aiValue);
    int GetTargValue() const;
};

class TESPackage : public TESForm
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLocation);
    void SetPackageTarget(PackageTarget* apTarget);
    void CopyAllFlags(TESPackage* apSource);
    int GetEscortFollowDistance();

    uint32_t iPackFlags;
    char pad24[0x38 - 0x24];
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarget;
    char pad48[0xc0 - 0x48];
    int iProcedureType;
};

class ActorPackage
{
public:
    char pad00[8];
    TESPackage* pPackage;
    char pad10[0x30 - 0x10];
};

class Actor;

class AIProcess
{
public:
    void SavePackageToExtraData(Actor* apActor);
    void SetTarget_MiddleHigh(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget);
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget)
    {
        if (pMiddleHigh)
            SetTarget_MiddleHigh(apActor, ahTarget);
        else
            hTarget = ahTarget;
    }
    void CreateFollowforEscort(Actor* apActor, TESPackage* apEscort);

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    uint32_t iDateLastProcessed;
    char pad54[0xbc - 0x54];
    BSPointerHandle<TESObjectREFR> hTarget;
};

class Actor : public TESObjectREFR
{
public:
    virtual void Actor_v001();
    virtual void Actor_v002();
    virtual void Actor_v003();
    virtual void Actor_v004();
    virtual void Actor_v005();
    virtual void Actor_v006();
    virtual void Actor_v007();
    virtual void Actor_v008();
    virtual void Actor_v009();
    virtual void Actor_v00a();
    virtual void Actor_v00b();
    virtual void Actor_v00c();
    virtual void Actor_v00d();
    virtual void Actor_v00e();
    virtual void Actor_v00f();
    virtual void Actor_v010();
    virtual void Actor_v011();
    virtual void Actor_v012();
    virtual void Actor_v013();
    virtual void Actor_v014();
    virtual void Actor_v015();
    virtual void Actor_v016();
    virtual void Actor_v017();
    virtual void Actor_v018();
    virtual void Actor_v019();
    virtual void Actor_v01a();
    virtual void Actor_v01b();
    virtual void Actor_v01c();
    virtual void Actor_v01d();
    virtual void Actor_v01e();
    virtual void Actor_v01f();
    virtual void Actor_v020();
    virtual void Actor_v021();
    virtual void Actor_v022();
    virtual void Actor_v023();
    virtual void Actor_v024();
    virtual void Actor_v025();
    virtual void Actor_v026();
    virtual void Actor_v027();
    virtual void Actor_v028();
    virtual void Actor_v029();
    virtual void Actor_v02a();
    virtual void Actor_v02b();
    virtual void Actor_v02c();
    virtual void Actor_v02d();
    virtual void Actor_v02e();
    virtual void Actor_v02f();
    virtual void Actor_v030();
    virtual void Actor_v031();
    virtual void Actor_v032();
    virtual void Actor_v033();
    virtual void Actor_v034();
    virtual void Actor_v035();
    virtual void Actor_v036();
    virtual void Actor_v037();
    virtual void Actor_v038();
    virtual void Actor_v039();
    virtual void Actor_v03a();
    virtual void Actor_v03b();
    virtual void Actor_v03c();
    virtual void Actor_v03d();
    virtual void Actor_v03e();
    virtual void Actor_v03f();
    virtual void Actor_v040();
    virtual void Actor_v041();
    virtual void Actor_v042();
    virtual void Actor_v043();
    virtual void Actor_v044();
    virtual void Actor_v045();
    virtual void Actor_v046();
    virtual void Actor_v047();
    virtual void Actor_v048();
    virtual void Actor_v049();
    virtual void Actor_v04a();
    virtual void Actor_v04b();
    virtual void Actor_v04c();
    virtual void Actor_v04d();
    virtual void Actor_v04e();
    virtual void Actor_v04f();
    virtual void Actor_v050();
    virtual void Actor_v051();
    virtual void Actor_v052();
    virtual void Actor_v053();
    virtual void Actor_v054();
    virtual void Actor_v055();
    virtual void Actor_v056();
    virtual void Actor_v057();
    virtual void Actor_v058();
    virtual void Actor_v059();
    virtual void Actor_v05a();
    virtual void Actor_v05b();
    virtual void Actor_v05c();
    virtual void Actor_v05d();
    virtual void Actor_v05e();
    virtual void Actor_v05f();
    virtual void Actor_v060();
    virtual void Actor_v061();
    virtual void Actor_v062();
    virtual void Actor_v063();
    virtual void Actor_v064();
    virtual void Actor_v065();
    virtual void Actor_v066();
    virtual void Actor_v067();
    virtual void Actor_v068();
    virtual void Actor_v069();
    virtual void Actor_v06a();
    virtual void Actor_v06b();
    virtual void Actor_v06c();
    virtual void Actor_v06d();
    virtual void Actor_v06e();
    virtual void Actor_v06f();
    virtual void Actor_v070();
    virtual void Actor_v071();
    virtual void Actor_v072();
    virtual void Actor_v073();
    virtual void Actor_v074();
    virtual void Actor_v075();
    virtual void Actor_v076();
    virtual void Actor_v077();
    virtual void Actor_v078();
    virtual void Actor_v079();
    virtual void Actor_v07a();
    virtual void Actor_v07b();
    virtual void Actor_v07c();
    virtual void Actor_v07d();
    virtual void Actor_v07e();
    virtual void Actor_v07f();
    virtual void Actor_v080();
    virtual void Actor_v081();
    virtual void Actor_v082();
    virtual void Actor_v083();
    virtual void Actor_v084();
    virtual void Actor_v085();
    virtual void Actor_v086();
    virtual void Actor_v087();
    virtual void Actor_v088();
    virtual void Actor_v089();
    virtual void Actor_v08a();
    virtual void Actor_v08b();
    virtual void Actor_v08c();
    virtual void Actor_v08d();
    virtual void Actor_v08e();
    virtual void Actor_v08f();
    virtual void Actor_v090();
    virtual void Actor_v091();
    virtual void Actor_v092();
    virtual void Actor_v093();
    virtual void Actor_v094();
    virtual void Actor_v095();
    virtual void Actor_v096();
    virtual void Actor_v097();
    virtual void Actor_v098();
    virtual void Actor_v099();
    virtual void Actor_v09a();
    virtual void Actor_v09b();
    virtual void Actor_v09c();
    virtual void Actor_v09d();
    virtual void Actor_v09e();
    virtual void Actor_v09f();
    virtual void Actor_v0a0();
    virtual void Actor_v0a1();
    virtual void Actor_v0a2();
    virtual void Actor_v0a3();
    virtual void Actor_v0a4();
    virtual void Actor_v0a5();
    virtual void Actor_v0a6();
    virtual void Actor_v0a7();
    virtual void Actor_v0a8();
    virtual void Actor_v0a9();
    virtual void Actor_v0aa();
    virtual void Actor_v0ab();
    virtual void Actor_v0ac();
    virtual void Actor_v0ad();
    virtual void Actor_v0ae();
    virtual void Actor_v0af();
    virtual void Actor_v0b0();
    virtual void Actor_v0b1();
    virtual void Actor_v0b2();
    virtual void Actor_v0b3();
    virtual void Actor_v0b4();
    virtual void Actor_v0b5();
    virtual void Actor_v0b6();
    virtual void Actor_v0b7();
    virtual void Actor_v0b8();
    virtual void Actor_v0b9();
    virtual void Actor_v0ba();
    virtual void Actor_v0bb();
    virtual void Actor_v0bc();
    virtual void Actor_v0bd();
    virtual void Actor_v0be();
    virtual void Actor_v0bf();
    virtual void Actor_v0c0();
    virtual void Actor_v0c1();
    virtual void Actor_v0c2();
    virtual void Actor_v0c3();
    virtual void Actor_v0c4();
    virtual void Actor_v0c5();
    virtual void Actor_v0c6();
    virtual void Actor_v0c7();
    virtual void Actor_v0c8();
    virtual void Actor_v0c9();
    virtual void Actor_v0ca();
    virtual void Actor_v0cb();
    virtual void Actor_v0cc();
    virtual void Actor_v0cd();
    virtual void Actor_v0ce();
    virtual void Actor_v0cf();
    virtual void Actor_v0d0();
    virtual void Actor_v0d1();
    virtual void Actor_v0d2();
    virtual void Actor_v0d3();
    virtual void Actor_v0d4();
    virtual void Actor_v0d5();
    virtual void Actor_v0d6();
    virtual void Actor_v0d7();
    virtual void Actor_v0d8();
    virtual void Actor_v0d9();
    virtual void Actor_v0da();
    virtual void Actor_v0db();
    virtual void Actor_v0dc();
    virtual void Actor_v0dd();
    virtual void Actor_v0de();
    virtual void Actor_v0df();
    virtual void Actor_v0e0();
    virtual void Actor_v0e1();
    virtual void Actor_v0e2();
    virtual void Actor_v0e3();
    virtual void Actor_v0e4();
    virtual void Actor_v0e5();
    virtual void Actor_v0e6();
    virtual void Actor_v0e7();
    virtual void Actor_v0e8();
    virtual void Actor_v0e9();
    virtual void Actor_v0ea();
    virtual void Actor_v0eb();
    virtual void Actor_v0ec();
    virtual void Actor_v0ed();
    virtual void Actor_v0ee();
    virtual void Actor_v0ef();
    virtual void Actor_v0f0();
    virtual void Actor_v0f1();
    virtual void Actor_v0f2();
    virtual void Actor_v0f3();
    virtual void Actor_v0f4();
    virtual void Actor_v0f5();
    virtual void Actor_v0f6();
    virtual void Actor_v0f7();
    virtual void Actor_v0f8();
    virtual void StandUp();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abSomething);

    bool IsInSittingSleepingState(bool abCheckGetUp);
    void AddFollower(Actor* apFollower, float afDistance);

    char pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess;
};

extern TESObjectREFR* pPlayer;
extern char AIProcess_cCurrentGameDay;
extern float AIProcess_fCurrentGameHour;
extern uint32_t AIProcess_eCurrentGameMonth;
extern uint32_t AIProcess_iCurrentGameYear;

void AIProcess::CreateFollowforEscort(Actor* apActor, TESPackage* apEscort)
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget)
    {
        Actor* pTarget = sptarget->formType == 0x41 ? (Actor*)(TESObjectREFR*)sptarget : 0;
        if (pTarget != apActor && pTarget && pTarget != pPlayer)
        {
            if (apActor->IsInSittingSleepingState(false))
                apActor->StandUp();
            TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_FOLLOW);
            pPackage->SetPackType(PTYPE_FOLLOW);
            pPackage->iPackFlags |= 6;
            pPackage->SetPackageLocation(CurrentPackage.pPackage->pPackLoc);
            PackageLocation* pLocation = pPackage->pPackLoc;
            pLocation->SetRadius(apEscort->GetEscortFollowDistance());
            pPackage->SetPackageTarget(CurrentPackage.pPackage->pPackTarget);
            pPackage->iProcedureType = 6;
            pPackage->pPackTarget->SetTargType(PACK_TARG_REFERENCE);
            pPackage->pPackTarget->SetTargReference(apActor);
            PackageTarget* pPackTarget = pPackage->pPackTarget;
            pPackTarget->SetTargValue(apEscort->pPackTarget->GetTargValue());
            pPackage->CopyAllFlags(apEscort);
            AIProcess* pProcess = pTarget->pCurrentProcess;
            pProcess->fHourLastProcessed = AIProcess_fCurrentGameHour;
            pProcess->fTimeAdjustmentsMade = 0.0f;
            pProcess->iDateLastProcessed = ((AIProcess_iCurrentGameYear << 4 | AIProcess_eCurrentGameMonth) << 9) | AIProcess_cCurrentGameDay;
            pProcess->SavePackageToExtraData(pTarget);
            apActor->AddFollower(pTarget, (float)apEscort->GetEscortFollowDistance());
            pTarget->PutCreatedPackage(pPackage, false, true, false);
            pProcess->SetTarget(apActor, BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor));
        }
    }
}
}   // namespace f4m_140e29f90

// @f4 0x140e2bb80
// AIProcess::SavePackageToExtraData   aiprocess.cpp:2357
namespace f4m_140e2bb90 {
// src: PC_PDB_2019 0x140e2bb90
// AIProcess::SavePackageToExtraData(Actor* apMob)

class Actor;
class TESPackage;
class ActorPackageData;
class ExtraDataList;
class HandleManager;
class TESObjectREFR;

extern "C" {
bool BSPointerHandleManagerInterface_GetSmartPointer(const void* handle, void* out);
void ExtraDataList_SetPackageExtra(void* extra, TESPackage* package, int flags, struct PackageHandle handle,
                   bool first, bool second, bool third);
ActorPackageData* ExtraDataList_GetActorPackageData(void* extra);
void ExtraDataList_SetActorPackageData(void* extra, ActorPackageData* data);
bool TESPackage_GetIsCreated(TESPackage* package);
void ActorPackage_StealInstanceData(void* package);
}

class HandleRefObject {
public:
    void** vtable;
    volatile long refCount;
};

class TESObjectREFR {
public:
    char pad0[0x20];
    HandleRefObject handleRef;
};

class NiPointerTESObjectREFR {
public:
    NiPointerTESObjectREFR() : ptr(0) {}
    ~NiPointerTESObjectREFR() {
        TESObjectREFR* object = ptr;
        if (!object) return;
        HandleRefObject* ref = &object->handleRef;
        long previous = _InterlockedExchangeAdd(&ref->refCount, -1);
        --previous;
        if ((previous & 0x3ff) == 0)
            ((void (*)(HandleRefObject*))ref->vtable[1])(ref);
    }
    TESObjectREFR* ptr;
};

struct PackageHandle {
    unsigned int bits;
    PackageHandle() {}
    PackageHandle(const PackageHandle& other) : bits(other.bits) {}
};

class ActorPackageData {
public:
    virtual void SaveData(int) = 0;
};

class TESPackage {
public:
    char pad0[8];
};

class ActorPackage {
public:
    char pad0[8];
    TESPackage* package;
    ActorPackageData* data;
    char pad1[4];
    int flags;
    char pad2[16];
};

class ExtraDataList {
public:
    char pad0[8];
};

class Actor {
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void ProcessPackageUpdate(unsigned int) = 0;
    char pad0[0x100 - 8];
    ExtraDataList* extraDataList;
};

class AIProcess {
public:
    char pad0[0x18];
    ActorPackage CurrentPackage;
    char pad1[0xbc - 0x48];
    PackageHandle hTarget;
    char pad2[0xde - 0xc0];
    unsigned char ucLowProcessFlags;
    char pad3[9];

    void SavePackageToExtraData(Actor* apMob);
};

void AIProcess::SavePackageToExtraData(Actor* apMob)
{
    if (!CurrentPackage.package || TESPackage_GetIsCreated(CurrentPackage.package))
        return;

    NiPointerTESObjectREFR sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer(&hTarget, &sptarget);

    const unsigned char flags = ucLowProcessFlags;
    ExtraDataList_SetPackageExtra(apMob->extraDataList, CurrentPackage.package, CurrentPackage.flags, hTarget,
                  (flags >> 1) & 1, flags & 1, (flags >> 5) & 1);

    apMob->ProcessPackageUpdate(0x80000000u);

    ActorPackageData* data = CurrentPackage.data;
    if (data) {
        ActorPackage_StealInstanceData(&CurrentPackage);
        ActorPackageData* saved = ExtraDataList_GetActorPackageData(apMob->extraDataList);
        if (saved)
            saved->SaveData(1);
        ExtraDataList_SetActorPackageData(apMob->extraDataList, data);
    }
}
}   // namespace f4m_140e2bb90

// @f4 0x140e2bf60
// AIProcess::GetEquippedItem   aiprocess.cpp:2484
namespace f4m_140e2bf70 {
class TESForm;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }
private:
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object = nullptr, TBO_InstanceData* data = nullptr);
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }
private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEquipSlot {
public:
    bool CheckForSlotConflict(const BGSEquipSlot* slot) const;
};
class EquippedItemData;
struct EquippedItem {
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    EquippedItemData* equippedData;
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T* GetData() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

struct MiddleHighProcessData {
    unsigned char otherData[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem> equippedItems;
};

class AIProcess {
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* slot) const;
private:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;
    void* lowProcess;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e2bf70
BGSObjectInstance AIProcess::GetEquippedItem(const BGSEquipSlot* slot) const
{
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock());
    MiddleHighProcessData* process = middleHigh;
    uint32_t match;
    if (process) {
        const uint32_t count = process->equippedItems.size;
        match = uint32_t(-1);
        for (uint32_t index = 0; index < count; ++index) {
            if (match != uint32_t(-1))
                break;
            const BGSEquipSlot* candidateSlot = process->equippedItems[index].equipSlot;
            if (candidateSlot->CheckForSlotConflict(slot))
                match = index;
        }
    } else {
        match = uint32_t(-1);
    }
    return match != uint32_t(-1) ? (middleHigh->equippedItems.GetData() + match)->item : BGSObjectInstance();
}
}   // namespace f4m_140e2bf70

// @f4 0x140e2c0f0
// AIProcess::GetEquippedItem   aiprocess.cpp:2496
namespace f4m_140e2c100 {
// src: PC_PDB_2019 0x140e2c100

class AIProcess;
class BGSEquipSlot;

// the lock guarding the process's equipped-item array (null when there is none)
extern "C" BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        const long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pNew = arPointer.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class EquippedItemData : public NiRefObject
{
};

class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    void* pObject;
    void* spInstanceData;
};

struct BGSEquipIndex
{
    bool operator==(const BGSEquipIndex& arIndex) const { return uiIndex == arIndex.uiIndex; }

    unsigned int uiIndex;
};

class EquippedItem
{
public:
    __forceinline EquippedItem& operator=(const EquippedItem& arItem)
    {
        Item = arItem.Item;
        pEquipSlot = arItem.pEquipSlot;
        EquipIndex = arItem.EquipIndex;
        spData = arItem.spData;
        return *this;
    }

    BGSObjectInstance Item;              // +0x00
    const BGSEquipSlot* pEquipSlot;      // +0x10
    BGSEquipIndex EquipIndex;            // +0x18
    NiPointer<EquippedItemData> spData;  // +0x20
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    EquippedItem& operator[](unsigned int auiIndex) const { return static_cast<EquippedItem*>(data)[auiIndex]; }

    template <class F>
    unsigned int find_if(const F& arFunctor) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        const EquippedItemArray& rItems = *this;
        for (unsigned int i = 0; i < rItems.size && uiIndex == 0xFFFFFFFF; ++i) {
            const EquippedItem& rItem = rItems[i];
            if (arFunctor(rItem))
                uiIndex = i;
        }
        return uiIndex;
    }
};

struct EquipIndexMatches
{
    EquipIndexMatches(const BGSEquipIndex& arIndex) : rIndex(arIndex) {}
    bool operator()(const EquippedItem& arItem) const { return arItem.EquipIndex == rIndex; }
    const BGSEquipIndex& rIndex;
};

class MiddleHighProcessData
{
public:
    char pad00[0x288];
    EquippedItemArray EquippedItems;     // +0x288
};

class AIProcess
{
public:
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const;

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;  // +0x08
};

bool AIProcess::GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const
{
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(this));
    MiddleHighProcessData* pData = pMiddleHigh;
    unsigned int uiIndex = pData ? pData->EquippedItems.find_if(EquipIndexMatches(aEquipIndex)) : 0xFFFFFFFF;
    if (pData) {
        if (uiIndex != 0xFFFFFFFF)
            arItem = pMiddleHigh->EquippedItems[uiIndex];
    }
    return uiIndex != 0xFFFFFFFF;
}
}   // namespace f4m_140e2c100

// @f4 0x140e2c620
// AIProcess::ClearEquippedItem   aiprocess.cpp:2556
namespace f4m_140e2c630 {
// src: PC_PDB_2019 0x140e2c630

class Actor;
class AIProcess;

extern "C" BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);

class BGSEquipSlot
{
public:
    bool CheckForSlotConflict(const BGSEquipSlot* apSlot) const;
};

class BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() const { return _InterlockedDecrement(&lRefCount); }

    mutable volatile long lRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class EquippedItemData : public NiRefObject
{
};

class EquippedWeaponData : public EquippedItemData
{
public:
    void ReleaseSounds(bool abFade);
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BGSEquipIndex
{
    unsigned int uiIndex;
};

extern "C" const BGSEquipIndex BGSEquipIndex_DEFAULT;

class EquippedItem
{
public:
    EquippedItem(const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot, BGSEquipIndex aIndex)
        : Item(arItem), pEquipSlot(apSlot), EquipIndex(aIndex) {}

    bool Matches(const EquippedItem& arItem) const
    {
        return Item.pObject == arItem.Item.pObject &&
            (!arItem.pEquipSlot || pEquipSlot->CheckForSlotConflict(arItem.pEquipSlot));
    }

    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

static __forceinline EquippedItem MakeMatchItem(TESForm* apItem, const BGSEquipSlot* apSlot)
{
    const BGSObjectInstance item(apItem, 0);
    return EquippedItem(item, apSlot, BGSEquipIndex_DEFAULT);
}

struct EquippedItemMatches
{
    explicit EquippedItemMatches(const EquippedItem& arItem) : rItem(arItem) {}
    bool operator()(const EquippedItem& arItem) const { return arItem.Matches(rItem); }

    const EquippedItem& rItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static size_t ItemOffset(unsigned int auiIndex) { return sizeof(T) * auiIndex; }

    T& ItemAtOffset(size_t itemOffset) const
    {
        return *reinterpret_cast<T*>(static_cast<char*>(this->data) + itemOffset);
    }
    void Remove(unsigned int auiIndex, unsigned int auiCount);

    template <class Predicate>
    unsigned int find_if(const Predicate& arMatches, unsigned int auiStart = 0, size_t startOffset = 0) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        const BSTArray& rItems = *this;
        const unsigned int uiSize = rItems.size;
        unsigned int i = auiStart;
        size_t itemOffset = startOffset;
        for (; i < uiSize && uiIndex == 0xFFFFFFFF; ++i, itemOffset += sizeof(T)) {
            if (arMatches(rItems.ItemAtOffset(itemOffset)))
                uiIndex = i;
        }
        return uiIndex;
    }
};

class MiddleHighProcessData
{
public:
    char pad00[0x288];
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
};

struct InventoryEvent
{
    unsigned int uiType;
    BGSEquipIndex EquipIndex;
};

extern "C" void AIProcess_NotifyInventoryEvent(AIProcess* apProcess, const InventoryEvent& arEvent);

class AIProcess
{
public:
    void ClearEquippedItem(Actor* apActor, TESForm* apItem, const BGSEquipSlot* apSlot);

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

void AIProcess::ClearEquippedItem(Actor*, TESForm* apItem, const BGSEquipSlot* apSlot)
{
    if (pMiddleHigh) {
        const EquippedItem matchItem = MakeMatchItem(apItem, apSlot);
        BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(this));

        unsigned int uiIndex = pMiddleHigh->EquippedItems.find_if(EquippedItemMatches(matchItem));
        while (uiIndex != 0xFFFFFFFF) {
            const BSTArray<EquippedItem, BSTArrayHeapAllocator>& rItems = pMiddleHigh->EquippedItems;
            EquippedItem& rItem = static_cast<EquippedItem*>(rItems.data)[uiIndex];
            const size_t itemOffset = rItems.ItemOffset(uiIndex);
            const unsigned char kWeaponFormType = 0x2B;
            if (rItem.Item.pObject->cFormType == kWeaponFormType) {
                static_cast<EquippedWeaponData*>(rItem.spData.m_pObject)->ReleaseSounds(false);
                const InventoryEvent event = {0, rItem.EquipIndex};
                AIProcess_NotifyInventoryEvent(this, event);
            }
            pMiddleHigh->EquippedItems.Remove(uiIndex, 1);
            uiIndex = pMiddleHigh->EquippedItems.find_if(EquippedItemMatches(matchItem), uiIndex, itemOffset);
        }
    }
}
}   // namespace f4m_140e2c630

// @f4 0x140e2c870
// AIProcess::ClearEquippedItems   aiprocess.cpp:2579
namespace f4m_140e2c880 {
class Actor;

// Reference counting the engine's scene objects use; the last release calls DeleteThis.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
        {
            pObject->DeleteThis();
        }
    }

    T* m_pObject;
};

// Reference counting for plain engine objects; the last release deletes the object.
class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
    T * pReleased = pObject;
    if (pReleased)
    {
        const auto t735 = _InterlockedDecrement(& pReleased->uiRefCount);
        if (t735 == 0)
        {
            delete pReleased;
        }
    }
}

    T* pObject;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
};

class EquippedItemData : public NiRefObject
{
};

class EquippedWeaponData : public EquippedItemData
{
public:
    void ReleaseSounds(bool abImmediate);
};

// The base object of an equipped item; only the form type byte is read here.
struct EquippedObject
{
    void* pVtable;                  // +0x00
    void* pSourceFiles;             // +0x08
    uint32_t uiFormFlags;           // +0x10
    uint32_t uiFormID;              // +0x14
    uint16_t usInGameFlags;         // +0x18
    uint8_t ucFormType;             // +0x1a
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    EquippedObject* pObject;                        // +0x00
    BSTSmartPointer<TBO_InstanceData> spInstance;   // +0x08
    uint64_t uiEquipSlot;                           // +0x10
    uint32_t uiStackID;                             // +0x18
    NiPointer<EquippedItemData> spData;             // +0x20
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(T* apEntry) : pEntry(apEntry) {}
        ~const_iterator() {}

        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        T& operator*() const { return *pEntry; }
        const_iterator& operator++()
        {
            ++pEntry;
            return *this;
        }

    protected:
        T* pEntry;
    };

    class iterator : public const_iterator
    {
    public:
        explicit iterator(T* apEntry) : const_iterator(apEntry) {}
        ~iterator() {}
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Clear()
    {
    if (this->data)
    {
        const auto t912 = this->data;
        DestructItems(static_cast < T * >(t912), size);
        this->Deallocate();
        size = 0;
    }
}

private:
    static void DestructItems(T* apItems, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            apItems[i].~T();
        }
    }
};

struct MiddleHighProcessData
{
    uint8_t aDataBeforeEquippedItems[0x280];                        // +0x000, not used here
    BSSpinLock EquippedItemsLock;                                   // +0x280
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;    // +0x288
};

// What changed in the actor's inventory.
struct InventoryEvent
{
    uint32_t eType;     // +0x00
    uint32_t uiStackID; // +0x04
};

class AIProcess
{
public:
    void ClearEquippedItems(Actor* apActor);

    BSSpinLock* AIProcess_GetEquippedItemArrayLock();                            // the equipped item list's lock
    void AIProcess_NotifyInventoryEvent(const InventoryEvent& arEvent);      // NotifyInventoryEvent

    void* pMiddleLow;                       // +0x00
    MiddleHighProcessData* pMiddleHigh;     // +0x08
};

enum
{
    kFormType_Weapon = 0x2b
};

// src: PC_PDB_2019 0x140e2c880
void AIProcess::ClearEquippedItems(Actor* apActor)
{
    if (pMiddleHigh == nullptr)
    {
        return;
    }
    BSAutoLock < BSSpinLock > kLock(AIProcess_GetEquippedItemArrayLock());
    BSTArray < EquippedItem, BSTArrayHeapAllocator > & rItems = pMiddleHigh->EquippedItems;
    for (BSTArray < EquippedItem, BSTArrayHeapAllocator >::iterator it = rItems.begin(), end = rItems.end(); it != end; ++ it)
    {
        EquippedItem & rItem = * it;
        const auto ucType = rItem.pObject->ucFormType;
        if (kFormType_Weapon == ucType)
        {
            static_cast < EquippedWeaponData * >(rItem.spData.m_pObject)->ReleaseSounds(false);
            InventoryEvent kEvent;
            kEvent.uiStackID = rItem.uiStackID;
            kEvent.eType = 0;
            AIProcess_NotifyInventoryEvent(kEvent);
        }
    }
    pMiddleHigh->EquippedItems.Clear();
}
}   // namespace f4m_140e2c880

// @f4 0x140e2d7f0
// AIProcess::UpdateMiddleLow   aiprocess.cpp:3726
namespace f4m_140e2d800 {
struct Owner_140e33e70;
struct Point { float x, y, z; };
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((uint32_t)_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t GetHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x20 - 0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        ACTIVE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

struct BSHandleEntry
{
    uint32_t uiBits;
    NiPointer<BSHandleRefObject> spPointer;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut)
    {
        const uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            const uint32_t uiIndex = uiHandle & BSPointerHandle<T>::INDEX_MASK;
            const uint32_t uiAge = uiHandle & BSPointerHandle<T>::AGE_MASK;
            BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!(rEntry.uiBits & BSPointerHandle<T>::ACTIVE_BIT)
                || (rEntry.uiBits & BSPointerHandle<T>::AGE_MASK) != uiAge
                || (aspSmartPointerOut->GetHandleIndex()) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspSmartPointerOut = 0;
            }
        }
        else
        {
            aspSmartPointerOut = 0;
        }
        return aspSmartPointerOut != 0;
    }
};

template class BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>;

typedef TESObjectREFR Reference;
typedef NiPointer<TESObjectREFR> RefPtr;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
struct Actor {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07(); 
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F(); 
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); 
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F(); 
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); 
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B(); virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F(); 
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); 
    virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B(); virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F(); 
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47(); 
    virtual void V48(); virtual void V49(); virtual void V4A(); virtual void V4B(); virtual void V4C(); virtual void V4D(); virtual void V4E(); virtual void V4F(); 
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57(); 
    virtual void V58(); virtual void V59(); virtual void V5A(); virtual void V5B(); virtual void V5C(); virtual void V5D(); virtual void V5E(); virtual void V5F(); 
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67(); 
    virtual void V68();
    virtual Point* GetRotation(Point*);
};
struct Package {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07(); 
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F(); 
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); 
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F(); 
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); 
    virtual void V28(); virtual void V29(); virtual void V2A(); virtual void V2B(); virtual void V2C(); virtual void V2D(); virtual void V2E(); virtual void V2F(); 
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); 
    virtual void V38(); virtual void V39(); virtual void V3A(); virtual void V3B(); virtual void V3C(); virtual void V3D(); virtual void V3E(); virtual void V3F(); 
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47(); 
    virtual void V48(); virtual void V49();
    virtual bool AtDestination(Actor*,int,float,bool);
    virtual bool CanUse(Reference*,Actor*,void*,float,bool);
};
struct HeadingForm {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07(); 
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F(); 
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); 
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D();
    virtual bool UsesHeading();
};
struct PackageNode {
    void* value; PackageNode* next;
    bool IsEmpty() const { return !next && !value; }
};
struct ReferenceCounter {
    virtual void Destroy();
    virtual void DeleteThis();
    long count;
};
template<class T> static T& Field(void* object, size_t offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(object)+offset);
}
struct Process {
    void* methods;
    void* middle;
    void* high;
    void* runtime;
    Package* basePackage;
    char timing[0x10];
    float startTime;
    char evaluation[0x24];
    int lastProcedure;
    PackageNode tasks;
};
extern Reference* pPlayer;
extern void* DAT_1458d0ac0;
extern int DAT_14371af28;
extern float DAT_14371b000, DAT_14371afe8, DAT_145b5b6d0;
extern float AIProcess_fCurrentGameHour;
extern int AIProcess_eCurrentGameMonth, AIProcess_iCurrentGameYear;
extern char AIProcess_cCurrentGameDay;
extern const int* Procedure_Action[];
Owner_140e33e70* ReleaseOwner(Owner_140e33e70*, unsigned);
extern int AIProcess_GetProcedureIndexRunning(Process*);
extern bool AIProcess_CheckforNewPackage(Process*,Actor*,bool);
extern void AIProcess_ClearCurrentDataforProcess(Process*,Actor*);
extern void Actor_AlertAccompanyToPackageChange(Actor*);
extern void AIProcess_SetLocationForPackage(Process*,Actor*,int);
extern void AIProcess_ResetTarget(Process*,Actor*);
extern bool AIProcess_CanProcessPackage(Process*,Actor*,Package*);
extern Reference* PackageLocation_GetLocReference(void*);
extern int PackageLocation_GetLocType(void*);
extern bool Actor_IsPathing(Actor*);
extern bool Actor_IsWaitingOnPath(Actor*);
extern void TESForm_GetFormByNumericID(int);
extern float Calendar_GetHour(void*);
extern unsigned char Calendar_GetDay(void*);
extern float TESPackage_GetPackageRadiusActorToLocation(Package*,Actor*,int);
extern void* TESPackage_GetLocationWorld(Package*,Actor*);
extern void* TESPackage_GetLocationCell(Package*,Actor*);
extern Point* TESPackage_GetLocationCoord(Package*,Point*,Actor*);
extern void Actor_SetPathfindingGoal(Actor*,Point*,void*,void*,float,void*);
extern int Actor_GetProcessLevel(Actor*);
extern void Actor_SetHeading(Actor*,float);
extern void AIProcess_AddToProcedureIndexRunning(Process*,Actor*,int32_t);
extern void AIProcess_ProcessUseItem_Low_Generic(Process*,Actor*);
extern void Actor_EndInterruptPackage(Actor*,int);
extern void* TESPackage_GetPackageSecondLocation(Package*);
extern void AIProcess_ProcessActivate_Low(Process*,Actor*,bool);
extern void AIProcess_SetTargetForPackage(Process*,Actor*);
extern void AIProcess_CreateFollowforEscort(Process*,Actor*,Package*);
extern void AIProcess_ProcessNotify(Process*,Actor*);
extern void AIProcess_ProcessFlee(Process*,Actor*);
extern void AIProcess_ProcessFleeNonCombat_Low(Process*,Actor*);
extern void AIProcess_ProcessAmbushWait_Low(Process*,Actor*);
extern void AIProcess_ProcessAcquire_Low(Process*,Actor*);
extern void AIProcess_ProcessAlarm_Low(Process*,Actor*);
extern void AIProcess_ProcessPursue_MiddleHigh(Process*,Actor*,unsigned);
extern void AIProcess_ProcessPursue_Low(Process*,Actor*,unsigned);
extern void AIProcess_ProcessFollow_Low(Process*,Actor*);
extern void AIProcess_ProcessMovementBlocked(Process*,Actor*);
extern bool PlayerCharacter_IsPlayerFollower(Reference*,Actor*);
extern int PlayerCharacter_GetNumberOfFollowers(Reference*);
extern void TESPackage_SetWaiting(Package*,int);
extern int PackageTarget_GetTargValue(void*);
extern float TESObjectREFR_GetDistanceSqFromReference(Actor*,Reference*,void*,void*,bool);
extern void AIProcess_ProcessEscort_Low(Process*,Actor*);
extern void AIProcess_ProcessGuard(Process*,Actor*);
extern void AIProcess_ProcessCustom(Process*,Actor*,bool,bool,float);
extern int Actor_GetCurrentProcessType(Actor*);
extern void AIProcess_PackageDone(Process*,Actor*,Package*);
extern bool TESPackage_GetOncePerDay(Package*);
extern bool TESPackage_GetIsCreated(Package*);
extern void Actor_SetRunOnceExtraPackage(Actor*,Package*,unsigned char);
extern void BSSimpleList_Remove(PackageNode*,void**,void*,void*);
extern void AIProcess_SetProcedureIndexRunning(Process*,int);

static bool AtDestination(Package* package,Actor* actor) {
    return package->AtDestination(actor,0,-1.0f,false);
}
static bool UsesHeading(Reference* target) {
    if (!target) return false;
    return Field<HeadingForm*>(target,0xe0)->UsesHeading();
}
static bool HasLocationType3(Package* package) {
    void* location=Field<void*>(package,0x38);
    return location && PackageLocation_GetLocType(location)==3;
}
static int Procedure(Process* process,Package* package) {
    int type=Field<int>(package,0xc0);
    return Procedure_Action[type][(AIProcess_GetProcedureIndexRunning(process))];
}
static void ResetMovement(Actor* actor) {
    void* state=Field<void*>(actor,0x300);
    Field<float>(state,0x48)=AIProcess_fCurrentGameHour;
    Field<int>(state,0x4c)=0;
    Field<unsigned int>(state,0x50)=((AIProcess_iCurrentGameYear<<4|AIProcess_eCurrentGameMonth)<<9)|AIProcess_cCurrentGameDay;
}

static bool EnsureObject(Process* process,Actor* actor,RefPtr& object) {
    if (!object) {
        AIProcess_SetTargetForPackage(process,actor);
        RefHandles::GetSmartPointer(Field<BSPointerHandle<TESObjectREFR> >(process,0xbc),object);
    }
    return object!=0;
}

void AIProcess_UpdateMiddleLow(Process* process,Actor* actor) {
    if (!actor) return;
    if ((Field<uint32_t>(actor,0x130)&0x1e0000)!=0x60000) {
    bool changed=false;
    if (AIProcess_CheckforNewPackage(process,actor,false)) {
        changed=true;
        AIProcess_ClearCurrentDataforProcess(process,actor);
        Actor_AlertAccompanyToPackageChange(actor);
        AIProcess_SetLocationForPackage(process,actor,0);
    }
    Package* package=process->basePackage;
    if (package && Field<int>(package,0xc0)!=-1 && !(Field<unsigned char>(package,0x22)&1)) {
        AIProcess_ResetTarget(process,actor);
        void* location=Field<void*>(process->basePackage,0x38);
        RefPtr object;
        RefHandles::GetSmartPointer(Field<BSPointerHandle<TESObjectREFR> >(process,0xbc),object);
        RefPtr destination;
        RefHandles::GetSmartPointer(Field<BSPointerHandle<TESObjectREFR> >(process,0xc0),destination);
        if (AIProcess_CanProcessPackage(process,actor,process->basePackage)) {
            switch (Procedure(process,process->basePackage)) {
            case 0: {
                Reference* target=0;
                Point points[2];
                if (location) target=PackageLocation_GetLocReference(location);
                if (!target) target=destination;
                if (!AtDestination(process->basePackage,actor) && !Actor_IsPathing(actor)) {
                    TESForm_GetFormByNumericID(0x3a);
                    Calendar_GetHour(DAT_1458d0ac0);
                    float range=TESPackage_GetPackageRadiusActorToLocation((&process->basePackage)[0],actor,0);
                    Package* current=process->basePackage;
                    if (Field<unsigned char>(current,0x24)==5) range=0;
                    void* world=TESPackage_GetLocationWorld(current,actor);
                    void* cell=TESPackage_GetLocationCell(current,actor);
                    Actor_SetPathfindingGoal(actor,TESPackage_GetLocationCoord(current,&points[0],actor),cell,world,range,0);
                }
                if (Actor_GetProcessLevel(actor)==2 && AtDestination(process->basePackage,actor)) {
                    if (UsesHeading(target) || HasLocationType3(process->basePackage)) {
                        Actor_SetHeading(actor,target ? Field<float>(target,0xc8) : actor->GetRotation(&points[1])->z);
                    }
                    AIProcess_AddToProcedureIndexRunning(process,actor,1);
                }
                break;
            }
            case 0x1b: case 0x31: AIProcess_ProcessUseItem_Low_Generic(process,actor); break;
            case 0xb: Actor_EndInterruptPackage(actor,0); break;
            case 0x30:
                if (object) {
                    Reference* form=Field<unsigned char>(object,0x1a)==0x41 ? object.m_pObject : 0;
                    if (form) {
                        if (TESPackage_GetPackageSecondLocation(process->basePackage) && !process->basePackage->CanUse(form,actor,0,-1.0f,true)) break;
                        AIProcess_ProcessActivate_Low(process,actor,true);
                    }
                }
                break;
            case 2: AIProcess_ProcessActivate_Low(process,actor,true); break;
            case 0x10:
                if (EnsureObject(process,actor,object) && object.m_pObject!=pPlayer) AIProcess_CreateFollowforEscort(process,actor,package);
                AIProcess_AddToProcedureIndexRunning(process,actor,1);
                break;
            case 0x28: AIProcess_AddToProcedureIndexRunning(process,actor,2); break;
            case 0x19: AIProcess_ProcessNotify(process,actor); break;
            case 9: AIProcess_ProcessFlee(process,actor); break;
            case 0x21: AIProcess_ProcessFleeNonCombat_Low(process,actor); break;
            case 0x1d: AIProcess_ProcessAmbushWait_Low(process,actor); break;
            case 0xd: AIProcess_ProcessActivate_Low(process,actor,false); break;
            case 3: AIProcess_ProcessAcquire_Low(process,actor); break;
            case 8: AIProcess_ProcessAlarm_Low(process,actor); break;
            case 0xe:
                if (process->middle) AIProcess_ProcessPursue_MiddleHigh(process,actor,0);
                else AIProcess_ProcessPursue_Low(process,actor,0);
                break;
            case 1:
                if (Field<int>(process->basePackage,0xc0)==0x18) AIProcess_AddToProcedureIndexRunning(process,actor,-1);
                break;
            case 6: case 0x1a: AIProcess_ProcessFollow_Low(process,actor); break;
            case 0x32: AIProcess_ProcessMovementBlocked(process,actor); break;
            case 0xc:
                if (!EnsureObject(process,actor,object)) { AIProcess_AddToProcedureIndexRunning(process,actor,1); break; }
                if (!(bool)((Field<unsigned>(object.m_pObject,0x10)>>5)&1)) {
                    if (Field<unsigned char>(package,0x22)&1) {
                        if (PlayerCharacter_IsPlayerFollower(pPlayer,actor)) break;
                        int limit=DAT_14371af28;
                        if (PlayerCharacter_GetNumberOfFollowers(pPlayer)<limit) TESPackage_SetWaiting(package,0);
                        break;
                    }
                    unsigned char type=Field<unsigned char>(package,0x24);
                    if (type!=0x1c) {
                        float limit;
                        float distance;
                        if (type==1) {
                            limit=(float)PackageTarget_GetTargValue(Field<void*>(package,0x40));
                            distance=TESObjectREFR_GetDistanceSqFromReference(actor,object,0,0,true);
                            limit*=limit;
                        } else {
                            PackageTarget_GetTargValue(Field<void*>((&process->basePackage)[0],0x40));
                            void* extra=Field<void*>(actor,0xb8);
                            limit=(extra && (Field<unsigned char>(extra,0x40)&1)) ? DAT_14371b000 : DAT_14371afe8;
                            distance=TESObjectREFR_GetDistanceSqFromReference(actor,object,0,0,true);
                            limit=limit*limit*0.25f;
                        }
                        if (distance>limit) break;
                    }
                }
            case 0x26: case 0x35: AIProcess_AddToProcedureIndexRunning(process,actor,1); break;
            case 7: AIProcess_ProcessEscort_Low(process,actor); break;
            case 0x2e: AIProcess_ProcessGuard(process,actor); break;
            case 0x34: AIProcess_ProcessCustom(process,actor,changed,false,DAT_145b5b6d0); break;
            case 0x37: AIProcess_ProcessCustom(process,actor,changed,true,DAT_145b5b6d0); break;
            }
        }
        if (Actor_GetCurrentProcessType(actor)==2 && process->basePackage && Procedure(process,process->basePackage)==0x37) {
            if (!(Field<unsigned char>(process,0xde)&0x20)) {
                AIProcess_PackageDone(process,actor,process->basePackage);
                Field<unsigned char>(process,0xde)|=0x20;
            }
            Package* current=process->basePackage;
            Field<unsigned char>(process,0xde)&=~4;
            if (current && Field<int>(current,0xc0)==0 && !AtDestination(current,actor)) {
                AIProcess_AddToProcedureIndexRunning(process,actor,-1);
                return;
            }
            if (process->basePackage && TESPackage_GetOncePerDay(process->basePackage)) {
                Package* owned=process->basePackage;
                Actor_SetRunOnceExtraPackage(actor,owned,Calendar_GetDay(DAT_1458d0ac0));
            }
            if (process->basePackage && TESPackage_GetIsCreated(process->basePackage))
                Actor_EndInterruptPackage(actor,0);
            Owner_140e33e70*& owner=Field<Owner_140e33e70*>(process,0x88);
            if (owner) ReleaseOwner(owner,1);
            owner=0;
            while (!process->tasks.IsEmpty()) {
                void* task=process->tasks.value;
                if (task) ReleaseOwner(static_cast<Owner_140e33e70*>(task),1);
                BSSimpleList_Remove(&process->tasks,&task,0,0);
            }
            Package* previous=process->basePackage;
            if (previous && !Field<int>(previous,0x58)) {
                AIProcess_CheckforNewPackage(process,actor,true);
                if (previous!=process->basePackage) AIProcess_SetProcedureIndexRunning(process,0);
            }
        }
    }
    if (!Actor_IsWaitingOnPath(actor)) ResetMovement(actor);
    } else ResetMovement(actor);
}
}   // namespace f4m_140e2d800

// @f4 0x140e2ee00
// AIProcess::ProcessFollow_Low   aiprocess.cpp:1762
namespace f4m_140e2ee10 {
class TESWorldSpace;
class HandleManager;
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
};
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BSPathingAvoidNodeArray;
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, BSPathingAvoidNodeArray*);
};
class PlayerCharacter
{
public:
    bool IsPlayerFollower(Actor*);
    int GetNumberOfFollowers();
};
class AITimer
{
public:
    float fStartTime;   // name is a guess
    float fDuration;    // name is a guess
};


// TESPackage::Load restores the trailing fields individually.
struct PACKAGE_DATA
{
    unsigned int packageFlags; // inferred
    char packageType; // inferred
    unsigned char uiUnknown05; // meaning unknown
    unsigned char uiUnknown06; // meaning unknown
    unsigned short uiUnknown08; // meaning unknown
    unsigned short uiUnknown0A; // meaning unknown
};

class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    bool GetIsCreated();
    void SetWaiting(bool);
    float GetPackageRadiusActorToRefTarget(Actor*, bool);
    PACKAGE_DATA PackData;
    class TESPackageData* pPackData;
    class PackageLocation* pPackLoc;
};
class ActorPackage
{
public:
    void Clear(Actor&);
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    class ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR> hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags, ucPreferredSpeed;
};

class AIProcess
{
public:
    bool SetTargetForPackage(Actor*);
    void AddToProcedureIndexRunning(Actor*, int);
    void ClearCurrentDataforProcess(Actor*);
    bool CheckforNewPackage(Actor*, bool);
private:
    void ProcessFollow_Low(Actor* apActor);

    class MiddleLowProcessData* pMiddleLow;
    class MiddleHighProcessData* pMiddleHigh;
    class HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed, fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    class CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<class ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer, fDeathTime, fTrackedDamage;
    class TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR> hFollowTarget, hTarget;
};

extern bool Actor_IsPathing(Actor*);
extern PlayerCharacter* pPlayer;
extern int DAT_14371af28;
extern const float DAT_142c4b1f0;

// src: PC_PDB_2019 0x140e2ee10
void AIProcess::ProcessFollow_Low(Actor* apActor)
{
    if (CurrentPackage.pPackage && ((CurrentPackage.pPackage->PackData.packageFlags >> 16) & 1))
    {
        if (pPlayer->IsPlayerFollower(apActor))
            return;
        int followerLimit = DAT_14371af28;
        if (pPlayer->GetNumberOfFollowers() >= followerLimit)
            return;
        CurrentPackage.pPackage->SetWaiting(false);
    }
    NiPointer<TESObjectREFR> sptarget;
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
    RefHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget)
    {
        SetTargetForPackage(apActor);
        RefHandles::GetSmartPointer(hTarget, sptarget);
    }
    if (!sptarget || (CurrentPackage.pPackage->pPackLoc &&
        CurrentPackage.pPackage->IsActorAtLocation(apActor, false, DAT_142c4b1f0, false) &&
        CurrentPackage.pPackage->PackData.packageType == 1))
    {
        AddToProcedureIndexRunning(apActor, 1);
        if (CurrentPackage.pPackage->GetIsCreated())
        {
            ClearCurrentDataforProcess(apActor);
            CurrentPackage.Clear(*apActor);
            CheckforNewPackage(apActor, false);
        }
    }
    else
    {
        float radius = CurrentPackage.pPackage->GetPackageRadiusActorToRefTarget(apActor, false);
        bool sameWorld = true;
        TESWorldSpace* actorWorld = apActor->GetWorldspace();
        if (actorWorld != sptarget->GetWorldspace())
            sameWorld = false;
        if (!Actor_IsPathing(apActor) && sptarget &&
            (!sameWorld || apActor->GetDistanceSqFromReference(sptarget, false, false, true) > radius * radius))
        {
            TESObjectCELL* cell = sptarget->pParentCell;
            apActor->SetPathfindingGoal(sptarget->data.Location, cell,
                                        sptarget->GetWorldspace(), radius, 0);
        }
    }
}
}   // namespace f4m_140e2ee10

// @f4 0x140e2fa10
// AIProcess::ProcessFleeNonCombat_Low   aiprocess.cpp:4022
namespace f4m_140e2fa20 {
class TESForm {
public:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetRefCount() const { return refCount & 0x3ff; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor;
class HandleManager;

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (ptr)
                ptr->DecRefCount();
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
    static BSPointerHandle<T> CreateHandle(T* object);

    static BSPointerHandle<T> GetHandle(T* object);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern "C" const ObjectRefHandle BSUntypedPointerHandle_hNull;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

template <>
inline ObjectRefHandle ObjectRefHandleManager::GetHandle(TESObjectREFR* object)
{
    if (object && !object->GetRefCount())
        return BSUntypedPointerHandle_hNull;
    return CreateHandle(object);
}

class PackageTarget {
public:
    int GetTargValue() const;
};

class TESPackage {
public:
    PackageTarget* GetPackageTarget() const { return packageTarget; }

private:
    uint8_t packageData[0x40];
    PackageTarget* packageTarget;
};

class AIProcess {
public:
    bool SetTargetForPackage(Actor* actor);

private:
    void ProcessFleeNonCombat_Low(Actor* actor);
    TESObjectREFR* GetLocationForPackage(Actor* actor, TESPackage* package, bool useCurrentLocation);

    uint8_t beforeCurrentPackage[0x20];
    TESPackage* currentPackage;
    uint8_t beforeFleeHandles[0xbc - 0x28];
    ObjectRefHandle fleeTarget;
    ObjectRefHandle fleeLocation;
};

extern "C" TESPackage* AIProcess_GetRunOncePackage(AIProcess* process);

// src: offline symbol metadata
void AIProcess::ProcessFleeNonCombat_Low(Actor* actor)
{
    TESPackage* package = AIProcess_GetRunOncePackage(this);
    if (!package)
        package = currentPackage;

    NiPointer<TESObjectREFR> target;
    {
        NiPointer<TESObjectREFR> resolved;
        ObjectRefHandleManager::GetSmartPointer(fleeTarget, resolved);
        if (!resolved.get()) {
            SetTargetForPackage(actor);
            ObjectRefHandleManager::GetSmartPointer(fleeTarget, resolved);
        }
        target = static_cast<NiPointer<TESObjectREFR>&&>(resolved);
    }

    if (currentPackage) {
        TESObjectREFR* location = GetLocationForPackage(actor, currentPackage, false);
        fleeLocation = ObjectRefHandleManager::GetHandle(location);
    }

    if (PackageTarget* packageTarget = package->GetPackageTarget())
        packageTarget->GetTargValue();
}
}   // namespace f4m_140e2fa20

// @f4 0x140e31640
// AIProcessPriv::EvaluateReferenceforAcquire   aiprocess.cpp:1927
namespace f4m_140e31650 {
class TESFaction;
class TESActorBase;
class BGSInventoryItem;
class TESContainer;
class HandleManager;
class TESObjectREFR;

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

enum PACKAGE_OBJECT_TYPE {};

// The game's memory context (TLS), set for the scope of the call.
extern __declspec(thread) int etMemContextS;
enum MEM_CONTEXT {};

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

// The game's heap delete (MemoryManager), inline as in its callers.
inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    __forceinline ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
        {
            ExtraDataList* pObj = const_cast<ExtraDataList*>(pPtr);
            pObj->~ExtraDataList();
            ::operator delete(pObj);
        }
    }
    const BSTSmartPointer& operator=(T* apObject);
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class ExtraDataList
{
public:
    ~ExtraDataList();
    TESActorBase* GetLevCreaOriginalBase() const;
    short GetCount() const;

    mutable long uiRefCount;   // 0x0
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class TESBoundObject : public TESForm
{
};

// form type 0x1e
class TESObjectBOOK : public TESBoundObject
{
public:
    unsigned char pad_0020[0x150];
    unsigned char cBookFlags;   // 0x170; flag 2: cannot be taken (reasoned name)
};

// form type 0x22
class TESObjectLIGH : public TESBoundObject
{
public:
    unsigned char pad_0020[0x134];
    unsigned int iLightFlags;   // 0x154 (reasoned name)

    bool CanBeCarried() const { return (iLightFlags >> 1) & 1; }   // guess: name (light flag 2)
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* pStackData;
};

namespace BSTArrayPrivate
{
    template <class T, class Allocator>
    class BSTArray : public Allocator, public BSTArrayBase
    {
    public:
        struct Iter {
            T* ptr;
            Iter(T* p) : ptr(p) {}
            bool operator!=(const Iter& o) const { return ptr != o.ptr; }
            Iter& operator++() { ++ptr; return *this; }
            T& operator*() const { return *ptr; }
        };
        bool empty() const { return size == 0; }
        Iter begin() { T* first = 0; if (!empty()) first = static_cast<T*>(data); return Iter(first); }
        Iter end() { T* last; if (empty()) last = 0; else last = static_cast<T*>(data) + size; return Iter(last); }
    };
}

class BGSInventoryList
{
public:
    unsigned char pad_0000[0x58];
    BSTArrayPrivate::BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;   // 0x58
    unsigned char pad_0070[0x8];
    BSReadWriteLock kRWLock;                    // 0x78
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ObjectRefHandle GetHandle();
    TESForm* GetSpace() const;
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }   // guess: name (form flag 0x4000)
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    unsigned char pad_0030[0xb0];
    TESBoundObject* pObjectReference;           // 0xe0 (data.pObjectReference)
    unsigned char pad_00e8[0x10];
    BGSInventoryList* pInventoryList;           // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList; // 0x100
};

extern ObjectRefHandle BSUntypedPointerHandle_hNull;   // the null reference handle

inline ObjectRefHandle TESObjectREFR::GetHandle()
{
    if (this && !(m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
}

class Actor : public TESObjectREFR
{
public:
    // Placeholder slots: they only place IsInFaction at its real vtable offset.
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260(); virtual void UnknownVirtual268(); virtual void UnknownVirtual270(); virtual void UnknownVirtual278();
    virtual void UnknownVirtual280(); virtual void UnknownVirtual288(); virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2a0(); virtual void UnknownVirtual2a8();
    virtual void UnknownVirtual2b0(); virtual void UnknownVirtual2b8(); virtual void UnknownVirtual2c0(); virtual void UnknownVirtual2c8(); virtual void UnknownVirtual2d0(); virtual void UnknownVirtual2d8();
    virtual void UnknownVirtual2e0(); virtual void UnknownVirtual2e8(); virtual void UnknownVirtual2f0(); virtual void UnknownVirtual2f8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320(); virtual void UnknownVirtual328(); virtual void UnknownVirtual330(); virtual void UnknownVirtual338();
    virtual void UnknownVirtual340(); virtual void UnknownVirtual348(); virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380(); virtual void UnknownVirtual388(); virtual void UnknownVirtual390(); virtual void UnknownVirtual398();
    virtual void UnknownVirtual3a0(); virtual void UnknownVirtual3a8(); virtual void UnknownVirtual3b0(); virtual void UnknownVirtual3b8(); virtual void UnknownVirtual3c0(); virtual void UnknownVirtual3c8();
    virtual void UnknownVirtual3d0(); virtual void UnknownVirtual3d8(); virtual void UnknownVirtual3e0(); virtual void UnknownVirtual3e8(); virtual void UnknownVirtual3f0(); virtual void UnknownVirtual3f8();
    virtual void UnknownVirtual400(); virtual void UnknownVirtual408(); virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440(); virtual void UnknownVirtual448(); virtual void UnknownVirtual450(); virtual void UnknownVirtual458();
    virtual void UnknownVirtual460(); virtual void UnknownVirtual468(); virtual void UnknownVirtual470(); virtual void UnknownVirtual478(); virtual void UnknownVirtual480(); virtual void UnknownVirtual488();
    virtual void UnknownVirtual490(); virtual void UnknownVirtual498(); virtual void UnknownVirtual4a0(); virtual void UnknownVirtual4a8(); virtual void UnknownVirtual4b0(); virtual void UnknownVirtual4b8();
    virtual void UnknownVirtual4c0(); virtual void UnknownVirtual4c8(); virtual void UnknownVirtual4d0(); virtual void UnknownVirtual4d8(); virtual void UnknownVirtual4e0(); virtual void UnknownVirtual4e8();
    virtual void UnknownVirtual4f0(); virtual void UnknownVirtual4f8(); virtual void UnknownVirtual500(); virtual void UnknownVirtual508(); virtual void UnknownVirtual510(); virtual void UnknownVirtual518();
    virtual void UnknownVirtual520(); virtual void UnknownVirtual528(); virtual void UnknownVirtual530(); virtual void UnknownVirtual538(); virtual void UnknownVirtual540(); virtual void UnknownVirtual548();
    virtual void UnknownVirtual550(); virtual void UnknownVirtual558(); virtual void UnknownVirtual560(); virtual void UnknownVirtual568(); virtual void UnknownVirtual570(); virtual void UnknownVirtual578();
    virtual void UnknownVirtual580(); virtual void UnknownVirtual588(); virtual void UnknownVirtual590(); virtual void UnknownVirtual598(); virtual void UnknownVirtual5a0(); virtual void UnknownVirtual5a8();
    virtual void UnknownVirtual5b0(); virtual void UnknownVirtual5b8(); virtual void UnknownVirtual5c0(); virtual void UnknownVirtual5c8(); virtual void UnknownVirtual5d0(); virtual void UnknownVirtual5d8();
    virtual void UnknownVirtual5e0(); virtual void UnknownVirtual5e8(); virtual void UnknownVirtual5f0(); virtual void UnknownVirtual5f8(); virtual void UnknownVirtual600(); virtual void UnknownVirtual608();
    virtual void UnknownVirtual610(); virtual void UnknownVirtual618(); virtual void UnknownVirtual620(); virtual void UnknownVirtual628(); virtual void UnknownVirtual630(); virtual void UnknownVirtual638();
    virtual void UnknownVirtual640(); virtual void UnknownVirtual648(); virtual void UnknownVirtual650(); virtual void UnknownVirtual658(); virtual void UnknownVirtual660(); virtual void UnknownVirtual668();
    virtual void UnknownVirtual670(); virtual void UnknownVirtual678(); virtual void UnknownVirtual680(); virtual void UnknownVirtual688(); virtual void UnknownVirtual690(); virtual void UnknownVirtual698();
    virtual void UnknownVirtual6a0(); virtual void UnknownVirtual6a8(); virtual void UnknownVirtual6b0(); virtual void UnknownVirtual6b8(); virtual void UnknownVirtual6c0(); virtual void UnknownVirtual6c8();
    virtual void UnknownVirtual6d0(); virtual void UnknownVirtual6d8(); virtual void UnknownVirtual6e0(); virtual void UnknownVirtual6e8(); virtual void UnknownVirtual6f0(); virtual void UnknownVirtual6f8();
    virtual void UnknownVirtual700(); virtual void UnknownVirtual708(); virtual void UnknownVirtual710(); virtual void UnknownVirtual718(); virtual void UnknownVirtual720(); virtual void UnknownVirtual728();
    virtual void UnknownVirtual730(); virtual void UnknownVirtual738(); virtual void UnknownVirtual740(); virtual void UnknownVirtual748(); virtual void UnknownVirtual750(); virtual void UnknownVirtual758();
    virtual void UnknownVirtual760(); virtual void UnknownVirtual768(); virtual void UnknownVirtual770(); virtual void UnknownVirtual778(); virtual void UnknownVirtual780(); virtual void UnknownVirtual788();
    virtual void UnknownVirtual790(); virtual void UnknownVirtual798(); virtual void UnknownVirtual7a0(); virtual void UnknownVirtual7a8(); virtual void UnknownVirtual7b0(); virtual void UnknownVirtual7b8();
    virtual void UnknownVirtual7c0(); virtual void UnknownVirtual7c8(); virtual void UnknownVirtual7d0(); virtual void UnknownVirtual7d8(); virtual void UnknownVirtual7e0(); virtual void UnknownVirtual7e8();
    virtual void UnknownVirtual7f0(); virtual void UnknownVirtual7f8(); virtual void UnknownVirtual800(); virtual void UnknownVirtual808(); virtual void UnknownVirtual810(); virtual void UnknownVirtual818();
    virtual void UnknownVirtual820(); virtual void UnknownVirtual828(); virtual void UnknownVirtual830(); virtual void UnknownVirtual838(); virtual void UnknownVirtual840(); virtual void UnknownVirtual848();
    virtual bool IsInFaction(const TESFaction* apFaction) const;   // slot 266 (+0x850)
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the player

class TESPackage
{
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
};

struct ObjectstoAcquire
{
    ObjectRefHandle hRef;                 // 0x0
    TESBoundObject* pObject;                             // 0x8
    int iCount;                                          // 0x10
    int iMaxCount;                                       // 0x14
    BSTSmartPointer<const ExtraDataList> spExtraList;    // 0x18
    int iPriority;                                       // 0x20
    unsigned short usFlags;
    __forceinline ~ObjectstoAcquire() {}

};

template <class T, class Allocator> class BSTArray;

template <>
class BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const ObjectstoAcquire& arItem);
};

// The search data passed as aiFilterData (field names are reasoned).
struct AcquireFilterData
{
    TESObjectREFR* pAcquirer;                                   // 0x0
    void* pSearch;                                              // 0x8
    PACKAGE_OBJECT_TYPE eObjectType;                            // 0x10
    TESForm* pTargetForm;                                       // 0x18
    TESFaction* pFaction;                                       // 0x20
    BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> Objects;  // 0x28
};

namespace AIProcessPriv
{
    class AddIfHelper
    {
    public:
        AddIfHelper(AcquireFilterData* apF, const ObjectRefHandle& arH) : pFilter(apF), hRef(arH) {}
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        AcquireFilterData* pFilter;
        ObjectRefHandle hRef;
    };

    bool EvaluateReferenceforAcquire(TESObjectREFR* apRef, __int64 aiFilterData);
}

struct lambda_f96015946e0dd7991d09fa2a37e264de
{
    lambda_f96015946e0dd7991d09fa2a37e264de(BGSInventoryItem& arItem, AIProcessPriv::AddIfHelper& arAddIf) : rItem(arItem), rAddIf(arAddIf) {}

    BGSInventoryItem& rItem;
    AIProcessPriv::AddIfHelper& rAddIf;
};

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer
BSContainer::ForEachResult TESContainer_ForEachContainerObject(TESContainer* apContainer, const lambda_f96015946e0dd7991d09fa2a37e264de& arFunc);

// src: PC_PDB_2019 0x140e31650
bool AIProcessPriv::EvaluateReferenceforAcquire(TESObjectREFR* apRef, __int64 aiFilterData)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6f), false, 0, 0);
    AcquireFilterData* pFilter = reinterpret_cast<AcquireFilterData*>(aiFilterData);

    if (!apRef || apRef == pFilter->pAcquirer || apRef->IsDeleted() || apRef->IsTemporary() || apRef->IsDisabled())
        return false;
    if (!pFilter->pAcquirer)
        return true;

    TESBoundObject* pBase = apRef->pObjectReference;
    ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(pBase->cFormType);
    bool bMatches = false;
    bool bIsActor = (apRef->cFormType == 0x41 ? apRef : 0) != 0;
    if (!pFilter->pSearch)
        return true;
    {
        if (pFilter->eObjectType && TESPackage::FormMatchesPackageObjectType(pBase, pFilter->eObjectType))
        {
            Actor* pActor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
            if (pFilter->pFaction && pActor)
                bMatches = pActor->IsInFaction(pFilter->pFaction);
            else
                bMatches = true;
        }
        else if (pFilter->pTargetForm)
        {
            if (pFilter->pTargetForm == pBase)
                bMatches = true;
            else if (bIsActor && reinterpret_cast<TESForm*>(apRef->spExtraList->GetLevCreaOriginalBase()) == pFilter->pTargetForm)
                bMatches = true;
        }
        else if (!pFilter->eObjectType)
            bMatches = true;
    }

    switch (eFormType)
    {
    case 0x1e:
        if (static_cast<TESObjectBOOK*>(pBase)->cBookFlags & 2)
            bMatches = false;
        break;
    case 0x22:
        if (!static_cast<TESObjectLIGH*>(pBase)->CanBeCarried())
            bMatches = false;
        break;
    }

    if (bMatches)
    {
        ObjectstoAcquire objectToAcquire;
        objectToAcquire.usFlags = 0;
        objectToAcquire.pObject = apRef->pObjectReference;
        objectToAcquire.iMaxCount = 0x7fffffff;
        objectToAcquire.hRef = apRef->GetHandle();
        objectToAcquire.iCount = apRef->spExtraList->GetCount();
        objectToAcquire.iPriority = 1;
        objectToAcquire.spExtraList = apRef->spExtraList;
        pFilter->Objects.Add(objectToAcquire);
    }

    switch (pFilter->eObjectType)
    {
    case 0: case 2: case 3: case 6: case 7: case 8: case 9: case 11: case 12: case 13: case 14: case 15: case 16:
    case 17: case 19: case 20:
        if (bIsActor && apRef != TESObjectREFR_pPlayerRefr)
            break;
        // fall through
    default:
        if (eFormType != 0x1f)
            return false;
        break;
    }

    if (apRef->GetSpace() != pFilter->pAcquirer->GetSpace())
        return false;

    AddIfHelper addIf(pFilter, BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef));
    BGSInventoryList* pList = apRef->pInventoryList;
    if (pList)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->kRWLock);
        BSTArrayPrivate::BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Iter pItem = pList->data.begin();
        BSTArrayPrivate::BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Iter pEnd = pList->data.end();
        for (; pItem != pEnd; ++pItem)
        {
            if (addIf(*pItem) != BSContainer::kContinue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(apRef);
        if (pContainer)
            TESContainer_ForEachContainerObject(pContainer, lambda_f96015946e0dd7991d09fa2a37e264de(BGSInventoryItem::GetScratchItem(), addIf));
    }
    return false;
}
}   // namespace f4m_140e31650

// @f4 0x140e330c0
// TESObjectREFR::ForEachInteraction<<lambda_643ddb6fe58234b93605e161defd9e4b> >   tesobjectrefr.h:709
namespace f4m_140e330d0 {
// TESObjectREFR_ForEachInteraction: finds the holder for a key (TESObjectREFR_GetInteractionExtra) and, when there is one, hands the value to its table
// (BSTArray_ForEach) under the global spin lock in ExtraInteraction_Lock. The shared BSSpinLock (scoped lock and unlock after
// CommonLibF4's BSAutoLock); the holder and its table are private stand-ins in own words.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;

struct HolderTable
{
    void BSTArray_ForEach(void* const& value);

    uint8_t unknown000[0x8];
};

struct Holder
{
    uint8_t unknown000[0x18];
    HolderTable table;
};

Holder* TESObjectREFR_GetInteractionExtra(void* key);

void TESObjectREFR_ForEachInteraction(void* key, void* value)
{
    Holder* holder = TESObjectREFR_GetInteractionExtra(key);
    if (holder)
    {
        AutoLock guard(ExtraInteraction_Lock);
        holder->table.BSTArray_ForEach(value);
    }
}
}   // namespace f4m_140e330d0

// @f4 0x140e33130
// TESObjectREFR::ForEachInventoryItem<AIProcessPriv::AddIfHelper>   tesobjectrefr.h:1004
namespace f4m_140e33140 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_2(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_2(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject(manager, &pair);
        }
    }
}
}   // namespace f4m_140e33140

// @f4 0x140e331c0
// TESObjectREFR::ForEachInventoryItem<BuildMultiTargetObjectListFunctor>   tesobjectrefr.h:1004
namespace f4m_140e331d0 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_3(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_2(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_2(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_3(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_2(manager, &pair);
        }
    }
}
}   // namespace f4m_140e331d0

// @f4 0x140e33250
// TESObjectREFR::ForEachInventoryItem<`anonymous namespace'::EvaluateInventoryFunctor>   tesobjectrefr.h:1004
namespace f4m_140e33260 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_4(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_3(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_3(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_4(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_3(manager, &pair);
        }
    }
}
}   // namespace f4m_140e33260
