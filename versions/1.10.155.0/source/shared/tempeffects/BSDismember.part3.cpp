#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <math.h>
#include <intrin.h>

// @f4 0x1402b20d0
// BSDismember::CloneBone   bsdismember.cpp:313
namespace f4m_1402b20e0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

class NiCloningProcess {};
class BSCloningProcess : public NiCloningProcess {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};
class NiObject : public NiRefObject {
public:
    NiObject* Clone(NiCloningProcess& kCloning) throw();
};
class NiObjectNET;
extern void NiObjectNET_SetName(NiObjectNET* self, const BSFixedString& amName) throw();
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    char pad18[0x30 - 0x18];
    void SetName(const BSFixedString& amName) throw() { NiObjectNET_SetName(this, amName); }
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld) {
                unsigned int newRefCount = _InterlockedDecrement(&pOld->m_uiRefCount);
                if (newRefCount == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
class NiPoint4 {
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& p) throw() { float fw = p.w, fz = p.z, fy = p.y, fx = p.x; x = fx; y = fy; z = fz; w = fw; return *this; }
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiAVObject;
class NiCollisionObject : public NiObject {
public:
    NiAVObject* m_pSceneObject;
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void SetSceneObject(NiAVObject* apSceneObject) throw();
};
class NiAVObject : public NiObjectNET {
public:
    NiTransform m_kLocal;
    char pad70[0x100 - 0x70];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    void SetCollisionObject(NiCollisionObject* apCollisionObject) throw() {
        m_spCollisionObject = apCollisionObject;
        if (m_spCollisionObject && m_spCollisionObject->m_pSceneObject != this)
            m_spCollisionObject->SetSceneObject(this);
    }
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned int uiChildArraySize) throw();
    char pad108[0x140 - 0x108];
    static void* operator new(unsigned __int64 aSize) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), aSize, 0x10, true);
    }
    static void operator delete(void*) throw();
};

namespace BSDismember {
// src: PC_PDB_2019 0x1402b20e0
NiNode* CloneBone(NiNode* apBone, BSCloningProcess& arCProc, bool abCollisionNeeded)
{
    NiNode* pClone = new NiNode(0);
    pClone->SetName(apBone->m_kName);
    pClone->m_kLocal.m_Translate = apBone->m_kLocal.m_Translate;
    pClone->m_kLocal.m_Rotate = apBone->m_kLocal.m_Rotate;
    pClone->m_kLocal.m_fScale = fabsf(apBone->m_kLocal.m_fScale);
    if (abCollisionNeeded && apBone->m_spCollisionObject)
        pClone->SetCollisionObject(static_cast<NiCollisionObject*>(apBone->m_spCollisionObject->Clone(arCProc)));
    return pClone;
}
}
}   // namespace f4m_1402b20e0

// @f4 0x1402b3c60
// <lambda_49bfad984fc468e214c985f05f2c1353>::operator()   bsdismember.cpp:1694
namespace f4m_1402b3c70 {
struct VTable59
{
    uint8_t pad0[0x1d8];
    void* fn1d8;
};

struct SourceObj
{
    VTable59* vtbl;
};

struct StringHolder
{
    void* str;
};

struct CutData
{
    uint8_t pad0[0x80];
    float f80;
    uint8_t pad84[0x10];
    uint32_t i94;
};

struct ResultData
{
    CutData* data;
    StringHolder* nameHolder;
    float* best;
    float* threshold;
    uint8_t* changed;
};

extern const float DAT_142c48d68;
extern unsigned char DAT_142c48f30[16];

float BSGeometrySegmentData_FindClosestValidCutOffset(void*, uint32_t, void*, float);

int lambda_49bfad98_op_call(ResultData* apArg1, SourceObj** apArg2)
{
    SourceObj* source = *apArg2;
    VTable59* vtbl = source->vtbl;
    void* blade = ((void* (*)(void*))vtbl->fn1d8)(source);

    StringHolder* nameHolder = apArg1->nameHolder;
    void* name = nameHolder->str;
    CutData* data = apArg1->data;

    float result = BSGeometrySegmentData_FindClosestValidCutOffset(blade, data->i94, (uint8_t*)name + 0x10, (&data->f80)[0]);

    if (result != DAT_142c48d68)
    {
        float* best = apArg1->best;
        float* threshold = apArg1->threshold;
        float diff = result - *best;
        diff = diff < 0.0f ? -diff : diff;
        if (diff < *threshold)
        {
            uint8_t* changed = apArg1->changed;
            *best = result;
            *changed = 1;
        }
    }
    return 1;
}
}   // namespace f4m_1402b3c70

// @f4 0x1402b85e0
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::ForEach<<lambda_49bfad984fc468e214c985f05f2c1353> >   bstarray.h:712
namespace f4m_1402b85f0 {
// addr: 0x1402b85f0
// src: reasoned, PC_PDB_2019 0x1402b85f0 (BSTArray of BSSubIndexTriShape pointers, ForEach with a BSDismember lambda)

class BSFixedString_1402b85f0
{
public:
    const char* data;
};

class BSGeometrySegmentData_1402b85f0;

// BSGeometrySegmentData_1402b85f0::FindClosestValidCutOffset
extern "C" float BSGeometrySegmentData_FindClosestValidCutOffset(const BSGeometrySegmentData_1402b85f0* self, unsigned int auiBone, const BSFixedString_1402b85f0* arName, float afOffset);

class BSSubIndexTriShape_1402b85f0
{
public:
    virtual void Vf00(); virtual void Vf01(); virtual void Vf02(); virtual void Vf03();
    virtual void Vf04(); virtual void Vf05(); virtual void Vf06(); virtual void Vf07();
    virtual void Vf08(); virtual void Vf09(); virtual void Vf10(); virtual void Vf11();
    virtual void Vf12(); virtual void Vf13(); virtual void Vf14(); virtual void Vf15();
    virtual void Vf16(); virtual void Vf17(); virtual void Vf18(); virtual void Vf19();
    virtual void Vf20(); virtual void Vf21(); virtual void Vf22(); virtual void Vf23();
    virtual void Vf24(); virtual void Vf25(); virtual void Vf26(); virtual void Vf27();
    virtual void Vf28(); virtual void Vf29(); virtual void Vf30(); virtual void Vf31();
    virtual void Vf32(); virtual void Vf33(); virtual void Vf34(); virtual void Vf35();
    virtual void Vf36(); virtual void Vf37(); virtual void Vf38(); virtual void Vf39();
    virtual void Vf40(); virtual void Vf41(); virtual void Vf42(); virtual void Vf43();
    virtual void Vf44(); virtual void Vf45(); virtual void Vf46(); virtual void Vf47();
    virtual void Vf48(); virtual void Vf49(); virtual void Vf50(); virtual void Vf51();
    virtual void Vf52(); virtual void Vf53(); virtual void Vf54(); virtual void Vf55();
    virtual void Vf56(); virtual void Vf57(); virtual void Vf58();
    virtual BSGeometrySegmentData_1402b85f0* GetSegmentData();   // 0x1d8
};

struct CutData_1402b85f0
{
    uint8_t pad[0x80];
    float fOffset;          // 0x80
    uint8_t pad2[0x10];
    unsigned int uiBone;    // 0x94
};

struct Owner_1402b85f0
{
    uint8_t pad[0x10];
    BSFixedString_1402b85f0 name;
};

struct Functor_1402b85f0
{
    CutData_1402b85f0* pCut;            // 0x00
    Owner_1402b85f0** ppNameOwner;              // 0x08
    float* pfBest;                      // 0x10
    float* pfTolerance;                 // 0x18
    bool* pbFound;                      // 0x20
};

struct Array_1402b85f0
{
    BSSubIndexTriShape_1402b85f0** data;
    uint64_t capacity;
    unsigned int size;
};


int BSTArray_ForEach(Array_1402b85f0* self, const Functor_1402b85f0* functor)
{
    BSSubIndexTriShape_1402b85f0** it = self->size == 0 ? 0 : self->data;
    BSSubIndexTriShape_1402b85f0** end = self->size == 0 ? 0 : self->data + self->size;
    for (; it != end; ++it) {
        BSGeometrySegmentData_1402b85f0* seg = (*it)->GetSegmentData();
        Owner_1402b85f0* o = *functor->ppNameOwner;
        float f = BSGeometrySegmentData_FindClosestValidCutOffset(seg, functor->pCut->uiBone, &o->name, functor->pCut->fOffset);
        if (f != 3.402823466e+38F) {
            float d = f - *functor->pfBest;
            if (!((d < 0.0f ? -d : d) >= *functor->pfTolerance)) {
                *functor->pfBest = f;
                *functor->pbFound = true;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402b85f0
