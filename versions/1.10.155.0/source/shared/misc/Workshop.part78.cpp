#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "Actor.h"
#include "TESObjectREFR.h"

// @f4 0x140205030
// Workshop::Budget::Initialize   workshop.cpp:5142
namespace f4m_140205040 {
struct SettingKey;

struct SettingKeys
{
    enum Index
    {
        SecondValue = 0x79,
        FirstValue = 0x7a,
        FourthValue = 0x7b,
        ThirdValue = 0x7c
    };

    SettingKey* entries[0x7d];
};

struct SettingReader
{
    virtual bool HasSetting(SettingKey* key);
    virtual float ReadSetting(SettingKey* key);
};

struct SettingOwner
{
    std::aligned_storage<0x58, 8>::type ownerState;
    SettingReader reader;
};

SettingKeys* BSTSingletonImplicit_QInstance();
extern uint32_t DAT_1436dc128;
extern uint32_t DAT_1436dc110;
extern uint32_t Workshop_Budget_MaxDraws;
extern uint32_t Workshop_Budget_MaxTriangles;
extern uint32_t Workshop_Budget_DrawCount;
extern uint32_t Workshop_Budget_TriangleCount;

void Workshop_Budget_Initialize(SettingOwner* owner)
{
    SettingKey* firstKey = BSTSingletonImplicit_QInstance()->entries[SettingKeys::FirstValue];
    uint32_t first = static_cast<uint32_t>(owner->reader.ReadSetting(firstKey));
    if (first == 0)
        first = DAT_1436dc128;
    Workshop_Budget_MaxDraws = first;

    SettingKey* secondKey = BSTSingletonImplicit_QInstance()->entries[SettingKeys::SecondValue];
    uint32_t second = static_cast<uint32_t>(owner->reader.ReadSetting(secondKey));
    if (second == 0)
        second = DAT_1436dc110;
    Workshop_Budget_MaxTriangles = second;

    SettingKey* thirdKey = BSTSingletonImplicit_QInstance()->entries[SettingKeys::ThirdValue];
    Workshop_Budget_DrawCount = static_cast<uint32_t>(owner->reader.ReadSetting(thirdKey));

    SettingKey* fourthKey = BSTSingletonImplicit_QInstance()->entries[SettingKeys::FourthValue];
    Workshop_Budget_TriangleCount = static_cast<uint32_t>(owner->reader.ReadSetting(fourthKey));
}
}   // namespace f4m_140205040

// @f4 0x140205240
// Workshop::Budget::RemoveObject   workshop.cpp:5184
namespace f4m_140205250 {
class NiAVObject;
class TESObjectREFR;

// src: PC_PDB_2019 (TESForm, reduced: the form type and the virtual slots up to TESObjectREFR::Get3D)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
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
    virtual NiAVObject* Get3D() const;            // slot 140

    void* pSourceFiles;                           // 08
    unsigned int iFormFlags;                      // 10
    unsigned int iFormID;                         // 14
    unsigned short sInGameFormFlags;              // 18
    unsigned char cFormType;                      // 1a
};

// src: PC_PDB_2019 (NiRefObject / BSHandleRefObject, reduced)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long uiRefCount;                     // 08
};

// src: PC_PDB_2019 (ActorValueInfo, opaque here)
class ActorValueInfo;

// src: PC_PDB_2019 (ActorValueOwner, reduced)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float afValue);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void SetActorValue(const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 (the event-sink and holder bases of TESObjectREFR, reduced to their vtables)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    class Event;
}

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

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR
{
public:
    bool IsImmobile() const;
};

enum ENUM_FORM_ID
{
    kACHR = 0x41
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    struct Adopt
    {
        explicit Adopt(T* apObject) : pObject(apObject) {}
        T* pObject;
    };
    NiPointer(const Adopt& arAdopt) : pObject(arAdopt.pObject) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle / BSPointerHandle / HandleManager)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle hHandle;
};

// src: PC_PDB_2019 (ActorValue singleton, reduced)
class ActorValue
{
public:
    char pad000[0x3d8];
    ActorValueInfo* pWorkshopCurrentDraws;        // 3d8, reasoned
    ActorValueInfo* pWorkshopCurrentTriangles;    // 3e0, reasoned
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace Workshop
{
    bool IsMannequin(const TESObjectREFR* apObject);
}

// The capture block of the geometry counting lambda in RemoveObject.
struct GeometryCounter
{
    float* pTriangles;
    unsigned int* pDraws;
};

int BSVisit_TraverseScenegraphGeometries(NiAVObject* apAVObject, GeometryCounter& arFunctor);   // BSVisit::TraverseScenegraphGeometries<lambda>

extern unsigned int Workshop_Budget_DrawCount;                // current workshop triangles
extern unsigned int Workshop_Budget_TriangleCount;                // current workshop draws
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;   // the workshop being edited
extern float DAT_142c48d60;

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer, taking the raw out-pointer it fills.
bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle<TESObjectREFR>& arHandle, TESObjectREFR*& arpObject) throw();

// Resolves the workshop handle, handing over the reference GetSmartPointer took.  Reasoned helper.
inline NiPointer<TESObjectREFR>::Adopt GetCurrentWorkshop()
{
    TESObjectREFR* pWorkshop = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(Workshop_hCurrentWorkshop, pWorkshop);
    return NiPointer<TESObjectREFR>::Adopt(pWorkshop);
}                       // 1.0f

namespace Workshop
{
namespace Budget
{

// src: PC_PDB_2019 0x140205250
void RemoveObject(TESObjectREFR& arObject) throw()
{
    Actor* pActor = arObject.cFormType == kACHR ? static_cast<Actor*>(&arObject) : 0;
    if (pActor && (!pActor->IsImmobile() || Workshop::IsMannequin(&arObject)))
        return;

    unsigned int draws = 0;
    NiAVObject* p3D = arObject.Get3D();
    float triangles = 0.0f;
    GeometryCounter counter = { &triangles, &draws };
    BSVisit_TraverseScenegraphGeometries(p3D, counter);

    float fCeil = (float)(int)triangles;
    if (!(fCeil - triangles >= 0.0f))
        fCeil += DAT_142c48d60;
    float fTriangles = 0.0f;
    if (fCeil >= 0.0f)
        fTriangles = fCeil;

    int iTriangles = Workshop_Budget_DrawCount - (unsigned int)fTriangles;
    if (iTriangles < 0)
        iTriangles = 0;
    Workshop_Budget_DrawCount = iTriangles;
    int iDraws = Workshop_Budget_TriangleCount - draws;
    if (iDraws < 0)
        iDraws = 0;
    Workshop_Budget_TriangleCount = iDraws;

    NiPointer<TESObjectREFR> spworkshop(GetCurrentWorkshop());
    if (spworkshop)
    {
        const ActorValueInfo& rDraws = *BSTSingletonImplicit<ActorValue>::QInstance().pWorkshopCurrentDraws;
        spworkshop->SetActorValue(rDraws, (float)Workshop_Budget_TriangleCount);
        const ActorValueInfo& rTriangles = *BSTSingletonImplicit<ActorValue>::QInstance().pWorkshopCurrentTriangles;
        spworkshop->SetActorValue(rTriangles, (float)Workshop_Budget_DrawCount);
    }
}

}
}
}   // namespace f4m_140205250

// @f4 0x140205430
// Workshop::IsStacked   workshop.cpp:5289
namespace f4m_140205440 {
struct TESObjectREFR;
struct BGSKeyword;

extern "C" BGSKeyword* DAT_1458df790;
extern "C" TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* arChild, BGSKeyword* aKeyword);

bool Workshop_IsStacked(TESObjectREFR* arChild)
{
    BGSKeyword* keyword = DAT_1458df790;
    return (keyword ? 0 != (TESObjectREFR_GetLinkedRef(arChild, keyword)) : false);
}
}   // namespace f4m_140205440

// @f4 0x140205460
// Workshop::IsDirectlyStackedOn   workshop.cpp:5301
namespace f4m_140205470 {
class BGSKeyword;

// src: RTTI
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    bool Workshop_IsDirectlyStackedOn(TESObjectREFR* other);
};

// The keyword the link is looked up under; null until the game data is loaded.
extern BGSKeyword* DAT_1458df790;

// Whether the reference's linked reference under the keyword is the given one.
bool TESObjectREFR::Workshop_IsDirectlyStackedOn(TESObjectREFR* other)
{
    BGSKeyword* keyword = DAT_1458df790;
    return keyword ? GetLinkedRef(keyword) == other : false;
}
}   // namespace f4m_140205470

// @f4 0x1402054a0
// Workshop::IsValidMultiSelectItem   workshop.cpp:5312
namespace f4m_1402054b0 {
// src: reasoned name - Workshop::IsValidMultiSelectItem
struct Keyword {};
bool Workshop_IsWorkshopItem(const TESObjectREFR& ref);
bool TESObjectREFR_IsSpline(TESObjectREFR* self);
TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* self, Keyword* key);
bool Actor_IsImmobile(Actor* self);
bool Workshop_IsMannequin(const TESObjectREFR* ref);
bool Workshop_WorkshopCanCreateRef(const TESObjectREFR* a, const TESObjectREFR* b);
extern Keyword* DAT_1458df790;

bool IsValidMultiSelectItem(TESObjectREFR* item)
{
    if (!item) goto fail;
    if (!Workshop_IsWorkshopItem(*item)) goto fail;
    if (TESObjectREFR_IsSpline(item)) goto fail;
    if (DAT_1458df790 && TESObjectREFR_GetLinkedRef(item, DAT_1458df790)) goto fail;
    Actor* actor = item->cFormType == 0x41 ? (Actor*)item : nullptr;
    if (actor)
    {
        if (!Actor_IsImmobile(actor)) goto fail;
        if (Workshop_IsMannequin(item)) goto fail;
    }
    bool ok = Workshop_WorkshopCanCreateRef(nullptr, item);
    if (ok) return true;
    goto fail;
fail:
    return false;
}
}   // namespace f4m_1402054b0

// @f4 0x140205530
// Workshop::GetRestrictedBuildRadius   workshop.cpp:5333
namespace f4m_140205540 {
class Actor;
struct TESForm;
struct TESObjectREFR;

extern unsigned __int64 DAT_1458e0020;
extern float DAT_1436dbf90;
extern float DAT_1436dbfc0;
extern float DAT_1436dbfa8;

bool Workshop_IsMannequin(TESObjectREFR* apRef);

class Actor
{
public:
    bool IsImmobile() const;
};

struct NiBound
{
    char pad[0xbc];
    float radius;
};

struct REFRVTable
{
    char pad[0x460];
    NiBound* (*Get3D)(TESObjectREFR* apRef);
};

struct KeywordVTable
{
    void (*Unk00)();
    bool (*HasKeyword)(void* apSelf, unsigned __int64 apKeyword, bool abCheckParents);
};

struct KeywordForm
{
    KeywordVTable* vtbl;
};

struct TESForm
{
    char pad[0x1a];
    unsigned char formType;
};

struct TESObjectREFR
{
    REFRVTable* vtbl;
    char pad0[0x12];
    unsigned char formType;
    char pad1[0x35];
    KeywordForm keywords;
    char pad2[0x88];
    TESForm* baseForm;
};

// Workshop::GetRestrictedBuildRadius
// src: PC_PDB_2019 0x140205540
float Workshop_GetRestrictedBuildRadius(TESObjectREFR* apRef)
{
    Actor* pActor;
    if (apRef == nullptr)
        goto clearActor;
    pActor = apRef->formType == 0x41 ? reinterpret_cast<Actor*>(apRef) : nullptr;
    if (pActor == nullptr)
        goto clearActor;
    if (!pActor->IsImmobile() || Workshop_IsMannequin(apRef))
        goto clearActor;
    goto haveActor;

clearActor:
    pActor = nullptr;

haveActor:
    bool bStatic = pActor != nullptr;
    float fLimit;
    if (!bStatic)
    {
        if (!apRef->keywords.vtbl->HasKeyword(&apRef->keywords, DAT_1458e0020, bStatic))
        {
            if (apRef->baseForm->formType == 0x29)
                fLimit = DAT_1436dbf90;
            else
                return 0.0f;
        }
        else
            fLimit = DAT_1436dbfc0;
    }
    else
        fLimit = DAT_1436dbfa8;

    float radius = apRef->vtbl->Get3D(apRef)->radius;
    if (radius >= fLimit)
        radius = fLimit;
    return radius;
}
}   // namespace f4m_140205540
