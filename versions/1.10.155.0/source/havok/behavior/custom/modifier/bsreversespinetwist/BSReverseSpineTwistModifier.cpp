#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <math.h>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141f739b0
// hkMath::sqrt   hkssemathfuncs.inl:220
namespace f4m_141f739c0 {
// Returns the square root of the value (a scalar SSE square root).
float hkMath_sqrt(float value)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&value)));
}
}   // namespace f4m_141f739c0

// @f4 0x141f739d0
// hkMath::quadFabs   hkssemathfuncs.inl:691
namespace f4m_141f739e0 {
// Clears the sign bit of each of the four lanes (absolute value of four floats held as integers).
__m128i hkMath_quadFabs(__m128i a_value)
{
	return _mm_srli_epi32(_mm_slli_epi32(a_value, 1), 1);
}
}   // namespace f4m_141f739e0

// @f4 0x141f739f0
// hkMath::fabs   hkssemathfuncs.inl:702
namespace f4m_141f73a00 {
// Returns the absolute value of the float (its sign bit cleared with SSE integer shifts).
float hkMath_fabs(float value)
{
    __m128i bits = _mm_castps_si128(_mm_load_ss(&value));
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1)));
}
}   // namespace f4m_141f73a00

// @f4 0x141f73a10
// BSSpringState::BSSpringState   bsreversespinetwistmodifier.cpp:192
namespace f4m_141f73a20 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10_141f73a20(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0x41200000;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace f4m_141f73a20

// @f4 0x141f73a30
// BSSpringState::BSSpringState   bsreversespinetwistmodifier.cpp:198
namespace f4m_141f73a40 {
// Returns its argument unchanged.
void* BSSpringState_ctor(void* object)
{
    return object;
}
}   // namespace f4m_141f73a40

// @f4 0x141f73a40
// BSSpringState::Update   bsreversespinetwistmodifier.cpp:207
namespace f4m_141f73a50 {
// A critically damped spring that smooths a value toward a target.  src: PC_PDB_2019 (layout)
class BSSpringState {
public:
    float Update(float timestep, float maxSmoothedValue, float maxAbsInputValue);

    float m_SpringConstant;               // 0x00
    float m_IN_ValueToSmooth;             // 0x04
    float m_Current;                      // 0x08
    float m_Equilibrium;                  // 0x0c
    float m_Velocity;                     // 0x10
};

// Scalar SSE helpers (reasoned): they load their arguments from memory, as the game's do.
inline float SSEClamp(float afValue, float afMin, float afMax)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&afValue), _mm_load_ss(&afMin)), _mm_load_ss(&afMax)));
}

inline float SSEAbs(float afValue)
{
    __m128i kBits = _mm_castps_si128(_mm_load_ss(&afValue));
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(kBits, 1), 1)));
}

inline float SSESqrt(float afValue)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&afValue)));
}

// Advances the spring by timestep: the input (clamped to +-maxAbsInputValue and scaled to maxSmoothedValue) is the
// equilibrium, and the exact critically damped solution moves the current value toward it.  src: PC_PDB_2019 0x141f73a50
float BSSpringState::Update(float timestep, float maxSmoothedValue, float maxAbsInputValue)
{
    float fScale = maxSmoothedValue / maxAbsInputValue;
    m_Equilibrium = SSEClamp(-m_IN_ValueToSmooth, -maxAbsInputValue, maxAbsInputValue) * fScale;
    float fOffset = m_Current - m_Equilibrium;
    if (SSEAbs(fOffset) > 0.0001f) {
        float fOmega = SSESqrt(m_SpringConstant);
        float fDecay = expf(-(fOmega * timestep));
        float fB = fOmega * fOffset + m_Velocity;
        float fDisplacement = (fB * timestep + fOffset) * fDecay;
        m_Current = m_Equilibrium + fDisplacement;
        m_Velocity = fB * fDecay - fDisplacement * fOmega;
    }
    return m_Current;
}
}   // namespace f4m_141f73a50

// @f4 0x141f73c40
// BSReverseSpineTwistModifier::BSReverseSpineTwistModifier   bsreversespinetwistmodifier.cpp:58
namespace f4m_141f73c50 {
struct Object;
struct Arg1;

struct Member58_Object
{
	char data[0x78];
};

struct Memberd0_Object
{
	char data[0x18];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned char u50;
	char pad51[0x7];
	Member58_Object k58;
	Memberd0_Object kd0;
	unsigned __int64 ue8;
	unsigned int uf0;
	unsigned int uf4;
};

struct Member58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	Member58_Arg1 k58;
};

extern void* DAT_142def588[];
extern void* DAT_142ea6778[];
void hkbNode_ctor();
void BSSpringState_ctor_2(void*);
void hkString_memCpy(void*, void*, unsigned int);

Object* BSReverseSpineTwistModifier_ctor(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea6778;
	BSSpringState_ctor_2(&apThis->kd0);
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf4 = 0x80000000;
	hkString_memCpy(&apThis->k58, &apArg1->k58, 0x8c);
	return apThis;
}
}   // namespace f4m_141f73c50

// @f4 0x141f73f00
// BSReverseSpineTwistModifier::deactivate   bsreversespinetwistmodifier.cpp:102
namespace f4m_141f73f10 {
void BSReverseSpineTwistModifier_deactivate(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0xf0) = 0;
}
}   // namespace f4m_141f73f10

// @f4 0x141f73f20
// BSReverseSpineTwistModifier::isValid   bsreversespinetwistmodifier.cpp:111
namespace f4m_141f73f30 {
class hkbCharacter;

// src: PC_PDB_2019 (class name)
class hkbVariableBindingSet {
public:
    struct Binding;

    const Binding* findBindingByMemberPath(const char* memberPath) const;
};

// src: PC_PDB_2019 (class name and the bone index fields)
class BSReverseSpineTwistModifier {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    uint8_t unk08[0x10 - 0x08];
    hkbVariableBindingSet* m_variableBindingSet;   // hkRefPtr
    uint8_t unk18[0x5a - 0x18];
    short m_COMIndex;
    short m_Bone0Index;
    uint8_t unk5E[0x80 - 0x5e];
    short m_Bone1Index;
    uint8_t unk82[0xb0 - 0x82];
    short m_Bone2Index;
};

// src: PC_PDB_2019 0x141f73f30
bool BSReverseSpineTwistModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindings = m_variableBindingSet;
    const hkBool comValid = m_COMIndex >= 0 || (bindings && bindings->findBindingByMemberPath("COMIndex"));
    const hkBool bone0Valid = m_Bone0Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone0Index"));
    const hkBool bone1Valid = m_Bone1Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone1Index"));
    const hkBool bone2Valid = m_Bone2Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone2Index"));
    const bool valid = comValid && bone0Valid && bone1Valid && bone2Valid;
    if (!valid) {
        if (!comValid) {
            errorString = "You must specify a COM bone.";
        } else if (!bone0Valid) {
            errorString = "You must specify a first bone.";
        } else if (!bone1Valid) {
            errorString = "You must specify a second bone.";
        } else if (!bone2Valid) {
            errorString = "You must specify a third bone.";
        }
    }
    return valid;
}
}   // namespace f4m_141f73f30

// @f4 0x141f74080
// BSReverseSpineTwistModifier::cloneNode   bsreversespinetwistmodifier.cpp:140
namespace f4m_141f74090 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSReverseSpineTwistModifier_ctor(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f74090(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x100);
    return mem ? BSReverseSpineTwistModifier_ctor(mem, arg) : 0;
}
}   // namespace f4m_141f74090

// @f4 0x141f742d0
// BSReverseSpineTwistModifier::predictiveModify   bsreversespinetwistmodifier.cpp:181
namespace f4m_141f742e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void BSReverseSpineTwistModifier_predictiveModify(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace f4m_141f742e0

// @f4 0x141f742e0
// BSReverseSpineTwistModifier::BSReverseSpineTwistModifier   bsreversespinetwistmodifier.cpp:66
namespace f4m_141f742f0 {
// Minimal stand-ins for the Havok types this constructor touches.
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void activate();

private:
    char m_beforeFlags[0x43 - 8];

protected:
    unsigned char m_nodeFlags;

private:
    char m_afterFlags[0xd0 - 0x44];
};

extern char* BSSpringState_ctor_2(char* springState);

class BSReverseSpineTwistModifier : public hkbNode {
public:
    BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    char m_springZ[0x18];
    short* m_parentOfBone0ToCOMIndicesData;
    int m_parentOfBone0ToCOMIndicesSize;
    int m_parentOfBone0ToCOMIndicesCapacity;
    char m_trailing[8];
};

// src: PC_PDB_2019 0x141f742f0
BSReverseSpineTwistModifier::BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
    BSSpringState_ctor_2(m_springZ);
    m_parentOfBone0ToCOMIndicesCapacity = static_cast<int>(0x80000000u);
    m_parentOfBone0ToCOMIndicesData = nullptr;
    m_parentOfBone0ToCOMIndicesSize = 0;
    if (flag.m_finishing)
        m_nodeFlags = 0x78;
}
}   // namespace f4m_141f742f0

// @f4 0x141f74360
// BSReverseSpineTwistModifier::~BSReverseSpineTwistModifier
namespace f4m_141f74370 {
class Allocator_141f74370 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141f74370 hkContainerHeapAllocator_s_alloc;

void hkbNode_dtor(void* object);

struct ShortBuffer_141f74370 {
    uint8_t field00[0xe8];
    void* data;
    uint32_t unkF0;
    int32_t count;
};

void BSReverseSpineTwistModifier_dtor(ShortBuffer_141f74370* object)
{
    int32_t count = object->count;
    object->unkF0 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_141f74370* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    hkbNode_dtor(object);
}
}   // namespace f4m_141f74370

// @f4 0x141f743d0
// BSReverseSpineTwistModifier::operator new   bsreversespinetwistmodifier.h:67
namespace f4m_141f743e0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSReverseSpineTwistModifier_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f743e0

// @f4 0x141f74400
// BSReverseSpineTwistModifier::operator delete   bsreversespinetwistmodifier.h:67
namespace f4m_141f74410 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSReverseSpineTwistModifier_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f74410

// @f4 0x141f74450
// BSReverseSpineTwistModifier::`scalar deleting destructor'
namespace f4m_141f74460 {
// Reference: saved FNV hkawaveletcompressedanimationclass.cpp ClearAndNotify; sibling task-0850 TLS/callback binding reviewed read-only.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {unsigned short* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->ReturnMemory(data,(cap&0x3fffffff)*2);data=0;capacity=0x80000000;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void slot0();virtual void slot1();virtual void Notify(void*,unsigned);};
struct ThreadData{
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
Callback* callback;};
struct Owner {void* vtable;unsigned short field8,size;unsigned fieldc;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
Array array;void hkbNode_dtor();Owner* BSReverseSpineTwistModifier_scalar_deleting_destructor(unsigned);};
Owner* Owner::BSReverseSpineTwistModifier_scalar_deleting_destructor(unsigned flags){array.Clear(&hkContainerHeapAllocator_s_alloc);hkbNode_dtor();if(flags&1){unsigned bytes=size==0xffff?0x100:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141f74460
