#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1404b0200
// BGSListForm::BGSListForm   bgslistform.cpp:38
namespace f4m_1404b0210 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1404b0210 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1404b0210() throw() {}
};

class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void TESForm_InitializeData(void* form) throw();

class BGSListForm : public TESForm_FUN_140151e30
{
public:
    BGSListForm();
    virtual ~BGSListForm();

    BSTArray_1404b0210<void*> ArrayOfForms;     // 0x20
    void* pScriptAddedTempFormA;                // 0x38
    uint32_t iScriptAddedFormCount;             // 0x40
};

// src: PC_PDB_2019 0x1404b0210
BGSListForm::BGSListForm()
{
    TESForm_InitializeData(this);
    iScriptAddedFormCount = 0;
    pScriptAddedTempFormA = 0;
    formType = 0x5e;
}
}   // namespace f4m_1404b0210

// @f4 0x1404b02c0
// BGSListForm::ClearData   bgslistform.cpp:57
namespace f4m_1404b02d0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1404b02d0
{
    explicit ScopedMemoryContext_1404b02d0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1404b02d0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* p, bool aligned) throw();
void BSTArrayBase_dtor(void* base) throw();
void BSTArrayHeapAllocator_dtor(void* allocator) throw();

class UIntArray_1404b02d0
{
public:
    ~UIntArray_1404b02d0() throw()
    {
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }

    void Clear() throw()
    {
        if (alloc.data)
        {
            alloc.Deallocate();
            base.size = 0;
        }
    }

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void ClearData();

    char pad08[0x20 - 8];
};

class BGSListForm : public TESForm
{
public:
    virtual void ClearData();

    UIntArray_1404b02d0 ArrayOfForms;           // 0x20
    UIntArray_1404b02d0* pScriptAddedTempFormA; // 0x38
    uint32_t iScriptAddedFormCount;             // 0x40
};

// src: PC_PDB_2019 0x1404b02d0
void BGSListForm::ClearData()
{
    ScopedMemoryContext_1404b02d0 scope(0x62);
    ArrayOfForms.Clear();
    UIntArray_1404b02d0* temp = pScriptAddedTempFormA;
    iScriptAddedFormCount = 0;
    if (temp)
    {
        temp->Clear();
        delete temp;
    }
    pScriptAddedTempFormA = 0;
}
}   // namespace f4m_1404b02d0

// @f4 0x1404b0640
// BGSListForm::InitItemImpl   bgslistform.cpp:117
namespace f4m_1404b0650 {
// src: modding community (TESForm layout)
class TESForm {
public:
    virtual void InitItemImpl();

    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int formID);
    void SetInitialized(bool initialized);
    bool IsInitialized() { return (formFlags >> 3) & 1; }

protected:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

// src: PC_PDB_2019 (iterator type)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : element(0) {}
    BSTArrayIterator(T* element) : element(element) {}

    template <class Array>
    BSTArrayIterator(Array& array, unsigned int endIndex)
    {
        if (!endIndex)
            element = 0;
        else
            element = array.GetData() + endIndex;
    }

    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return element != other.element; }
    T& operator*() const { return *element; }
    void operator++() { ++element; }

    T* element;
};

// src: PC_PDB_2019 0x1404b0650 (array type and allocator)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
};

// src: PC_PDB_2019 0x1404b0650
class BGSListForm : public TESForm {
public:
    virtual void InitItemImpl();

private:
    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<unsigned int, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;
};

// src: PC_PDB_2019 (scoped memory context)
class AutoMemContext {
public:
    explicit AutoMemContext(unsigned int context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    void Restore()
    {
        etMemContextS = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x1404b0650
void BGSListForm::InitItemImpl()
{
    unsigned int formID;
    AutoMemContext memoryContext(98);

    if (!IsInitialized()) {
        typedef BSTArrayIterator<TESForm*> FormIterator;
        FormIterator form(ArrayOfForms.size == 0 ? 0 : ArrayOfForms.GetData());
        FormIterator* current = &form;
        while (current && *current != FormIterator(ArrayOfForms, ArrayOfForms.size)) {
            formID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(*form));
            AddCompileIndex(formID, GetFile(-1));
            TESForm* resolvedForm = GetFormByNumericID(formID);
            if (resolvedForm) {
                *form = resolvedForm;
                ++form;
            } else {
                TESForm** items = ArrayOfForms.GetData();
                const unsigned int count = ArrayOfForms.size;
                const unsigned int index = static_cast<unsigned int>(form.element - items);
                if (count == 1) {
                    if (items) {
                        ArrayOfForms.size = 0;
                        form.element = 0;
                        continue;
                    }
                } else {
                    ArrayOfForms.MoveItems(items, index, index + 1, count - index - 1, sizeof(TESForm*));
                    --ArrayOfForms.size;
                }
                if (!ArrayOfForms.size) {
                    form.element = 0;
                    continue;
                }
                form.element = ArrayOfForms.GetData() + index;
            }
        }
        SetInitialized(true);
    }
    memoryContext.Restore();
}
}   // namespace f4m_1404b0650

// @f4 0x1404b07b0
// BGSListForm::GetItemIndex   bgslistform.cpp:151
namespace f4m_1404b07c0 {
template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    int Find(const T& item, unsigned int start = 0) const {
        int found = -1;
        for (unsigned int index = start; index < this->size && found == -1; ++index) {
            if (static_cast<T*>(this->data)[index] == item) {
                found = index;
            }
        }
        return found;
    }
};

class BGSListForm : public TESForm {
public:
    BSTArray<TESForm*> ArrayOfForms;
    BSTArray<unsigned int>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;

    int GetItemIndex(const TESForm* apForm) const;
};

// src: PC_PDB_2019 0x1404b07c0
int BGSListForm::GetItemIndex(const TESForm* apForm) const {
    unsigned int scriptCount = 0;
    int found = -1;
    int ret = -1;
    if (pScriptAddedTempFormA && apForm) {
        scriptCount = pScriptAddedTempFormA->size;
        const unsigned int formID = apForm->iFormID;
        found = pScriptAddedTempFormA->Find(formID);
    }
    if (found != -1) {
        ret = found;
    } else {
        TESForm* form = const_cast<TESForm*>(apForm);
        found = ArrayOfForms.Find(form);
        if (found != -1) {
            ret = found + scriptCount;
        }
    }
    return ret;
}
}   // namespace f4m_1404b07c0

// @f4 0x1404b0870
// BGSListForm::GetItemAtIndex   bgslistform.cpp:228
namespace f4m_1404b0880 {
struct TESForm;

extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

template <class T>
struct SimpleArray {
    uint32_t size() const { return base.size; }
    T operator[](uint32_t index) const { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The form list the target walks: its own form array, plus a pointer to the
// array of form IDs that scripts added later.
struct FormList {
    uint8_t header[0x20];
    SimpleArray<TESForm*> forms;
    SimpleArray<uint32_t>* addedIDs;
};

TESForm* BGSListForm_GetItemAtIndex(FormList* list, uint32_t index)
{
    TESForm* form = 0;
    uint32_t count = 0;
    if (list->addedIDs) {
        count = list->addedIDs->size();
        if (index < count) {
            form = TESForm_GetFormByNumericID((*list->addedIDs)[index]);
            if (form)
                return form;
        }
    }
    index -= count;
    if (index < list->forms.size())
        form = list->forms[index];
    return form;
}
}   // namespace f4m_1404b0880

// @f4 0x1404b08d0
// BGSListForm::GetItemAtIndex   bgslistform.cpp:221
namespace f4m_1404b08e0 {
struct TESForm;

extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

template <class T>
struct SimpleArray {
    uint32_t size() const { return base.size; }
    T operator[](uint32_t index) const { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The form list the target walks: its own form array, plus a pointer to the
// array of form IDs that scripts added later.
struct FormList {
    uint8_t header[0x20];
    SimpleArray<TESForm*> forms;
    SimpleArray<uint32_t>* addedIDs;
};

TESForm* BGSListForm_GetItemAtIndex_2(FormList* list, uint32_t index)
{
    TESForm* form = 0;
    uint32_t count = 0;
    if (list->addedIDs) {
        count = list->addedIDs->size();
        if (index < count) {
            form = TESForm_GetFormByNumericID((*list->addedIDs)[index]);
            if (form)
                return form;
        }
    }
    index -= count;
    if (index < list->forms.size())
        form = list->forms[index];
    return form;
}
}   // namespace f4m_1404b08e0

// @f4 0x1404b0930
// BGSListForm::GetItemAtFormListIndex   bgslistform.cpp:233
namespace f4m_1404b0940 {
// BGSListForm_GetItemAtFormListIndex: entry a_index of the pointer array at +0x20, or null when a_index is not below the count at +0x30.
// src: reasoned (name unknown)
struct Object_1404b0940 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void**   data;  // 20
    uint32_t capacity;  // 28
    uint32_t unk2C;  // 2C
    uint32_t count;  // 30

    void* BGSListForm_GetItemAtFormListIndex(uint32_t a_index);
};

void* Object_1404b0940::BGSListForm_GetItemAtFormListIndex(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_1404b0940

// @f4 0x1404b0950
// BGSListForm::ContainsOnlyType   bgslistform.cpp:244
namespace f4m_1404b0960 {
// BGSListForm::ContainsOnlyType
// src: PDB 1.10.155 0x1404b0960

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;   // +0x1a
};

// The form list's array of TESForm*: the engine's heap allocator block followed by its element count.
struct FormArray {
    bool empty() const { return base.size == 0; }
    TESForm** begin() const { return base.size == 0 ? 0 : static_cast<TESForm**>(allocator.data); }
    TESForm** end() const { return base.size == 0 ? 0 : static_cast<TESForm**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;   // data +0x00, capacity +0x08
    BSTArrayBase base;                 // size +0x10
};

class BGSListForm {
public:
    bool ContainsOnlyType(uint32_t type) const;

    uint8_t unk00[0x20];
    FormArray forms;                   // +0x20
};

bool BGSListForm::ContainsOnlyType(uint32_t type) const
{
    bool result = !forms.empty();
    for (TESForm* form : forms) {
        result = form->formType == type;
        if (!result)
            break;
    }
    return result;
}
}   // namespace f4m_1404b0960

// @f4 0x1404b09b0
// BGSListForm::QSizeOfArray   bgslistform.cpp:258
namespace f4m_1404b09c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404b09c0 {
    uint8_t unknown0[48];
    int value;
};

// Reads the value through argument 1.
int BGSListForm_QSizeOfArray(Owner_1404b09c0* p) { return p->value; }
}   // namespace f4m_1404b09c0

// @f4 0x1404b0c60
// BGSListForm::RemoveScriptAddedForm   bgslistform.cpp:316
namespace f4m_1404b0c70 {
// src: PC_PDB_2019 0x1404b0c70 (BGSListForm::RemoveScriptAddedForm, Shared/TESForms/Gameplay/BGSListForm.cpp)

// src: RTTI / CommonLibF4 (TESForm vtable: slot 13 AddChange)
class TESForm
{
public:
	virtual ~TESForm();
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
	virtual bool AddChange(uint32_t auiChangeFlags);

	uint32_t GetFormID() const { return iFormID; }

	void* pSourceFiles;      // 08
	uint32_t iFormFlags;     // 10
	uint32_t iFormID;        // 14
	uint16_t sInGameFormFlags; // 18
	uint8_t cFormType;       // 1A
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	uint32_t Find(const T& arItem, uint32_t auiStart = 0) const
	{
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = auiStart; i < this->size && uiIndex == (uint32_t)-1; ++i)
		{
			if (((T*)this->data)[i] == arItem)
				uiIndex = i;
		}
		return uiIndex;
	}

	void RemoveFast(uint32_t auiIndex, uint32_t auiCount);
};

class BGSListForm : public TESForm
{
public:
	enum
	{
		CHANGE_FORM_LIST_ADDED_FORM = 0x80000000,
	};

	void RemoveScriptAddedForm(TESForm* apAddedForm);

	BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;            // 20
	BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;  // 38
	uint32_t iScriptAddedFormCount;                                    // 40
};

void BGSListForm::RemoveScriptAddedForm(TESForm* apAddedForm)
{
	if (apAddedForm && iScriptAddedFormCount > 0)
	{
		uint32_t uiIndex;
		if (pScriptAddedTempFormA && (uiIndex = pScriptAddedTempFormA->Find(apAddedForm->GetFormID())) != (uint32_t)-1)
		{
			pScriptAddedTempFormA->RemoveFast(uiIndex, 1);
		}
		else
		{
			uiIndex = ArrayOfForms.Find(apAddedForm, ArrayOfForms.size - iScriptAddedFormCount);
			if (uiIndex == (uint32_t)-1)
				return;
			ArrayOfForms.RemoveFast(uiIndex, 1);
		}
		--iScriptAddedFormCount;
		AddChange(CHANGE_FORM_LIST_ADDED_FORM);
	}
}
}   // namespace f4m_1404b0c70

// @f4 0x1404b0d40
// BGSListForm::SaveGame   bgslistform.cpp:351
namespace f4m_1404b0d50 {
// addr: 0x1404b0d50
// src: public symbol (BGSListForm::SaveGame), PC_PDB_2019 0x1404b0d50

struct TESForm_1404b0d50;

#pragma pack(push, 1)
struct BGSSaveFormBuffer_1404b0d50
{
    void* vtbl;                     // 0x00
    uint8_t* Buffer;                // 0x08
    uint32_t iBufferSize;           // 0x10
    uint32_t iBufferPosition;       // 0x14
    char pad18[3];
    uint32_t flags;                 // 0x1b
};
#pragma pack(pop)

template <class T>
struct BSTArray_1404b0d50 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct BGSListForm_1404b0d50
{
    char pad00[0x20];
    BSTArray_1404b0d50<TESForm_1404b0d50*> ArrayOfForms;        // 0x20
    BSTArray_1404b0d50<uint32_t>* pScriptAddedTempFormA;        // 0x38
    uint32_t iScriptAddedFormCount;                             // 0x40
};

void TESForm_SaveGame(BGSListForm_1404b0d50* form, BGSSaveFormBuffer_1404b0d50* apSaveGameBuffer);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer_1404b0d50* buffer, uint32_t aiNewSize);
void BGSSaveGameBuffer_SaveFormID(BGSSaveFormBuffer_1404b0d50* buffer, uint32_t aiFormID, uint32_t aiMetaData);
void BGSSaveGameBuffer_SaveFormID_2(BGSSaveFormBuffer_1404b0d50* buffer, const TESForm_1404b0d50* apForm, uint32_t aiMetaData);

void BGSListForm_SaveGame(BGSListForm_1404b0d50* form, BGSSaveFormBuffer_1404b0d50* apSaveGameBuffer)
{
    TESForm_SaveGame(form, apSaveGameBuffer);
    if (apSaveGameBuffer->flags & 0x80000000)
    {
        uint32_t value = form->iScriptAddedFormCount;
        uint32_t newPosition = apSaveGameBuffer->iBufferPosition + sizeof(uint32_t);
        if (newPosition > apSaveGameBuffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
        memcpy(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition, &value, sizeof(uint32_t));
        apSaveGameBuffer->iBufferPosition = newPosition;
        uint32_t remaining = form->iScriptAddedFormCount;
        if (form->pScriptAddedTempFormA)
        {
            BSTArray_1404b0d50<uint32_t>* temp = form->pScriptAddedTempFormA;
            BSTArrayBase* base = temp;
            uint32_t count = base->size;
            uint32_t* it = 0;
            if (temp->size)
                it = (uint32_t*)temp->data;
            uint32_t* end = 0;
            uint32_t n = temp->size;
            if (n)
                end = &((uint32_t*)temp->data)[n];
            for (; it != end; ++it)
                BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, *it, 0);
            remaining -= count;
        }
        for (uint32_t i = form->ArrayOfForms.size - remaining; i < form->ArrayOfForms.size; ++i)
            BGSSaveGameBuffer_SaveFormID_2(apSaveGameBuffer, ((TESForm_1404b0d50**)form->ArrayOfForms.data)[i], 0);
    }
}
}   // namespace f4m_1404b0d50

// @f4 0x1404b0e30
// BGSListForm::LoadGame   bgslistform.cpp:385
namespace f4m_1404b0e40 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// The change flags of a saved form.  src: PC_PDB_2019 BGSChangeFlags
struct BGSChangeFlags {
    uint32_t iFlags;
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer, f4decomp_symbols.json (BGSLoadGameBuffer methods)
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();

    bool LoadFormID(uint32_t& auiFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);

    void* BufferData;
    void* BufferHeap;
    uint32_t BufferCapacity;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class TESForm;

// What is known about the form being read.  src: PC_PDB_2019 BGSLoadFormData
struct BGSLoadFormData {
    uint32_t iFormID;
    uint32_t uiDataSize;
    uint32_t uiUncompressedSize;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    uint16_t usFlags;
    uint8_t FormInfo;
    uint8_t cVersion;
};

// The save game data of one form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

// The base of every form.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (TESForm methods)
class TESForm {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void* Unk198();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    bool IsCreated() const;

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404b0e40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<unsigned int> on the heap allocator.
struct Unknown1404b0e40IdArray {
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    Unknown1404b0e40IdArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void Add(const uint32_t& item)
    {
        Unknown1404b0e40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<TESForm*> on the heap allocator.
struct Unknown1404b0e40FormArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A list of forms.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void RemoveAllScriptAddedForms();
    void AddScriptAddedForm(TESForm* apForm);

    Unknown1404b0e40FormArray ArrayOfForms;
    Unknown1404b0e40IdArray* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

// Reads the forms scripts added to the list; forms that cannot be resolved yet are kept by id.
// src: PC_PDB_2019 0x1404b0e40
void BGSListForm::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->iChangeFlags.iFlags & 0x80000000) {
        if (iScriptAddedFormCount) {
            RemoveAllScriptAddedForms();
        }
        uint32_t iscriptAddedFormCount = 0;
        apLoadGameBuffer->LoadDataEndian(&iscriptAddedFormCount, 4, 4);
        for (uint32_t i = 0; i < iscriptAddedFormCount; ++i) {
            uint32_t uiformID = 0;
            apLoadGameBuffer->LoadFormID(uiformID);
            TESForm* form = TESForm::GetFormByNumericID(uiformID);
            if (form && !form->Unk198() && !form->IsCreated()) {
                AddScriptAddedForm(form);
            } else {
                if (!pScriptAddedTempFormA) {
                    pScriptAddedTempFormA = new Unknown1404b0e40IdArray;
                }
                pScriptAddedTempFormA->Add(uiformID);
                ++iScriptAddedFormCount;
            }
        }
    }
}
}   // namespace f4m_1404b0e40

// @f4 0x1404b0fe0
// BGSListForm::Revert   bgslistform.cpp:418
namespace f4m_1404b0ff0 {
// Reverts the form list as any form; when the added-form change is reverted, the forms added in game are cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer); the two change-flag fields are named in our own words
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x40];
    uint32_t changeFlags;           // 040: the changes this load restores
    uint32_t revertedChangeFlags;   // 044: the changes a revert undoes
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void TESForm_Revert(BGSLoadFormBuffer* buffer);   // TESForm's Revert (src: CommonLibF4 TESForms.h)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSListForm); the change type after CommonLibF4 TESForms.h
class BGSListForm : public TESForm
{
public:
    enum
    {
        kFormListAddedForm = 1u << 31   // CHANGE_TYPE
    };

    void BGSListForm_Revert(BGSLoadFormBuffer* buffer);   // Revert
    void BGSListForm_RemoveAllScriptAddedForms();   // clears the forms added in game
};

void BGSListForm::BGSListForm_Revert(BGSLoadFormBuffer* buffer)
{
    TESForm::TESForm_Revert(buffer);
    if (buffer->revertedChangeFlags & kFormListAddedForm)
        BGSListForm_RemoveAllScriptAddedForms();
}
}   // namespace f4m_1404b0ff0

// @f4 0x1404b1020
// BGSListForm::FindItemAtIndex   bgslistform.cpp:188
namespace f4m_1404b1030 {
struct TESForm;

extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

template <class T>
struct SimpleArray {
    uint32_t size() const { return base.size; }
    T operator[](uint32_t index) const { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The form list the target walks: its own form array, plus a pointer to the
// array of form IDs that scripts added later.
struct FormList {
    uint8_t header[0x20];
    SimpleArray<TESForm*> forms;
    SimpleArray<uint32_t>* addedIDs;
};

TESForm* BGSListForm_FindItemAtIndex(FormList* list, uint32_t index)
{
    TESForm* form = 0;
    uint32_t count = 0;
    if (list->addedIDs) {
        count = list->addedIDs->size();
        if (index < count) {
            form = TESForm_GetFormByNumericID((*list->addedIDs)[index]);
            if (form)
                return form;
        }
    }
    index -= count;
    if (index < list->forms.size())
        form = list->forms[index];
    return form;
}
}   // namespace f4m_1404b1030

// @f4 0x1404b1090
// <lambda_ececaa8ceb7bddf536e27f9b2358c51b>::operator()   bgslistform.cpp:124
namespace f4m_1404b10a0 {
struct SaveReader;
struct Form;

struct LoadContext
{
    SaveReader* reader;
};

union FormReference
{
    uint32_t formId;
    Form* form;
};

void* TESForm_GetFile(SaveReader* reader, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, void* mapping);
Form* TESForm_GetFormByNumericID(uint32_t formId);

int lambda_ececaa8c_op_call(LoadContext* context, FormReference* reference, bool* missing)
{
    uint32_t formId = reference->formId;
    void* mapping = TESForm_GetFile(context->reader, -1);
    TESForm_AddCompileIndex(&formId, mapping);
    Form* form = TESForm_GetFormByNumericID(formId);
    if (form)
        reference->form = form;
    else
        *missing = true;
    return 1;
}
}   // namespace f4m_1404b10a0

// @f4 0x1404b1100
// BSTArray<TESForm *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_ececaa8ceb7bddf536e27f9b2358c51b> >   bstarray.h:614
namespace f4m_1404b1110 {
extern "C" {
void* __fastcall TESForm_GetFile(void* form, int idx);
void __fastcall TESForm_AddCompileIndex(uint32_t* id, void* file);
void* __fastcall TESForm_GetFormByNumericID(uint32_t id);
}

struct CtxPair {
    void* p00;
    void* p08;
};
struct RemovableArr : public BSTArrayHeapAllocator, public BSTArrayBase {
    __forceinline uint64_t* Data() const { return static_cast<uint64_t*>(data); }
    __forceinline uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) { count = remain; }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) { return 0; }
        return Data() + idx;
    }
    __forceinline uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) { size = 0; return 0; }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) { return 0; }
        return Data() + idx;
    }
    // src: PC_PDB_2019 0x1404b1110
    void BSTArray_ConditionalRemove(CtxPair* ctx, bool fastRemove);
};

struct LocalEndIter {
    uint64_t* ptr;
    __forceinline LocalEndIter(const RemovableArr* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    __forceinline ~LocalEndIter() {}
};

void RemovableArr::BSTArray_ConditionalRemove(CtxPair* ctx, bool fastRemove) {
    uint64_t* it;
    if (size == 0) { it = 0; } else { it = Data(); }
    int result = 1;
    while (it != LocalEndIter(this).ptr && result == 1) {
        uint32_t id = static_cast<uint32_t>(*it);
        void* f = TESForm_GetFile(ctx->p00, -1);
        TESForm_AddCompileIndex(&id, f);
        void* form = TESForm_GetFormByNumericID(id);
        if (form) {
            *it = reinterpret_cast<uint64_t>(form);
            ++it;
        } else {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            it = fastRemove ? RemoveFastAt(idx) : RemoveOrderedAt(idx);
        }
    }
}
}   // namespace f4m_1404b1110

// @f4 0x1404b1270
// Find<TESForm *,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:215
namespace f4m_1404b1280 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1404b1280

// @f4 0x1404b12c0
// ConcreteFormFactory<BGSListForm,94>::ConcreteFormFactory<BGSListForm,94>   tesform.h:206
namespace f4m_1404b12d0 {
class TESForm;
class BGSListForm;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSListForm, 94>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(94, this);
}
}   // namespace f4m_1404b12d0

// @f4 0x1404b12f0
// ConcreteObjectFormFactory<BGSListForm,94,38,4>::ConcreteObjectFormFactory<BGSListForm,94,38,4>   tesform.h:231
namespace f4m_1404b1300 {
// Constructor of the BGSListForm object factory: records the factory's name and registers it for form type 0x5E.

class BGSListForm;  // src: RTTI
class IFormFactory;

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory* a_factory);

class IFormFactory  // src: RTTI
{
public:
	IFormFactory(const char* a_name) :
		name(a_name)
	{
	}

	virtual void* Create();

	const char* name;  // 08
};

template <class T, int FORM_TYPE>
class ConcreteFormFactory : public IFormFactory  // src: RTTI
{
public:
	ConcreteFormFactory(const char* a_name) :
		IFormFactory(a_name)
	{
		IFormFactory_RegisterFormFactory((uint8_t)FORM_TYPE, this);
	}

	virtual void* Create();
};

template <class T, int FORM_TYPE, int UNK1, int UNK2>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>  // src: RTTI
{
public:
	ConcreteObjectFormFactory(const char* a_name) :
		ConcreteFormFactory<T, FORM_TYPE>(a_name)
	{
	}

	virtual void* Create();
};

template ConcreteObjectFormFactory<BGSListForm, 0x5E, 0x26, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404b1300

// @f4 0x1404b1330
// ConcreteFormFactory<BGSListForm,94>::~ConcreteFormFactory<BGSListForm,94>   tesform.h:207
namespace f4m_1404b1340 {
class TESForm;
class BGSListForm;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSListForm, 94>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(94);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404b1340

// @f4 0x1404b1390
// BSTArray<unsigned int,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1404b13a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b13a0

// @f4 0x1404b1410
// ConcreteFormFactory<BGSListForm,94>::`scalar deleting destructor'
namespace f4m_1404b1420 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSListForm (form type 0x5e).
struct BGSListFormFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c8fdd8; // ConcreteFormFactory<BGSListForm, 94> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSListFormFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSListForm,94> (scalar deleting destructor)
BGSListFormFormFactory* BGSListFormFormFactory_DeletingDestructor(BGSListFormFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c8fdd8;
    IFormFactory_UnregisterFormFactory(0x5e);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404b1420

// @f4 0x1404b1480
// ConcreteObjectFormFactory<BGSListForm,94,38,4>::`scalar deleting destructor'
namespace f4m_1404b1490 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c8fdd8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSListForm; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSListForm(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c8fdd8;
    IFormFactory_UnregisterFormFactory(94);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b1490

// @f4 0x1404b14f0
// BGSListForm::`scalar deleting destructor'
namespace f4m_1404b1500 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

struct Array_1404b1500
{
    // Destructor body: frees the storage.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

// src: RTTI
class TESForm
{
public:
    TESForm() {}
    virtual ~TESForm() {}

    uint8_t unk08[0x18];
};

void TESForm_dtor(TESForm* form); // TESForm destructor

// src: RTTI
class BGSListForm : public TESForm
{
public:
    BGSListForm() {}
    virtual ~BGSListForm() {}

    BGSListForm* BGSListForm_scalar_deleting_destructor(uint32_t flags);
    void         BGSListForm_ClearData(); // empties the list

    Array_1404b1500 forms; // 0x20
};

// Deleting destructor: empties the list, frees the array, runs the form destructor and frees the list when bit 0 is set.
BGSListForm* BGSListForm::BGSListForm_scalar_deleting_destructor(uint32_t flags)
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->BGSListForm::BGSListForm();
    BGSListForm_ClearData();
    forms.Destroy();
    TESForm_dtor(this);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1404b1500

// @f4 0x1404b1640
// ConcreteFormFactory<BGSListForm,94>::GetFormID   tesform.h:219
namespace f4m_1404b1650 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSListForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSListFormFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5e);
}
}   // namespace f4m_1404b1650

// @f4 0x1404b1650
// ConcreteFormFactory<BGSListForm,94>::GetFormName   tesform.h:215
namespace f4m_1404b1660 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b1660

// @f4 0x1404b1660
// ConcreteObjectFormFactory<BGSListForm,94,38,4>::GetObjectCategory   tesform.h:235
namespace f4m_1404b1670 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSListForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSListFormFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404b1670

// @f4 0x1404b1670
// ConcreteObjectFormFactory<BGSListForm,94,38,4>::GetObjectName   tesform.h:233
namespace f4m_1404b1680 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b1680

// @f4 0x1404b1680
// ConcreteObjectFormFactory<BGSListForm,94,38,4>::GetObjectType   tesform.h:234
namespace f4m_1404b1690 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSListForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSListFormFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x26);
}
}   // namespace f4m_1404b1690

// @f4 0x1429cfe00
// `anonymous namespace'::`dynamic initializer for 'sFormListFactory''   bgslistform.cpp:31
namespace f4m_1429cfe10 {
extern void* sFormListFactory_f;
extern void* DAT_142c8fe28[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sFormListFactory();
int atexit_f(void (*apFunc)());

void init_sFormListFactory()
{
	IFormFactory_RegisterFormFactory(0x5e, &sFormListFactory_f);
	sFormListFactory_f = DAT_142c8fe28;
	atexit_f(destroy_sFormListFactory);
}
}   // namespace f4m_1429cfe10
