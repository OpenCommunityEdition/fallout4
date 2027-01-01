#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142b60020
// Workshop::`dynamic atexit destructor for 'fWorkshopSupportedItemBoundsMult''
namespace f4m_142b60030 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopSupportedItemBoundsMult:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopSupportedItemBoundsMult;

// Exit-time destructor of the INI setting "fWorkshopSupportedItemBoundsMult:Workshop".  src: STRING "fWorkshopSupportedItemBoundsMult:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSupportedItemBoundsMult_Workshop()
{
    Workshop_fWorkshopSupportedItemBoundsMult.~SettingT();
}
}   // namespace f4m_142b60030

// @f4 0x142b60060
// Workshop::`dynamic atexit destructor for 'fWorkshopSupportedItemRayCastLength''
namespace f4m_142b60070 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopSupportedItemRayCastLength:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopSupportedItemRayCastLength;

// Exit-time destructor of the INI setting "fWorkshopSupportedItemRayCastLength:Workshop".  src: STRING "fWorkshopSupportedItemRayCastLength:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSupportedItemRayCastLength_Workshop()
{
    Workshop_fWorkshopSupportedItemRayCastLength.~SettingT();
}
}   // namespace f4m_142b60070

// @f4 0x142b600a0
// Workshop::`dynamic atexit destructor for 'fWorkshopSupportedItemRayCastStart''
namespace f4m_142b600b0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopSupportedItemRayCastStart:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopSupportedItemRayCastStart;

// Exit-time destructor of the INI setting "fWorkshopSupportedItemRayCastStart:Workshop".  src: STRING "fWorkshopSupportedItemRayCastStart:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSupportedItemRayCastStart_Workshop()
{
    Workshop_fWorkshopSupportedItemRayCastStart.~SettingT();
}
}   // namespace f4m_142b600b0

// @f4 0x142b600e0
// Workshop::`dynamic atexit destructor for 'fWorkshopThinItemCeilingCheckHeight''
namespace f4m_142b600f0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopThinItemCeilingCheckHeight:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopThinItemCeilingCheckHeight;

// Exit-time destructor of the INI setting "fWorkshopThinItemCeilingCheckHeight:Workshop".  src: STRING "fWorkshopThinItemCeilingCheckHeight:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop()
{
    Workshop_fWorkshopThinItemCeilingCheckHeight.~SettingT();
}
}   // namespace f4m_142b600f0

// @f4 0x142b60160
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'inputIsFalse''
namespace f4m_142b60170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0aa0;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_inputIsFalse() { BSFixedString_dtor(&DAT_1458e0aa0); }
}   // namespace f4m_142b60170

// @f4 0x142b60170
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'inputIsTrue''
namespace f4m_142b60180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0a90;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_inputIsTrue() { BSFixedString_dtor(&DAT_1458e0a90); }
}   // namespace f4m_142b60180

// @f4 0x142b60180
// Workshop::`dynamic atexit destructor for 'kLastGroundInfo''
namespace f4m_142b60190 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray Workshop_kLastGroundInfo;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void Workshop_destroy_kLastGroundInfo()
{
    if (Workshop_kLastGroundInfo.heap.data) {
        BSTArray_DestructItems(&Workshop_kLastGroundInfo, 0, Workshop_kLastGroundInfo.base.size);
        Workshop_kLastGroundInfo.heap.Deallocate();
        Workshop_kLastGroundInfo.base.size = 0;
    }
    BSTArrayBase_dtor(&Workshop_kLastGroundInfo.base);
    BSTArrayHeapAllocator_dtor(&Workshop_kLastGroundInfo.heap);
}
}   // namespace f4m_142b60190

// @f4 0x142b601e0
// Workshop::`dynamic atexit destructor for 'kReferenceEventSink''
namespace f4m_142b601f0 {
struct TESOpenCloseEvent;
struct TESDestructionStageChangedEvent;
namespace TESHarvestEvent { struct ItemHarvested; }
namespace LocationLinked { struct Event; }
namespace Bleedout { struct Event; }

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class WorkshopReferenceEventSink :
    public BSTEventSink<TESOpenCloseEvent>,
    public BSTEventSink<TESDestructionStageChangedEvent>,
    public BSTEventSink<TESHarvestEvent::ItemHarvested>,
    public BSTEventSink<LocationLinked::Event>,
    public BSTEventSink<Bleedout::Event>
{
};
extern WorkshopReferenceEventSink kReferenceEventSink_f;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void Workshop_destroy_kReferenceEventSink()
{
    kReferenceEventSink_f.WorkshopReferenceEventSink::~WorkshopReferenceEventSink();
}
}   // namespace f4m_142b601f0

// @f4 0x142b60230
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'outputIsFalse''
namespace f4m_142b60240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0ab0;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_outputIsFalse() { BSFixedString_dtor(&DAT_1458e0ab0); }
}   // namespace f4m_142b60240

// @f4 0x142b60240
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'outputIsTrue''
namespace f4m_142b60250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0aa8;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_outputIsTrue() { BSFixedString_dtor(&DAT_1458e0aa8); }
}   // namespace f4m_142b60250

// @f4 0x142b60250
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'outputIsUndetermined''
namespace f4m_142b60260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0ab8;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_outputIsUndetermined() { BSFixedString_dtor(&DAT_1458e0ab8); }
}   // namespace f4m_142b60260

// @f4 0x142b60260
// ``anonymous namespace'::IsValidSnapPoint'::`2'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b60270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char parentNameStr_f;
void BSFixedString_dtor(void *object);

void IsValidSnapPoint_2_destroy_parentNameStr() { BSFixedString_dtor(&parentNameStr_f); }
}   // namespace f4m_142b60270

// @f4 0x142b60270
// ``anonymous namespace'::ForEachConnectPoint<<lambda_09033b360aa59d8c0bfd0730523e16da> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b60280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0c10;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr() { BSFixedString_dtor(&DAT_1458e0c10); }
}   // namespace f4m_142b60280

// @f4 0x142b60280
// ``anonymous namespace'::ForEachConnectPoint<<lambda_251b328ca0810e9aa5057e781d3511e9> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b60290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b00;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_2() { BSFixedString_dtor(&DAT_1458e0b00); }
}   // namespace f4m_142b60290

// @f4 0x142b60290
// ``anonymous namespace'::ForEachConnectPoint<<lambda_4b299c8a200705ad441c2845ed38a042> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b10;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_3() { BSFixedString_dtor(&DAT_1458e0b10); }
}   // namespace f4m_142b602a0

// @f4 0x142b602a0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_5a6045c16f6fe1a592ed05ef81bcbebb> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b30;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_4() { BSFixedString_dtor(&DAT_1458e0b30); }
}   // namespace f4m_142b602b0

// @f4 0x142b602b0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_711f7a2c204187dfe096886a41265be1> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b40;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_5() { BSFixedString_dtor(&DAT_1458e0b40); }
}   // namespace f4m_142b602c0

// @f4 0x142b602c0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_7cb1745168a5ef10ad8964deffaf0890> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b20;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_6() { BSFixedString_dtor(&DAT_1458e0b20); }
}   // namespace f4m_142b602d0

// @f4 0x142b602d0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_9dace97028ed6782c305bf9b35cffcb0> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0af0;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_7() { BSFixedString_dtor(&DAT_1458e0af0); }
}   // namespace f4m_142b602e0

// @f4 0x142b602e0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_e75324c6453d2a766407621717bc32eb> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0da0;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_8() { BSFixedString_dtor(&DAT_1458e0da0); }
}   // namespace f4m_142b602f0

// @f4 0x142b603f0
// Workshop::`dynamic atexit destructor for 'sWorkshopCannotRepairItemPrompt''
namespace f4m_142b60400 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopCannotRepairItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopCannotRepairItemPrompt;

void SettingDestructor_sWorkshopCannotRepairItemPrompt()
{
    Workshop_sWorkshopCannotRepairItemPrompt = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopCannotRepairItemPrompt);

    Setting_dtor(&Workshop_sWorkshopCannotRepairItemPrompt);
}
}   // namespace f4m_142b60400

// @f4 0x142b60430
// Workshop::`dynamic atexit destructor for 'sWorkshopContainerContentsTransferred''
namespace f4m_142b60440 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopContainerContentsTransferred" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopContainerContentsTransferred;

void SettingDestructor_sWorkshopContainerContentsTransferred()
{
    Workshop_sWorkshopContainerContentsTransferred = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopContainerContentsTransferred);

    Setting_dtor(&Workshop_sWorkshopContainerContentsTransferred);
}
}   // namespace f4m_142b60440

// @f4 0x142b60470
// Workshop::`dynamic atexit destructor for 'sWorkshopItemStored''
namespace f4m_142b60480 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopItemStored" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopItemStored;

void SettingDestructor_sWorkshopItemStored()
{
    Workshop_sWorkshopItemStored = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopItemStored);

    Setting_dtor(&Workshop_sWorkshopItemStored);
}
}   // namespace f4m_142b60480

// @f4 0x142b604b0
// Workshop::`dynamic atexit destructor for 'sWorkshopItemsUsed''
namespace f4m_142b604c0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopItemsUsed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopItemsUsed;

void SettingDestructor_sWorkshopItemsUsed()
{
    Workshop_sWorkshopItemsUsed = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopItemsUsed);

    Setting_dtor(&Workshop_sWorkshopItemsUsed);
}
}   // namespace f4m_142b604c0

// @f4 0x142b605f0
// `dynamic atexit destructor for 'sWorkshopMenuScrapText''
namespace f4m_142b60600 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopMenuScrapText" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sWorkshopMenuScrapText_f;

void SettingDestructor_sWorkshopMenuScrapText()
{
    sWorkshopMenuScrapText_f = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&sWorkshopMenuScrapText_f);

    Setting_dtor(&sWorkshopMenuScrapText_f);
}
}   // namespace f4m_142b60600

// @f4 0x142b60630
// Workshop::`dynamic atexit destructor for 'sWorkshopRatingBeds''
namespace f4m_142b60640 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting Workshop_sWorkshopRatingBeds;
extern SettingCollection* SettingT_pCollection_2;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void Workshop_destroy_sWorkshopRatingBeds()
{
    Workshop_sWorkshopRatingBeds.vtable = DAT_142c4a918;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopRatingBeds);
    Setting_dtor(&Workshop_sWorkshopRatingBeds);
}
}   // namespace f4m_142b60640

// @f4 0x142b60670
// Workshop::`dynamic atexit destructor for 'sWorkshopRatingFood''
namespace f4m_142b60680 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopRatingFood" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingFood;

void SettingDestructor_sWorkshopRatingFood()
{
    Workshop_sWorkshopRatingFood = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopRatingFood);

    Setting_dtor(&Workshop_sWorkshopRatingFood);
}
}   // namespace f4m_142b60680

// @f4 0x142b606b0
// Workshop::`dynamic atexit destructor for 'sWorkshopRatingHappiness''
namespace f4m_142b606c0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopRatingHappiness" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingHappiness;

void SettingDestructor_sWorkshopRatingHappiness()
{
    Workshop_sWorkshopRatingHappiness = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopRatingHappiness);

    Setting_dtor(&Workshop_sWorkshopRatingHappiness);
}
}   // namespace f4m_142b606c0

// @f4 0x142b606f0
// Workshop::`dynamic atexit destructor for 'sWorkshopRatingPopulation''
namespace f4m_142b60700 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopRatingPopulation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingPopulation;

void SettingDestructor_sWorkshopRatingPopulation()
{
    Workshop_sWorkshopRatingPopulation = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopRatingPopulation);

    Setting_dtor(&Workshop_sWorkshopRatingPopulation);
}
}   // namespace f4m_142b60700

// @f4 0x142b60730
// Workshop::`dynamic atexit destructor for 'sWorkshopRatingPower''
namespace f4m_142b60740 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopRatingPower" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingPower;

void SettingDestructor_sWorkshopRatingPower()
{
    Workshop_sWorkshopRatingPower = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopRatingPower);

    Setting_dtor(&Workshop_sWorkshopRatingPower);
}
}   // namespace f4m_142b60740

// @f4 0x142b60770
// Workshop::`dynamic atexit destructor for 'sWorkshopRatingSafety''
namespace f4m_142b60780 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopRatingSafety" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingSafety;

void SettingDestructor_sWorkshopRatingSafety()
{
    Workshop_sWorkshopRatingSafety = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopRatingSafety);

    Setting_dtor(&Workshop_sWorkshopRatingSafety);
}
}   // namespace f4m_142b60780

// @f4 0x142b607b0
// Workshop::`dynamic atexit destructor for 'sWorkshopRatingWater''
namespace f4m_142b607c0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopRatingWater" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingWater;

void SettingDestructor_sWorkshopRatingWater()
{
    Workshop_sWorkshopRatingWater = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopRatingWater);

    Setting_dtor(&Workshop_sWorkshopRatingWater);
}
}   // namespace f4m_142b607c0

// @f4 0x142b607f0
// Workshop::`dynamic atexit destructor for 'sWorkshopRedundantWiresRemoved''
namespace f4m_142b60800 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopRedundantWiresRemoved" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRedundantWiresRemoved;

void SettingDestructor_sWorkshopRedundantWiresRemoved()
{
    Workshop_sWorkshopRedundantWiresRemoved = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopRedundantWiresRemoved);

    Setting_dtor(&Workshop_sWorkshopRedundantWiresRemoved);
}
}   // namespace f4m_142b60800

// @f4 0x142b60830
// Workshop::`dynamic atexit destructor for 'sWorkshopRepairItemPrompt''
namespace f4m_142b60840 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopRepairItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRepairItemPrompt;

void SettingDestructor_sWorkshopRepairItemPrompt()
{
    Workshop_sWorkshopRepairItemPrompt = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopRepairItemPrompt);

    Setting_dtor(&Workshop_sWorkshopRepairItemPrompt);
}
}   // namespace f4m_142b60840

// @f4 0x142b60870
// Workshop::`dynamic atexit destructor for 'sWorkshopScrapItemPrompt''
namespace f4m_142b60880 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopScrapItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopScrapItemPrompt;

void SettingDestructor_sWorkshopScrapItemPrompt()
{
    Workshop_sWorkshopScrapItemPrompt = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopScrapItemPrompt);

    Setting_dtor(&Workshop_sWorkshopScrapItemPrompt);
}
}   // namespace f4m_142b60880

// @f4 0x142b608b0
// Workshop::`dynamic atexit destructor for 'sWorkshopScrapPrompt''
namespace f4m_142b608c0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopScrapPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopScrapPrompt;

void SettingDestructor_sWorkshopScrapPrompt()
{
    Workshop_sWorkshopScrapPrompt = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopScrapPrompt);

    Setting_dtor(&Workshop_sWorkshopScrapPrompt);
}
}   // namespace f4m_142b608c0

// @f4 0x142b608f0
// Workshop::`dynamic atexit destructor for 'sWorkshopStoreItemPrompt''
namespace f4m_142b60900 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopStoreItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopStoreItemPrompt;

void SettingDestructor_sWorkshopStoreItemPrompt()
{
    Workshop_sWorkshopStoreItemPrompt = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopStoreItemPrompt);

    Setting_dtor(&Workshop_sWorkshopStoreItemPrompt);
}
}   // namespace f4m_142b60900

// @f4 0x142b60930
// Workshop::`dynamic atexit destructor for 'sWorkshopWallItemsStored''
namespace f4m_142b60940 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopWallItemsStored" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopWallItemsStored;

void SettingDestructor_sWorkshopWallItemsStored()
{
    Workshop_sWorkshopWallItemsStored = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopWallItemsStored);

    Setting_dtor(&Workshop_sWorkshopWallItemsStored);
}
}   // namespace f4m_142b60940

// @f4 0x142b60970
// Workshop::`dynamic atexit destructor for 'sWorkshopWire''
namespace f4m_142b60980 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "sWorkshopWire" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopWire;

void SettingDestructor_sWorkshopWire()
{
    Workshop_sWorkshopWire = &DAT_142c4a918;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&Workshop_sWorkshopWire);

    Setting_dtor(&Workshop_sWorkshopWire);
}
}   // namespace f4m_142b60980

// @f4 0x142b609b0
// Workshop::`dynamic atexit destructor for 'spInputLayer''
namespace f4m_142b609c0 {
struct Object;
struct MemoryManager;

extern Object* Workshop_spInputLayer;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

int BSInputEnableLayer_DecRef(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void Workshop_destroy_spInputLayer()
{
    Object* object = Workshop_spInputLayer;
    if (object == NULL)
        return;
    if (BSInputEnableLayer_DecRef(object) != 0)
        return;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_142b609c0

// @f4 0x142b60a10
// Workshop::`anonymous namespace'::`dynamic atexit destructor for 'spSharedScrappableNPSystemData''
namespace f4m_142b60a20 {
class RefObject_142b60a20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142b60a20* DAT_1458e09a0;

// Releases the reference held at 0x1458e09a0 and clears it.
void Workshop_destroy_spSharedScrappableNPSystemData()
{
    if (DAT_1458e09a0) {
        DAT_1458e09a0->RemoveReference();
    }
    DAT_1458e09a0 = 0;
}
}   // namespace f4m_142b60a20

// @f4 0x142b60a70
// Workshop::`dynamic atexit destructor for 'uWorkshopBudgetDrawCount''
namespace f4m_142b60a80 {
// src: CommonLibF4 (RE::Setting / RE::SettingCollection)
class Setting
{
public:
    virtual ~Setting();
};

// src: CommonLibF4 (RE::SettingCollection: destructor, Add, Remove)
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

// src: PDB 1.10.155 (Setting: vtable, data, name)
struct SettingStorage
{
    const void* __vftable;  // 00
    uint64_t data;          // 08
    const char* name;       // 10
};

// src: PDB 1.10.155 (Workshop::uWorkshopBudgetDrawCount, a SettingT<INISettingCollection>)
extern SettingStorage Workshop_uWorkshopBudgetDrawCount;
// src: PDB 1.10.155 (SettingT<INISettingCollection>::`vftable')
extern const unsigned char DAT_142c4a930[];
// src: PDB 1.10.155 (SettingT<INISettingCollection>::pCollection)
extern SettingCollection* SettingT_pCollection;

extern void SettingT_InitCollection();            // SettingT<INISettingCollection>::InitCollection
extern void Setting_dtor(Setting* setting);  // Setting::~Setting

// src: PDB 1.10.155
// Workshop::`dynamic atexit destructor for 'uWorkshopBudgetDrawCount''
void Workshop_destroy_uWorkshopBudgetDrawCount()
{
    Workshop_uWorkshopBudgetDrawCount.__vftable = DAT_142c4a930;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&Workshop_uWorkshopBudgetDrawCount));
    Setting_dtor(reinterpret_cast<Setting*>(&Workshop_uWorkshopBudgetDrawCount));
}
}   // namespace f4m_142b60a80

// @f4 0x142b60ab0
// Workshop::`dynamic atexit destructor for 'uWorkshopBudgetTriangleCount''
namespace f4m_142b60ac0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uWorkshopBudgetTriangleCount:Workshop".
extern SettingT<INISettingCollection> Workshop_uWorkshopBudgetTriangleCount;

// Exit-time destructor of the INI setting "uWorkshopBudgetTriangleCount:Workshop".  src: STRING "uWorkshopBudgetTriangleCount:Workshop" (the setting's key)
void DestroyINISetting_uWorkshopBudgetTriangleCount_Workshop()
{
    Workshop_uWorkshopBudgetTriangleCount.~SettingT();
}
}   // namespace f4m_142b60ac0
