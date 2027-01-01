#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <new>
#include <algorithm>
#include <array>
#include <string.h>

// @f4 0x141bf1f40
// NiUnionBV::LoadBinary   niunionbv.cpp:355
namespace f4m_141bf1f50 {
struct Reader{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual size_t Read(void*,unsigned);size_t read;};struct Stream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;Reader* reader;void* NiBoundingVolume_CreateFromStream();};struct Object{void NiBoundingVolume_LoadBinary(Stream*);void NiUnionBV_AddBoundingVolume(void*);void NiUnionBV_LoadBinary(Stream*);};void Object::NiUnionBV_LoadBinary(Stream* stream){NiBoundingVolume_LoadBinary(stream);unsigned count;Reader* reader=stream->reader;reader->read+=reader->Read(&count,4);for(unsigned i=0;i<count;++i)NiUnionBV_AddBoundingVolume(stream->NiBoundingVolume_CreateFromStream());}
}   // namespace f4m_141bf1f50

// @f4 0x141bf1fc0
// NiUnionBV::SaveBinary   niunionbv.cpp:368
namespace f4m_141bf1fd0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

struct NiTransform;

// src: modding community (Gamebryo NiBoundingVolume: UpdateWorldData is slot 5)
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void UpdateWorldData(const NiBoundingVolume& model, const NiTransform& world);
};

// src: RTTI (.?AVNiUnionBV@@); fields from this function, names from the modding community (Gamebryo)
class NiUnionBV {
public:
    virtual ~NiUnionBV();

    void* unk08;
    NiBoundingVolume** volumes;  // 10 (array storage)
    uint16_t unk18;
    uint16_t volumeCount;        // 1A
};

// src: modding community (Gamebryo NiBoundingVolume: slot 1 saves the volume to a stream)
class UnionMemberVolume {
public:
    virtual void Slot00();
    virtual void SaveBinary(PairStream& stream);  // slot 1
};

void NiBoundingVolume_SaveBinary(NiUnionBV* volume, PairStream& stream);  // NiBoundingVolume's version of this slot

// src: modding community (NiBoundingVolume::SaveBinary, slot 1, overridden by NiUnionBV) and RTTI. Saves the base
// part, the member count, and each member volume.
void SaveBinary(NiUnionBV* volume, PairStream& stream)
{
    NiBoundingVolume_SaveBinary(volume, stream);
    unsigned int count = volume->volumeCount;
    PairSaveBinary(stream, count);
    for (unsigned int i = 0; i < volume->volumeCount; ++i) {
        UnionMemberVolume* member = reinterpret_cast<UnionMemberVolume*>(volume->volumes[i]);
        if (member) {
            member->SaveBinary(stream);
        }
    }
}
}   // namespace f4m_141bf1fd0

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

// @f4 0x141bf22e0
// NiUnionBV::UpdateWorldData   niunionbv.cpp:155
namespace f4m_141bf22f0 {
struct NiTransform;

// src: modding community (Gamebryo NiBoundingVolume: UpdateWorldData is slot 5)
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void UpdateWorldData(const NiBoundingVolume& model, const NiTransform& world);
};

// src: RTTI (.?AVNiUnionBV@@); fields from this function, names from the modding community (Gamebryo)
class NiUnionBV {
public:
    virtual ~NiUnionBV();

    void* unk08;
    NiBoundingVolume** volumes;  // 10 (array storage)
    uint16_t unk18;
    uint16_t volumeCount;        // 1A
};

// src: modding community (NiBoundingVolume::UpdateWorldData, slot 5, here NiUnionBV's) and RTTI. Each member volume
// is moved into world space from the matching member of the model union.
void UpdateWorldData(NiUnionBV* bv, const NiUnionBV& model, const NiTransform& world)
{
    for (uint32_t i = 0; i < bv->volumeCount; ++i) {
        bv->volumes[i]->UpdateWorldData(*model.volumes[i], world);
    }
}
}   // namespace f4m_141bf22f0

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

// @f4 0x141bf2590
// NiUnionBV::Clone   niunionbv.cpp:337
namespace f4m_141bf25a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for NiUnionBV (src: RTTI); its copy constructor is NiUnionBV_ctor.
class NiUnionBV_FUN_141bf2ca0
{
public:
    NiUnionBV_FUN_141bf2ca0(const NiUnionBV_FUN_141bf2ca0& other) throw();
    virtual ~NiUnionBV_FUN_141bf2ca0();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

NiUnionBV_FUN_141bf2ca0* NiUnionBV_Clone(const NiUnionBV_FUN_141bf2ca0* source)
{
    return new NiUnionBV_FUN_141bf2ca0(*source);
}
}   // namespace f4m_141bf25a0

// @f4 0x141bf25f0
// NiUnionBV::operator==   niunionbv.cpp:127
namespace f4m_141bf2600 {
struct BoundingVolumeItem
{
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0c();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1c();
    virtual void unk20();
    virtual void unk24();
    virtual bool IsDifferent(BoundingVolumeItem* pkOther);
};

struct BoundingVolumeList
{
    BoundingVolumeItem** m_ppkBase;
    unsigned short m_usUnk04;
    unsigned short m_usSize;

    BoundingVolumeItem*& GetAt(unsigned int ui)
    {
        return m_ppkBase[ui];
    }
    unsigned short GetSize() const
    {
        return m_usSize;
    }
};

class UnionBoundingVolume
{
  public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual int GetType();

    bool Equals(UnionBoundingVolume* pkOther);

  protected:
    int m_unk04;
    BoundingVolumeList m_kUnsortedGeometryList;
};

// src: New Vegas niunionbv array comparison twin.
bool UnionBoundingVolume::Equals(UnionBoundingVolume* pkOther)
{
    if (pkOther->GetType() != 4)
        return false;
    if (m_kUnsortedGeometryList.GetSize() != pkOther->m_kUnsortedGeometryList.GetSize())
        return false;
    for (unsigned int ui = 0; ui < m_kUnsortedGeometryList.GetSize(); ui++)
    {
        if (m_kUnsortedGeometryList.GetAt(ui)->IsDifferent(pkOther->m_kUnsortedGeometryList.GetAt(ui)))
            return false;
    }
    return true;
}
}   // namespace f4m_141bf2600

// @f4 0x141bf26a0
// NiUnionBV::operator!=   niunionbv.cpp:149
namespace f4m_141bf26b0 {
class Object_141bf26b0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Slot09();
};

// src: reasoned; the negation of vtable slot 9 (a third class). Name unknown.
bool NiUnionBV_op_differs(Object_141bf26b0* object)
{
    return !object->Slot09();
}
}   // namespace f4m_141bf26b0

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

// @f4 0x141bf2be0
// NiTArray<NiBoundingVolume *,NiTMallocInterface<NiBoundingVolume *> >::NiTArray<NiBoundingVolume *,NiTMallocInterface<NiBoundingVolume *> >   nitarray.inl:19
namespace f4m_141bf2bf0 {
// NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> (Gamebryo array of 8-byte NiBoundingVolume* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiBoundingVolume {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> (src: RTTI)
extern const void* const DAT_142e1c108[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>>(maxSize, growBy)
NiTArray_NiBoundingVolume* ConstructNiTArray_NiBoundingVolume(NiTArray_NiBoundingVolume* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e1c108;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141bf2bf0

// @f4 0x141bf2c30
// NiTPrimitiveArray<NiBoundingVolume *>::NiTPrimitiveArray<NiBoundingVolume *>   nitarray.inl:471
namespace f4m_141bf2c40 {
// NiTPrimitiveArray<NiBoundingVolume*>, a NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiBoundingVolume {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> base and of NiTPrimitiveArray<NiBoundingVolume*> (src: RTTI)
extern const void* const DAT_142e1c108[];
extern const void* const DAT_142e1c118[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiBoundingVolume*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiBoundingVolume* ConstructNiTPrimitiveArray_NiBoundingVolume(NiTPrimitiveArray_NiBoundingVolume* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e1c108;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e1c118;
    return array;
}
}   // namespace f4m_141bf2c40

// @f4 0x141bf2dc0
// NiTArray<NiBoundingVolume *,NiTMallocInterface<NiBoundingVolume *> >::`scalar deleting destructor'
namespace f4m_141bf2dd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e1c108[];
void NiFree(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e1c108;
    NiFree(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141bf2dd0

// @f4 0x141bf2e30
// NiTPrimitiveArray<NiBoundingVolume *>::`scalar deleting destructor'
namespace f4m_141bf2e40 {
class NiBoundingVolume;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiFree(void* allocation) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

template <class T>
class NiTMallocInterface;

template <class T, class Allocator>
class NiTArray
{
    T* elements;

public:
    virtual ~NiTArray() throw() { NiFree(elements); }
    NiTArray* NiTPrimitiveArray_scalar_deleting_destructor(uint32_t flags);
};

template <>
NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*> >*
NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*> >::NiTPrimitiveArray_scalar_deleting_destructor(uint32_t flags)
{
    this->NiTArray::~NiTArray();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141bf2e40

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

// @f4 0x141bf2f20
// NiTArray<NiBoundingVolume *,NiTMallocInterface<NiBoundingVolume *> >::AddFirstEmpty   nitarray.inl:209
namespace f4m_141bf2f30 {
struct Array{void* vtable;void** data;unsigned short capacity,end,count,grow;void NiTArray_SetSize(unsigned);void Set(unsigned i,void* const& value){if(i>=end){end=(unsigned short)(i+1);if(value)++count;}else if(value){if(!data[i])++count;}else if(data[i])--count;data[i]=value;}unsigned NiTArray_AddFirstEmpty(void* const&);};
unsigned Array::NiTArray_AddFirstEmpty(void* const& value){void* element=value;if(!element)return 0xffffffffu;unsigned short i;for(i=0;i<end;++i){if(!data[i]){data[i]=element;++count;return i;}}unsigned n=end;if(n>=capacity)NiTArray_SetSize(n+grow);Set(n,value);return n;}
}   // namespace f4m_141bf2f30

// @f4 0x141bf30d0
// NiTArray<NiBoundingVolume *,NiTMallocInterface<NiBoundingVolume *> >::SetAt   nitarray.inl:151
namespace f4m_141bf30e0 {
// src: FNV sparse NiTArray SetAt reference; concrete template identity unknown.
struct Array{void* vptr;void** data;unsigned short capacity,size,occupied,growth;void NiTArray_SetAt(unsigned,void* const&);};
void Array::NiTArray_SetAt(unsigned index,void* const& element){if(index>=size){size=(unsigned short)(index+1);if(element)++occupied;}else if(element){if(!data[index])++occupied;}else if(data[index])--occupied;data[index]=element;}
}   // namespace f4m_141bf30e0

// @f4 0x141bf3140
// NiTArray<NiBoundingVolume *,NiTMallocInterface<NiBoundingVolume *> >::SetAtGrow   nitarray.inl:189
namespace f4m_141bf3150 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize(Object* object, uint32_t index);
void NiTArray_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize(object, object->offset + index);
    }
    NiTArray_SetAt(object, index, context);
    return index;
}
}   // namespace f4m_141bf3150

// @f4 0x141bf3190
// NiTArray<NiBoundingVolume *,NiTMallocInterface<NiBoundingVolume *> >::SetSize   nitarray.inl:77
namespace f4m_141bf31a0 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree(void* memory);

void NiTArray_SetSize(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree(oldData);
}
}   // namespace f4m_141bf31a0

// @f4 0x141bf3280
// NiUnionBV::Type   niunionbv.inl:17
namespace f4m_141bf3290 {
class NiUnionBV;

unsigned int NiUnionBV_Type(const NiUnionBV*)
{
    return 4u;
}
}   // namespace f4m_141bf3290

// @f4 0x141bf3290
// NiUnionBV::WhichObjectIntersect   niunionbv.inl:36
namespace f4m_141bf32a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int NiUnionBV_WhichObjectIntersect(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace f4m_141bf32a0
