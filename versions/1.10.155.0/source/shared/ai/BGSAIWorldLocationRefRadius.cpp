#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14000b220
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14000b220 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14000b220

// @f4 0x14000b240
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14000b240 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14000b240

// @f4 0x14000b280
// BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius   bgsaiworldlocationrefradius.cpp:46
namespace f4m_14000b280 {
// src: RTTI (??_7BGSAIWorldLocationRefRadius@@6B@) and PDB 1.10.155
struct BGSAIWorldLocationRefRadius {
    virtual ~BGSAIWorldLocationRefRadius() {}

    uint64_t locationRef;
    uint64_t radius;
    bool enabled;

    BGSAIWorldLocationRefRadius();
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius()
{
    memset(&locationRef, 0, sizeof(uint64_t));
    radius = 0;
    enabled = true;
}
}   // namespace f4m_14000b280

// @f4 0x14000b2b0
// BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius   bgsaiworldlocationrefradius.cpp:55
namespace f4m_14000b2b0 {
// src: PC_PDB_2019 0x14000b2b0

// The reference-counted pointer the constructor takes.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;  // 0x00
};

// A handle into the game's reference table.
template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;  // 0x00
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle() : handle(0) {}

    unsigned int handle;  // 0x00
};

// The base form of a reference. Only the vtable slot used by the constructor is
// declared; the slots before it are named by their vtable offsets.
class TESForm
{
public:
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void slot60();
    virtual void slot68();
    virtual void slot70();
    virtual void slot78();
    virtual void slot80();
    virtual void slot88();
    virtual void slot90();
    virtual void slot98();
    virtual void slotA0();
    virtual void slotA8();
    virtual void slotB0();
    virtual void slotB8();
    virtual void slotC0();
    virtual void slotC8();
    virtual void slotD0();
    virtual void slotD8();
    virtual void slotE0();
    virtual void slotE8();
    virtual bool IsUsable();
};

class TESObjectREFR;

// A placed reference. Only the members the constructor uses are named.
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool IsFurniture() const;

    unsigned long long unk000;  // 0x000
    unsigned long long unk008;  // 0x008
    unsigned long long unk010;  // 0x010
    unsigned long long unk018;  // 0x018
    unsigned long long unk020;  // 0x020
    unsigned long long unk028;  // 0x028
    unsigned long long unk030;  // 0x030
    unsigned long long unk038;  // 0x038
    unsigned long long unk040;  // 0x040
    unsigned long long unk048;  // 0x048
    unsigned long long unk050;  // 0x050
    unsigned long long unk058;  // 0x058
    unsigned long long unk060;  // 0x060
    unsigned long long unk068;  // 0x068
    unsigned long long unk070;  // 0x070
    unsigned long long unk078;  // 0x078
    unsigned long long unk080;  // 0x080
    unsigned long long unk088;  // 0x088
    unsigned long long unk090;  // 0x090
    unsigned long long unk098;  // 0x098
    unsigned long long unk0A0;  // 0x0a0
    unsigned long long unk0A8;  // 0x0a8
    unsigned long long unk0B0;  // 0x0b0
    unsigned long long unk0B8;  // 0x0b8
    unsigned long long unk0C0;  // 0x0c0
    unsigned long long unk0C8;  // 0x0c8
    unsigned long long unk0D0;  // 0x0d0
    unsigned long long unk0D8;  // 0x0d8
    TESForm* baseForm;          // 0x0e0
};

extern const float DEG_TO_RAD_f;
extern const float DAT_14371b468;
extern const float DAT_14371aa90;
extern const float DAT_14371aaa8;
extern const float DAT_14371b450;
extern const float DAT_14371c2a8;
extern const float DAT_14371c308;
extern const float DAT_14371c2c0;
extern const float DAT_14371b438;
extern TESForm* pXMarker;

// An AI world location that points at a reference with a radius.
class BGSAIWorldLocationRefRadius
{
public:
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius);

    virtual void slot00();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x08
    float fRadius;                                                         // 0x0c
    float fHeight;                                                         // 0x10
    float fAngleTolerance;                                                 // 0x14
    bool bPreferSoftPathing;                                               // 0x18
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius)
    : hRef(aspRef->GetHandle())
{
    fRadius = 0.0f;
    fHeight = afRadius > DAT_14371b468 ? afRadius : DAT_14371b468;
    TESForm* pBase = aspRef->baseForm;
    bPreferSoftPathing = true;
    if (pBase->IsUsable() || pBase == pXMarker)
    {
        fRadius = afRadius > DAT_14371aaa8 ? afRadius : DAT_14371aaa8;
        fAngleTolerance = DEG_TO_RAD_f * DAT_14371c2c0;
    }
    else if (aspRef->IsFurniture())
    {
        fRadius = afRadius > DAT_14371aa90 ? afRadius : DAT_14371aa90;
        fAngleTolerance = DAT_14371c2a8 * DEG_TO_RAD_f;
        bPreferSoftPathing = DAT_14371aa90 >= afRadius;
    }
    else
    {
        bool preferSoft = DAT_14371b450 > afRadius;
        fAngleTolerance = DAT_14371c308 * DEG_TO_RAD_f;
        fRadius = preferSoft ? DAT_14371b438 : afRadius;
        bPreferSoftPathing = preferSoft;
    }
}
}   // namespace f4m_14000b2b0

// @f4 0x14000b400
// BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius   bgsaiworldlocationrefradius.cpp:89
namespace f4m_14000b400 {
class TESFile;
class TESForm;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class TBO_InstanceData;

// The base of the parts a form is built from.  src: PC_PDB_2019 (class name); virtual functions src: modding
// community (CommonLibF4), order checked against the executable's vtable
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* apComponent, TESForm* apForm);
    virtual void CopyComponent(BaseFormComponent* apComponent);
};
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); virtual functions src: modding community
// (CommonLibF4; slots 0x0C, 0x10 and 0x1A agree with the bound names)
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, void* apCopyMap);
    virtual bool AddChange(uint32_t auiChangeFlags);
    virtual void RemoveChange(uint32_t auiChangeFlags);
    virtual bool FindInFileFast(TESFile* apFile);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual uint8_t GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, uint32_t auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apData) const;
    virtual bool IsHeadingMarker() const;
};
// A form with a size in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// A handle (an index into the handle table) that finds an object while it exists.  src: PC_PDB_2019 (class names);
// layout src: modding community (CommonLibF4)
template <int FreeListBits, int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A reference: one placed instance of a base object.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
    // src: PC_PDB_2019 (bound name)
    bool IsFurniture() const;
    char unk00[0xe0];
    TESBoundObject* pObjectReference;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// src: PC_PDB_2019 (data names)
extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation;
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;
extern SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance;
// The base object of heading markers.  src: reasoned
extern TESBoundObject* pXMarker;

// A place an actor can go to: a reference and the radius around it (its base, BGSTypedItem, is not modelled).  src:
// PC_PDB_2019 (class name, field names)
class BGSAIWorldLocationRefRadius {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight);
    virtual ~BGSAIWorldLocationRefRadius();
    BSPointerHandle<TESObjectREFR> hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight)
    : hRef(aspRef->GetHandle()), fRadius(0.0f),
      fHeight(afHeight > fAIMinLocationHeight.uValue.f ? afHeight : fAIMinLocationHeight.uValue.f)
{
    TESBoundObject* pBase = aspRef->pObjectReference;
    if (!pBase->IsHeadingMarker() && pBase != pXMarker) {
        if (aspRef->IsFurniture()) {
            fRadius = afRadius > fAIFurnitureDestinationRadius.uValue.f ? afRadius : fAIFurnitureDestinationRadius.uValue.f;
            fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * 0.017453292f;
            bPreferSoftPathing = fAIFurnitureDestinationRadius.uValue.f >= afRadius;
        } else {
            bool bForce = fAIDistanceRadiusForceToMinLocation.uValue.f > afRadius;
            fAngleTolerance = fDefaultAngleTolerance.uValue.f * 0.017453292f;
            if (bForce)
                afRadius = fAIDistanceRadiusMinLocation.uValue.f;
            fRadius = afRadius;
            bPreferSoftPathing = bForce;
        }
    } else {
        fRadius = afRadius > fAIMarkerDestinationRadius.uValue.f ? afRadius : fAIMarkerDestinationRadius.uValue.f;
        fAngleTolerance = fHeadingMarkerAngleTolerance.uValue.f * 0.017453292f;
        bPreferSoftPathing = true;
    }
}
}   // namespace f4m_14000b400

// @f4 0x14000b560
// BGSAIWorldLocationRefRadius::Clone   bgsaiworldlocationrefradius.cpp:197
namespace f4m_14000b560 {
// addr: 0x14000b560
// src: RTTI, PC_PDB_2019 0x14000b560

extern __declspec(thread) int etMemContextS;

struct BSHandleRefObject_14000b560
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14000b560
{
    char pad00[0x20];
    BSHandleRefObject_14000b560 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_14000b560* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct IAIWorldLocation_14000b560
{
    void* vftable;
};

struct BGSAIWorldLocationRefRadius_14000b560;

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR_14000b560** out) throw();
BGSAIWorldLocationRefRadius_14000b560* BGSAIWorldLocationRefRadius_Allocate(TESObjectREFR_14000b560** spref, float radius, float height) throw();

struct MemContextScope_14000b560
{
    int saved;
    MemContextScope_14000b560(int ctx) throw() : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemContextScope_14000b560() throw() { etMemContextS = saved; }
};

struct BGSAIWorldLocationRefRadius_14000b560 : IAIWorldLocation_14000b560
{
    uint32_t hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;

    IAIWorldLocation_14000b560* BGSAIWorldLocationRefRadius_Clone() const;
};


struct NiPointer_14000b560
{
    TESObjectREFR_14000b560* m_pObject;
    NiPointer_14000b560() throw() : m_pObject(0) {}
    ~NiPointer_14000b560() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    operator TESObjectREFR_14000b560*() const throw() { return m_pObject; }
};
IAIWorldLocation_14000b560* BGSAIWorldLocationRefRadius_14000b560::BGSAIWorldLocationRefRadius_Clone() const
{
    MemContextScope_14000b560 scope(0x70);
    TESObjectREFR_14000b560* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&hRef, &spref);
    IAIWorldLocation_14000b560* result = 0;
    {
        NiPointer_14000b560 ref;
        ref.m_pObject = spref;
        if (ref)
            result = BGSAIWorldLocationRefRadius_Allocate(&spref, fRadius, fHeight);
    }
    return result;
}
}   // namespace f4m_14000b560

// @f4 0x14000b620
// BGSAIWorldLocationRefRadius::GetRefDistanceSqFrom   bgsaiworldlocationrefradius.cpp:214
namespace f4m_14000b620 {
struct ReferenceHandle
{
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long references;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Point3
{
    float x;
    float y;
    float z;

    float DistanceSquared(const Point3& other) const
    {
        const float dz = z - other.z;
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float zSquared = dz * dz;
        const float xSquared = dx * dx;
        const float ySquared = dy * dy;
        return ySquared + xSquared + zSquared;
    }
};

struct ObjectReference
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    ReferenceHandle handle;
    const void* inactiveGraphEventVtable;
    const void* animationEventVtable;
    const void* inventoryEventVtable;
    const void* animationGraphManagerVtable;
    const void* keywordFormVtable;
    const void* actorValueOwnerVtable;
    const void* actorValueEventSourceVtable;
    uint64_t referenceStorage68;
    uint64_t referenceStorage70;
    uint64_t referenceStorage78;
    uint64_t referenceStorage80;
    uint64_t referenceStorage88;
    uint64_t referenceStorage90;
    uint64_t referenceStorage98;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t referenceStorageB8;
    uint32_t referenceStorageC0;
    Point3 rotation;
    Point3 position;
};

struct ReferencePtr
{
    ObjectReference* reference;
};

struct BGSAIWorldLocationRefRadius
{
    virtual ~BGSAIWorldLocationRefRadius();
    virtual void Initialize();
    virtual void Clear();
    virtual bool Contains(const ObjectReference* reference);

    uint32_t centerHandle;

    float BGSAIWorldLocationRefRadius_GetRefDistanceSqFrom(const ObjectReference* candidate);
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, ReferencePtr* result);

float BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius_GetRefDistanceSqFrom(const ObjectReference* candidate)
{
    float distance = FLT_MAX;
    ReferencePtr center = {nullptr};
    BSPointerHandleManagerInterface_GetSmartPointer(&centerHandle, &center);
    ObjectReference* reference = center.reference;
    if (reference)
    {
        if (Contains(candidate))
            distance = reference->position.DistanceSquared(candidate->position);
        reference->handle.Release();
    }
    return distance;
}
}   // namespace f4m_14000b620

// @f4 0x14000b7e0
// BGSAIWorldLocationRefRadius::GetOrientation   bgsaiworldlocationrefradius.cpp:249
namespace f4m_14000b7e0 {
// BGSAIWorldLocationRefRadius, virtual function slot 6 (RTTI). Resolves the
// world-location reference to a radius value; returns 0.0f when unresolved.

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(void* handle, void** result);

// Ref-counted header at +0x20 of the resolved reference: vtable at +0x00,
// 32-bit reference count at +0x08; releasing the last count calls slot 1.
struct RefCountedPart {
    virtual void slot0() {}
    virtual void releaseHook() {}
    long refCount;   // +0x08
};

// The resolved world-location reference object.
struct ResolvedRef {
    int unk00;   // +0x00
    int unk04;   // +0x04
    int unk08;   // +0x08
    int unk0c;   // +0x0c
    int unk10;   // +0x10
    int unk14;   // +0x14
    int unk18;   // +0x18
    int unk1c;   // +0x1c
    RefCountedPart counter;   // +0x20 (vtable +0x20, refCount +0x28)
    int unk30;   // +0x30
    int unk34;   // +0x34
    int unk38;   // +0x38
    int unk3c;   // +0x3c
    int unk40;   // +0x40
    int unk44;   // +0x44
    int unk48;   // +0x48
    int unk4c;   // +0x4c
    int unk50;   // +0x50
    int unk54;   // +0x54
    int unk58;   // +0x58
    int unk5c;   // +0x5c
    int unk60;   // +0x60
    int unk64;   // +0x64
    int unk68;   // +0x68
    int unk6c;   // +0x6c
    int unk70;   // +0x70
    int unk74;   // +0x74
    int unk78;   // +0x78
    int unk7c;   // +0x7c
    int unk80;   // +0x80
    int unk84;   // +0x84
    int unk88;   // +0x88
    int unk8c;   // +0x8c
    int unk90;   // +0x90
    int unk94;   // +0x94
    int unk98;   // +0x98
    int unk9c;   // +0x9c
    int unka0;   // +0xa0
    int unka4;   // +0xa4
    int unka8;   // +0xa8
    int unkac;   // +0xac
    int unkb0;   // +0xb0
    int unkb4;   // +0xb4
    int unkb8;   // +0xb8
    int unkbc;   // +0xbc
    int unkc0;   // +0xc0
    int unkc4;   // +0xc4
    float radius;   // +0xc8
};

struct BGSAIWorldLocationRefRadius {
    int unk00;   // +0x00 (vtable pointer)
    int unk04;   // +0x04
    unsigned int handle;   // +0x08
};

extern "C" float BGSAIWorldLocationRefRadius_GetOrientation(BGSAIWorldLocationRefRadius* self) {
    ResolvedRef* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->handle, (void**)&ref);
    if (ref) {
        RefCountedPart* counter = &ref->counter;
        float radius = ref->radius;
        long oldCount = _InterlockedExchangeAdd(&counter->refCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0) {
            counter->releaseHook();
        }
        return radius;
    }
    return 0.0f;
}
}   // namespace f4m_14000b7e0

// @f4 0x14000b850
// BGSAIWorldLocationRefRadius::GetLocationCoord   bgsaiworldlocationrefradius.cpp:256
namespace f4m_14000b850 {
extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer(void* source, void** result);
extern uint8_t NiPoint3_INFINITY_POINT3;
}

class ReferenceState {
public:
    virtual void Slot0() = 0;
    virtual void Release() = 0;

    long count;
};

// src: target disassembly, resolves the value and releases the temporary reference.
void* ResolveReferencedValue(void* self)
{
    void* object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(static_cast<uint8_t*>(self) + 8, &object);

    if (object) {
        uint8_t* base = static_cast<uint8_t*>(object);
        void* value = base + 0xd0;
        ReferenceState* reference = reinterpret_cast<ReferenceState*>(base + 0x20);
        if ((_InterlockedDecrement(&reference->count) & 0x3ff) == 0)
            reference->Release();
        return value;
    }

    return &NiPoint3_INFINITY_POINT3;
}
}   // namespace f4m_14000b850

// @f4 0x14000b8c0
// BGSAIWorldLocationRefRadius::GetParentCell   bgsaiworldlocationrefradius.cpp:263
namespace f4m_14000b8c0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);

struct Cls_140008f10 {
    uint8_t unk00[8];
    uint8_t unk08[0xb0];
    void* unk_b8;
};

struct RefCounted_140008f10 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* BGSAIWorldLocationRefRadius_GetParentCell(Cls_140008f10* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted_140008f10* rc = reinterpret_cast<RefCounted_140008f10*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace f4m_14000b8c0

// @f4 0x14000bac0
// BGSAIWorldLocationRefRadius::GetAsRef   bgsaiworldlocationrefradius.cpp:314
namespace f4m_14000bac0 {
// BGSAIWorldLocationRefRadius_GetAsRef: returns the 32-bit handle at +0x08 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14000bac0 {
    Handle_14000bac0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14000bac0 {
    uint64_t unk00;  // 00
    uint32_t handle;  // 08

    Handle_14000bac0 BGSAIWorldLocationRefRadius_GetAsRef();
};

Handle_14000bac0 Object_14000bac0::BGSAIWorldLocationRefRadius_GetAsRef()
{
    return Handle_14000bac0(handle);
}
}   // namespace f4m_14000bac0

// @f4 0x14000bad0
// BGSAIWorldLocationRefRadius::GetPathingOrientAtEndTolerance   bgsaiworldlocationrefradius.cpp:325
namespace f4m_14000bad0 {
// BGSAIWorldLocationRefRadius_GetPathingOrientAtEndTolerance: float getter at offset 0x14.
// src: reasoned â€” movss getter shape.
struct Self14000bad0 {
    void* f00; void* f08;
    int   f10;
    float value;
};
float BGSAIWorldLocationRefRadius_GetPathingOrientAtEndTolerance(Self14000bad0* self) { return self->value; }
}   // namespace f4m_14000bad0

// @f4 0x14000bae0
// BGSAIWorldLocationRefRadius::GetWorldLocation   bgsaiworldlocationrefradius.cpp:336
namespace f4m_14000bae0 {
extern float NiPoint3_INFINITY_POINT3;
extern float DAT_1438487e4;
extern float DAT_1438487e8;

struct Counter {
    virtual void Func0() throw();
    virtual void Func1() throw();
    long count;
};

struct Obj {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    Counter counter;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Result {
    Vec3 v;
    uint8_t padc[0x4];
    void* q;
};

struct Ptr {
    Obj* ptr;
    Ptr(Obj* p) throw() : ptr(p) {}
    ~Ptr() throw() {
        if (ptr) {
            Counter* c = &ptr->counter;
            if ((_InterlockedDecrement(&c->count) & 0x3ff) == 0) {
                c->Func1();
            }
        }
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer(void* self, Obj** out) throw();
Result* TESObjectREFR_GetWorldLocation(Obj* obj, Result* tmp) throw();

class Target {
public:
    bool BGSAIWorldLocationRefRadius_GetWorldLocation(Result& out);
};

bool Target::BGSAIWorldLocationRefRadius_GetWorldLocation(Result& out)
{
    Obj* raw = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer((uint8_t*)this + 8, &raw);
    Ptr h(raw);
    Result tmp;
    Result tmp2;
    Result* src;
    if (h.ptr) {
        src = TESObjectREFR_GetWorldLocation(h.ptr, &tmp2);
    } else {
        tmp.v.x = NiPoint3_INFINITY_POINT3;
        tmp.v.y = DAT_1438487e4;
        tmp.v.z = DAT_1438487e8;
        tmp.q = nullptr;
        src = &tmp;
    }
    out.v = src->v;
    out.q = src->q;
    return h.ptr != nullptr;
}
}   // namespace f4m_14000bae0

// @f4 0x14000bbb0
// BGSAIWorldLocationRefRadius::IsValid   bgsaiworldlocationrefradius.cpp:344
namespace f4m_14000bbb0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
template <class T, class Handle = UntypedHandle> class BSPointerHandle : public Handle {};

struct HandleEntry {
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<T>& handle)
    {
        const uint32_t index = handle.Index();
        const HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        bool valid = false;
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class NiPoint3;
class BGSWorldLocation;

// Interface prefix through IsValid. The unnamed accessors are identified by
// their implementations in the two reference-backed location classes.
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const;
    virtual bool IsRefAt(TESObjectREFR* ref) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool UsesMinimumRadius() const;
    virtual float GetAngleTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const;
    virtual bool IsRadiusLocation() const;
    virtual BSPointerHandle<TESObjectREFR> GetRefHandle() const;
    virtual bool IsValid() const;
};

class BGSAIWorldLocation : public IAIWorldLocation {};
template <class T, class Base> class BGSTypedItem : public Base {};

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation> {
public:
    virtual bool IsValid() const;
private:
    BSPointerHandle<TESObjectREFR> refHandle;
    float radius;
    float height;
    float angleTolerance;
    bool usesMinimumRadius;
};

// src: PC_PDB_2019 0x14000bbb0
bool BGSAIWorldLocationRefRadius::IsValid() const
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(refHandle) &&
        (GetWorldSpace() || GetCell());
}
}   // namespace f4m_14000bbb0

// @f4 0x14000bc30
// BGSAIWorldLocationRefRadius::GetPreferSoftPathing   bgsaiworldlocationrefradius.cpp:350
namespace f4m_14000bc30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int BGSAIWorldLocationRefRadius_GetPreferSoftPathing(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_14000bc30

// @f4 0x14000bc40
// BGSAIWorldLocationRefRadius::IsAirborne   bgsaiworldlocationrefradius.cpp:356
namespace f4m_14000bc40 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);

struct Cls_14000bc40 {
    uint8_t unk00[8];
    uint8_t unk08[0x18];
};

struct RefCounted_14000bc40 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool BGSAIWorldLocationRefRadius_IsAirborne(Cls_14000bc40* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x5a])(ptr);
        RefCounted_14000bc40* rc = reinterpret_cast<RefCounted_14000bc40*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace f4m_14000bc40

// @f4 0x14000bcc0
// BGSAIWorldLocationRefRadius::SetRadius   bgsaiworldlocationrefradius.cpp:363
namespace f4m_14000bcc0 {
// BGSAIWorldLocationRefRadius_SetRadius: float setter at offset 0xc.
// src: reasoned â€” movss setter shape.
struct Self14000bcc0 {
    void* f00;
    int   f08;
    float value;
};
void BGSAIWorldLocationRefRadius_SetRadius(Self14000bcc0* self, float v) { self->value = v; }
}   // namespace f4m_14000bcc0

// @f4 0x14000bdf0
// BGSAIWorldLocationRefRadius::LoadGame   bgsaiworldlocationrefradius.cpp:382
namespace f4m_14000bdf0 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

void BGSLoadGameBuffer_LoadFormID(unsigned __int64, void*);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSAIWorldLocationRefRadius_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadFormID(auiArg1, &apThis->k8);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->kc, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k18, 1, 1);
}
}   // namespace f4m_14000bdf0

// @f4 0x14000be70
// BGSAIWorldLocationRefRadius::InitLoadGame   bgsaiworldlocationrefradius.cpp:393
namespace f4m_14000be70 {
// src: RTTI (BGSAIWorldLocationRefRadius, virtual slot 26)
struct BGSAIWorldLocationRefRadius {
    virtual ~BGSAIWorldLocationRefRadius();

    void BGSAIWorldLocationRefRadius_InitLoadGame();
};

// Empty override: this location type has nothing to do here.
void BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius_InitLoadGame()
{
}
}   // namespace f4m_14000be70

// @f4 0x14000be80
// BGSAIWorldLocationRefRadius::Allocate   bgsaiworldlocationrefradius.cpp:120
namespace f4m_14000be80 {
struct Handle
{
    uint32_t value;
};

struct BGSAIWorldLocationRefRadius
{
    void* vtable;
    Handle hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;
};

struct WorldLocationFactory
{
    virtual void Slot0();
    virtual BGSAIWorldLocationRefRadius* Allocate();
};

struct BaseObject
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual bool UseDefaultRadius();
};

struct Reference
{
    uint8_t pad0[0xe0];
    BaseObject* baseObject;
};

struct RefPointer
{
    Reference* object;
};

extern WorldLocationFactory* BGSAIWorldLocationRefRadius_LocFactory;
extern BaseObject* pXMarker;
extern float DEG_TO_RAD_f;
extern float DAT_14371aa90;
extern float DAT_14371aaa8;
extern float DAT_14371b438;
extern float DAT_14371b450;
extern float DAT_14371b468;
extern float DAT_14371c2a8;
extern float DAT_14371c2c0;
extern float DAT_14371c308;

Handle* TESObjectREFR_GetHandle(void*, void*);
unsigned char TESObjectREFR_IsFurniture(void*);

BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius_Allocate_2(const RefPointer& aspRef, float afRadius)
{

    BGSAIWorldLocationRefRadius* result = BGSAIWorldLocationRefRadius_LocFactory->Allocate();
    Handle handle;
    result->hRef.value = TESObjectREFR_GetHandle(aspRef.object, &handle)->value;

    float height = DAT_14371b468;
    if (afRadius > DAT_14371b468)
        height = afRadius;
    (&result->fHeight)[0] = height;

    BaseObject* baseObject = aspRef.object->baseObject;
    if (!(!baseObject->UseDefaultRadius() && baseObject != pXMarker)) {
        if (!(afRadius > DAT_14371aaa8))
            afRadius = DAT_14371aaa8;
        result->fRadius = afRadius;
        float angleTolerance = DEG_TO_RAD_f * DAT_14371c2c0;
        auto* __restrict fieldPtr1 = &result->bPreferSoftPathing;
        (fieldPtr1)[0] = true;
        result->fAngleTolerance = angleTolerance;
    } else {
        if (TESObjectREFR_IsFurniture(aspRef.object) != 0)
        {
            float radius = DAT_14371aa90;
            if (afRadius > DAT_14371aa90)
                radius = afRadius;
            result->fRadius = radius;
            (&result->fAngleTolerance)[0] = DAT_14371c2a8 * DEG_TO_RAD_f;
            (&result->bPreferSoftPathing)[0] = DAT_14371aa90 >= afRadius;
            return result;
        }

        bool preferSoftPathing = DAT_14371b450 > afRadius;
        result->fAngleTolerance = DAT_14371c308 * DEG_TO_RAD_f;
        if (preferSoftPathing)
            afRadius = DAT_14371b438;
        result->fRadius = afRadius;
        result->bPreferSoftPathing = preferSoftPathing;
    }
    return result;
}
}   // namespace f4m_14000be80

// @f4 0x14000bfd0
// BGSAIWorldLocationRefRadius::Allocate   bgsaiworldlocationrefradius.cpp:160
namespace f4m_14000bfd0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESFile;

struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    // Slots 0x08-0xE8 are not used here.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    // Name is a guess: false in TESForm; TESObjectSTAT returns true for a form flag or one fixed form ID.
    virtual bool IsLocationMarker() const;

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class BSHandleRefObject : public NiRefObject {};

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
class TESBoundObject : public TESForm {};
struct OBJ_REFR
{
    NiPoint3A rotation;                 // +00 guess
    NiPoint3A position;                 // +10 guess
    TESBoundObject* pBaseObject;         // +20 guess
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
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    BSPointerHandle<TESObjectREFR> GetHandle();
    bool IsFurniture() const;
};

extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;
extern SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation;
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
};

class BGSAIWorldLocation : public IAIWorldLocation {};
template <class T, class Base> class BGSTypedItem : public Base {};

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>
{
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight);

    BSPointerHandle<TESObjectREFR> hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;
};

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() = 0;
};

extern IBSTCreator<IAIWorldLocation>* BGSAIWorldLocationRefRadius_LocFactory;
extern TESBoundObject* pXMarker;
const float DEG_TO_RAD = 3.14159265358979323846f / 180.0f;

// src: PC_PDB_2019 0x14000bfd0
BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius::Allocate(
    const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight)
{
    BGSAIWorldLocationRefRadius* location = static_cast<BGSAIWorldLocationRefRadius*>(BGSAIWorldLocationRefRadius_LocFactory->Create());
    location->hRef = aspRef.m_pObject->GetHandle();
    location->fHeight = afHeight > fAIMinLocationHeight.uValue.f ? afHeight : fAIMinLocationHeight.uValue.f;

    TESBoundObject* baseObject = aspRef.m_pObject->data.pBaseObject;
    if (baseObject->IsLocationMarker() || baseObject == pXMarker)
    {
        location->fRadius = afRadius > fAIMarkerDestinationRadius.uValue.f ? afRadius : fAIMarkerDestinationRadius.uValue.f;
        location->fAngleTolerance = fHeadingMarkerAngleTolerance.uValue.f * DEG_TO_RAD;
        location->bPreferSoftPathing = true;
    }
    else if (aspRef.m_pObject->IsFurniture())
    {
        location->fRadius = afRadius > fAIFurnitureDestinationRadius.uValue.f ? afRadius : fAIFurnitureDestinationRadius.uValue.f;
        location->fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * DEG_TO_RAD;
        location->bPreferSoftPathing = afRadius <= fAIFurnitureDestinationRadius.uValue.f;
    }
    else
    {
        bool useMinimum = afRadius < fAIDistanceRadiusForceToMinLocation.uValue.f;
        location->fAngleTolerance = fDefaultAngleTolerance.uValue.f * DEG_TO_RAD;
        location->fRadius = useMinimum ? fAIDistanceRadiusMinLocation.uValue.f : afRadius;
        location->bPreferSoftPathing = useMinimum;
    }
    return location;
}
}   // namespace f4m_14000bfd0

// @f4 0x14000c140
// <lambda_c0db0c281ba505648fe65aebba0ac9cd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14000c140 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c0db0c28_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000c140

// @f4 0x14000c1c0
// <lambda_8c96de9a7be14d5a9356d9b9642b1b57>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14000c1c0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8c96de9a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000c1c0

// @f4 0x14000c250
// <lambda_d3b3fbed4c542729b9e0db944aba0b22>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14000c250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d3b3fbed_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000c250

// @f4 0x14000c2a0
// <lambda_d3b3fbed4c542729b9e0db944aba0b22>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14000c2a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d3b3fbed(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14000c2a0

// @f4 0x14000c320
// <lambda_1456346832bfb78692bff2a10211ebd3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14000c320 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_14563468_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14000c320

// @f4 0x14000c340
// <lambda_1456346832bfb78692bff2a10211ebd3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14000c340 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_14563468(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14000c340

// @f4 0x14000c3a0
// BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::`scalar deleting destructor'
namespace f4m_14000c3a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000c3a0

// @f4 0x14000c400
// BGSAIWorldLocationRefRadius::`scalar deleting destructor'
namespace f4m_14000c400 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationRefRadius_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000c400

// @f4 0x14000c470
// BGSAIWorldLocationRefRadius::GetRadius   bgsaiworldlocationrefradius.h:60
namespace f4m_14000c470 {
// BGSAIWorldLocationRefRadius_GetRadius: float getter at offset 0xc.
// src: reasoned â€” movss getter shape.
struct Self14000c470 {
    void* f00;
    int   f08;
    float value;
};
float BGSAIWorldLocationRefRadius_GetRadius(Self14000c470* self) { return self->value; }
}   // namespace f4m_14000c470

// @f4 0x14000c480
// BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::QType   bgstypeditem.h:46
namespace f4m_14000c480 {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_TypeName;

class BGSAIWorldLocationRefRadius;
class BGSAIWorldLocation;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation> {
public:
    virtual const void* BGSTypedItem_QType() const;
};

const void* BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>::BGSTypedItem_QType() const
{
    return &BGSTypedItem_TypeName;
}
}   // namespace f4m_14000c480

// @f4 0x14299ff70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_14299ff80 {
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
}   // namespace f4m_14299ff80

// @f4 0x14299ffa0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_14299ffb0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_14299ffb0

// @f4 0x14299ffb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_14299ffc0 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_14299ffc0

// @f4 0x14299ffc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_14299ffd0 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_14299ffd0

// @f4 0x14299ffd0
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_14299ffe0 {
void BSFixedString_ctor(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_14299ffe0

// @f4 0x14299fff0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a0000 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a0000

// @f4 0x142b51720
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b51730 {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry DAT_1458cd038;

// Walks the table backwards from its end, releasing each object reference.
void destroy_HandleEntries() {
    int index = 0x1fffff;
    CountedEntry* cursor = &DAT_1458cd038;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace f4m_142b51730

// @f4 0x142b51780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b51790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b51790

// @f4 0x142b51790
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b517a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b517a0

// @f4 0x142b517a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142b517b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142b517b0
