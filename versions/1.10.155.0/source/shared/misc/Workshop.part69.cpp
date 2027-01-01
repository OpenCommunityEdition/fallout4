#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"

// @f4 0x1401f6530
// Workshop::GetIsWireArt   workshop.cpp:14132
namespace f4m_1401f6540 {
extern void *DAT_1458df870;
// src: reasoned — dispatches an optional object's embedded observer interface.
bool DispatchOptionalObjectObserver(void *object) {
  if (object) {
    void *component = static_cast<uint8_t *>(object) + 0x70;
    typedef bool (*Dispatch)(void *, void *, uint32_t);
    Dispatch *methods = *static_cast<Dispatch **>(component);
    return methods[1](component, DAT_1458df870, 0);
  }
  return false;
}
}   // namespace f4m_1401f6540

// @f4 0x1401f6570
// Workshop::InitWorkshopItem   workshop.cpp:15105
namespace f4m_1401f6580 {
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void AddUnique(void* a, void* b);
extern "C" void* DAT_1458dfde8;
extern "C" char AllWorkshopsA;

struct Cls_1401f6580 {
    uint8_t unk00[0x50];
    void* vtable50;
};

extern "C" void Workshop_InitWorkshopItem(Cls_1401f6580* self)
{
    if (TESForm_IsCreated(self)) {
        return;
    }
    void* p = DAT_1458dfde8;
    if (p == nullptr) {
        return;
    }
    void* vt = self->vtable50;
    if (!reinterpret_cast<bool(__fastcall*)(void*, void*, uint32_t)>(reinterpret_cast<void**>(vt)[1])(&self->vtable50, p, 0)) {
        return;
    }
    uint8_t buf[8];
    void* r = TESObjectREFR_GetHandle(self, buf);
    AddUnique(&AllWorkshopsA, r);
}
}   // namespace f4m_1401f6580

// @f4 0x1401f65d0
// Workshop::QAllWorkshopsArray   workshop.cpp:15114
namespace f4m_1401f65e0 {
// src: reasoned name

extern unsigned char AllWorkshopsA[];

void* Workshop_QAllWorkshopsArray()
{
    return AllWorkshopsA;
}
}   // namespace f4m_1401f65e0

// @f4 0x1401f6710
// Workshop::AddStoredItem   workshop.cpp:9710
namespace f4m_1401f6720 {
void* AllocateDefaultAlignedBytes(size_t size);

struct ExtraEntry;
struct ExtraDataList;

// Component at 0x50 of a reference; slot 1 answers a keyword-style query.
class ReferenceQuery
{
public:
    virtual void Slot00();
    virtual bool Matches(void* key, void* context);
};

struct Reference
{
    uint8_t unk00[0x50];
    ReferenceQuery query;      // 0x50
    uint8_t unk58[0xa8];
    ExtraDataList* extraList;  // 0x100
};

struct CountedForm
{
    uint8_t unk00[0x14];
    uint32_t formID;  // 0x14
};

extern void* DAT_1458dfde8;

ExtraEntry* TESObjectREFR_GetExtraData(Reference* reference, uint8_t type);
ExtraEntry* Workshop_ExtraData_ctor(void* memory);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraEntry* entry);
void Workshop_ExtraData_AddDeletedItem(ExtraEntry* entry, uint32_t formID, uint32_t count);

// Records count (at least 1) of form in the reference's 0xbf extra data, creating the entry when missing.
void Workshop_AddStoredItem(Reference* reference, CountedForm* form, uint32_t count)
{
    if (reference && DAT_1458dfde8 && reference->query.Matches(DAT_1458dfde8, 0) && form) {
        ExtraEntry* entry = TESObjectREFR_GetExtraData(reference, 0xbf);
        if (!entry) {
            void* memory = AllocateDefaultAlignedBytes(0x58);
            entry = memory ? Workshop_ExtraData_ctor(memory) : 0;
            ExtraDataList_AddExtra(reference->extraList, entry);
        }
        Workshop_ExtraData_AddDeletedItem(entry, form->formID, count < 1 ? 1 : count);
    }
}
}   // namespace f4m_1401f6720

// @f4 0x1401f67d0
// Workshop::ExtraData::~ExtraData   workshop.cpp:16858
namespace f4m_1401f67e0 {
// addr: 0x1401f67e0
// src: reasoned teardown of an extra-data object through member destructors.

extern void ClearArray(void *p, bool b);
extern void ClearArray_2(void *p, bool b);
extern void BSTArrayBase_dtor(void *p);
extern void BSTArrayHeapAllocator_dtor(void *p);

struct ExtraDataRoot_1401f67e0 {};

class BSExtraData : public ExtraDataRoot_1401f67e0 {
public:
  virtual ~BSExtraData() {}
protected:
  void *next;
  uint16_t flags;
  uint8_t type;
};

struct ArrayStorage_1401f67e0 {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
  ~ArrayStorage_1401f67e0() {
    if (allocator.data) {
      allocator.Deallocate();
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
    BSTArrayHeapAllocator_dtor(&allocator);
  }
};

namespace Workshop {
class ExtraData final : public BSExtraData {
public:
  __forceinline ~ExtraData() throw() {
    ClearArray(&grids, true);
    ClearArray_2(&deleted, true);
  }
private:
  uint8_t pad18[8];
  ArrayStorage_1401f67e0 grids;
  ArrayStorage_1401f67e0 deleted;
};

}

void Workshop_ExtraData_dtor(Workshop::ExtraData *object) {
  object->Workshop::ExtraData::~ExtraData();
}
}   // namespace f4m_1401f67e0
