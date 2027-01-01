#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x142b56060
// `dynamic atexit destructor for 'iExteriorBufferSize''
namespace f4m_142b56070 {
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

// The INI setting "uExterior Cell Buffer:General".
extern SettingT<INISettingCollection> iExteriorBufferSize_f;

// Exit-time destructor of the INI setting "uExterior Cell Buffer:General".  src: STRING "uExterior Cell Buffer:General" (the setting's key)
void DestroyINISetting_uExterior_Cell_Buffer_General()
{
    iExteriorBufferSize_f.~SettingT();
}
}   // namespace f4m_142b56070

// @f4 0x142b56160
// `BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b56170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0a30;
void BSTEventSource_dtor(void *object);

void QInstance_10_destroy_instance() { BSTEventSource_dtor(&DAT_1458d0a30); }
}   // namespace f4m_142b56170

// @f4 0x142b566b0
// `LoadingStatusChanged::QEventSource'::`2'::`dynamic atexit destructor for 'src''
namespace f4m_142b566c0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1458d09a8;
extern ElementArray DAT_1458d0990;
extern ElementArray DAT_1458d0978;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void QEventSource_2_destroy_src() {
    DestroyArray(&DAT_1458d09a8);
    DestroyArray(&DAT_1458d0990);
    DestroyArray(&DAT_1458d0978);
}
}   // namespace f4m_142b566c0
