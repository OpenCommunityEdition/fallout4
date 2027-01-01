#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <new>
#include <algorithm>
#include <array>
#include <string.h>

// @f4 0x141bf20b0
// NiUnionBV::~NiUnionBV   niunionbv.cpp:46
namespace f4m_141bf20c0 {
extern "C" void* DAT_142e1c128;
extern "C" void* DAT_142e1c108;
extern "C" void* DAT_142e1bf18;
extern "C" void NiUnionBV_RemoveAllBoundingVolumes(void* self);
extern "C" void NiFree(void* self);

struct NiUnionBV_141bf20c0 {
    void* vtable;
    void* vtable08;
    void* field10;
};

extern "C" void NiUnionBV_dtor(NiUnionBV_141bf20c0* self)
{
    self->vtable = &DAT_142e1c128;
    NiUnionBV_RemoveAllBoundingVolumes(self);
    void* p = self->field10;
    self->vtable08 = &DAT_142e1c108;
    NiFree(p);
    self->vtable = &DAT_142e1bf18;
}
}   // namespace f4m_141bf20c0

// @f4 0x141bf2100
// NiUnionBV::AddBoundingVolume   niunionbv.cpp:51
namespace f4m_141bf2110 {
struct Array_FUN_141bf2110 {void* vtable;void** data;unsigned short capacity,end,count,grow;void NiTArray_SetSize(unsigned);void Set(unsigned i,void* const& value){if(i>=end){end=(unsigned short)(i+1);if(value)++count;}else if(value){if(!data[i])++count;}else if(data[i])--count;data[i]=value;}unsigned Add(void* const& value){void* element=value;if(!element)return 0xffffffffu;unsigned short i;for(i=0;i<end;++i){if(!data[i]){data[i]=element;++count;return i;}}unsigned n=end;if(n>=capacity)NiTArray_SetSize(n+grow);Set(n,value);return n;}};
struct Object_FUN_141bf2110 {void* first;Array_FUN_141bf2110 array;void NiUnionBV_AddBoundingVolume(void*);};
void Object_FUN_141bf2110::NiUnionBV_AddBoundingVolume(void* value){if(!value)return;for(unsigned i=0;i<array.end;++i)if(value==array.data[i])return;array.Add(value);}
}   // namespace f4m_141bf2110

// @f4 0x141bf2260
// NiUnionBV::RemoveAllBoundingVolumes   niunionbv.cpp:81
namespace f4m_141bf2270 {
struct Cls_141bf2270 {
    uint8_t unk00[0x10];
    void** data;
    uint8_t unk18[2];
    uint16_t count;
    uint8_t unk1c[2];
};

extern "C" void NiUnionBV_RemoveAllBoundingVolumes(Cls_141bf2270* self)
{
    uint16_t si = 0;
    uint32_t di = si;
    if (si < self->count) {
        do {
            void* rcx = self->data[di];
            if (rcx != nullptr) {
                void** rax = *static_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(rax[2])(rcx, 1);
            }
            ++di;
        } while (di < self->count);
    }
    uint16_t dx = si;
    if (si < self->count) {
        do {
            uint16_t cx = dx;
            ++dx;
            self->data[cx] = nullptr;
        } while (dx < self->count);
    }
    *reinterpret_cast<uint32_t*>(&self->count) = si;
}
}   // namespace f4m_141bf2270

// @f4 0x141bf24b0
// NiUnionBV::Copy   niunionbv.cpp:104
namespace f4m_141bf24c0 {
// NiUnionBV::Copy
// src: PDB 1.10.155 (Bethesda Fallout4.pdb) - NiUnionBV.obj; RTTI vtable slot 8 (+0x40).
// This function copies bounding volumes from another union bounding volume into this one.

// Forward declarations / class definitions matching PDB 1.10.155 layout

class NiBoundingVolume {
public:
    // vtable layout (src: PDB 1.10.155 NiBoundingVolume_vtbl)
    virtual void LoadBinary(void* kStream);                    // slot 0
    virtual void SaveBinary(void* kStream);                    // slot 1
    virtual ~NiBoundingVolume();                               // slot 2
    virtual int Type();                                        // slot 3  (+0x18)
    virtual unsigned int WhichObjectIntersect();               // slot 4
    virtual void UpdateWorldData(const NiBoundingVolume* kSource, const void* kXform); // slot 5
    virtual NiBoundingVolume* Create();                        // slot 6  (+0x30)
    virtual NiBoundingVolume* Clone();                         // slot 7
    virtual void Copy(NiBoundingVolume* kSource);        // slot 8  (+0x40)
    virtual bool operator==(const NiBoundingVolume* kSource);  // slot 9
    virtual bool operator!=(const NiBoundingVolume* kSource);  // slot 10
};

// NiTArray for NiBoundingVolume* - layout from PDB 1.10.155 NiTArray
// src: PDB 1.10.155
struct NiTArray_NiBoundingVolumePtr {
    void* vftable;                          // +0x00
    NiBoundingVolume** m_pBase;             // +0x08
    unsigned short m_usMaxSize;             // +0x10
    unsigned short m_usSize;                // +0x12
    unsigned short m_usESize;               // +0x14
    // padding to 0x18
};

class __declspec(align(8)) NiUnionBV : public NiBoundingVolume {
public:
    NiTArray_NiBoundingVolumePtr m_kBoundingVolume;   // +0x08
    unsigned int m_uiWhichObjectIntersect;            // +0x20

    // Explicitly redeclare Copy from base to ensure vtable resolution
    virtual void Copy(NiBoundingVolume* kSource);
};

// External functions (src: DECLS.txt / HINTS.txt)
void NiUnionBV_RemoveAllBoundingVolumes(void* thisPtr);  // NiUnionBV::RemoveAllBoundingVolumes
void NiTArray_SetSize(void* arrayPtr, unsigned int count);  // NiTArray::SetSize

// Target function
void NiUnionBV::Copy(NiBoundingVolume* kABV)
{
    if (kABV->Type() == 4)  // Union type (src: PDB 1.10.155)
    {
        NiUnionBV* pkUnion = static_cast<NiUnionBV*>(kABV);
        
        // Remove existing bounding volumes
        NiUnionBV_RemoveAllBoundingVolumes(this);
        
        // Resize this's array to match source's size
        NiTArray_SetSize(&this->m_kBoundingVolume, pkUnion->m_kBoundingVolume.m_usSize);
        
        // Copy each bounding volume
        for (unsigned int i = 0; i < pkUnion->m_kBoundingVolume.m_usSize; ++i)
        {
            NiBoundingVolume* pkABV = pkUnion->m_kBoundingVolume.m_pBase[i];
            NiBoundingVolume* pkNew = pkABV->Create();
            pkNew->Copy(pkABV);
            
            // Inline SetAt logic from NiTArray::SetAt
            if (i >= this->m_kBoundingVolume.m_usSize)
            {
                this->m_kBoundingVolume.m_usESize++;
                this->m_kBoundingVolume.m_usSize = i + 1;
            }
            else if (this->m_kBoundingVolume.m_pBase[i] == nullptr)
            {
                this->m_kBoundingVolume.m_usESize++;
            }
            this->m_kBoundingVolume.m_pBase[i] = pkNew;
        }
    }
}
}   // namespace f4m_141bf24c0

// @f4 0x141bf26c0
// NiUnionBV::UnionOtherTestIntersect   niunionbv.cpp:177
namespace f4m_141bf26d0 {
struct PredicateSearch
{
    char prefix[16];
    void** m_pp;
    char reserved[2];
    unsigned short m_cnt;
    char tailReserved[4];
    int m_found;
};
bool __cdecl NiBoundingVolume_TestIntersect(float, void*, void*, void*, void*);
bool __cdecl NiUnionBV_UnionOtherTestIntersect(float afValue, PredicateSearch* pContainer, void* a, void* b, void* c)

{

    unsigned int i = 0;

    for (; i < pContainer->m_cnt; ++i)

    {

        void* e = pContainer->m_pp[i];

        if (NiBoundingVolume_TestIntersect(afValue, e, a, b, c))

        {

            pContainer->m_found = (int)i;

            return true;

        }

    }

    return false;

}
}   // namespace f4m_141bf26d0

// @f4 0x141bf2760
// NiUnionBV::UnionUnionTestIntersect   niunionbv.cpp:198
namespace f4m_141bf2770 {
struct Item_141bf2770;

struct List_141bf2770
{
    char pad0[0x10];
    Item_141bf2770** data;   // 0x10
    char pad1[2];
    uint16_t count;          // 0x1a
    char pad2[4];
    uint32_t index;          // 0x20
    Item_141bf2770* Get(uint32_t n) const { return data[n]; }
};

bool NiBoundingVolume_TestIntersect(float f, Item_141bf2770* a, void* c, Item_141bf2770* b, void* e);

bool NiUnionBV_UnionUnionTestIntersect(float f, List_141bf2770* listA, void* c, List_141bf2770* listB, void* e)
{
    for (uint32_t i = 0; i < listA->count; ++i)
    {
        Item_141bf2770* a = listA->Get(i);
        for (uint32_t j = 0; j < listB->count; ++j)
        {
            if (NiBoundingVolume_TestIntersect(f, a, c, listB->Get(j), e))
            {
                listA->index = i;
                listB->index = j;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141bf2770

// @f4 0x141bf2830
// NiUnionBV::UnionTriTestIntersect   niunionbv.cpp:229
namespace f4m_141bf2840 {
struct Container{void* field00;void* field08;void** children;unsigned short field18,count;unsigned field1c;unsigned found;void* At(unsigned i) const {return children[i];}};bool NiBoundingVolume_TestTriIntersect(float,void*,void*,void*,void*,void*,void*);bool NiUnionBV_UnionTriTestIntersect(float time,Container* object,void* a,void* b,void* c,void* d,void* e){for(unsigned i=0;i<object->count;++i){if(NiBoundingVolume_TestTriIntersect(time,object->At(i),a,b,c,d,e)){object->found=i;return true;}}return false;}
}   // namespace f4m_141bf2840

// @f4 0x141bf28f0
// NiUnionBV::UnionOtherFindIntersect   niunionbv.cpp:257
namespace f4m_141bf2900 {
class NiBoundingVolume{public:virtual void Delete();static bool NiBoundingVolume_FindIntersect(float,const NiBoundingVolume&,const NiPoint3&,const NiBoundingVolume&,const NiPoint3&,float&,NiPoint3&,bool,NiPoint3&,NiPoint3&);};
class NiUnionBV:public NiBoundingVolume{public:void* arrayVT;NiBoundingVolume** children;unsigned short capacity,count,used,grow;mutable unsigned found;NiBoundingVolume* At(unsigned i)const{return children[i];}static bool UnionOtherFindIntersect(float,const NiBoundingVolume&,const NiPoint3&,const NiBoundingVolume&,const NiPoint3&,float&,NiPoint3&,bool,NiPoint3&,NiPoint3&);};
// src: PC_PDB_2019 0x141bf2900
bool NiUnionBV::UnionOtherFindIntersect(float time,const NiBoundingVolume& a,const NiPoint3& v0,const NiBoundingVolume& b,const NiPoint3& v1,float& intrTime,NiPoint3& point,bool normals,NiPoint3& n0,NiPoint3& n1){const NiUnionBV& object=static_cast<const NiUnionBV&>(a);for(unsigned i=0;i<object.count;++i){if(NiBoundingVolume::NiBoundingVolume_FindIntersect(time,*object.At(i),v0,b,v1,intrTime,point,normals,n0,n1)){object.found=i;return true;}}return false;}
}   // namespace f4m_141bf2900

// @f4 0x141bf29d0
// NiUnionBV::UnionUnionFindIntersect   niunionbv.cpp:281
namespace f4m_141bf29e0 {
class NiBoundingVolume {
public:
    virtual void Slot0();
    static bool FindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
        bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);
};

class NiBVArray {
public:
    virtual void Slot0();
    NiBoundingVolume** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usGrowBy;
};

class NiUnionBV : public NiBoundingVolume {
public:
    static bool UnionUnionFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
        bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);
    NiBVArray m_kBoundingVolume;
    unsigned int m_uiWhichObjectIntersect;
};

bool NiUnionBV::UnionUnionFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiUnionBV& kUnion0 = (NiUnionBV&)kABV0;
    NiUnionBV& kUnion1 = (NiUnionBV&)kABV1;
    for (unsigned int i = 0; i < kUnion0.m_kBoundingVolume.m_usSize; i++) {
        NiBoundingVolume* pkBV0 = kUnion0.m_kBoundingVolume.m_pBase[i];
        for (unsigned int j = 0; j < kUnion1.m_kBoundingVolume.m_usSize; j++) {
            NiBoundingVolume* pkBV1 = kUnion1.m_kBoundingVolume.m_pBase[j];
            if (NiBoundingVolume::FindIntersect(fTime, *pkBV0, kV0, *pkBV1, kV1, fIntrTime, kIntrPt,
                bCalcNormals, kNormal0, kNormal1)) {
                kUnion0.m_uiWhichObjectIntersect = i;
                kUnion1.m_uiWhichObjectIntersect = j;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141bf29e0

// @f4 0x141bf2ae0
// NiUnionBV::UnionTriFindIntersect   niunionbv.cpp:312
namespace f4m_141bf2af0 {
struct SearchNode;

struct ChildArray
{
    void* vtable;
    SearchNode** data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;

    uint16_t GetSize() const { return size; }
    SearchNode* GetAt(uint32_t index) const { return data[index]; }
};

struct SearchNode
{
    void* vtable;
    ChildArray children;
    uint32_t foundIndex;
};

bool NiBoundingVolume_FindTriIntersect(float value, SearchNode* node, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7,
                   void* arg8, void* arg9, bool arg10, void* arg11, void* arg12);

bool NiUnionBV_UnionTriFindIntersect(float value, SearchNode* node, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7,
                   void* arg8, void* arg9, bool arg10, void* arg11, void* arg12)
{
    for (uint32_t i = 0; i < node->children.GetSize(); ++i)
    {
        if (NiBoundingVolume_FindTriIntersect(value, node->children.GetAt(i), arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12))
        {
            node->foundIndex = i;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141bf2af0

// @f4 0x141bf2ea0
// NiUnionBV::`scalar deleting destructor'
namespace f4m_141bf2eb0 {
// src: FNV hash-container lifetime reference; target vtable data and allocator bindings.
extern const unsigned char DAT_142e1c128[];
extern const unsigned char DAT_142e1c108[];
extern const unsigned char DAT_142e1bf18[];
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);void NiFree(void*);
struct HashView{const void* vptr;const void* secondary;void* table;void NiUnionBV_RemoveAllBoundingVolumes();HashView* NiUnionBV_scalar_deleting_destructor(unsigned);};
HashView* HashView::NiUnionBV_scalar_deleting_destructor(unsigned flags){vptr=DAT_142e1c128;NiUnionBV_RemoveAllBoundingVolumes();void* data=table;secondary=DAT_142e1c108;NiFree(data);vptr=DAT_142e1bf18;if(flags&1){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_141bf2eb0
