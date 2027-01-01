#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>
#include <stddef.h>
#include <new>

// @f4 0x141bb25e0
// BSSkin::BoneData::LoadBinary   bsskininstance.cpp:59
namespace f4m_141bb25f0 {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t aiOffset);
    virtual uint64_t GetPosition() const;
    virtual void GetBufferInfo(void* arInfo);

    size_t Read(void* pvBuffer, size_t stBytes) {
        const size_t stRead = DoRead(pvBuffer, stBytes);
        m_uiAbsoluteCurrentPos += stRead;
        return stRead;
    }

private:
    virtual size_t DoRead(void* pvBuffer, size_t stBytes);
    virtual size_t DoWrite(const void* pvBuffer, size_t stBytes);

public:
    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();

    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

class NiObject {
public:
    virtual ~NiObject();

    // Unbound callee at 0x141b94a40 (the pack names it NiObject::LinkObject).
    void NiObject_LoadBinary(NiStream& arStream);

    long m_uiRefCount;
};

class NiBound {
public:
    void LoadBinary(NiStream& arStream);

    float fCenterX;
    float fCenterY;
    float fCenterZ;
    float fRadius;
};

class NiTransform {
public:
    void LoadBinary(NiStream& arStream);

    float m_pEntry[3][3];
    float fTranslateX;
    float fTranslateY;
    float fTranslateZ;
    float fScale;
};

namespace BSSkin {

struct __declspec(align(16)) BoundTransform {
    NiBound Bound;
    NiTransform Transform;
};

}  // namespace BSSkin

template <unsigned int ALIGN>
struct BSTAlignedHeapArrayAllocator {
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int auiSize);

    struct Range {
        explicit Range(const BSTArray& arArray) {
            pFirst = pLast = nullptr;
            if (arArray.size) {
                pFirst = static_cast<T*>(arArray.data);
                pLast = pFirst + arArray.size;
            }
        }

        T* pFirst;
        T* pLast;
    };
};

namespace BSSkin {

class BoneData : public NiObject {
public:
    virtual void LoadBinary(NiStream& arStream);

    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> DataA;
};

}  // namespace BSSkin

// src: PC_PDB_2019 0x141bb25f0
void BSSkin::BoneData::LoadBinary(NiStream& arStream) {
    NiObject::NiObject_LoadBinary(arStream);
    unsigned int uibones;
    arStream.m_pkIstr->Read(&uibones, sizeof(uibones));
    DataA.SetSize(uibones);
    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::Range kRange(DataA);
    for (BoundTransform* pIter = kRange.pFirst; pIter != kRange.pLast; ++pIter) {
        pIter->Bound.LoadBinary(arStream);
        pIter->Transform.LoadBinary(arStream);
    }
}
}   // namespace f4m_141bb25f0

// @f4 0x141bb2690
// BSSkin::BoneData::LinkObject   bsskininstance.cpp:100
namespace f4m_141bb26a0 {
void NiObject_LinkObject();

void BSSkin_BoneData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141bb26a0

// @f4 0x141bb26a0
// BSSkin::BoneData::RegisterStreamables   bsskininstance.cpp:110
namespace f4m_141bb26b0 {
void NiObject_RegisterStreamables();

void BSSkin_BoneData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141bb26b0

// @f4 0x141bb26b0
// BSSkin::BoneData::SaveBinary   bsskininstance.cpp:80
namespace f4m_141bb26c0 {
// Writes a skin's bone data (one bounding sphere and bone-to-skin transform per bone) to a stream.

class NiStream;

// A Gamebryo stream over a file or buffer.  src: PC_PDB_2019 (class name)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual size_t DoWrite(const void* buffer, size_t bytes);  // src: reasoned name

    size_t Write(const void* buffer, size_t bytes)
    {
        size_t written = DoWrite(buffer, bytes);
        absoluteCurrentPos += written;
        return written;
    }

    size_t absoluteCurrentPos;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class NiStream {
public:
    virtual ~NiStream();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;

    NiBinaryStream* output;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    // src: PC_PDB_2019 0x141b94a80
    virtual void SaveBinary(NiStream& stream);
};

// src: PC_PDB_2019 (class name)
class NiBound {
public:
    // src: PC_PDB_2019 0x141bb2570
    void SaveBinary(NiStream& stream);

    NiPoint3 center;
    float radius;
};

// A rotation matrix whose rows are padded to four floats.  src: PC_PDB_2019 (class name)
class NiMatrix3 {
public:
    float entry[3][4];
};

// src: PC_PDB_2019 (class name)
class NiTransform {
public:
    // src: PC_PDB_2019 0x141b900c0
    void SaveBinary(NiStream& stream);

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

namespace BSSkin {

// src: PC_PDB_2019 (class name)
class BoneData : public NiObject {
public:
    // One bone's bounds and transform.  src: reasoned name
    struct BoneTransforms {
        NiBound boundingSphere;
        NiTransform boneToSkin;
    };

    void SaveBinary(NiStream& stream);

    // A BSTArray of BoneTransforms.
    class TransformArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        class iterator {
        public:
            iterator(BoneTransforms* data, uint32_t size, uint32_t index) : current(size == 0 ? 0 : data + index) {}
            BoneTransforms& operator*() const { return *current; }
            iterator& operator++()
            {
                ++current;
                return *this;
            }
            bool operator!=(const iterator& other) const { return current != other.current; }

            BoneTransforms* current;
        };

        iterator begin() { return iterator(static_cast<BoneTransforms*>(data), size, 0); }
        iterator end() { return iterator(static_cast<BoneTransforms*>(data), size, size); }
    };

    TransformArray transforms;
};

// src: PC_PDB_2019 0x141bb26c0
void BoneData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    uint32_t count = transforms.size;
    stream.output->Write(&count, sizeof(count));
    for (auto& bone : transforms) {
        bone.boundingSphere.SaveBinary(stream);
        bone.boneToSkin.SaveBinary(stream);
    }
}

}
}   // namespace f4m_141bb26c0

// @f4 0x141bb2750
// BSSkin::BoneData::IsEqual   bsskininstance.cpp:119
namespace f4m_141bb2760 {
void NiObject_IsEqual();

void BSSkin_BoneData_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace f4m_141bb2760

// @f4 0x141bb2760
// BSSkin::BoneData::CreateObject   bsskininstance.cpp:52
namespace f4m_141bb2770 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBoneData = 0x3d
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    __declspec(nothrow) NiObject();
};

// Constructors of the aligned array's pieces are bound by address in the symbol map.
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* array);

struct BoneDataArray
{
    BoneDataArray()
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(allocatorState);
        BSTArrayBase_ctor(&base);
    }

    unsigned char allocatorState[16];
    BSTArrayBase base;
    unsigned char tail[4];
};

static_assert(sizeof(BoneDataArray) == 24, "layout");

namespace BSSkin
{

class BoneData : public NiObject
{
public:
    static NiObject* CreateObject();

private:
    BoneData() {}

    BoneDataArray DataA;
};

static_assert(sizeof(BoneData) == 40, "layout");

} // namespace BSSkin

// src: PC_PDB_2019 0x141bb2770
NiObject* BSSkin::BoneData::CreateObject()
{
    AutoMemContext context(kBoneData);
    return new BSSkin::BoneData;
}
}   // namespace f4m_141bb2770

// @f4 0x141bb2830
// BSSkin::Instance::CreateClone   bsskininstance.cpp:555
namespace f4m_141bb2840 {
class BSSkinInstance;

bool BSSkin_Instance_NeedClone(BSSkinInstance* instance, void* description);
BSSkinInstance* BSSkin_Instance_MakeClone(BSSkinInstance* instance, void* description);

// BSSkin::Instance, virtual function slot 26.
BSSkinInstance* BSSkin_Instance_CreateClone(BSSkinInstance* instance, void* description)
{
    if (BSSkin_Instance_NeedClone(instance, description))
        return BSSkin_Instance_MakeClone(instance, description);
    return instance;
}
}   // namespace f4m_141bb2840

// @f4 0x141bb2880
// BSSkin::Instance::CopyMembers   bsskininstance.cpp:731
namespace f4m_141bb2890 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
};

class NiAVObject;
class NiPoint3A;
class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    void CopyMembers(NiObject* apDest, NiCloningProcess& arProcess);
};

namespace BSSkin
{
    // The bone bounds and transforms, a BSTArray<BoundTransform> on a 16-byte aligned heap allocator. Its
    // allocator's type name cannot be declared here, so SetSize is called through its placeholder.
    class BoundTransformArray
    {
    public:
        bool BSTArray_SetSize(unsigned int auiSize);  // BSTArray<BSSkin::BoundTransform, ...>::SetSize

        void* data;
        unsigned int capacity;
        unsigned int size;
    };

    class BoneData : public NiRefObject
    {
    public:
        BoundTransformArray TransformsA;
    };

    class Instance : public NiObject
    {
    public:
        void CopyMembers(Instance* apDest, NiCloningProcess& arProcess);
        void SetScales(const NiPoint3A* apScales, unsigned int auiCount);

        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
        NiPointer<BoneData> spBoneData;
        const NiAVObject* pRootParent;
        NiPoint3A* pScaleA;
        BSSpinLock ProcessingBonesLock;
        NiTransform kPivotOriginOffset;
    };
}

// src: PC_PDB_2019 0x141bb2890
void BSSkin::Instance::CopyMembers(Instance* apDest, NiCloningProcess& arProcess)
{
    NiObject::CopyMembers(apDest, arProcess);

    apDest->spBoneData = spBoneData;

    unsigned int uiBones = BoneTransA.size;
    apDest->BoneA.SetSize(uiBones);
    apDest->BoneTransA.SetSize(uiBones);
    if (apDest->spBoneData.m_pObject)
        apDest->spBoneData.m_pObject->TransformsA.BSTArray_SetSize(uiBones);

    apDest->kPivotOriginOffset = kPivotOriginOffset;

    if (pScaleA)
        apDest->SetScales(pScaleA, BoneTransA.size);
}
}   // namespace f4m_141bb2890

// @f4 0x141bb29e0
// BSSkin::Instance::LoadBinary   bsskininstance.cpp:755
namespace f4m_141bb29f0 {
// Forward declarations
class NiStream;
class NiTransform;
class NiPoint3A;

// Callees
void NiObject_LoadBinary(void* pThis, NiStream& arStream); // NiObject::LoadBinary
unsigned int NiStream_ReadLinkID(NiStream& arStream); // NiStream::ReadLinkID
void NiTransform_LoadBinary(NiTransform* pkTransform, NiStream& arStream); // NiTransform::LoadBinary
unsigned int NiStream_ReadMultipleLinkIDs(NiStream& arStream); // NiStream::ReadMultipleLinkIDs
void BSTArray_SetSize_2(void* pkArray, unsigned int uiSize); // BSTArray::SetSize
void BSTArray_SetSize_3(void* pkArray, unsigned int uiSize); // BSTArray::SetSize
void BSTArray_SetSize(void* pkArray, unsigned int uiSize); // BSTArray::SetSize
void* MemoryManager_UpdateInitState(void* cbuffer, void* pInitFence); // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* cbuffer, unsigned __int64 size, unsigned int alignment, bool alignmentRequired); // MemoryManager::Allocate
void NiPoint3_LoadBinary(NiPoint3A* pkPoint, NiStream& arStream); // NiPoint3::LoadBinary

extern "C" const float DAT_142c48d60;
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

struct BSStreamHeader {
    unsigned int uiVersion; // offset 0 (0x8 in NiStream)
};

struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes); // slot 5 (offset 0x28)
    unsigned __int64 m_uiAbsoluteCurrentPos; // offset 8
};

class NiStream {
public:
    void** __vftable; // 0
    BSStreamHeader m_BSStreamHeader; // offset 8
    char padC[0x398 - 0xC];
    NiBinaryStream* m_pkIstr; // offset 0x398 (920)
};

class NiTransform {
public:
    char pad0[0x3c];
    float m_fScale; // 0x3c
};

class NiPoint3A {
public:
    void* operator new[](size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }
    float x, y, z;
    unsigned int pad;
};

namespace BSSkin {
struct BoneData {
    char pad0[0x10];
    BSTArrayBase DataA; // 0x10
};

class Instance {
public:
    virtual void LoadBinary(NiStream& arStream); // src: PC_PDB_2019 0x141bb29f0

    char pad8[8]; // 0x08
    char BoneA[0x18]; // 0x10
    char BoneTransA[0x18]; // 0x28
    BoneData* spBoneData; // 0x40
    void* pRootParent; // 0x48
    NiPoint3A* pScaleA; // 0x50
};
}

// BSSkin::Instance::LoadBinary // src: PC_PDB_2019 0x141bb29f0
void BSSkin::Instance::LoadBinary(NiStream& arStream)
{
    NiObject_LoadBinary(this, arStream);
    NiStream_ReadLinkID(arStream);
    NiStream_ReadLinkID(arStream);

    if (arStream.m_BSStreamHeader.uiVersion < 0x71) {
        NiTransform rootParentToSkin;
        rootParentToSkin.m_fScale = DAT_142c48d60;
        NiTransform_LoadBinary(&rootParentToSkin, arStream);
    }

    unsigned int multipleLinkIDs = NiStream_ReadMultipleLinkIDs(arStream);
    BSTArray_SetSize_2(&this->BoneA, multipleLinkIDs);
    BSTArray_SetSize_3(&this->BoneTransA, multipleLinkIDs);

    BoneData* pBoneData = this->spBoneData;
    if (pBoneData != nullptr) {
        BSTArray_SetSize(&pBoneData->DataA, multipleLinkIDs);
    }

    if (arStream.m_BSStreamHeader.uiVersion >= 0x79) {
        NiBinaryStream* istr = arStream.m_pkIstr;
        unsigned int uiscales = 0;
        istr->m_uiAbsoluteCurrentPos += istr->DoRead(&uiscales, sizeof(uiscales));
        if (uiscales != 0) {
            this->pScaleA = new NiPoint3A[uiscales];
            for (unsigned int i = 0; i < uiscales; ++i) {
                NiPoint3_LoadBinary(&this->pScaleA[i], arStream);
            }
        }
    }
}
}   // namespace f4m_141bb29f0

// @f4 0x141bb2b30
// BSSkin::Instance::LinkObject   bsskininstance.cpp:821
namespace f4m_141bb2b40 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator cbegin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator cend() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: Gamebryo (NiObject)
class NiObject : public NiRefObject
{
};

class NiTransform;

// src: PC_PDB_2019 (NiAVObject: its world transform at 0x70)
class NiAVObject : public NiObject
{
public:
    char cData10[0x70 - 0x10];
    char cWorld[0x34];   // NiTransform at 0x70

    NiTransform* GetWorldTransform() { return reinterpret_cast<NiTransform*>(cWorld); }
};

// src: Gamebryo (NiStream)
class NiStream
{
public:
    NiObject* GetObjectFromLinkID();
    unsigned int GetNumberOfLinkIDs();
};

namespace BSSkin
{
    // src: PC_PDB_2019 (BSSkin::BoneData)
    class BoneData : public NiObject
    {
    };

    // src: PC_PDB_2019 (BSSkin::Instance: the bones at 0x10, their world transforms at 0x28, the bone data at 0x40 and the
    // skeleton root at 0x48)
    class Instance : public NiObject
    {
    public:
        virtual void LinkObject(NiStream& arStream);

        void NiObject_LinkObject(NiStream& arStream);   // NiObject::LinkObject

        BSTArray<NiAVObject*> Bones;                   // 0x10
        BSTArray<NiTransform*> BoneWorldTransforms;    // 0x28
        NiPointer<BoneData> spBoneData;                // 0x40
        NiAVObject* pRootParent;                       // 0x48
    };

    // Resolves the stream links: the skeleton root, the bone data and each bone, then caches the bones' world transforms.
    // src: PC_PDB_2019 0x141bb2b40
    void Instance::LinkObject(NiStream& arStream)
    {
        NiObject_LinkObject(arStream);
        pRootParent = static_cast<NiAVObject*>(arStream.GetObjectFromLinkID());
        spBoneData = static_cast<BoneData*>(arStream.GetObjectFromLinkID());
        arStream.GetNumberOfLinkIDs();
        for (NiAVObject **ppBone = Bones.begin(), **ppEnd = Bones.end(); ppBone != ppEnd; ++ppBone)
            *ppBone = static_cast<NiAVObject*>(arStream.GetObjectFromLinkID());
        uint32_t uiIndex = 0;
        for (BSTArray<NiAVObject*>::const_iterator it = Bones.cbegin(), itEnd = Bones.cend(); it != itEnd; ++it)
        {
            BoneWorldTransforms[uiIndex] = *it ? (*it)->GetWorldTransform() : 0;
            ++uiIndex;
        }
    }
}
}   // namespace f4m_141bb2b40

// @f4 0x141bb2c40
// BSSkin::Instance::RegisterStreamables   bsskininstance.cpp:849
namespace f4m_141bb2c50 {
class Child_141bb2c50
{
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
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Visit(void* context);      // slot 29
};

bool NiObject_RegisterStreamables(void* self);

struct Instance_141bb2c50
{
    char pad00[0x10];
    Child_141bb2c50** data;         // 0x10
    uint32_t capacity;              // 0x18
    uint32_t pad1c;
    uint32_t size;                  // 0x20
    char pad24[0x1c];
    Child_141bb2c50* child40;       // 0x40
    Child_141bb2c50* child48;       // 0x48

    Child_141bb2c50** begin() { return size == 0 ? 0 : data; }
    Child_141bb2c50** end() { return size == 0 ? 0 : data + size; }
};

bool BSSkin_Instance_RegisterStreamables(Instance_141bb2c50* self, void* context)
{
    if (!NiObject_RegisterStreamables(self))
        return false;
    if (self->child48)
        self->child48->Visit(context);
    self->child40->Visit(context);
    Child_141bb2c50** it = self->begin();
    Child_141bb2c50** last = self->end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->Visit(context);
    }
    return true;
}
}   // namespace f4m_141bb2c50

// @f4 0x141bb2cf0
// BSSkin::Instance::SaveBinary   bsskininstance.cpp:791
namespace f4m_141bb2d00 {
class SaveStream {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t Write(const void* buffer, uint64_t size);

    uint64_t position;
};

class SaveObject;

class Saver {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void WriteObject(SaveObject* object);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    SaveStream* stream;  // 3A0
};

struct Entry {
    uint64_t unk00;
    uint64_t unk08;
};

void NiObject_SaveBinary(void* object, Saver* saver);
void NiPoint3_SaveBinary(Entry* entry, Saver* saver);

struct ObjectIterator {
    SaveObject** ptr;

    ObjectIterator(SaveObject** p) : ptr(p) {}
    SaveObject* operator*() const { return *ptr; }
    ObjectIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const ObjectIterator& other) const { return ptr != other.ptr; }
};

struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ObjectIterator begin() { return base.size == 0 ? 0 : (SaveObject**)allocator.data; }
    ObjectIterator end() { return base.size == 0 ? 0 : (SaveObject**)allocator.data + base.size; }
};

struct SaveNode {
    uint64_t unk00;
    uint64_t unk08;
    ObjectArray children;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t entryCount;
    uint32_t unk3c;
    SaveObject* first;
    SaveObject* second;
    Entry* entries;

};

// Writes the base data, the two linked objects, the child objects and the entries.
void BSSkin_Instance_SaveBinary(SaveNode* node, Saver* saver)
{
    NiObject_SaveBinary(node, saver);
    saver->WriteObject(node->second);
    saver->WriteObject(node->first);

    uint32_t count = node->entryCount;
    SaveStream* stream = saver->stream;
    stream->position += stream->Write(&count, 4);

    for (SaveObject* object : node->children)
        saver->WriteObject(object);

    Entry* list = node->entries;
    uint32_t written = list ? count : 0;
    stream = saver->stream;
    stream->position += stream->Write(&written, 4);
    if (written) {
        for (uint32_t i = 0; i < written; ++i)
            NiPoint3_SaveBinary(&list[i], saver);
    }
}
}   // namespace f4m_141bb2d00

// @f4 0x141bb2e00
// BSSkin::Instance::IsEqual   bsskininstance.cpp:877
namespace f4m_141bb2e10 {
void NiObject_IsEqual();

void BSSkin_Instance_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace f4m_141bb2e10

// @f4 0x141bb2f70
// BSSkin::Instance::~Instance   bsskininstance.cpp:322
namespace f4m_141bb2f80 {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();
void NiAlignedFree(void* handle) throw();

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class SkinArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~SkinArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;   // 0x08
};

class RefCounted_141bb2f80
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long refCount;
};

struct SharedRef_141bb2f80
{
    ~SharedRef_141bb2f80() throw()
    {
        RefCounted_141bb2f80* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }

    RefCounted_141bb2f80* object;
};

namespace BSSkin
{
// src: RTTI (class name)
class Instance : public NiRefObject
{
public:
    virtual ~Instance() throw();

    SkinArray<void*> nodes;             // 0x10
    SkinArray<void*> transforms;        // 0x28
    SharedRef_141bb2f80 skinData;       // 0x40
    void* unknown48;                    // 0x48
    void* buffer;                       // 0x50
    char unknown58[0x48];               // 0x58
    void* handleA;                      // 0xa0
    void* handleB;                      // 0xa8
};
}

BSSkin::Instance::~Instance() throw()
{
    void* memory = buffer;
    if (memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
        buffer = 0;
    }
    NiAlignedFree(handleA);
    NiAlignedFree(handleB);
}
}   // namespace f4m_141bb2f80

// @f4 0x141bb3070
// BSSkin::Instance::PostLinkObject   bsskininstance.cpp:841
namespace f4m_141bb3080 {
// Does nothing (an empty override or callback).
void BSSkin_Instance_PostLinkObject()
{
}
}   // namespace f4m_141bb3080

// @f4 0x141bb3080
// BSSkin::Instance::UpdateModelBound   bsskininstance.cpp:420
namespace f4m_141bb3090 {
extern const __m128 DirectX_g_XMIdentityR3;
extern __declspec(align(16)) const float DirectX_g_XMOne[4];
extern const __m128 DAT_142e16700;
extern __declspec(align(16)) const float vhalf[4];
extern __declspec(align(16)) const float vradMerge[4];
extern const __m128 vemptyBound;

struct __declspec(align(16)) PackedVector
{
    float values[4];
    PackedVector(__m128 v) { _mm_store_ps(values, v); }
    __m128 andNot(__m128 v) const { return _mm_andnot_ps(*this, v); }
    operator __m128() const { return _mm_load_ps(values); }
};

template <int lane> inline __m128 splat(__m128 v)
{
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(lane, lane, lane, lane));
}

inline __m128 selectComponents(__m128 mask, __m128 a, __m128 b)
{
    return _mm_or_ps(_mm_and_ps(mask, b), PackedVector(mask).andNot(a));
}

class __declspec(align(16)) NiBound
{
  public:
    NiPoint3 m_kCenter;
    float m_fRadius;
    NiBound(__m128 bound) { _mm_store_ps(&m_kCenter.x, bound); }
    __m128 packed() const { return _mm_load_ps(&m_kCenter.x); }
};

template <class Vector> static inline __m128 rotate(const NiTransform& transform, const __m128& point)
{
    __m128 x = _mm_mul_ps(splat<0>(point), _mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt));
    Vector yAxis = _mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt);
    __m128 y = _mm_mul_ps(splat<1>(point), yAxis);
    __m128 z = _mm_mul_ps(splat<2>(point), _mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

template <class Vector> static inline __m128 transformSphere(const NiTransform& transform, const __m128& sphere)
{
    __m128 factor = splat<3>(_mm_load_ps(&transform.m_Translate.x));
    __m128 center =
        _mm_add_ps(_mm_mul_ps(rotate<Vector>(transform, sphere), factor), _mm_load_ps(&transform.m_Translate.x));
    return selectComponents(DAT_142e16700, center, _mm_mul_ps(factor, sphere));
}

static inline void inverse(const NiTransform& transform, NiTransform& result)
{
    __m128 z = _mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt);
    __m128 x = _mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt);
    __m128 w = DirectX_g_XMIdentityR3;
    PackedVector xyLow = _mm_shuffle_ps(x, y, 0x44);
    PackedVector xyHigh = _mm_shuffle_ps(x, y, 0xee);
    __m128 translation = _mm_load_ps(&transform.m_Translate.x);
    PackedVector zwLow = _mm_shuffle_ps(z, w, 0x44);
    PackedVector zwHigh = _mm_shuffle_ps(z, w, 0xee);
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, _mm_shuffle_ps(xyLow, zwLow, 0x88));
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, _mm_shuffle_ps(xyLow, zwLow, 0xdd));
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, _mm_shuffle_ps(xyHigh, zwHigh, 0x88));
    __m128 inverseScale = _mm_div_ps(_mm_load_ps(DirectX_g_XMOne), splat<3>(translation));
    __m128 shift = _mm_mul_ps(rotate<__m128>(result, _mm_sub_ps(_mm_setzero_ps(), translation)), inverseScale);
    shift = _mm_shuffle_ps(shift, shift, 0x27);
    shift = _mm_move_ss(shift, inverseScale);
    _mm_store_ps(&result.m_Translate.x, _mm_shuffle_ps(shift, shift, 0x27));
}

inline __m128 sumSquaresXYZ(__m128 difference)
{
    __m128 sum = _mm_mul_ps(difference, difference);
    __m128 zy = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, zy);
    zy = splat<1>(zy);
    sum = _mm_add_ss(sum, zy);
    return splat<0>(sum);
}

// The fourth lane holds radius. If either sphere contains the other, keep the larger one.
inline __m128 mergeSpheres(__m128 a, __m128 b)
{
    __m128 comparison = splat<3>(_mm_cmple_ps(a, b));
    __m128 half = _mm_load_ps(vhalf);
    __m128 mask = _mm_load_ps(vradMerge);
    __m128 one = _mm_load_ps(DirectX_g_XMOne);
    PackedVector difference = _mm_sub_ps(a, b);
    PackedVector distance = _mm_sqrt_ps(sumSquaresXYZ(difference));
    __m128 scaledDelta = _mm_mul_ps(_mm_add_ps(distance, difference), half);
    __m128 reciprocal = _mm_div_ps(one, distance);
    __m128 radius = _mm_mul_ps(_mm_add_ps(_mm_add_ps(distance, b), a), half);
    __m128 weight = _mm_mul_ps(scaledDelta, reciprocal);
    __m128 center = _mm_add_ps(_mm_mul_ps(splat<3>(weight), difference), b);
    __m128 merged = selectComponents(mask, center, radius);
    __m128 absolute = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), difference), difference);
    __m128 contained = splat<3>(_mm_cmple_ps(distance, absolute));
    __m128 larger = selectComponents(comparison, a, b);
    return selectComponents(contained, merged, larger);
}

template <class T> struct SkinIterator
{
    T* cursor;

    SkinIterator(T* p) : cursor(p) {}
    SkinIterator& operator++()
    {
        ++cursor;
        return *this;
    }
    T& operator*() const { return *cursor; }
    T* operator->() const { return cursor; }
    bool operator!=(const SkinIterator& other) const { return cursor != other.cursor; }
};

class NiAVObject : public NiObject
{
  public:
    unsigned char objectNet[24];
    NiAVObject* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

template <class T> struct SkinArray : BSTArray<T, BSTArrayHeapAllocator>
{
    T* storage() const { return static_cast<T*>(data); }
    T* begin() const { return !size ? 0 : storage(); }
    T* end() const { return !size ? 0 : storage() + size; }
};

namespace BSSkin
{
struct BoundTransform
{
    NiBound Bound;
    NiTransform Transform;
};
class BoneData : public NiObject
{
  public:
    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> DataA;
    BoundTransform* begin() const { return !DataA.size ? 0 : static_cast<BoundTransform*>(DataA.pBuffer); }
};
class Instance : public NiObject
{
  public:
    BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    SkinArray<const NiTransform*> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
    void UpdateModelBound(NiBound& arBound);
};
}

// src: PC_PDB_2019 0x141bb3090
void BSSkin::Instance::UpdateModelBound(NiBound& arBound)
{
    SkinIterator<const NiTransform*> bone = BoneTransA.begin();
    SkinIterator<BSSkin::BoundTransform> entry = spBoneData->begin();
    __m128 bound =
        (*bone ? NiBound(transformSphere<PackedVector>(**bone, entry->Bound.packed())) : NiBound(vemptyBound)).packed();
    while (++bone != SkinIterator<const NiTransform*>(BoneTransA.end()))
    {
        ++entry;
        if (*bone)
            bound = mergeSpheres(bound, transformSphere<__m128>(**bone, entry->Bound.packed()));
    }
    NiTransform worldToRootParent;
    worldToRootParent.m_fScale = 1.0f;
    inverse(pRootParent->m_kWorld, worldToRootParent);
    _mm_store_ps(&arBound.m_kCenter.x, transformSphere<__m128>(worldToRootParent, bound));
}
}   // namespace f4m_141bb3090

// @f4 0x141bb3390
// BSSkin::Instance::MakeClone   bsskininstance.cpp:542
namespace f4m_141bb33a0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct Created;
struct Owner;

Created* BSSkin_Instance_ctor(void* a_memory);
void BSSkin_Instance_CopyMembers(Owner* a_owner, Created* a_created, void* a_context);
void BSSkin_Instance_PostCopy(Owner* a_owner, Created* a_created, void* a_context);

Created* BSSkin_Instance_MakeClone(Owner* a_owner, void* a_context)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(0xC0, 0x10, true);
	Created* created = memory ? BSSkin_Instance_ctor(memory) : 0;
	BSSkin_Instance_CopyMembers(a_owner, created, a_context);
	BSSkin_Instance_PostCopy(a_owner, created, a_context);
	return created;
}
}   // namespace f4m_141bb33a0

// @f4 0x141bb3560
// BSSkin::Instance::MakeBonesReal   bsskininstance.cpp:641
namespace f4m_141bb3570 {
struct NiMatrix3
{
    float entry[3][4];
};

struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiNode;

class NiObjectNET : public NiObject
{
public:
    void* name;
    void* controllers;
    void* extraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    float worldBound[4];
    void* collisionObject;
    uint64_t flags;
    uint64_t unk110;
    uint64_t unk118;
};

class NiNode : public NiAVObject
{
public:
    BSTArrayHeapAllocator childrenAllocator;
    BSTArrayBase children;
    uint64_t unk138;
};

class BSFlattenedBoneTree : public NiNode
{
public:
    // One flattened bone; its world transform sits at 0x40.
    struct Bone
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        NiTransform world;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
    };

    // src: PC_PDB_2019 0x141bb3570 (callees)
    static const BSFlattenedBoneTree* Find(const NiAVObject* a_root, int a_depth);
    NiNode* GetOrCreateBoneNode(int a_index, bool& a_created);

    // Index of the bone whose world transform is a_world, or -1.  src: reasoned name
    int64_t GetBoneIndex(const NiTransform* a_world) const
    {
        const char* address = reinterpret_cast<const char*>(a_world);
        const char* first = reinterpret_cast<const char*>(bones);
        int64_t index = -1;
        if (address >= first && address < reinterpret_cast<const char*>(bones + boneCount)) {
            index = static_cast<size_t>(address - first) / sizeof(Bone);
            if (a_world != &bones[index].world) {
                index = -1;
            }
        }
        return index;
    }

    int32_t boneCount;
    Bone* bones;
};

namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        void MakeBonesReal();

        BSTArrayHeapAllocator bonesAllocator;
        BSTArrayBase bones;
        BSTArrayHeapAllocator worldTransformsAllocator;
        BSTArrayBase worldTransforms;
        void* boneData;
        NiAVObject* rootNode;
    };
}

// Replaces the skin's flattened bone references with real bone nodes.
// src: PC_PDB_2019 0x141bb3570
void BSSkin::Instance::MakeBonesReal()
{
    BSFlattenedBoneTree* tree = const_cast<BSFlattenedBoneTree*>(BSFlattenedBoneTree::Find(rootNode, 2));
    if (tree) {
        bool created = false;
        for (uint32_t i = 0; i < worldTransforms.size; ++i) {
            NiNode** boneNodes = static_cast<NiNode**>(bonesAllocator.data);
            if (!boneNodes[i]) {
                const NiTransform** transforms = static_cast<const NiTransform**>(worldTransformsAllocator.data);
                int index = static_cast<int>(tree->GetBoneIndex(transforms[i]));
                if (index != 0) {
                    NiNode* node = tree->GetOrCreateBoneNode(index, created);
                    if (node && i < worldTransforms.size) {
                        static_cast<NiNode**>(bonesAllocator.data)[i] = node;
                        static_cast<const NiTransform**>(worldTransformsAllocator.data)[i] = &node->world;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141bb3570

// @f4 0x141bb36c0
// BSSkin::Instance::GetWorldToSkinTransform   bsskininstance.cpp:526
namespace f4m_141bb36d0 {
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

namespace BSSkin {

class BoneData;

class Instance : public NiObject {
public:
    void GetWorldToSkinTransform(NiTransform& arWorldToSkin) const;

    BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
    NiPoint3A* pScaleA;
    BSSpinLock ProcessingBonesLock;
    NiTransform kPivotOriginOffset;
    void* pvBoneMatrices;
    void* pvPrevBoneMatrices;
    unsigned int uiNumMatrices;
    unsigned int uiNumRegisters;
    unsigned int uiAllocatedSize;
    unsigned int uiFrameID;
};

// src: PC_PDB_2019 0x141bb36d0
void Instance::GetWorldToSkinTransform(NiTransform& arWorldToSkin) const
{
    using namespace DirectX;

    const NiTransform& kWorld = pRootParent->m_kWorld;

    XMMATRIX mRotation(
        _mm_load_ps(kWorld.m_Rotate.m_pEntry[0].m_pt),
        _mm_load_ps(kWorld.m_Rotate.m_pEntry[1].m_pt),
        _mm_load_ps(kWorld.m_Rotate.m_pEntry[2].m_pt),
        g_XMIdentityR3.v);
    XMMATRIX mInverseRotation;

    // Q14: DirectX::XMMatrixTranspose expanded so the translation/scale load sits before the last
    // row-pair shuffle and the 4th transposed row is written, matching register coloring (xmm1-xmm3).
    XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
    XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTranslateScale = _mm_load_ps(&kWorld.m_Translate.x);
    XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));

    mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
    mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));

    XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
    XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);

    _mm_store_ps(arWorldToSkin.m_Rotate.m_pEntry[0].m_pt, mInverseRotation.r[0]);
    _mm_store_ps(arWorldToSkin.m_Rotate.m_pEntry[1].m_pt, mInverseRotation.r[1]);
    _mm_store_ps(arWorldToSkin.m_Rotate.m_pEntry[2].m_pt, mInverseRotation.r[2]);

    XMVECTOR vRotatedTranslate =
        XMVectorSplatX(vNegTranslate) * mInverseRotation.r[0] +
        XMVectorSplatY(vNegTranslate) * mInverseRotation.r[1] +
        XMVectorSplatZ(vNegTranslate) * mInverseRotation.r[2];
    XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);

    XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
    vSwapped = _mm_move_ss(vSwapped, vInvScale);
    _mm_store_ps(&arWorldToSkin.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

}
}   // namespace f4m_141bb36d0

// @f4 0x141bb3780
// BSSkin::Instance::SetScales   bsskininstance.cpp:335
namespace f4m_141bb3790 {
void* __cdecl operator new[](size_t auiSize);

// src: PC_PDB_2019 0x141bb3790
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiPoint3 { public: float x, y, z; };

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A& operator=(const NiPoint3A& p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); return *this; }
    float w;
    static void operator delete[](void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }
};

namespace BSSkin {

class Instance
{
public:
    void SetScales(const NiPoint3A* apScaleA, unsigned int auiSize);
    char pad00[0x38];
    unsigned int uiBoneTransCount;   // +0x38 (BoneTransA size)
    char pad3c[0x14];
    NiPoint3A* pScaleA;              // +0x50
};

void Instance::SetScales(const NiPoint3A* apScaleA, unsigned int auiSize)
{
    if (apScaleA)
    {
        if (auiSize == uiBoneTransCount)
        {
            if (!pScaleA)
                pScaleA = new NiPoint3A[uiBoneTransCount];
            for (unsigned int i = 0; i < uiBoneTransCount; ++i)
                pScaleA[i] = apScaleA[i];
        }
    }
    else if (pScaleA)
    {
        delete[] pScaleA;
        pScaleA = 0;
    }
}

}
}   // namespace f4m_141bb3790

// @f4 0x141bb3850
// BSSkin::Instance::SetNumBones   bsskininstance.cpp:363
namespace f4m_141bb3860 {
struct Object;

struct Member10_Object
{
	char data[0x18];
};

struct Member28_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member28_Object k28;
	unsigned __int64 u40;
};

void BSTArray_SetSize_2(void*);
unsigned __int64 BSTArray_SetSize_3(void*, unsigned int);
void BSTArray_SetSize(unsigned __int64, unsigned int);

void BSSkin_Instance_SetNumBones(Object* apThis, unsigned int auiArg1)
{
	BSTArray_SetSize_2(&apThis->k10);
	unsigned __int64 r1 = BSTArray_SetSize_3(&apThis->k28, (unsigned int)auiArg1);
	unsigned __int64 v0 = apThis->u40;
	if (v0)
	{
	unsigned __int64 v1 = r1;
	BSTArray_SetSize(v0 + 0x10, (unsigned int)auiArg1);
	}
}
}   // namespace f4m_141bb3860

// @f4 0x141bb38a0
// BSSkin::Instance::PostCopy   bsskininstance.cpp:565
namespace f4m_141bb38b0 {
struct NiTransform {
  float rotation[3][4];
  float translation[3];
  float scale;
};
struct NiAVObject : NiObject {
  const char *name;
  void *controllers;
  void *extraData;
  NiAVObject *parent;
  NiTransform local;
  NiTransform world;
  float worldBound[4];
  NiTransform previousWorld;
  void *collisionObject;
  unsigned __int64 flags;
  size_t userData;
  float fadeAmount;
  signed char multType, meshLODFadingLevel, previousMeshLODFadingLevel,
      meshLODLevel;
};
struct BoneRecord {
  NiTransform local, world;
  unsigned short hierarchy[4];
  NiAVObject *node;
  void *recordMetadata[2];
};
struct BSFlattenedBoneTree : NiAVObject {
  void *childArrayVtable;
  NiAVObject **children;
  unsigned short childCapacity, childCount, filledChildren, growth;
  unsigned dirtyState;
  float meshLODFadeAmount;
  int boneCount;
  BoneRecord *bones;
  int indexOf(NiTransform *transform) const {
    size_t address = reinterpret_cast<size_t>(transform);
    size_t begin = reinterpret_cast<size_t>(bones);
    if (address >= begin &&
        address < reinterpret_cast<size_t>(bones + boneCount)) {
      size_t index = (reinterpret_cast<unsigned char *>(transform) -
                      reinterpret_cast<unsigned char *>(bones)) /
                     sizeof(BoneRecord);
      if (transform == &bones[index].world)
        return static_cast<int>(index);
    }
    return -1;
  }
};
extern BSFlattenedBoneTree *BSFlattenedBoneTree_Find(NiAVObject *, int);
extern NiAVObject *BSFlattenedBoneTree_GetBoneNode(BSFlattenedBoneTree *, int);
extern void BSCRC32_GenerateCRC(unsigned *, NiObject *, unsigned);
struct CloneEntry {
  NiObject *original;
  NiObject *clone;
  CloneEntry *next;
};
struct CloneMap {
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  CloneEntry *sentinel;
  void *storage;
  CloneEntry *entries;
  bool lookup(NiObject *key, NiAVObject *&result) const {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    CloneEntry *entry = entries;
    CloneEntry *match = 0;
    if (entry)
      entry += (static_cast<size_t>(capacity - 1) & hash);
    if (entry && entry->next) {
      do {
        if (entry->original == key) {
          match = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != sentinel);
    }
    bool found = match != 0;
    if (found)
      result = static_cast<NiAVObject *>(match->clone);
    return found;
  }
};

struct NiCloningProcess {
  CloneMap cloneMap;
};
template <class T> struct SkinArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct SkinInstance : NiObject {
  SkinArray<NiAVObject *> nodes;
  SkinArray<NiTransform *> transforms;
  void *skinData;
  NiAVObject *root;
};

// src: reasoned from BSSkin::Instance RTTI and the clone construction path.
void RemapClonedSkinBones(SkinInstance *source, SkinInstance *copy,
                          NiCloningProcess &process) {
  const CloneMap &map = process.cloneMap;
  NiAVObject *root = 0;
  BSFlattenedBoneTree *oldTree = 0;
  BSFlattenedBoneTree *newTree = 0;
  bool found = map.lookup(source->root, root);
  bool treesLoaded = false;
  copy->root = found ? root : source->root;
  for (unsigned i = 0; i < source->transforms.size; ++i) {
    NiAVObject *cloned = 0;
    if (source->nodes[i]) {
      copy->nodes[i] =
          map.lookup(source->nodes[i], cloned) ? cloned : source->nodes[i];
      copy->transforms[i] = &copy->nodes[i]->world;
    } else {
      copy->nodes[i] = 0;
      copy->transforms[i] = 0;
      if (!treesLoaded) {
        oldTree = BSFlattenedBoneTree_Find(source->root, 1);
        newTree = BSFlattenedBoneTree_Find(copy->root, 1);
        treesLoaded = true;
      }
      if (!oldTree)
        continue;
      NiTransform *originalTransform = source->transforms[i];
      int index = oldTree->indexOf(originalTransform);
      if (index < 0)
        continue;
      NiAVObject *node = BSFlattenedBoneTree_GetBoneNode(oldTree, index);
      if (node) {
        copy->nodes[i] = map.lookup(node, cloned) ? cloned : node;
        copy->transforms[i] = &copy->nodes[i]->world;
      } else if (newTree) {
        BoneRecord &bone = newTree->bones[index];
        copy->transforms[i] = bone.node ? &bone.node->world : &bone.world;
      }
    }
  }
}
}   // namespace f4m_141bb38b0

// @f4 0x141bb3c00
// BSSkin::Instance::NeedClone   bsskininstance.cpp:673
namespace f4m_141bb3c10 {
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    __forceinline bool Contains(K akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound != nullptr;
    }

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

class NiAVObject;

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTArrayOfPointers {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : data); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : data + size); }

    T* data;
    unsigned int capacity;
    uint32_t pad0C;
    unsigned int size;
    uint32_t pad14;
};

namespace BSSkin {
    // src: PC_PDB_2019 (class and member names)
    class Instance {
    public:
        virtual ~Instance();

        bool NeedClone(NiCloningProcess& arProcess) const;

        uint64_t uiRefCount;
        BSTArrayOfPointers<const NiAVObject*> BoneA;
        BSTArrayOfPointers<const void*> BoneTransA;
        void* spBoneData;
        const NiAVObject* pRootParent;
    };
}

// src: PC_PDB_2019 0x141bb3c10
bool BSSkin::Instance::NeedClone(NiCloningProcess& arProcess) const
{
    bool bNeed = arProcess.m_kCloneMap.Contains(reinterpret_cast<NiObject*>(const_cast<NiAVObject*>(pRootParent)));
    if (!bNeed) {
        for (auto iter = BoneA.begin(), last = BoneA.end(); iter != last; ++iter) {
            bNeed = arProcess.m_kCloneMap.Contains(reinterpret_cast<NiObject*>(const_cast<NiAVObject*>(*iter)));
            if (bNeed) {
                break;
            }
        }
    }
    return bNeed;
}
}   // namespace f4m_141bb3c10

// @f4 0x141bb3d50
// BSSkin::Instance::AllocBoneData   bsskininstance.cpp:376
namespace f4m_141bb3d60 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

class BSShaderPropertyLightData : public NiRefObject {
public:
    BSShaderPropertyLightData* BSSkin_BoneData_ctor(uint32_t count);

    uint8_t unk10[0x18];
};

struct LightDataPointer {
    __forceinline LightDataPointer& operator=(NiRefObject* other) {
        NiRefObject* old = object;
        if (old != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && !_InterlockedDecrement(&old->refCount)) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct LightingProperty {
    void BSSkin_Instance_AllocBoneData();

    uint8_t unk00[0x38];
    uint32_t lightCount;
    uint32_t pad3c;
    LightDataPointer lightData;
};

// Creates the light data on first use.
void LightingProperty::BSSkin_Instance_AllocBoneData() {
    if (!lightData.object) {
        void* memory = GetMemoryManager()->Allocate(0x28, 0, false);
        BSShaderPropertyLightData* data = memory ? static_cast<BSShaderPropertyLightData*>(memory)->BSSkin_BoneData_ctor(lightCount) : 0;
        lightData = data;
    }
}
}   // namespace f4m_141bb3d60

// @f4 0x141bb3e40
// BSSkin::RegisterLoaders   bsskininstance.cpp:1014
namespace f4m_141bb3e50 {
void BSSkin_BoneData_CreateObject();
void BSSkin_Instance_CreateObject();
void NiStream_RegisterLoader(const char*, void (*)());

void BSSkin_RegisterLoaders()
{
    NiStream_RegisterLoader("BSSkin::BoneData", BSSkin_BoneData_CreateObject);
    NiStream_RegisterLoader("BSSkin::Instance", BSSkin_Instance_CreateObject);
}
}   // namespace f4m_141bb3e50

// @f4 0x141bb3e80
// BSSkin::UnregisterLoaders   bsskininstance.cpp:1023
namespace f4m_141bb3e90 {
void NiStream_UnregisterLoader(const char* name);

void BSSkin_UnregisterLoaders()
{
    NiStream_UnregisterLoader("BSSkin::BoneData");
    NiStream_UnregisterLoader("BSSkin::Instance");
}
}   // namespace f4m_141bb3e90

// @f4 0x141bb3ed0
// <lambda_733ccdf060305fab4e61786d83cb8dec>::operator()   bsskininstance.cpp:68
namespace f4m_141bb3ee0 {
struct BinaryStream;
struct ExtraData
{
    uint8_t streamFields[0x40];
};

struct ObjectRecord
{
    uint64_t headerData[2];
    ExtraData extraData;
};

struct SaveContext
{
    BinaryStream* stream;
    uint32_t lambda_733ccdf0_op_call(ObjectRecord* record);
};

void NiBound_LoadBinary(ObjectRecord* record, BinaryStream* stream);
void NiTransform_LoadBinary(ExtraData* extraData, BinaryStream* stream);

uint32_t SaveContext::lambda_733ccdf0_op_call(ObjectRecord* record)
{
    NiBound_LoadBinary(record, stream);
    NiTransform_LoadBinary(&record->extraData, stream);
    return 1;
}
}   // namespace f4m_141bb3ee0

// @f4 0x141bb3f20
// <lambda_03bbe8c93473996734e7216816c86230>::operator()   bsskininstance.cpp:88
namespace f4m_141bb3f30 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

void NiBound_SaveBinary(Arg1*, unsigned __int64);
void NiTransform_SaveBinary(void*, unsigned __int64);

unsigned int lambda_03bbe8c9_op_call(Object* apThis, Arg1* apArg1)
{
	NiBound_SaveBinary(apArg1, apThis->u0);
	NiTransform_SaveBinary(&apArg1->k10, apThis->u0);
	return 1;
}
}   // namespace f4m_141bb3f30

// @f4 0x141bb3f80
// <lambda_f297fe0b494a1805b8eb32bfa3d8ca5e>::operator()   bsskininstance.cpp:680
namespace f4m_141bb3f90 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket_141bb3f90
{
    uint64_t key;       // 0x00
    uint64_t value;     // 0x08
    TableBucket_141bb3f90* next;  // 0x10
};

struct HashTable_141bb3f90
{
    uint8_t unk00[0xc];
    uint32_t mask;         // 0x0c
    uint8_t unk10[0x8];
    TableBucket_141bb3f90* end;      // 0x18
    uint8_t unk20[0x8];
    TableBucket_141bb3f90* buckets;  // 0x28
};

// A lookup request: where to report the result flag, the table, and where
// the found value goes.
struct LookupRequest_141bb3f90
{
    uint8_t* status;                 // 0x00
    HashTable_141bb3f90* table;      // 0x08
    uint64_t* out;                   // 0x10
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// Looks a key up in the request's table, stores the value and a found flag.
int lambda_f297fe0b_op_call(LookupRequest_141bb3f90* request, const uint64_t* key)
{
    uint64_t keyValue = *key;
    uint64_t* out = request->out;
    HashTable_141bb3f90* table = request->table;

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, keyValue, 0);

    TableBucket_141bb3f90* buckets = table->buckets;
    TableBucket_141bb3f90* found = nullptr;
    if (buckets != nullptr)
    {
        TableBucket_141bb3f90* bucket = &buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == keyValue)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    *request->status = any;

    int unfound = *request->status == 0;
    return unfound;
}
}   // namespace f4m_141bb3f90

// @f4 0x141bb40c0
// <lambda_32029d0509eb4b11c5f38e9af56c9bf0>::operator()   bsskininstance.cpp:802
namespace f4m_141bb40d0 {
struct Object;
struct Arg1;
class Type2_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned __int64 u0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};



unsigned int lambda_32029d05_op_call(Object* apThis, Arg1* apArg1)
{
	apThis->p0->V11(apArg1->u0);
	return 1;
}
}   // namespace f4m_141bb40d0

// @f4 0x141bb40f0
// <lambda_da81797ce682cb21a7966d785465a071>::operator()   bsskininstance.cpp:832
namespace f4m_141bb4100 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

unsigned int lambda_da81797c_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = NiStream_GetObjectFromLinkID(apThis->u0);
	apArg1->u0 = r0;
	return 1;
}
}   // namespace f4m_141bb4100

// @f4 0x141bb4130
// <lambda_9ad5cb3a795c6caeb5b9e7028fb5186d>::operator()   bsskininstance.cpp:860
namespace f4m_141bb4140 {
class FUN_141bb4140_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Apply(void* value); // 0xe8
};

// Reasoned: functor; applies the value to the target if any; continues.
struct FUN_141bb4140_Functor
{
    int32_t lambda_9ad5cb3a_op_call(FUN_141bb4140_Target** target);
    void* value; // 0x00
};

int32_t FUN_141bb4140_Functor::lambda_9ad5cb3a_op_call(FUN_141bb4140_Target** target)
{
    if (*target)
        (*target)->Apply(value);
    return 1;
}
}   // namespace f4m_141bb4140

// @f4 0x141bb42f0
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::ForEach<<lambda_03bbe8c93473996734e7216816c86230> >   bstarray.h:700
namespace f4m_141bb4300 {
class NiStream;

struct NiBound { void SaveBinary(NiStream& kStream); char data[0x10]; };
struct NiTransform { void SaveBinary(NiStream& kStream); char data[0x40]; };

struct BoundTransform
{
    NiBound kBound;
    NiTransform kTransform;
};

struct SaveFunctor_141bb4300
{
    NiStream* pStream;
};

struct BoundTransformArray_141bb4300
{
    BoundTransform* pData;
    uint32_t uiCapacity;
    uint32_t pad;
    uint32_t uiSize;
    int ForEach(const SaveFunctor_141bb4300& functor);
};

// src: PC_PDB_2019 0x141bb4300
int BoundTransformArray_141bb4300::ForEach(const SaveFunctor_141bb4300& functor)
{
    BoundTransform* last = 0;
    BoundTransform* it = 0;
    if (uiSize)
    {
        it = pData;
        last = it + uiSize;
    }
    BoundTransform* cur = it;
    for (; cur != last; ++cur)
    {
        cur->kBound.SaveBinary(*functor.pStream);
        cur->kTransform.SaveBinary(*functor.pStream);
    }
    return 1;
}
}   // namespace f4m_141bb4300

// @f4 0x141bb4360
// BSSkin::BoneData::ForEach<<lambda_03bbe8c93473996734e7216816c86230> >   bsskininstance.h:106
namespace f4m_141bb4370 {
struct Element
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x3f];
};

struct Array
{
    uint8_t unknown000[0x10];
    Element* begin;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void NiBound_SaveBinary(Element* element, void* source);
void NiTransform_SaveBinary(uint8_t* field, void* source);

void BSSkin_BoneData_ForEach(Array* array, void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
    {
        NiBound_SaveBinary(element, source);
        NiTransform_SaveBinary(&element->unknown010, source);
    }
}
}   // namespace f4m_141bb4370

// @f4 0x141bb43d0
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_32029d0509eb4b11c5f38e9af56c9bf0> >   bstarray.h:700
namespace f4m_141bb43e0 {
class Visitor_141bb43e0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Visit(void* item);
};

struct ItemList_141bb43e0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach(ItemList_141bb43e0* list, Visitor_141bb43e0** visitor)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
        (*visitor)->Visit(*it);
    return 1;
}
}   // namespace f4m_141bb43e0

// @f4 0x141bb4430
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::ForEach<<lambda_733ccdf060305fab4e61786d83cb8dec> >   bstarray.h:700
namespace f4m_141bb4440 {
struct LinkedPart
{
	void NiTransform_LoadBinary(void* a_context);
};

struct LinkedEntry
{
	void NiBound_LoadBinary(void* a_context);

	uint8_t    unk00[0x10];
	LinkedPart part;  // 10
	uint8_t    unk11[0x3F];
};

struct LinkedEntryArray
{
	LinkedEntry* begin() const { return size == 0 ? 0 : data; }
	LinkedEntry* end() const { return size == 0 ? 0 : data + size; }

	LinkedEntry* data;      // 00
	uint32_t     capacity;  // 08
	uint32_t     pad0C;     // 0C
	uint32_t     size;      // 10
};

uint32_t BSTArray_ForEach_2(LinkedEntryArray& a_entries, void* const& a_context)
{
	for (LinkedEntry* it = a_entries.begin(), *end = a_entries.end(); it != end; ++it) {
		it->NiBound_LoadBinary(a_context);
		it->part.NiTransform_LoadBinary(a_context);
	}
	return 1;
}
}   // namespace f4m_141bb4440

// @f4 0x141bb44a0
// BSSkin::BoneData::ForEach<<lambda_733ccdf060305fab4e61786d83cb8dec> >   bsskininstance.h:106
namespace f4m_141bb44b0 {
struct Element
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x3f];
};

struct Array
{
    uint8_t unknown000[0x10];
    Element* begin;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void NiBound_LoadBinary(Element* element, void* source);
void NiTransform_LoadBinary(uint8_t* field, void* source);

void BSSkin_BoneData_ForEach_2(Array* array, void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
    {
        NiBound_LoadBinary(element, source);
        NiTransform_LoadBinary(&element->unknown010, source);
    }
}
}   // namespace f4m_141bb44b0

// @f4 0x141bb4510
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_9ad5cb3a795c6caeb5b9e7028fb5186d> >   bstarray.h:700
namespace f4m_141bb4520 {
// Calls virtual slot 29 with the captured argument on every non-null object in the array; returns 1. Real name
// unknown.

class Element141bb4520
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Apply(void* argument);   // slot 29
};

struct ElementArray141bb4520 : BSTArrayHeapAllocator, BSTArrayBase
{
    Element141bb4520** begin() { Element141bb4520** p = 0; if (size) p = (Element141bb4520**)data; return p; }
    Element141bb4520** end() { Element141bb4520** p = 0; if (size) p = (Element141bb4520**)data + size; return p; }
};

int BSTArray_ForEach_3(ElementArray141bb4520& elements, void* const& argument)
{
    for (Element141bb4520** it = elements.begin(), **last = elements.end(); it != last; ++it) {
        if (*it)
            (*it)->Apply(argument);
    }
    return 1;
}
}   // namespace f4m_141bb4520

// @f4 0x141bb4580
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_da81797ce682cb21a7966d785465a071> >   bstarray.h:700
namespace f4m_141bb4590 {
class Source;

extern "C" void* NiStream_GetObjectFromLinkID(Source* source);

class ObjectArray
{
public:
    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_4(ObjectArray* object, Source* const& source)
{
    void** current = object->count == 0 ? 0 : object->items;
    void** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
        *current = NiStream_GetObjectFromLinkID(source);
    return 1;
}
}   // namespace f4m_141bb4590

// @f4 0x141bb4640
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_f297fe0b494a1805b8eb32bfa3d8ca5e> >   bstarray.h:712
namespace f4m_141bb4650 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_f297fe0b_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_5(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_f297fe0b_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141bb4650

// @f4 0x141bb4720
// BSVisit::TraverseScenegraphAVObjects<<lambda_19fcde819fd88690d42e58b084057a4c> >   bsnodevisitation.h:431
namespace f4m_141bb4730 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_19fcde81_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_19fcde81_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141bb4730

// @f4 0x141bb47f0
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::BSTArray<NiAVObject const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141bb4800 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141bb4800

// @f4 0x141bb4810
// BSTArray<NiTransform const *,BSTArrayHeapAllocator>::BSTArray<NiTransform const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141bb4820 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141bb4820

// @f4 0x141bb4830
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:72
namespace f4m_141bb4840 {
// The array object built here: the engine's heap allocator block, followed by
// the element count.  The element type is 0x50 bytes and never appears in this
// function.
class CountedArray : public BSTArrayHeapAllocator {
public:
    uint32_t count;  // 0x10: element count
};

void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* heap);
void BSTArrayBase_ctor(uint32_t* count);
void BSTArray_InitialSetup(CountedArray* array, uint32_t capacity, uint32_t count);

// Initialises the allocator block, then the element count, then grows the
// array to hold max(capacity, count) elements and default-constructs count.
CountedArray* BSTArray_ctor_3(CountedArray* array, uint32_t capacity, uint32_t count) {
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArray_InitialSetup(array, capacity, count);
    return array;
}
}   // namespace f4m_141bb4840

// @f4 0x141bb4880
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141bb4890 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141bb4890

// @f4 0x141bb4910
// BSSkin::BoneData::BoneData   bsskininstance.h:79
namespace f4m_141bb4920 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Member20_Object k20;
};

extern void* DAT_142e16438[];
void NiObject_ctor();
void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArray_InitialSetup(void*, unsigned int, unsigned int);

Object* BSSkin_BoneData_ctor(Object* apThis, unsigned int auiArg1)
{
	NiObject_ctor();
	apThis->pVtable = DAT_142e16438;
	BSTAlignedHeapArrayAllocatorBase_ctor(&apThis->k10);
	BSTArrayBase_ctor(&apThis->k20);
	BSTArray_InitialSetup(&apThis->k10, (unsigned int)auiArg1, (unsigned int)auiArg1);
	return apThis;
}
}   // namespace f4m_141bb4920

// @f4 0x141bb49f0
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::~BSTArray<NiAVObject const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141bb4a00 {
struct NiAVObject;  // NiAVObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiAVObjectPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141bb4a00

// @f4 0x141bb4a30
// BSTArray<NiTransform const *,BSTArrayHeapAllocator>::~BSTArray<NiTransform const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141bb4a40 {
struct NiTransform;  // NiTransform
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiTransform*, BSTArrayHeapAllocator>
struct NiTransformPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiTransformPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141bb4a40

// @f4 0x141bb4a70
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_141bb4a80 {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_3(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace f4m_141bb4a80

// @f4 0x141bb4af0
// NiPointer<BSSkin::BoneData>::~NiPointer<BSSkin::BoneData>   nismartpointer.h:119
namespace f4m_141bb4b00 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141bb4b00

// @f4 0x141bb4b70
// BSSkin::Instance::operator new   bsskininstance.h:129
namespace f4m_141bb4b80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSSkin_Instance_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141bb4b80

// @f4 0x141bb4bc0
// BSSkin::Instance::operator delete   bsskininstance.h:129
namespace f4m_141bb4bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSSkin_Instance_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141bb4bd0

// @f4 0x141bb4c00
// NiPointer<BSSkin::BoneData>::operator=   nismartpointer.h:143
namespace f4m_141bb4c10 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141bb4c10

// @f4 0x141bb4c40
// NiPointer<BSSkin::BoneData>::operator=   nismartpointer.h:155
namespace f4m_141bb4c50 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bb4c50

// @f4 0x141bb4d20
// BSSkin::BoneData::`scalar deleting destructor'
namespace f4m_141bb4d30 {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class BSTArrayHeapAllocator_FUN_141b11790
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11790() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
    uint32_t pad;
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_141bb4d30 : public BSTArrayHeapAllocator_FUN_141b11790, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_141bb4d30() throw()
    {
        if (data)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate();
            size = 0;
        }
    }
};

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;   // 0x08
};

namespace BSSkin
{
// src: RTTI (class name, virtual slot 0: deleting destructor)
class BoneData : public NiRefObject
{
public:

    void* BSSkin_BoneData_scalar_deleting_destructor(uint32_t flags);

    BSTArray_141bb4d30<void*> items;    // 0x10
};
}

void* BSSkin::BoneData::BSSkin_BoneData_scalar_deleting_destructor(uint32_t flags)
{
    this->BoneData::~BoneData();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141bb4d30

// @f4 0x141bb4dc0
// BSSkin::Instance::`scalar deleting destructor'
namespace f4m_141bb4dd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSSkin_Instance_dtor(void*, int);

void* BSSkin_Instance_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSkin_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bb4dd0

// @f4 0x141bb4e40
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141bb4e50 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfObjectPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_Clear(BSTArrayOfObjectPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_141bb4e50

// @f4 0x141bb4e70
// BSTArray<NiTransform const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141bb4e80 {
struct NiTransform;  // NiTransform

// BSTArray<NiTransform*, BSTArrayHeapAllocator>
struct NiTransformPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiTransformPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141bb4e80

// @f4 0x141bb4ea0
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141bb4eb0 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_2(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141bb4eb0

// @f4 0x141bb4ef0
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141bb4f00 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 NiPoint3_ZERO;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO), radius(0.0f) {}
};

struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};

namespace BSSkin {
struct BoundTransform {
    NiBound bound;
    NiTransform transform;
};
}

template <int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        unsigned capacity;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x141bb4f00
template <>
void BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    BSSkin::BoundTransform* next = static_cast<BSSkin::BoundTransform*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSSkin::BoundTransform;
}
}   // namespace f4m_141bb4f00

// @f4 0x141bb4f50
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141bb4f60 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141bb4f60

// @f4 0x141bb4f60
// BSTArray<NiTransform const *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141bb4f70 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_141bb4f70

// @f4 0x141bb4f70
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141bb4f80 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_141bb4f80

// @f4 0x141bb4f80
// BSSkin::BoneData::GetRTTI   bsskininstance.h:75
namespace f4m_141bb4f90 {
extern char BSSkin_BoneData_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSSkin_BoneData_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSSkin_BoneData_GetRTTI() const
{
    return &BSSkin_BoneData_ms_RTTI;
}
}   // namespace f4m_141bb4f90

// @f4 0x141bb4f90
// BSSkin::Instance::GetRTTI   bsskininstance.h:122
namespace f4m_141bb4fa0 {
extern char BSSkin_Instance_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSSkin_Instance_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSSkin_Instance_GetRTTI() const
{
    return &BSSkin_Instance_ms_RTTI;
}
}   // namespace f4m_141bb4fa0

// @f4 0x141bb4fa0
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141bb4fb0 {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c6b140[];

uint64_t BSTArray_InitialReserve(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c6b140);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(arg2), 0x50);
    return callResult1;
}
}   // namespace f4m_141bb4fb0

// @f4 0x141bb4fe0
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialSetup   bstarray.inl:1495
namespace f4m_141bb4ff0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 NiPoint3_ZERO;

__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];
};

__declspec(align(16)) struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(1.0f) {}
};

// One 0x50-byte element: an anchor point and a transform.
__declspec(align(16)) struct AnchoredTransform
{
    NiPoint3 point;
    uint32_t unk0C;
    NiTransform transform;

    AnchoredTransform() : point(NiPoint3_ZERO), unk0C(0) {}
};

template <int Alignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator
    {
    public:
        void* data;
        uint32_t capacity;
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

struct AnchoredTransformArray
{
    BSTAlignedHeapArrayAllocator<16>::Allocator allocator;
    BSTArrayBase base;

    // Default-constructs count elements starting at index.
    void ConstructItems(uint32_t index, uint32_t count)
    {
        AnchoredTransform* item = static_cast<AnchoredTransform*>(allocator.data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (item) AnchoredTransform();
            ++item;
        }
    }

    // Grows or shrinks the block to hold count elements.
    bool SetAllocSize(uint32_t count)
    {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&allocator);
        return BSTArrayBase_InitialReserve(&base, functor, count, sizeof(AnchoredTransform));
    }

    bool BSTArray_InitialSetup(uint32_t capacity, uint32_t count);
};

// Empties the array, reserves room for max(capacity, count) elements and default-constructs count of them.
bool AnchoredTransformArray::BSTArray_InitialSetup(uint32_t capacity, uint32_t count)
{
    base.size = 0;
    bool result = SetAllocSize(capacity > count ? capacity : count);
    if (result && count != 0) {
        ConstructItems(0, count);
        base.size = count;
    }
    return result;
}
}   // namespace f4m_141bb4ff0

// @f4 0x141bb50b0
// BSTAlignedHeapArrayAllocator<16>::Allocator::Reallocate   bstalignedheaparrayallocator.h:129
namespace f4m_141bb50c0 {
uint64_t BSTAlignedHeapArrayAllocatorBase_Reallocate(uint64_t, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t BSTAlignedHeapArrayAllocator_Allocator_Reallocate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const uint64_t callResult1 = BSTAlignedHeapArrayAllocatorBase_Reallocate(arg1, 16, static_cast<uint32_t>(arg2), static_cast<uint32_t>(arg3), static_cast<uint32_t>(arg4), static_cast<uint32_t>(arg5), static_cast<uint32_t>(arg6));
    return callResult1;
}
}   // namespace f4m_141bb50c0

// @f4 0x141bb5100
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141bb5110 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_141bb5110 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_2(PointerArray_141bb5110* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_141bb5110

// @f4 0x141bb5190
// BSTArray<NiTransform const *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141bb51a0 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_141bb51a0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_3(PointerArray_141bb51a0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_141bb51a0

// @f4 0x141bb5220
// BSTArray<BSSkin::BoundTransform,BSTAlignedHeapArrayAllocator<16>::Allocator>::SetSize   bstarray.inl:380
namespace f4m_141bb5230 {
namespace bst_ss_141bb5230 {

struct AlignedAlloc {
    void* data;
    uint32_t capacity;
};

struct Arr {
    AlignedAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss_141bb5230

extern "C" bool BSTAlignedHeapArrayAllocatorBase_Allocate(bst_ss_141bb5230::AlignedAlloc* alloc, uint8_t align, uint32_t count, uint32_t itemSize);
extern "C" bool BSTAlignedHeapArrayAllocatorBase_Reallocate(bst_ss_141bb5230::AlignedAlloc* alloc, uint8_t align, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems(bst_ss_141bb5230::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_SetSize(bst_ss_141bb5230::Arr* self, uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (self->alloc.data) {
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        if (newSize > self->alloc.capacity) {
            if (self->alloc.capacity == 0) {
                ok = BSTAlignedHeapArrayAllocatorBase_Allocate(&self->alloc, 0x10, newSize, 0x50);
            } else {
                ok = BSTAlignedHeapArrayAllocatorBase_Reallocate(&self->alloc, 0x10, newSize, oldSize, 0, 0, 0x50);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize >= oldSize) {
            BSTArray_ConstructDefaultItems(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace f4m_141bb5230

// @f4 0x142aef180
// `dynamic initializer for 'BSSkin::BoneData::ms_RTTI''   bsskininstance.cpp:46
namespace f4m_142aef190 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSkin_BoneData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkin::BoneData type by name.  src: STRING "BSSkin::BoneData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSSkin_BoneData_ms_RTTI, "BSSkin::BoneData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aef190

// @f4 0x142aef1a0
// `dynamic initializer for 'BSSkin::Instance::ms_RTTI''   bsskininstance.cpp:131
namespace f4m_142aef1b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSkin_Instance_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkin::Instance type by name.  src: STRING "BSSkin::Instance"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&BSSkin_Instance_ms_RTTI, "BSSkin::Instance", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aef1b0
