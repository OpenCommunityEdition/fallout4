#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140a27680
// HUDDirectionalHitIndicatorDataModel::ProcessEvent   huddirectionalhitindicatordatamodel.cpp:48
namespace f4m_140a27690 {
class ForwardedItem;

// src: reasoned name. An object with a collection at +0x58.
struct CollectionAt58 {
    char unk00[0x58];
    char collection[1];  // 58
};

void HUDModes_OnHUDModesChanged(void* collection, ForwardedItem* item);  // adds the item to the collection

// src: reasoned name (one instance of a handler template). Adds the held item to the collection at +0x58 and
// returns 0.
uint32_t HUDDirectionalHitIndicatorDataModel_ProcessEvent(CollectionAt58* object, ForwardedItem** item)
{
    HUDModes_OnHUDModesChanged(object->collection, *item);
    return 0;
}
}   // namespace f4m_140a27690

// @f4 0x140a276a0
// HUDDirectionalHitIndicatorDataModel::ProcessEvent   huddirectionalhitindicatordatamodel.cpp:57
namespace f4m_140a276b0 {
class Actor;
class NiPoint3;

class NiCamera {
public:
    bool WorldPtToScreenPt(const NiPoint3& point, float& x, float& y, float tolerance) const;
};

extern "C" NiCamera* Main_WorldRootCamera();
extern "C" uint64_t DAT_145b5b6d8;

class TESForm {
public:
    enum FormType { kActorReference = 0x41 };

    unsigned char formState[0x1a];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {};
extern "C" TESObjectREFR* pPlayer;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

class Actor : public TESObjectREFR {
public:
    const NiPoint3& GetLocationOnActor() const;
    BSPointerHandle<Actor> GetActorHandle();
};

class TESHitEvent {
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;

    unsigned char hitState[0x90];
    float damage;
    unsigned char additionalHitState[0x6c];
    bool hasHitData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value)
    {
        const unsigned int index = AddUninitialized();
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(value);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        Allocator& heap = *this;
        const unsigned int capacity = heap.capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(&heap);
        return BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
    }
};

template <class Event> class BSTEventSource;
enum class BSEventNotifyControl { kContinue };

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDModeEvent;

class HUDModes {
public:
    unsigned char modeState[0x1c];
    bool enabled;
};

class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent> {
    BSEventNotifyControl ProcessEvent(const HUDModeEvent& event, BSTEventSource<HUDModeEvent>* source) override;
    BSEventNotifyControl ProcessEvent(const TESHitEvent& event, BSTEventSource<TESHitEvent>* source) override;

    struct DirectionalHit {
        DirectionalHit(const BSPointerHandle<Actor>& actor, uint64_t time) : time(time), actor(actor) {}
        DirectionalHit(const DirectionalHit& other) : time(other.time), actor(other.actor) {}

        uint64_t time;
        BSPointerHandle<Actor> actor;
    };

    unsigned char hitIndicatorResult[0x30];
    BSTArray<DirectionalHit> pendingHits;
    HUDModes modes;
};

// src: PC_PDB_2019 0x140a276b0
BSEventNotifyControl HUDDirectionalHitIndicatorDataModel::ProcessEvent(const TESHitEvent& event,
                                                                       BSTEventSource<TESHitEvent>*)
{
    if (modes.enabled) {
        const TESObjectREFR* player = pPlayer;
        if (event.GetTarget() == player && event.GetCause()) {
            TESObjectREFR* cause = event.GetCause();
            Actor* actor = cause->formType == TESForm::kActorReference ? static_cast<Actor*>(cause) : 0;
            if (actor && actor != pPlayer && event.hasHitData && !(event.damage <= 0.0f)) {
                float x = 0.0f;
                float y = 0.0f;
                const NiPoint3& position = actor->GetLocationOnActor();
                if (!Main_WorldRootCamera()->WorldPtToScreenPt(position, x, y, 0.00001f)) {
                    const uint64_t time = DAT_145b5b6d8;
                    const DirectionalHit hit(actor->GetActorHandle(), time);
                    pendingHits.Add(hit);
                }
            }
        }
    }
    return BSEventNotifyControl::kContinue;
}
}   // namespace f4m_140a276b0

// @f4 0x140a279b0
// <lambda_17da203d9796c047817f4bb741426d59>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a279c0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_17da203d_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a279c0

// @f4 0x140a27b10
// <lambda_01f36e3c289d249dd18f84288cda1170>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a27b20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_01f36e3c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a27b20

// @f4 0x140a27b30
// <lambda_01f36e3c289d249dd18f84288cda1170>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a27b40 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_01f36e3c(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a27b40

// @f4 0x140a27f90
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::CopyTo<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140a27fa0 {
struct HUDDirectionalHitIndicatorData
{
    HUDDirectionalHitIndicatorData& operator=(const HUDDirectionalHitIndicatorData& arOther)
    {
        if (&arOther != this)
        {
            unk08 = arOther.unk08;
            unk00 = arOther.unk00;
            unk10 = arOther.unk10;
            unk14 = arOther.unk14;
        }
        return *this;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint8_t unk14;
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

// src: PC_PDB_2019 0x140a27fa0
template <>
template <>
bool BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::CopyTo<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>(BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(HUDDirectionalHitIndicatorData)))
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
}   // namespace f4m_140a27fa0

// @f4 0x140a29b50
// HUDDirectionalHitIndicatorDataModel::`scalar deleting destructor'
namespace f4m_140a29b60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDDirectionalHitIndicatorDataModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDDirectionalHitIndicatorDataModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDDirectionalHitIndicatorDataModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a29b60

// @f4 0x142a798b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a798c0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a798c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a798c0

// @f4 0x142a79920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a79930 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a79930

// @f4 0x142a79980
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a79990 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a79990

// @f4 0x142a79a60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a79a70 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60e64;
extern float DAT_145a60e68;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60e64 = fBS2HkScaleSC_f;
	DAT_145a60e68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a79a70

// @f4 0x142a79a90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a79aa0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60e54;
extern float DAT_145a60e58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a60e54 = fHk2BSScaleSC;
	DAT_145a60e58 = fHk2BSScaleSC;
}
}   // namespace f4m_142a79aa0

// @f4 0x142bc8810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc8820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc8820
