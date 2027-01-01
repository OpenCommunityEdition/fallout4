#include "f4_common.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140294590
// TESRegionObject::AddToSaveArray   tesregionobject.cpp:203
namespace f4m_1402945a0 {
// src: PC_PDB_2019 0x1402945a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void TESRegionObject_AddToSaveArray(uint8_t*, uint8_t*, int32_t);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void memcpy_f(uint8_t*, uint64_t, int64_t);

struct Slot52 {
    uint8_t b[52];
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
};

void TESRegionObject_AddToSaveArray(uint8_t* self, uint8_t* a1, int32_t a2)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint32_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint32_t t3;
    int32_t t4;
    uint64_t t5;
    if (((uint64_t)a1 != (uint64_t)0)) {
        if ((*(uint32_t*)(a1 + 0x8) == *(uint32_t*)(a1 + 0xc))) {
            *(uint32_t*)(a1 + 0x10) = (*(uint32_t*)(a1 + 0x10) + 1);
            t0 = *(uint32_t*)(a1 + 0x10);
            t1 = *(uint64_t*)(a1);
            *(uint32_t*)(a1 + 0x8) = ((t0 + 1) << (uint8_t)0x8);
            r2 = (uint8_t*)new Slot52[((t0 + 1) << (uint8_t)0x8)];
            t3 = *(uint32_t*)(a1 + 0xc);
            *(uint64_t*)(a1) = (uint64_t)r2;
            memcpy_f(r2, t1, ((int64_t)t3 * (int64_t)0x34));
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t1, false);
        }
        t4 = *(int32_t*)(a1 + 0xc);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x4) = (uint16_t)a2;
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1))) = *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x14);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x8) = *(uint32_t*)(self + 0x10);
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0xc) = (uint8_t)*(uint8_t*)(self + 0x14);
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0xd) = (uint8_t)*(uint8_t*)(self + 0x15);
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0xe) = (uint8_t)*(uint8_t*)(self + 0x16);
        *(uint8_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0xf) = (uint8_t)*(uint8_t*)(self + 0x17);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x10) = (uint16_t)*(uint16_t*)(self + 0x18);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x12) = (uint16_t)*(uint16_t*)(self + 0x1a);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x14) = *(uint32_t*)(self + 0x1c);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x18) = *(uint32_t*)(self + 0x20);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x1c) = *(uint32_t*)(self + 0x24);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x20) = *(uint32_t*)(self + 0x28);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x24) = *(uint32_t*)(self + 0x2c);
        *(uint32_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x30) = *(uint32_t*)(self + 0x38);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x28) = (uint16_t)*(uint16_t*)(self + 0x30);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x2a) = (uint16_t)*(uint16_t*)(self + 0x32);
        *(uint16_t*)(((uint8_t*)(uint8_t*)((int64_t)t4 * (int64_t)0x34) + *(uint64_t*)(a1)) + 0x2c) = (uint16_t)*(uint16_t*)(self + 0x34);
        *(uint32_t*)(a1 + 0xc) = (*(uint32_t*)(a1 + 0xc) + 1);
        t5 = *(uint64_t*)(self + 0x40);
        if ((t5 != (uint64_t)0)) {
            if (((t5 + (uint64_t)8) != (uint64_t)0)) {
                v0 = (t5 + (uint64_t)8);
                do {
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0) != (uint64_t)0)) {
                        TESRegionObject_AddToSaveArray((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v0), a1, (int32_t)t4);
                    }
                    v0 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x8);
                } while ((v0 != (uint64_t)0));
                v1 = v0;
            } else {
                v1 = (t5 + (uint64_t)8);
            }
            v2 = v1;
        } else {
            v2 = (uint64_t)0;
        }
    }
}
}   // namespace f4m_1402945a0

// @f4 0x140294bf0
// TESRegionObject::TESRegionObject   tesregionobject.cpp:165
namespace f4m_140294c00 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
	unsigned short u18;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned short u30;
	unsigned short u32;
	unsigned short u34;
	char pad36[0x2];
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
	unsigned short u18;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned short u30;
	unsigned short u32;
	unsigned short u34;
	char pad36[0x2];
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

extern void* DAT_142c6a470[];
unsigned __int64 TESRegionObjectList_Copy(unsigned __int64, unsigned int);

Object* TESRegionObject_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->pVtable = DAT_142c6a470;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned char)apArg1->u14;
	apThis->u15 = (unsigned char)apArg1->u15;
	apThis->u16 = (unsigned char)apArg1->u16;
	apThis->u18 = (unsigned short)apArg1->u18;
	apThis->u1a = (unsigned short)apArg1->u1a;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u17 = (unsigned char)apArg1->u17;
	apThis->u38 = apArg1->u38;
	apThis->u30 = (unsigned short)apArg1->u30;
	apThis->u32 = (unsigned short)apArg1->u32;
	apThis->u34 = (unsigned short)apArg1->u34;
	unsigned short v0 = apArg1->u34;
	unsigned __int64 r0 = TESRegionObjectList_Copy(apArg1->u40, 0);
	apThis->u40 = r0;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace f4m_140294c00

// @f4 0x140294cb0
// TESRegionObject::~TESRegionObject   tesregionobject.cpp:193
namespace f4m_140294cc0 {
extern "C" void* DAT_142c6a470;
extern "C" void* DAT_142c6a3b0;

struct TESRegionObject_140294cc0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" void TESRegionObject_dtor(TESRegionObject_140294cc0* self)
{
    self->vtable = &DAT_142c6a470;
    void* p = self->unk40;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
    }
    self->vtable = &DAT_142c6a3b0;
}
}   // namespace f4m_140294cc0

// @f4 0x140294d30
// TESRegionObject::SetCluster   tesregionobject.cpp:276
namespace f4m_140294d40 {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetCluster(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) > 0x64)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x14);
        if (!(static_cast<uint8_t>(arg2) == value1)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x14) = static_cast<uint8_t>(arg2);
            TESRegionObject_ConstrainData();
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140294d40

// @f4 0x140294d60
// TESRegionObject::SetMinSlopeDegrees   tesregionobject.cpp:291
namespace f4m_140294d70 {
// src: PC_PDB_2019 0x140294d70
// Shared/Regions/TESRegionObject.cpp

class TESForm;
class TESRegionObject;
class TESRegionObjectList;

class TESRegionObjectBase
{
public:
    virtual ~TESRegionObjectBase();
};

class TESRegionObjectList
{
public:
    virtual ~TESRegionObjectList();

    BSSimpleList<TESRegionObject*> m_list; // 0x08
    bool m_bCopyObjects;                   // 0x18
    uint32_t m_uiUnk1C;                    // 0x1C
};

class TESRegionObject : public TESRegionObjectBase
{
public:
    struct REGION_OBJECT_DATA
    {
        uint32_t unk10;     // 0x10
        uint8_t unk14;      // 0x14
        uint8_t ucMinSlope; // 0x15
        uint8_t ucMaxSlope; // 0x16
        uint8_t unk17;      // 0x17
        uint32_t unk18;     // 0x18
        uint32_t unk1C;     // 0x1C
        uint64_t unk20;     // 0x20
        uint64_t unk28;     // 0x28
        uint64_t unk30;     // 0x30
        uint64_t unk38;     // 0x38
    };

    bool SetMinSlopeDegrees(unsigned char acMinSlopeDegrees);
    void ConstrainData();

    TESForm* pForm;                  // 0x08
    REGION_OBJECT_DATA Data;         // 0x10
    TESRegionObjectList* pChildren;  // 0x40
    TESRegionObject* pParent;        // 0x48
};

bool TESRegionObject::SetMinSlopeDegrees(unsigned char acMinSlopeDegrees)
{
    TESRegionObject* pParentObject = pParent;

    if (pParentObject)
        acMinSlopeDegrees = pParentObject->Data.ucMinSlope > acMinSlopeDegrees
                                ? pParentObject->Data.ucMinSlope
                                : acMinSlopeDegrees;

    if (acMinSlopeDegrees > 90 ||
        acMinSlopeDegrees > Data.ucMaxSlope ||
        acMinSlopeDegrees == Data.ucMinSlope)
    {
        return false;
    }

    Data.ucMinSlope = acMinSlopeDegrees;

    TESRegionObjectList* pList = pChildren;
    BSSimpleList<TESRegionObject*>* pNode = pList ? &pList->m_list : 0;

    if (pParentObject)
    {
        if (Data.ucMinSlope < pParentObject->Data.ucMinSlope)
            Data.ucMinSlope = pParentObject->Data.ucMinSlope;
        if (Data.ucMaxSlope > pParentObject->Data.ucMaxSlope)
            Data.ucMaxSlope = pParentObject->Data.ucMaxSlope;
    }

    for (; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        pNode->m_item->ConstrainData();
    }

    return true;
}
}   // namespace f4m_140294d70

// @f4 0x140294e00
// TESRegionObject::SetMaxSlopeDegrees   tesregionobject.cpp:312
namespace f4m_140294e10 {
struct RangeNode;

struct RangeLink
{
    RangeNode* child;
    RangeLink* next;
};

struct RangeChildren
{
    void* owner;
    RangeLink first;
};

struct RangeNode
{
    const void* vtable;
    void* owner;
    uint32_t flags;
    uint8_t value;
    uint8_t lowerLimit;
    uint8_t upperLimit;
    void* payload;
    void* metadata;
    RangeNode* previous;
    RangeNode* next;
    void* context;
    RangeChildren* children;
    RangeNode* parent;
};

void TESRegionObject_ConstrainData(RangeNode* node);

bool TESRegionObject_SetMaxSlopeDegrees(RangeNode* node, uint8_t upperLimit)
{
    const RangeNode* parent = node->parent;
    if (parent)
    {
        upperLimit = parent->upperLimit < upperLimit ? parent->upperLimit : upperLimit;
    }
    if (upperLimit > 90 || upperLimit < node->lowerLimit || upperLimit == node->upperLimit)
    {
        return false;
    }

    node->upperLimit = upperLimit;
    RangeLink* link = node->children ? &node->children->first : nullptr;
    if (parent)
    {
        if (node->lowerLimit < parent->lowerLimit)
        {
            node->lowerLimit = parent->lowerLimit;
        }
        if (node->upperLimit > parent->upperLimit)
        {
            node->upperLimit = parent->upperLimit;
        }
    }
    while (link && link->child)
    {
        TESRegionObject_ConstrainData(link->child);
        link = link->next;
    }
    return true;
}
}   // namespace f4m_140294e10

// @f4 0x140294ea0
// TESRegionObject::SetParentRadius   tesregionobject.cpp:333
namespace f4m_140294eb0 {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetParentRadius(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x1a);
    if (!(static_cast<uint16_t>(arg2) < value1)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x18);
        if (!(static_cast<uint16_t>(arg2) == value2)) {
            *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(arg2);
            TESRegionObject_ConstrainData();
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140294eb0

// @f4 0x140294ed0
// TESRegionObject::SetGenerateNearRadius   tesregionobject.cpp:348
namespace f4m_140294ee0 {
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetGenerateNearRadius(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x1a);
    if (!(static_cast<uint16_t>(arg2) == value1)) {
        *reinterpret_cast<uint16_t*>(arg1 + 0x1a) = static_cast<uint16_t>(arg2);
        TESRegionObject_ConstrainData();
        return 1;
    }
    return 0;
}
}   // namespace f4m_140294ee0

// @f4 0x140295130
// TESRegionObject::ConstrainData   tesregionobject.cpp:492
namespace f4m_140295140 {
struct Unk295140;

struct Unk295140Node {
    Unk295140* child;
    Unk295140Node* next;
};

struct Unk295140 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    Unk295140* unk48;
};

void TESRegionObject_ConstrainData(Unk295140* self)
{
    Unk295140Node* node = (Unk295140Node*)self->unk40;
    if (node) {
        node = (Unk295140Node*)((char*)node + 8);
    }

    Unk295140* source = self->unk48;
    if (source) {
        if (self->unk15 < source->unk15) {
            self->unk15 = source->unk15;
        }
        if (self->unk16 > source->unk16) {
            self->unk16 = source->unk16;
        }
    }

    if (node) {
        do {
            Unk295140* child = node->child;
            if (!child) {
                break;
            }
            TESRegionObject_ConstrainData(child);
            node = node->next;
        } while (node);
    }
}
}   // namespace f4m_140295140

// @f4 0x140295540
// TESRegionObject::ValidObject   tesregionobject.cpp:679
namespace f4m_140295550 {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw();
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString path;     // 0x08
    char pad10[0x30 - 0x10];
};

class TESForm : public BaseFormComponent
{
public:
    char pad08[8];
    uint32_t iFormFlags;    // 0x10
    uint32_t iFormID;       // 0x14
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    uint16_t sInGameFormFlags;
    uint8_t cFormType;      // 0x1a
};

class TESBoundObject : public TESForm
{
public:
    char pad20[0x10];
};

class TESRegionObject
{
public:
    enum REGION_OBJECT_VALID
    {
        VALID = 0,
        NULL_FORM = 1,
        DELETED = 2,
        NOT_BOUND_OBJECT = 5,
        NO_MODEL = 6,
        EMPTY_MODEL = 7
    };

    static REGION_OBJECT_VALID ValidObject(TESForm* apForm);
};

// src: PC_PDB_2019 0x140295550
TESRegionObject::REGION_OBJECT_VALID TESRegionObject::ValidObject(TESForm* apForm)
{
    if (!apForm)
        return NULL_FORM;
    if (apForm->IsDeleted())
        return DELETED;
    if (apForm->cFormType != 0x17) {
        if (!dynamic_cast<TESBoundObject*>(apForm))
            return NOT_BOUND_OBJECT;
        TESModel* model = dynamic_cast<TESModel*>(apForm);
        if (!model) {
            if (apForm->cFormType != 0x12)
                return NO_MODEL;
        } else if (apForm->cFormType != 0x12) {
            if (!model->path.QLength())
                return EMPTY_MODEL;
        }
    }
    return VALID;
}
}   // namespace f4m_140295550

// @f4 0x140295680
// TESRegionObject::GetTextForWaterState   tesregionobject.cpp:724
namespace f4m_140295690 {
class DynamicMemoryManagementPol;

template <class CharT, int MaxSize, class Alloc>
class BSStringT {
public:
    bool Set(const CharT* str, size_t maxLen);
};

extern const char DAT_142c4bb83[];

bool TESRegionObject_GetTextForWaterState(int mode, BSStringT<char, -1, DynamicMemoryManagementPol>& out) {
    switch (mode) {
    case 0:
        return out.Set("Above - At Least", 0);
    case 1:
        return out.Set("Above - At Most", 0);
    case 2:
        return out.Set("Below - At Least", 0);
    case 3:
        return out.Set("Below - At Most", 0);
    case 4:
        return out.Set("Either - At Least", 0);
    case 5:
        return out.Set("Either - At Most", 0);
    case 6:
        return out.Set("Either - At Most Above", 0);
    case 7:
        return out.Set("Either - At Most Below", 0);
    default:
        return out.Set(DAT_142c4bb83, 0);
    }
}
}   // namespace f4m_140295690

// @f4 0x140295770
// <lambda_336fdb56572f462edfc1bc46eda68744>::<lambda_336fdb56572f462edfc1bc46eda68744>   bsqueuedresourcecollection.h:216
namespace f4m_140295780 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_336fdb56_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140295780

// @f4 0x140295780
// <lambda_336fdb56572f462edfc1bc46eda68744>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140295790 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_336fdb56_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140295790

// @f4 0x140295810
// <lambda_b9dde23cbf1271835bfebf3d588294e3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140295820 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b9dde23c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140295820

// @f4 0x140295830
// <lambda_b9dde23cbf1271835bfebf3d588294e3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140295840 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b9dde23c(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140295840

// @f4 0x140295860
// TESRegionObject::`scalar deleting destructor'
namespace f4m_140295870 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c6a470;
extern "C" void* DAT_142c6a3b0;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct TESRegionObject_140295870 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" TESRegionObject_140295870* TESRegionObject_scalar_deleting_destructor(TESRegionObject_140295870* self, int flags)
{
    self->vtable = &DAT_142c6a470;
    void* p = self->unk40;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Dtor)(void*, int);
        reinterpret_cast<Dtor>(vt[0])(p, 1);
    }
    self->vtable = &DAT_142c6a3b0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140295870

// @f4 0x140295930
// TESRegionObject::GetID   tesregionobject.h:173
namespace f4m_140295940 {
class TESRegionObject {
public:
    uint32_t TESRegionObject_GetID() const;
};

uint32_t TESRegionObject::TESRegionObject_GetID() const
{
    return 0;
}
}   // namespace f4m_140295940

// @f4 0x140295940
// BSSimpleList<TESRegionObject *>::GetItem   bssimplelist.inl:80
namespace f4m_140295950 {
// Returns the object it is given, unchanged.
void* BSSimpleList_GetItem(void* object)
{
    return object;
}
}   // namespace f4m_140295950

// @f4 0x140295950
// TESRegionObject::GetMaxSlopeDegrees   tesregionobject.h:186
namespace f4m_140295960 {
struct ByteField {
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    uint32_t unk10;   // 0x10
    uint16_t unk14;   // 0x14
    uint8_t byte16;   // 0x16
};

uint8_t TESRegionObject_GetMaxSlopeDegrees(ByteField* self)
{
    return self->byte16;
}
}   // namespace f4m_140295960

// @f4 0x140295960
// TESRegionObject::GetMaximumZ   tesregionobject.h:196
namespace f4m_140295970 {
// The object this getter reads: a float at +0x20.
struct FloatValueAt20_140295970
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    float value;    // 20
};

float TESRegionObject_GetMaximumZ(FloatValueAt20_140295970* object)
{
    return object->value;
}
}   // namespace f4m_140295970

// @f4 0x140295970
// TESRegionObject::GetMinSlopeDegrees   tesregionobject.h:184
namespace f4m_140295980 {
struct Object_140295980
{
    uint8_t unk00[0x15];
    uint8_t value; // 0x15
};

// Returns the 8-bit field at offset 0x15.
uint32_t TESRegionObject_GetMinSlopeDegrees(const Object_140295980* object)
{
    return object->value;
}
}   // namespace f4m_140295980

// @f4 0x140295980
// TESRegionObject::GetMinimumZ   tesregionobject.h:194
namespace f4m_140295990 {
// The object this getter reads: a float at +0x1c.
struct FloatValueAt1C_140295990
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint32_t unk18; // 18
    float value;    // 1c
};

float TESRegionObject_GetMinimumZ(FloatValueAt1C_140295990* object)
{
    return object->value;
}
}   // namespace f4m_140295990

// @f4 0x140295990
// BSSimpleList<TESRegionObject *>::GetNext   bssimplelist.inl:86
namespace f4m_1402959a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402959a0

// @f4 0x1402959a0
// TESRegionObject::GetObjectA   tesregionobject.h:176
namespace f4m_1402959b0 {
class TESRegionObject {
public:
    uint64_t TESRegionObject_GetObjectA() const;
};

uint64_t TESRegionObject::TESRegionObject_GetObjectA() const
{
    return *reinterpret_cast<const uint64_t*>(reinterpret_cast<const unsigned char*>(this) + 0x8);
}
}   // namespace f4m_1402959b0

// @f4 0x1402959b0
// TESRegionObject::GetParentRadius   tesregionobject.h:190
namespace f4m_1402959c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
};

unsigned int TESRegionObject_GetParentRadius(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1402959c0

// @f4 0x1402959c0
// TESRegionObject::GetSink   tesregionobject.h:202
namespace f4m_1402959d0 {
// The object this getter reads: a float at +0x24.
struct FloatValueAt24_1402959d0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint32_t unk20; // 20
    float value;    // 24
};

float TESRegionObject_GetSink(FloatValueAt24_1402959d0* object)
{
    return object->value;
}
}   // namespace f4m_1402959d0

// @f4 0x1402959d0
// TESRegionObject::GetSinkVariance   tesregionobject.h:198
namespace f4m_1402959e0 {
// The object this getter reads: a float at +0x28.
struct FloatValueAt28_1402959e0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    float value;    // 28
};

float TESRegionObject_GetSinkVariance(FloatValueAt28_1402959e0* object)
{
    return object->value;
}
}   // namespace f4m_1402959e0

// @f4 0x1402959e0
// TESRegionObject::GetSizeVariance   tesregionobject.h:200
namespace f4m_1402959f0 {
// The object this getter reads: a float at +0x2c.
struct FloatValueAt2C_1402959f0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint32_t unk28; // 28
    float value;    // 2c
};

float TESRegionObject_GetSizeVariance(FloatValueAt2C_1402959f0* object)
{
    return object->value;
}
}   // namespace f4m_1402959f0

// @f4 0x1402959f0
// TESRegionObject::GetVertColor   tesregionobject.h:244
namespace f4m_140295a00 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt38ByFFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[14]) & 0xffffff;
}
}   // namespace f4m_140295a00

// @f4 0x140295a00
// TESRegionObject::SetColorFalloff   tesregionobject.h:239
namespace f4m_140295a10 {
struct S {
    char pad00[0x38];
    uint32_t f38;
};

void TESRegionObject_SetColorFalloff(S* self, uint32_t v)
{
    uint32_t cur = self->f38;
    self->f38 = ((v << 24) | 0xffffff) & (cur | 0xff000000);
}
}   // namespace f4m_140295a10

// @f4 0x140295a20
// TESRegionObject::SetFlags   tesregionobject.h:205
namespace f4m_140295a30 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140295a30 {
    uint8_t unknown0[23];
    bool value;
};

// Stores the incoming value into the object's field.
void TESRegionObject_SetFlags(Owner_140295a30* p, bool value) { p->value = value; }
}   // namespace f4m_140295a30

// @f4 0x140295a30
// TESRegionObject::SetParent   tesregionobject.h:179
namespace f4m_140295a40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void TESRegionObject_SetParent(UnkObject* self, void* value) {
    self->unk48 = value;
}
}   // namespace f4m_140295a40

// @f4 0x140295a40
// TESRegionObject::SetVertColor   tesregionobject.h:246
namespace f4m_140295a50 {
struct S {
    char pad00[0x38];
    uint32_t f38;
};

void TESRegionObject_SetVertColor(S* self, uint32_t v)
{
    uint32_t cur = self->f38;
    self->f38 = (v | 0xff000000) & (cur | 0xffffff);
}
}   // namespace f4m_140295a50
