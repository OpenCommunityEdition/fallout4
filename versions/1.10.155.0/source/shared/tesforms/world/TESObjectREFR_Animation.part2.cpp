#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include <float.h>
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x140430030
// TESObjectREFR::LoadAnimation   tesobjectrefr_animation.cpp:1142
namespace f4m_140430040 {
// src: PC_PDB_2019 0x140430040

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern const char DAT_142c4bb83[];
extern float DAT_142c4b1f4;
extern float DAT_142c48d68;
extern float DAT_142c4b1f0;

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class FixedLengthMemoryManagementPol {
};

template <class T, int N, class Policy>
class BSStringT {
public:
    __forceinline BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0)
    {
        size_t uiLength = strlen(apString);
        size_t uiSize = uiLength + 1;
        if (uiSize) {
            pString = aBuffer;
            sMaxLen = N;
            if (uiSize > N)
                uiSize = N;
        }
        if (uiSize <= uiLength)
            uiLength = uiSize - 1;
        if (pString) {
            if (sMaxLen >= 1) {
                size_t uiDestSize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apString + uiLength > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLength);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLength);
                pString[uiLength] = 0;
                sLen = (uint16_t)(uiLength <= 0xFFFF ? uiLength : 0xFFFF);

            } else {
                sLen = 0;
            }
        }
    }

    bool Set(const T* apString, size_t auiMaxLength);

    uint32_t GetLength() const { return sLen == 0xFFFF ? (uint32_t)strlen(pString) : sLen; }
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T aBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

bool operator==(const BSFixedString& arLeft, const char* apRight);

extern BSFixedString BGSOpenCloseForm_OpenStringSC;
extern BSFixedString BGSOpenCloseForm_CloseStringSC;

class BGSLoadGameBuffer {
public:
    char* LoadStringA(char* apBuffer);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class IAnimationStreamReadBase_FUN_140f8f910 {
public:
    ~IAnimationStreamReadBase_FUN_140f8f910();

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool ReadBool(bool& abValue);
};

class IAnimationStreamRead : public IAnimationStreamReadBase_FUN_140f8f910 {
};

class AnimationStreamLoadGame : public IAnimationStreamRead {
public:
    AnimationStreamLoadGame(BGSLoadFormBuffer* apBuffer) : pBuffer(apBuffer) {}

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool ReadBool(bool& abValue);

    BGSLoadFormBuffer* pBuffer;
};

class NiObjectNET {
public:
    virtual ~NiObjectNET();
};

struct NiUpdateData {
    NiUpdateData(float afTime, uint32_t auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiUpdateMask(0), uiRenderObjects(0) {}

    float fTime;
    void* pCamera;
    uint32_t uiFlags;
    uint32_t uiUpdateMask;
    uint32_t uiRenderObjects;
};

class NiAVObject : public NiObjectNET {
public:
    void NiAVObject_UpdateSelected(NiUpdateData& arData);
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile long iLock;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    char pad08[0x20 - 0x08];
    float fValue;
    bool bFlag;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;

    char pad00[0x18];
};

class ExtraDataList {
public:
    void SetLastFinishedSequence(const char* apSequence);

    long iRefCount;
    uint32_t uiPad04;
    BaseExtraList kExtraData;
    BSReadWriteLock kLock;
};

class TESForm {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* GetCurrent3D() const;

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t cPad1B;
    uint32_t uiPad1C;
};

class TESBoundObject : public TESForm {
};

class BGSOpenCloseForm {
public:
    static bool IsOpenCloseForm(TESForm* apForm);
};

namespace BSPrecomputedVisibility {
namespace DoorStateData {
void SetDoorIDOpen(uint32_t auiDoorID, bool abOpen);
}
}

class BipedAnim;
struct LoadBipedObjectsFunctor {
    LoadBipedObjectsFunctor(IAnimationStreamRead& arStream) : pStream(&arStream) {}

    IAnimationStreamRead* pStream;
};

class BipedAnim {
public:
    ~BipedAnim();

    void BipedAnim_ForEachBipedObject(LoadBipedObjectsFunctor& arFunctor);

    __forceinline void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    long iRefCount;
};

class BipedPointer {
public:
    BipedPointer(const BipedPointer& arPointer) : pBiped(arPointer.pBiped)
    {
        if (pBiped)
            _InterlockedIncrement(&pBiped->iRefCount);
    }
    ~BipedPointer()
    {
        BipedAnim* pOld = pBiped;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }

    BipedAnim* operator->() const { return pBiped; }
    operator BipedAnim*() const { return pBiped; }

    BipedAnim* pBiped;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t uiRefCount;
};

class BSTEventSink_FUN_A {
public:
    virtual ~BSTEventSink_FUN_A();
};
class BSTEventSink_FUN_B {
public:
    virtual ~BSTEventSink_FUN_B();
};
class BSTEventSink_FUN_C {
public:
    virtual ~BSTEventSink_FUN_C();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();

    bool LoadAnimationGraphManager(IAnimationStreamRead& arStream);
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct ActorValueEventSource {
    char pad00[0x58];
};

class TESObjectCELL;
class TESObjectREFR;

class TESObjectCELL {
public:
    static void QueueAnimatedRefOperation(TESObjectREFR* apRef, bool abAdd);
};

struct OBJ_REFR {
    float afAngle[4];
    float afLocation[4];
    TESBoundObject* pObjectReference;
    uint64_t uiPad28;
};

struct LOADED_REF_DATA {
    char pad00[0x20];
    uint16_t usFlags;
    bool GetQueued() const { return (usFlags >> 10) & 1; }
    bool GetAdded() const { return (usFlags >> 9) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink_FUN_A, public BSTEventSink_FUN_B, public BSTEventSink_FUN_C, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public ActorValueEventSource {
public:
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual const BipedPointer& GetBiped(bool abFirstPerson) const;

    virtual NiAVObject* Get3D() const;

    static bool LoadControllerManager(NiControllerManager* apManager, BGSLoadFormBuffer* apBuffer, float afTime);
    bool SetSequencePosition(NiControllerManager* apManager, const char* apSequence, float afPosition);
    bool LoadAnimation(BGSLoadFormBuffer* apLoadGameBuffer);

    bool IsAnimationQueued() const { return pLoadedData ? pLoadedData->GetQueued() : false; }
    bool IsAnimationAdded() const { return pLoadedData ? pLoadedData->GetAdded() : false; }
    void ClearAnimationAdded()
    {
        if (pLoadedData)
            pLoadedData->usFlags &= ~0x200;
    }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

bool TESObjectREFR::LoadAnimation(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer) {
        AnimationStreamLoadGame loadStream(apLoadGameBuffer);
        if (!LoadAnimationGraphManager(loadStream)) {
            NiControllerManager* pmanager = NiControllerManager::GetNiControllerManager(TESObjectREFR::Get3D());
            char acBuffer[260];
            apLoadGameBuffer->LoadStringA(acBuffer);
            BSStringT<char, 260, FixedLengthMemoryManagementPol> strlastFinishedSequence(acBuffer);
            if (strlastFinishedSequence.GetLength()) {
                spExtraList->SetLastFinishedSequence(strlastFinishedSequence.c_str());
                float fposition;
                if (BGSOpenCloseForm::IsOpenCloseForm(data.pObjectReference)) {
                    if (BGSOpenCloseForm_OpenStringSC == strlastFinishedSequence.c_str()) {
                        strlastFinishedSequence.Set(BGSOpenCloseForm_CloseStringSC.QString(), 0);
                        if (data.pObjectReference->cFormType == 0x20)
                            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, true);
                        fposition = DAT_142c4b1f4;
                    } else if (BGSOpenCloseForm_CloseStringSC == strlastFinishedSequence.c_str()) {
                        strlastFinishedSequence.Set(BGSOpenCloseForm_OpenStringSC.QString(), 0);
                        if (data.pObjectReference->cFormType == 0x20)
                            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, false);
                        fposition = DAT_142c4b1f4;
                    } else {
                        fposition = DAT_142c48d68;
                    }
                } else {
                    fposition = DAT_142c48d68;
                }
                SetSequencePosition(pmanager, strlastFinishedSequence.c_str(), fposition);
            }
            if (LoadControllerManager(pmanager, apLoadGameBuffer, DAT_142c4b1f0))
                TESObjectCELL::QueueAnimatedRefOperation(this, true);
        }
        if (IsAnimationQueued()) {
            ExtraDataList* pList = spExtraList;
            BSExtraData* pdataA;
            {
                BSAutoReadLock lock(&pList->kLock);
                pdataA = pList->kExtraData.GetExtraData(0x10);
            }
            if (pdataA) {
                pdataA->fValue = 1.0f;
                pdataA->bFlag = false;
                if (IsAnimationAdded()) {
                    TESObjectCELL::QueueAnimatedRefOperation(this, true);
                    ClearAnimationAdded();
                }
            }
        }
        LoadBipedObjectsFunctor loadObjectsFunctor(loadStream);
        BipedPointer spbiped3rd(GetBiped(false));
        bool bshouldload3rd = true;
        static_cast<IAnimationStreamRead&>(loadStream).ReadBool(bshouldload3rd);
        if (bshouldload3rd && spbiped3rd)
            spbiped3rd->BipedAnim_ForEachBipedObject(loadObjectsFunctor);
        bool bshouldLoad1st = false;
        static_cast<IAnimationStreamRead&>(loadStream).ReadBool(bshouldLoad1st);
        BipedPointer spbiped1st(GetBiped(true));
        if (bshouldLoad1st && spbiped1st && spbiped1st != spbiped3rd)
            spbiped1st->BipedAnim_ForEachBipedObject(loadObjectsFunctor);
        NiAVObject* p3D = GetCurrent3D();
        if (p3D) {
            NiUpdateData updateData(0.0f, 3);
            p3D->NiAVObject_UpdateSelected(updateData);
        }
    }
    return true;
}
}   // namespace f4m_140430040

// @f4 0x140430d20
// TESObjectREFR::CheckAndFixSkinAndBoneOrder   tesobjectrefr_animation.cpp:182
namespace f4m_140430d30 {
class NiAVObject;
class NiNode;
class BSGeometry;

// Skin instance holding the bone pointers referenced by a skinned geometry.  // src: PC_PDB_2019
namespace BSSkin
{
    class Instance : public NiRefObject
    {
    public:
        BSTArray<NiAVObject*, BSTArrayHeapAllocator> m_kBones;   // 0x10
    };
}

// Intrusive reference-counting pointer for NiRefObject derivatives.  // src: CommonLibF4
template <class T>
class NiPointer
{
public:
    NiPointer(T *apObject = NULL) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }

    T *m_pObject;
};

// Child array stored inside NiNode; m_usSize counts active slots.  // src: PC_PDB_2019
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T *m_pBase;                   // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

// Scene graph base object; virtual type queries sit at fixed vtable slots.  // src: CommonLibF4
class NiAVObject : public NiRefObject
{
public:
    virtual const void *GetRTTI() const;      // 0x10
    virtual void vfunc03();                   // 0x18
    virtual NiNode *IsNode();                 // 0x20
    virtual void *IsSwitchNode();             // 0x28
    virtual void *IsFadeNode();               // 0x30
    virtual void *IsMultiBoundNode();         // 0x38
    virtual BSGeometry *IsGeometry();         // 0x40

    virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11(); virtual void vfunc12();
    virtual void vfunc13(); virtual void vfunc14(); virtual void vfunc15(); virtual void vfunc16();
    virtual void vfunc17(); virtual void vfunc18();
    virtual void vfunc19(); virtual void vfunc20(); virtual void vfunc21(); virtual void vfunc22();
    virtual void vfunc23(); virtual void vfunc24(); virtual void vfunc25(); virtual void vfunc26();
    virtual void vfunc27(); virtual void vfunc28(); virtual void vfunc29(); virtual void vfunc30();
    virtual void vfunc31(); virtual void vfunc32(); virtual void vfunc33(); virtual void vfunc34();
    virtual void vfunc35(); virtual void vfunc36(); virtual void vfunc37(); virtual void vfunc38();
    virtual void vfunc39(); virtual void vfunc40(); virtual void vfunc41(); virtual void vfunc42();
    virtual void vfunc43(); virtual void vfunc44(); virtual void vfunc45(); virtual void vfunc46();
    virtual void vfunc47(); virtual void vfunc48(); virtual void vfunc49(); virtual void vfunc50();
    virtual void vfunc51(); virtual void vfunc52(); virtual void vfunc53(); virtual void vfunc54();
    virtual void vfunc55(); virtual void vfunc56(); virtual void vfunc57();

    unsigned char pad_0010[0x110];            // 0x10 .. 0x120
};

// Scene graph node holding its children array and attach/detach virtuals.  // src: PC_PDB_2019
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);   // 0x1d0
    virtual void vfunc59(); virtual void vfunc60(); virtual void vfunc61();
    virtual void vfunc62();
    virtual void DetachChildAt(uint32_t auiIndex);                      // 0x1f8

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

// Renderable geometry carrying a skin instance.  // src: PC_PDB_2019
class BSGeometry : public NiAVObject
{
public:
    unsigned char pad_0120[0x20];                 // 0x120 .. 0x140
    NiPointer<BSSkin::Instance> spSkinInstance;   // 0x140
};

// Begin and end pointers of a BSTArray; both return NULL when empty.  // src: F4SE
template <class T>
inline T **ListBegin(BSTArray<T *, BSTArrayHeapAllocator> &arList)
{
    if (arList.size == 0)
        return NULL;
    return static_cast<T **>(arList.data);
}

template <class T>
inline T **ListEnd(BSTArray<T *, BSTArrayHeapAllocator> &arList)
{
    if (arList.size == 0)
        return NULL;
    return static_cast<T **>(arList.data) + arList.size;
}

// World object reference declaring virtual slot 154.  // src: PC_PDB_2019
class TESObjectREFR
{
protected:
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
};

// Moves skinned children after the bone nodes they depend on, returning false if
// any child had to be reordered.
// src: PC_PDB_2019 0x140430d30
bool TESObjectREFR::CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest)
{
    bool bRet = false;   // Q14: single return local allocates rdx for the early-break DeleteThis vtable load
    bool bwarn = false;
    const uint32_t size = arNodeToTest.m_kChildren.m_usSize;
    for (uint32_t ichild = 0; ichild < size; ++ichild)
    {
        NiPointer<NiAVObject> child = arNodeToTest.m_kChildren.m_pBase[ichild];
        if (!child)
            continue;

        // Q14: local capture lambda keeps ichild and bwarn in the caller home slots
        auto moveToEnd = [&](NiAVObject* obj)
        {
            arNodeToTest.DetachChildAt(ichild);
            arNodeToTest.AttachChild(obj, false);
            bwarn = true;
        };

        if (child->IsGeometry() && child->IsGeometry()->spSkinInstance)
            moveToEnd(child);
        else if (child->IsNode())
        {
            NiNode* node = child->IsNode();
            if (node->m_kChildren.m_usSize > 0)
            {
                NiAVObject* first = node->m_kChildren.m_pBase[0];
                if (first && first->IsGeometry())
                {
                    BSSkin::Instance* skin = first->IsGeometry()->spSkinInstance;
                    if (skin)
                    {
                        NiAVObject** it = ListBegin(skin->m_kBones);
                        NiAVObject** end = ListEnd(skin->m_kBones);
                        for (; it != end; ++it)
                        {
                            if (*it && *it != child)
                            {
                                moveToEnd(child);
                                break;
                            }
                        }
                    }
                    continue;
                }
            }
            break;   // Q14: single break merges the early-exit child destructor into one block
        }
    }
    if (!bwarn)
        bRet = true;
    return bRet;
}
}   // namespace f4m_140430d30

// @f4 0x140431230
// TESObjectREFR::EventSuccessfullyProcessed   tesobjectrefr_animation.cpp:612
namespace f4m_140431240 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BSAnimationGraphManager;
class ExtraAnimGraphManager : public BSExtraData {
public:
    enum { Type = 0x10 };
    BSAnimationGraphManager* graphManager;
    // Field names inferred from the animation event handler.
    float updateRate;
    bool inactive;
};

class BaseExtraList {
    char data[0x18];
public:
    BSExtraData* GetExtraData(unsigned char type) const;
};

class ExtraDataList {
    char header[8];
    BaseExtraList list;
    mutable BSReadWriteLock lock;
public:
    BSExtraData* GetExtraData(unsigned char type) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(lock);
        return list.GetExtraData(type);
    }
};

struct LOADED_REF_DATA {
    char data[0x20];
    unsigned short flags;
    enum { QueuedAnimation = 1 << 9, ProcessAnimationEvents = 1 << 10 };
};

class TESObjectREFR;
class TESObjectCELL {
public:
    static void QueueAnimatedRefOperation(TESObjectREFR* ref, bool queue);
};

class TESForm {
protected:
    virtual ~TESForm();
    char data[0x18];
};
class BSHandleRefObject : public NiRefObject {};
template <class T> class BSTEventSink {
protected:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class IAnimationGraphManagerHolder {
protected:
    virtual void EventSuccessfullyProcessed();
};

class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder {
    char data[0xa0];
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
public:
    bool GetLoadedDataFlag(unsigned int mask) const {
        // Q14: Keep the missing-data return separate from the flag test.
        if (pLoadedData)
            return (pLoadedData->flags & mask) != 0;
        return false;
    }
    void ClearLoadedDataFlag(unsigned int mask) {
        if (pLoadedData)
            pLoadedData->flags &= ~mask;
    }
protected:
    virtual void EventSuccessfullyProcessed();
};

// src: PC_PDB_2019 0x140431240
void TESObjectREFR::EventSuccessfullyProcessed() {
    if (!GetLoadedDataFlag(LOADED_REF_DATA::ProcessAnimationEvents))
        return;

    ExtraAnimGraphManager* extra = static_cast<ExtraAnimGraphManager*>(
        spExtraList->GetExtraData(ExtraAnimGraphManager::Type));
    if (!extra)
        return;

    extra->updateRate = 1.0f;
    extra->inactive = false;
    if (GetLoadedDataFlag(LOADED_REF_DATA::QueuedAnimation)) {
        TESObjectCELL::QueueAnimatedRefOperation(this, true);
        ClearLoadedDataFlag(LOADED_REF_DATA::QueuedAnimation);
    }
}
}   // namespace f4m_140431240

// @f4 0x140431680
// TESObjectREFR::IsAnimationGraphInactive   tesobjectrefr_animation.cpp:534
namespace f4m_140431690 {
class BSFixedString;
struct BSAnimationGraphEvent;

template<class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSIntrusiveRefCounted
{
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace AnimationSystemUtils
{
    template<class Visitor> struct VisithkbGraphFunctor
    {
        Visitor& visitor;
    };
}

namespace
{
    struct InactiveGraphCheckFunctor
    {
        bool& inactive;
    };
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
    // ForEachAnimationGraph instantiated with the Havok graph visitor adapter.
    void BSAnimationGraphManager_ForEachAnimationGraph(AnimationSystemUtils::VisithkbGraphFunctor<InactiveGraphCheckFunctor>& visitor);
};

class IAnimationGraphManagerHolder
{
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { TESFileArray* array; };
class TESForm : public BaseFormComponent
{
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
    bool IsAnimationGraphInactive();
};

// src: PC_PDB_2019 0x140431690
bool TESObjectREFR::IsAnimationGraphInactive()
{
    bool result = false;
    ManagerPtr manager;
    if (GetAnimationGraphManager(manager)) {
        bool inactive = true;
        InactiveGraphCheckFunctor check = { inactive };
        AnimationSystemUtils::VisithkbGraphFunctor<InactiveGraphCheckFunctor> visitor = { check };
        manager->BSAnimationGraphManager_ForEachAnimationGraph(visitor);
        result = inactive;
    }
    return result;
}
}   // namespace f4m_140431690

// @f4 0x140431a50
// TESObjectREFR::UpdateAnimation_GraphManager   tesobjectrefr_animation.cpp:516
namespace f4m_140431a60 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_140431a60
{
    explicit ScopedMemoryContext_140431a60(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140431a60() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAnimationUpdateData
{
    BSAnimationUpdateData(float afTimeDelta)
        : fTime(afTimeDelta), pad08(0), pad10(0), bFlag0(false), bFlag1(false), bFlag2(false), bFlag3(true),
          bFlag4(true), bFlag5(true)
    {
    }

    float fTime;        // 0x00
    void* pad08;        // 0x08
    void* pad10;        // 0x10
    bool bFlag0;        // 0x18
    bool bFlag1;        // 0x19
    bool bFlag2;        // 0x1a (mandatory update)
    bool bFlag3;        // 0x1b
    bool bFlag4;        // 0x1c
    bool bFlag5;        // 0x1d
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_FIRST = 0
};

struct BIPOBJECT
{
    char pad[0x58];
};

class BipedAnim
{
public:
    template <class T>
    bool VisitObjects(T& visitor)
    {
        bool keepGoing = true;
        for (uint32_t i = 0; i < 44 && keepGoing; ++i)
        {
            BIPED_OBJECT obj = (BIPED_OBJECT)i;
            keepGoing = visitor(obj, object[i]);
        }
        return keepGoing;
    }

    char pad00[0x10];
    BIPOBJECT object[44];   // 0x10
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct UpdateAnimationBIPObjectVisitor
{
    UpdateAnimationBIPObjectVisitor(const BSAnimationUpdateData& arUpdateData);
    bool operator()(const BIPED_OBJECT& aeObject, const BIPOBJECT& arObject) const;

    const BSAnimationUpdateData* pUpdateData;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& arUpdateData);
};

class TESObjectREFRBase_140431a60
{
public:
    virtual ~TESObjectREFRBase_140431a60();
    char pad08[0x48 - 8];
};

class TESObjectREFR : public TESObjectREFRBase_140431a60, public IAnimationGraphManagerHolder
{
public:
    virtual void Virt01();
    virtual void Virt02();
    virtual void Virt03();
    virtual void Virt04();
    virtual void Virt05();
    virtual void Virt06();
    virtual void Virt07();
    virtual void Virt08();
    virtual void Virt09();
    virtual void Virt10();
    virtual void Virt11();
    virtual void Virt12();
    virtual void Virt13();
    virtual void Virt14();
    virtual void Virt15();
    virtual void Virt16();
    virtual void Virt17();
    virtual void Virt18();
    virtual void Virt19();
    virtual void Virt20();
    virtual void Virt21();
    virtual void Virt22();
    virtual void Virt23();
    virtual void Virt24();
    virtual void Virt25();
    virtual void Virt26();
    virtual void Virt27();
    virtual void Virt28();
    virtual void Virt29();
    virtual void Virt30();
    virtual void Virt31();
    virtual void Virt32();
    virtual void Virt33();
    virtual void Virt34();
    virtual void Virt35();
    virtual void Virt36();
    virtual void Virt37();
    virtual void Virt38();
    virtual void Virt39();
    virtual void Virt40();
    virtual void Virt41();
    virtual void Virt42();
    virtual void Virt43();
    virtual void Virt44();
    virtual void Virt45();
    virtual void Virt46();
    virtual void Virt47();
    virtual void Virt48();
    virtual void Virt49();
    virtual void Virt50();
    virtual void Virt51();
    virtual void Virt52();
    virtual void Virt53();
    virtual void Virt54();
    virtual void Virt55();
    virtual void Virt56();
    virtual void Virt57();
    virtual void Virt58();
    virtual void Virt59();
    virtual void Virt60();
    virtual void Virt61();
    virtual void Virt62();
    virtual void Virt63();
    virtual void Virt64();
    virtual void Virt65();
    virtual void Virt66();
    virtual void Virt67();
    virtual void Virt68();
    virtual void Virt69();
    virtual void Virt70();
    virtual void Virt71();
    virtual void Virt72();
    virtual void Virt73();
    virtual void Virt74();
    virtual void Virt75();
    virtual void Virt76();
    virtual void Virt77();
    virtual void Virt78();
    virtual void Virt79();
    virtual void Virt80();
    virtual void Virt81();
    virtual void Virt82();
    virtual void Virt83();
    virtual void Virt84();
    virtual void Virt85();
    virtual void Virt86();
    virtual void Virt87();
    virtual void Virt88();
    virtual void Virt89();
    virtual void Virt90();
    virtual void Virt91();
    virtual void Virt92();
    virtual void Virt93();
    virtual void Virt94();
    virtual void Virt95();
    virtual void Virt96();
    virtual void Virt97();
    virtual void Virt98();
    virtual void Virt99();
    virtual void Virt100();
    virtual void Virt101();
    virtual void Virt102();
    virtual void Virt103();
    virtual void Virt104();
    virtual void Virt105();
    virtual void Virt106();
    virtual void Virt107();
    virtual void Virt108();
    virtual void Virt109();
    virtual void Virt110();
    virtual void Virt111();
    virtual void Virt112();
    virtual void Virt113();
    virtual void Virt114();
    virtual void Virt115();
    virtual void Virt116();
    virtual void Virt117();
    virtual void Virt118();
    virtual void Virt119();
    virtual void Virt120();
    virtual void Virt121();
    virtual void Virt122();
    virtual void Virt123();
    virtual void Virt124();
    virtual void Virt125();
    virtual void Virt126();
    virtual void Virt127();
    virtual void Virt128();
    virtual void Virt129();
    virtual void Virt130();
    virtual void Virt131();
    virtual void Virt132();
    virtual void Virt133();
    virtual void Virt134();
    virtual void Virt135();
    virtual void Virt136();
    virtual void Virt137();
    virtual void Virt138();
    virtual void Virt139();
    virtual void Virt140();
    virtual void Virt141();
    virtual void Virt142();
    virtual void Virt143();
    virtual void Virt144();
    virtual void Virt145();
    virtual void Virt146();
    virtual void Virt147();
    virtual void Virt148();
    virtual void Virt149();
    virtual void Virt150();
    virtual void Virt151();
    virtual void Virt152();
    virtual void Virt153();
    virtual void Virt154();
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData& arUpdateData);   // 0x4d8
    virtual void Virt156();
    virtual void Virt157();
    virtual void Virt158();
    virtual void Virt159();
    virtual void Virt160();
    virtual void Virt161();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped();                           // 0x510

    bool GetHasMandatoryAnimUpdate() const;
    void UpdateAnimation_GraphManager(float afDelta);
};

// src: PC_PDB_2019 0x140431a60
void TESObjectREFR::UpdateAnimation_GraphManager(float afDelta)
{
    ScopedMemoryContext_140431a60 memoryContext(0x73);
    BSAnimationUpdateData updateData(afDelta);
    updateData.bFlag2 = GetHasMandatoryAnimUpdate();
    ModifyAnimationUpdateData(updateData);
    UpdateAnimationGraphManager(updateData);
    updateData.pad10 = 0;
    const BSTSmartPointer<BipedAnim>& biped = GetBiped();
    if (biped.pPtr)
    {
        UpdateAnimationBIPObjectVisitor visitor(updateData);
        biped.pPtr->VisitObjects(visitor);
    }
}
}   // namespace f4m_140431a60

// @f4 0x1404327c0
// BSTArray<BSStaticStringT<260>,BSScrapArrayAllocator>::ConstructItems<BSStaticStringT<260> const &>   bstarray.inl:1352
namespace f4m_1404327d0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};


template<unsigned short N>
class BSStaticStringT {
    char buffer[N];
    char* data;
    unsigned short size;
    unsigned short capacity;
    bool BSStringT_Set(const char*, size_t);

public:
    BSStaticStringT(const BSStaticStringT& other) : data(0), size(0), capacity(0)
    {
        BSStringT_Set(other.data ? other.data : "", 0);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1404327d0
void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<const BSStaticStringT<260>&>(
    unsigned aiStartIndex, unsigned aiCount, const BSStaticStringT<260>& aP0)
{
    BSStaticStringT<260>* next = static_cast<BSStaticStringT<260>*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSStaticStringT<260>(aP0);
}
}   // namespace f4m_1404327d0

// @f4 0x140432aa0
// BSAnimationGraphManager::ForEachAnimationGraph<<lambda_89ccc0078307588c7ac0759eab5de4e6> >   bsanimationgraphmanager.h:170
namespace f4m_140432ab0 {
// src: PC_PDB_2019 0x140432ab0

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);

    unsigned char unknown0[0x58];
};

class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Deactivate();   // vtable +0xa0

    unsigned char unknown8[0x8];
    BSTEventSource<BSActiveGraphIfInactiveEvent> kActiveGraphSource;   // 0x10
    BSTEventSource<BSAnimationGraphEvent> kAnimationGraphSource;       // 0x68
};

// The reference whose graphs are released; its event sinks sit at 0x30 and 0x38.
class AnimationGraphOwnerBase {
public:
    virtual ~AnimationGraphOwnerBase();

    unsigned char unknown8[0x28];
};

class AnimationGraphOwner : public AnimationGraphOwnerBase, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent> {
};

// The lambda's closure: the owner, captured by value.
struct ReleaseGraphFunctor {
    void operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspGraph) const
    {
        aspGraph->kActiveGraphSource.UnregisterSink(pOwner);
        aspGraph->kAnimationGraphSource.UnregisterSink(pOwner);
        aspGraph->Deactivate();
    }

    AnimationGraphOwner* pOwner;
};

// BSTSmallArray<T, 1>: one item stored inline until it grows.
template <class T>
class BSTSmallArray1 {
public:
    const T* QData() const { return (uiCapacity & 0x80000000) ? reinterpret_cast<const T*>(&pHeap) : reinterpret_cast<const T*>(pHeap); }

    uint32_t uiCapacity;
    void* pHeap;
    uint32_t uiSize;
};

class BSAnimationGraphManager {
public:
    void BSAnimationGraphManager_ForEachAnimationGraph_2(const ReleaseGraphFunctor& arFunctorC) const;

    unsigned char unknown0[0x40];
    BSTSmallArray1<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> > spGraphA;   // 0x40
    unsigned char unknown58[0x70];
    mutable BSSpinLock slUpdateLock;   // 0xc8
};

void BSAnimationGraphManager::BSAnimationGraphManager_ForEachAnimationGraph_2(const ReleaseGraphFunctor& arFunctorC) const
{
    MemoryContextScope Context(0x73);
    BSAutoLock<BSSpinLock> Lock(slUpdateLock);
    for (uint32_t i = 0; i < spGraphA.uiSize; ++i) {
        const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& spGraph = spGraphA.QData()[i];
        if (spGraph.pPtr) {
            arFunctorC(spGraph);
        }
    }
}
}   // namespace f4m_140432ab0

// @f4 0x140432be0
// BipedAnim::ForEachBipedObject<`anonymous namespace'::LoadBipedObjectsFunctor>   bipedanim.h:189
namespace f4m_140432bf0 {
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && !_InterlockedDecrement(&p->uiRefCount)) {
            delete p;
        }
    }
    T* pObject;
};

class IAnimationStreamRead {
public:
    virtual ~IAnimationStreamRead();
};
class AnimationStreamLoadGame : public IAnimationStreamRead {};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(void*);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
    static bool LoadAnimationGraphManager(IAnimationStreamRead& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arspManager);
};

struct BIPOBJECT {
    char pad00[0x40];
    IAnimationGraphManagerHolder* pGraphHolder;
    char pad48[0x58 - 0x48];
};

namespace {
struct LoadBipedObjectsFunctor {
    AnimationStreamLoadGame& rLoadGameStream;
    bool operator()(const BIPOBJECT& arObject) const
    {
        IAnimationGraphManagerHolder* pHolder = arObject.pGraphHolder;
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (pHolder) {
            pHolder->GetAnimationGraphManagerImpl(spManager);
        }
        IAnimationGraphManagerHolder::LoadAnimationGraphManager(rLoadGameStream, spManager);
        return true;
    }
};
}

class BipedAnim {
public:
    enum { BIP_COUNT = 44 };
    volatile long uiRefCount;
    void* pRoot;
    BIPOBJECT object[BIP_COUNT];
    template <class T> void ForEachBipedObject(const T& visitor) const;
};

// src: PC_PDB_2019 0x140432bf0
template <>
void BipedAnim::ForEachBipedObject<LoadBipedObjectsFunctor>(const LoadBipedObjectsFunctor& visitor) const
{
    bool bContinue = true;
    for (unsigned int i = 0; i < BIP_COUNT && bContinue; ++i) bContinue = visitor(object[i]);
}
}   // namespace f4m_140432bf0

// @f4 0x140432c60
// BipedAnim::ForEachBipedObject<SaveBipedObjectsFunctor>   bipedanim.h:189
namespace f4m_140432c70 {
// src: PC_PDB_2019 0x140432c70

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && !_InterlockedDecrement(&p->uiRefCount)) {
            delete p;
        }
    }
    T* pObject;
};

class IAnimationStreamWrite {
public:
    virtual ~IAnimationStreamWrite();
};
class AnimationStreamSaveGame : public IAnimationStreamWrite {};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(void*);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
    static bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arspManager, bool abFlag);
};

struct BIPOBJECT {
    char pad00[0x40];
    IAnimationGraphManagerHolder* pGraphHolder;
    char pad48[0x58 - 0x48];
};

struct SaveBipedObjectsFunctor {
    AnimationStreamSaveGame& rSaveGameStream;
    bool operator()(const BIPOBJECT& arObject) const
    {
        IAnimationGraphManagerHolder* pHolder = arObject.pGraphHolder;
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (pHolder) {
            pHolder->GetAnimationGraphManagerImpl(spManager);
        }
        IAnimationGraphManagerHolder::SaveAnimationGraphManager(rSaveGameStream, spManager, true);
        return true;
    }
};

class BipedAnim {
public:
    enum { BIP_COUNT = 44 };
    volatile long uiRefCount;
    void* pRoot;
    BIPOBJECT object[BIP_COUNT];
    template <class T> void ForEachBipedObject(const T& visitor) const;
};

template <>
void BipedAnim::ForEachBipedObject<SaveBipedObjectsFunctor>(const SaveBipedObjectsFunctor& visitor) const
{
    bool bContinue = true;
    for (unsigned int i = 0; i < BIP_COUNT && bContinue; ++i) bContinue = visitor(object[i]);
}
}   // namespace f4m_140432c70

// @f4 0x140433aa0
// ExtraDataList::RemoveAnimationGraphManager   extradatalist.h:1482
namespace f4m_140433ab0 {
// src: Bethesda's BSReadWriteLock (UnlockWrite is a named function)
class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint8_t unk00[8];
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock); // LockForWrite
void BaseExtraList_RemoveExtra(void* list, uint8_t flags);

// Holds a write lock for its lifetime.
struct WriteLocker_140433ab0
{
    WriteLocker_140433ab0(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~WriteLocker_140433ab0()
    {
        if (lock)
        {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct Object_140433ab0
{
    void ExtraDataList_RemoveAnimationGraphManager();

    void*           unk00;
    uint8_t         list[0x18]; // 0x08
    BSReadWriteLock lock;       // 0x20
};

void Object_140433ab0::ExtraDataList_RemoveAnimationGraphManager()
{
    WriteLocker_140433ab0 locker(&lock);
    BaseExtraList_RemoveExtra(list, 0x10);
}
}   // namespace f4m_140433ab0

// @f4 0x1429ce100
// `dynamic initializer for 'bFileControllerOnRoot''   tesobjectrefr_animation.cpp:79
namespace f4m_1429ce110 {
// src: PC_PDB_2019 0x1429ce110: bFileControllerOnRoot. One definition, two functions: its dynamic initializer 0x1429ce110 and its atexit
// destructor 0x142b6a400.
SettingT<INISettingCollection> bFileControllerOnRoot("bFileControllerOnRoot:TestAllCells", true);
}   // namespace f4m_1429ce110

// @f4 0x142b6a3f0
// `dynamic atexit destructor for 'bFileControllerOnRoot''
namespace f4m_142b6a400 {
// src: PC_PDB_2019 0x1429ce110: bFileControllerOnRoot. One definition, two functions: its dynamic initializer 0x1429ce110 and its atexit
// destructor 0x142b6a400.
SettingT<INISettingCollection> bFileControllerOnRoot("bFileControllerOnRoot:TestAllCells", true);
}   // namespace f4m_142b6a400
