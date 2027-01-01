#include "f4_common.h"
#include <stdint.h>
#include <functional>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14023c390
// BSContainer::ArrayElementDeleter<Workshop::WorkshopMenuNode>::operator()   bstarrayalg.h:114
namespace f4m_14023c3a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Workshop_WorkshopMenuNode_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_op_call_3(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Workshop_WorkshopMenuNode_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_14023c3a0

// @f4 0x14023c560
// BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<<lambda_06d9d0e3509f7160d8315866fce3036d> >::operator()   bstscrapset.h:125
namespace f4m_14023c570 {
uint64_t Workshop_ExtraData_RemoveConnection(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t BSTScrapSet_SetForEachConstShimFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    Workshop_ExtraData_RemoveConnection(value4, value3, value1, 0, 1);
    return 1;
}
}   // namespace f4m_14023c570

// @f4 0x14023c5c0
// BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<<lambda_0dd64cbfa5ecce4601ba228cc57401e3> >::operator()   bstscrapset.h:125
namespace f4m_14023c5d0 {
namespace BSContainer {
enum ForEachResult : int;
}

class TESObjectREFR;

struct ScrapSetLambda_14023c5d0 {
    TESObjectREFR* value;
};

struct ScrapSetShim_14023c5d0 {
    ScrapSetLambda_14023c5d0* lambda;
};

struct ScrapSetNodeVtable_14023c5d0 {
    char pad00[0x460];
    TESObjectREFR* (*Visit)(void* self, TESObjectREFR* value);
};

struct ScrapSetNode_14023c5d0 {
    ScrapSetNodeVtable_14023c5d0* vtable;
};

void BSVisit_TraverseScenegraphNPCollision(TESObjectREFR* result, TESObjectREFR* const* value);

class BSTScrapSet_TESObjectREFR_ptr_SetForEachConstShimFunctor_lambda_0dd64cbfa5ecce4601ba228cc57401e3 {
public:
    // src: PC_PDB_2019 0x14023c5d0
    BSContainer::ForEachResult operator()(TESObjectREFR* const& akKey, TESObjectREFR* const&) const;
};

BSContainer::ForEachResult BSTScrapSet_TESObjectREFR_ptr_SetForEachConstShimFunctor_lambda_0dd64cbfa5ecce4601ba228cc57401e3::operator()(TESObjectREFR* const& akKey, TESObjectREFR* const&) const
{
    const ScrapSetShim_14023c5d0* shim = (const ScrapSetShim_14023c5d0*)this;
    ScrapSetNode_14023c5d0* node = (ScrapSetNode_14023c5d0*)akKey;
    if (node != nullptr) {
        TESObjectREFR* value = shim->lambda->value;
        TESObjectREFR* result = node->vtable->Visit(node, value);
        BSVisit_TraverseScenegraphNPCollision(result, &value);
    }
    return (BSContainer::ForEachResult)1;
}
}   // namespace f4m_14023c5d0

// @f4 0x14023c9e0
// Workshop::FindWorkshopEditItem::operator()   workshop.cpp:8725
namespace f4m_14023c9f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj38
{
    int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
    unsigned char m6; // +0x6
};


extern int BSUntypedPointerHandle_hNull;
extern int Workshop_CurrentPowerConnectionType;
void* BSPointerHandleManagerInterface_GetSmartPointer(Object*, void*);
unsigned char SplineUtils_GetClosestConnectionType(void*, void*, int, void*, void*);
void* Workshop_SetSelectedEditItem(void*, Object*, void*);
void* Workshop_QSource(int);
void* BSTEventSource_Notify(void*, void*);

void Workshop_FindWorkshopEditItem_op_call(void* apThis, Object* ahRef, void* arContactPoint)
{
    int tmp;
    void* tmp2;
    unsigned char tmp3;
    int tmp4;
    StackObj38 tmp5;
    tmp = ahRef->m0;
    Workshop_SetSelectedEditItem(&tmp, ahRef, arContactPoint);
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(ahRef, &tmp2);
    tmp4 = 0;
    tmp3 = 0;
    Object2* value3 = (Object2*)tmp2;
    unsigned char result3 = SplineUtils_GetClosestConnectionType(tmp2, arContactPoint, 0, &tmp4, &tmp3);
    if (result3 != 0)
    {
        int value5 = Workshop_CurrentPowerConnectionType;
        Workshop_CurrentPowerConnectionType = tmp4;
        if (tmp4 != value5)
        {
            tmp5.m4 = 0x0; tmp5.m4_hi = 0x0;
            tmp5.m6 = 1;
            tmp5.m0 = BSUntypedPointerHandle_hNull;
            void* result4 = Workshop_QSource(value5);
            BSTEventSource_Notify(result4, &tmp5);
        }
    }
    if (value3 != 0)
    {
        Object3* sub = (Object3*)&value3->m20;
        long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_14023c9f0

// @f4 0x14023cc20
// Workshop::RecalculateResourcesLinkedRefChildVisitor::operator()   workshop.cpp:6625
namespace f4m_14023cc30 {
// addr: 0x14023cc30
// src: public symbol name, PC_PDB_2019 0x14023cc30 (Workshop::RecalculateResourcesLinkedRefChildVisitor call operator)

struct BSHandleRefObject_14023cc30 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14023cc30 {
    char pad00[0x10];
    uint32_t formFlags;
    char pad14[0x20 - 0x14];
    BSHandleRefObject_14023cc30 handleRef;
    char pad30[0x16c - 0x30];
    uint32_t flags16c;
    uint32_t field170;
};

template <class T> struct NiPointer_14023cc30 {
    T* m_pObject;

    ~NiPointer_14023cc30() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_14023cc30* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
};

struct RefArray_14023cc30 {
    TESObjectREFR_14023cc30** data;
    char pad08[8];
    uint32_t count;

    TESObjectREFR_14023cc30** begin() const { TESObjectREFR_14023cc30** p = 0; if (count) p = data; return p; }
    TESObjectREFR_14023cc30** end() const { TESObjectREFR_14023cc30** p = 0; if (count) p = data + count; return p; }
};

struct TESDataHandler_14023cc30 {
    char pad00[0x998];
    RefArray_14023cc30 refs;
};

struct Lambda_14023cc30 {
    NiPointer_14023cc30<TESObjectREFR_14023cc30>* item;
    void* visitor;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t& handle, TESObjectREFR_14023cc30*& out) throw();
// Workshop::IsResourceObject
extern "C" bool Workshop_IsResourceObject(TESObjectREFR_14023cc30* ref) throw();
// visitor helper
extern "C" int lambda_b030d93a_op_call(const Lambda_14023cc30& functor, TESObjectREFR_14023cc30* child) throw();
extern "C" TESDataHandler_14023cc30* DAT_1458cf080;

struct Visitor_14023cc30 {
    static int Workshop_RecalculateResourcesLinkedRefChildVisitor_op_call(void* self, uint32_t& handle);
};

int Visitor_14023cc30::Workshop_RecalculateResourcesLinkedRefChildVisitor_op_call(void* self, uint32_t& handle)
{
    NiPointer_14023cc30<TESObjectREFR_14023cc30> spitem;
    spitem.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, spitem.m_pObject);
    if (!spitem.m_pObject)
        return 1;

    uint32_t flags = spitem.m_pObject->formFlags;
    if (((uint8_t)(flags >> 11) & 1) || ((uint8_t)(flags >> 5) & 1))
        return 1;
    if (!Workshop_IsResourceObject(spitem.m_pObject))
        return 1;

    Lambda_14023cc30 lambda;
    lambda.visitor = self;
    lambda.item = &spitem;

    TESDataHandler_14023cc30* dataHandler = DAT_1458cf080;
    uint32_t count = dataHandler->refs.count;
    TESObjectREFR_14023cc30** it = 0;
    TESObjectREFR_14023cc30** end = 0;
    TESObjectREFR_14023cc30**& cur = it;
    cur = dataHandler->refs.begin();
    end = dataHandler->refs.end();
    for (; cur != end; ++cur)
    {
        TESObjectREFR_14023cc30* child = *it;
        if (!child)
            continue;
        if (child->field170 != 9)
            continue;
        if ((uint8_t)(child->flags16c >> 1) & 1)
            continue;
        if (!lambda_b030d93a_op_call(lambda, child))
            return 1;
    }
    return 1;
}
}   // namespace f4m_14023cc30
