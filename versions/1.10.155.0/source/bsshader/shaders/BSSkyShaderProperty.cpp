#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14287bea0
// BSSkyShaderProperty::CreateClone   bsskyshaderproperty.cpp:150
namespace f4m_14287beb0 {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSSkyShaderProperty@@); the fields this function copies
struct BSSkyShaderPropertyCloneView {
    uint8_t unk00[8];
};

BSSkyShaderPropertyCloneView* BSSkyShaderProperty_ctor(void* memory);   // the constructor; returns the object
void BSSkyShaderProperty_CopyMembers(BSSkyShaderPropertyCloneView* object, BSSkyShaderPropertyCloneView* clone, NiCloningProcess& process);  // copies the members

// src: RTTI (slot 26 of BSSkyShaderProperty's vtable) and Gamebryo (CreateClone): a new BSSkyShaderProperty on the engine heap (0xb0 bytes) with the base members copied.
BSSkyShaderPropertyCloneView* CreateClone(BSSkyShaderPropertyCloneView* object, NiCloningProcess& process)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    BSSkyShaderPropertyCloneView* clone = memory ? BSSkyShaderProperty_ctor(memory) : 0;
    BSSkyShaderProperty_CopyMembers(object, clone, process);
    return clone;
}
}   // namespace f4m_14287beb0

// @f4 0x14287bf30
// BSSkyShaderProperty::CopyMembers   bsskyshaderproperty.cpp:161
namespace f4m_14287bf40 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

void BSShaderProperty_CopyMembers();

int BSSkyShaderProperty_CopyMembers(__int64 obj, __int64 obj2)
{
    __int64 ptr2;
    __int64 ptr3;
    int value;
    BSShaderProperty_CopyMembers();
    __int64 cursor = obj + 128;
    __int64 count = 3;
    __int64 ptr = obj2 - obj;
    do {
        ptr2 = *(__int64*)cursor;
        ptr3 = *(__int64*)((char*)ptr + cursor);
        if (ptr2 != ptr3) {
            if (ptr3 != 0) {
                _InterlockedIncrement((long*)((char*)ptr3 + 8));
            }
            *(__int64*)cursor = ptr3;
            if (ptr2 != 0) {
                value = _InterlockedDecrement((long*)((char*)ptr2 + 8));
                if (value == 0) {
                    ((VObject*)ptr2)->Unk_01();
                }
            }
        }
        cursor = cursor + 8;
        count = count - 1;
    } while (count != 0);
    *(int*)((char*)obj2 + 0xa0) = (unsigned int)*(int*)((char*)obj + 0xa0);
    unsigned int result = *(int*)((char*)obj + 0xa8);
    *(int*)((char*)obj2 + 0xa8) = result;
    return result;
}
}   // namespace f4m_14287bf40

// @f4 0x14287bfd0
// BSSkyShaderProperty::LoadBinary   bsskyshaderproperty.cpp:26
namespace f4m_14287bfe0 {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class SkyShaderBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct SkyShaderStream {
    uint8_t unk000[0x398];
    SkyShaderBinaryStream* input;   // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void SkyShaderLoadBinary(SkyShaderStream& stream, T& value)
{
    SkyShaderBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

// src: reasoned layout from this function: the load-time scratch data (built by BSShaderMaterial_ctor, destroyed by
// BSShaderMaterial_dtor)
struct SkyShaderLoadData {
    uint8_t unk00[0x40];
};

// src: RTTI (.?AVBSSkyShaderProperty@@, a BSShaderProperty); the fields this function loads
struct BSSkyShaderPropertyView {
    uint8_t unk00[0x98];
    uint8_t name[8];        // 98 (a BSFixedString)
    uint8_t unkA0[4];
    uint16_t cloudIndex;    // A4
    uint8_t unkA6[2];
    uint32_t skyType;       // A8 (3: clouds, numbered as they load)
};

extern uint32_t BSSkyShaderProperty_uiCurrentCloudLayer;   // the next cloud number
void BSShaderMaterial_ctor(SkyShaderLoadData* data) throw();                                                 // builds the scratch data
void BSShaderMaterial_dtor(SkyShaderLoadData* data) throw();                                                 // destroys it
void BSShaderProperty_LoadBinary(BSSkyShaderPropertyView* property, SkyShaderStream& stream, SkyShaderLoadData* data) throw();  // BSShaderProperty's load
void NiStream_LoadCStringAsFixedString(SkyShaderStream& stream, void* name) throw();                                     // loads a fixed string
void BSShaderProperty_SetMaterial(BSSkyShaderPropertyView* property, SkyShaderLoadData* data, uint32_t flags) throw();  // finishes the load

// src: RTTI (slot 27 of BSSkyShaderProperty's vtable) and Gamebryo (LoadBinary): the base property, the texture
// name and the sky type; clouds get the next cloud number.
void LoadBinary(BSSkyShaderPropertyView* property, SkyShaderStream& stream)
{
    SkyShaderLoadData data;
    BSShaderMaterial_ctor(&data);
    BSShaderProperty_LoadBinary(property, stream, &data);
    NiStream_LoadCStringAsFixedString(stream, property->name);
    SkyShaderLoadBinary(stream, property->skyType);
    if (property->skyType == 3) {
        property->cloudIndex = static_cast<uint16_t>(BSSkyShaderProperty_uiCurrentCloudLayer++);
    }
    BSShaderProperty_SetMaterial(property, &data, 0);
    BSShaderMaterial_dtor(&data);
}
}   // namespace f4m_14287bfe0

// @f4 0x14287c080
// BSSkyShaderProperty::LinkObject   bsskyshaderproperty.cpp:39
namespace f4m_14287c090 {
void BSShaderProperty_LinkObject();

void BSSkyShaderProperty_LinkObject(void)
{
    BSShaderProperty_LinkObject();
    return;
}
}   // namespace f4m_14287c090

// @f4 0x14287c090
// BSSkyShaderProperty::RegisterStreamables   bsskyshaderproperty.cpp:44
namespace f4m_14287c0a0 {
void BSShaderProperty_RegisterStreamables();

void BSSkyShaderProperty_RegisterStreamables(void)
{
    BSShaderProperty_RegisterStreamables();
    return;
}
}   // namespace f4m_14287c0a0

// @f4 0x14287c0a0
// BSSkyShaderProperty::SaveBinary   bsskyshaderproperty.cpp:49
namespace f4m_14287c0b0 {
struct BinaryStream_14287c0b0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;
};

struct SkyPropertyStream_14287c0b0 {
    char unknown[0x3a0];
    BinaryStream_14287c0b0* binary;
};

struct BSSkyShaderProperty {
    char unknown0[0x98];
    const char* name;
    char unknown1[8];
    uint32_t propertyValue;

    void BSSkyShaderProperty_SaveBinary(SkyPropertyStream_14287c0b0* stream);
};

void BSShaderProperty_SaveBinary(BSSkyShaderProperty* property, SkyPropertyStream_14287c0b0* stream);
const char* BSFixedString_QString(const char* const* name);
void NiStream_SaveCString(SkyPropertyStream_14287c0b0* stream, const char* name);

void BSSkyShaderProperty::BSSkyShaderProperty_SaveBinary(SkyPropertyStream_14287c0b0* stream)
{
    BSShaderProperty_SaveBinary(this, stream);
    NiStream_SaveCString(stream, BSFixedString_QString(&name));
    BinaryStream_14287c0b0* output = stream->binary;
    output->position += output->Write(&propertyValue, sizeof(propertyValue));
}
}   // namespace f4m_14287c0b0

// @f4 0x14287c100
// BSSkyShaderProperty::IsEqual   bsskyshaderproperty.cpp:56
namespace f4m_14287c110 {
void BSShaderProperty_IsEqual();

void BSSkyShaderProperty_IsEqual(void)
{
    BSShaderProperty_IsEqual();
    return;
}
}   // namespace f4m_14287c110

// @f4 0x14287c110
// BSSkyShaderProperty::CreateObject   bsskyshaderproperty.cpp:19
namespace f4m_14287c120 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSSkyShaderProperty_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_14287c120 {
    uint32_t prev;

    AutoTag_14287c120(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag_14287c120()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr_14287c120()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xb0-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag_14287c120()
{
    AutoTag_14287c120 guard(0x3b);
    void* obj = MemoryManager_Allocate(GetMemMgr_14287c120(), 0xb0, 0, false);
    if (obj) {
        return BSSkyShaderProperty_ctor(obj);
    }
    return 0;
}
}   // namespace f4m_14287c120

// @f4 0x14287c250
// BSSkyShaderProperty::BSSkyShaderProperty   bsskyshaderproperty.cpp:77
namespace f4m_14287c260 {
class NiRefObject_14287c260
{
public:
    virtual ~NiRefObject_14287c260() throw();
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

inline void Release_14287c260(NiRefObject_14287c260* p) throw()
{
    if (p)
    {
        unsigned newRefCount = (unsigned)_InterlockedDecrement(&p->refCount);
        if (newRefCount == 0)
            p->DeleteThis();
    }
}

extern "C" unsigned NiColorA_WHITE;
extern "C" unsigned DAT_143848ca4;
extern "C" unsigned DAT_143848ca8;
extern "C" unsigned DAT_143848cac;

void BSFixedString_ctor(void* self) throw();

struct FixedString_14287c260
{
    const char* data;
};

class BSShaderProperty_FUN_1427bb950
{
public:
    BSShaderProperty_FUN_1427bb950() throw();
    virtual ~BSShaderProperty_FUN_1427bb950() throw();
    char pad[0x70 - 8];
};

class BSSkyShaderProperty : public BSShaderProperty_FUN_1427bb950
{
public:
    BSSkyShaderProperty();
    virtual ~BSSkyShaderProperty() throw();

    uint32_t color[4];                         // 0x70
    NiRefObject_14287c260* textures[3];     // 0x80
    FixedString_14287c260 name;             // 0x98
    uint32_t field_a0;
    uint16_t field_a4;
    uint16_t pad_a6;
    uint32_t field_a8;
};

BSSkyShaderProperty::BSSkyShaderProperty()  // src: PC_PDB_2019 0x14287c260
{
    color[0] = 0; color[1] = 0; color[2] = 0; color[3] = 0;
    NiRefObject_14287c260** tex = textures;
    tex[0] = 0;
    tex[1] = 0;
    tex[2] = 0;
    BSFixedString_ctor(&name);
    field_a0 = 0;
    field_a8 = 8;
    field_a4 = 0;
    color[0] = NiColorA_WHITE;
    color[1] = DAT_143848ca4;
    color[2] = DAT_143848ca8;
    color[3] = DAT_143848cac;
    for (int i = 0; i < 3; ++i)
    {
        NiRefObject_14287c260* p = textures[i];
        if (p)
        {
            textures[i] = 0;
            Release_14287c260(p);
        }
    }
}
}   // namespace f4m_14287c260

// @f4 0x14287c320
// BSSkyShaderProperty::~BSSkyShaderProperty   bsskyshaderproperty.cpp:91
namespace f4m_14287c330 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x78];
    unsigned char m80;
    uint8_t pad81[0x17];
    unsigned char m98;
    uint8_t pad99[0x7];
    int ma0;
    unsigned short ma4;
    uint8_t pada6[0x2];
    int ma8;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern unsigned char DAT_1430991e8[];
void BSFixedString_dtor(void*);
void BSShaderProperty_dtor(Object*);

void BSSkyShaderProperty_dtor(Object* apArg1)
{
    int zero = 0;
    apArg1->ma8 = 8;
    apArg1->m0 = DAT_1430991e8;
    apArg1->ma0 = zero;
    apArg1->ma4 = (unsigned short)zero;
    Object2* cur = (Object2*)((uint8_t*)apArg1 + 0x80);
    uintptr_t count = (uintptr_t)zero + 3;
    do
    {
        if (cur->m0 != 0)
        {
            Object3* value = cur->m0;
            cur->m0 = 0;
            long refCount = _InterlockedDecrement((long*)&value->m8);
            if (refCount == 0)
            {
                value->vf1();
            }
        }
        cur = (Object2*)((uint8_t*)cur + 0x8);
        count = count - 1;
    } while (count != 0);
    Object4* cur2 = (Object4*)((uint8_t*)apArg1 + 0x98);
    BSFixedString_dtor(cur2);
    int count2 = 2;
    do
    {
        Object4* value2 = (Object4*)((uint8_t*)cur2 - 0x8);
        if (value2->m0 != 0)
        {
            Object5* ptr = value2->m0;
            long refCount2 = _InterlockedDecrement((long*)&ptr->m8);
            if (refCount2 == 0)
            {
                ptr->vf1();
            }
        }
        cur2 = value2;
        count2 = count2 - 1;
    } while (count2 >= 0);
    BSShaderProperty_dtor(apArg1);
}
}   // namespace f4m_14287c330

// @f4 0x14287c3e0
// BSSkyShaderProperty::QShader   bsskyshaderproperty.cpp:104
namespace f4m_14287c3f0 {
class BSSkyShaderProperty;

unsigned int BSSkyShaderProperty_QShader(const BSSkyShaderProperty*)
{
    return 7u;
}
}   // namespace f4m_14287c3f0

// @f4 0x14287c610
// BSSkyShaderProperty::ForEachTexture   bsskyshaderproperty.cpp:258
namespace f4m_14287c620 {
struct SkyTexture;
class SkyTextureVisitor {
public:
    virtual void Slot0();
    virtual int Visit(SkyTexture* texture);
};

struct SkyShaderProperty {
    char base[0x80];
    SkyTexture* textures[3];
};

int BSSkyShaderProperty_ForEachTexture(SkyShaderProperty* property, SkyTextureVisitor* visitor)
{
    int status;
    for (int i = 0; i < 3; ++i) {
        status = visitor->Visit(property->textures[i]);
        if (status <= 0)
            break;
    }
    return status;
}
}   // namespace f4m_14287c620

// @f4 0x14287c670
// CreateNS_BSSkyShaderProperty::Create   bsskyshaderproperty.cpp:19
namespace f4m_14287c680 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSSkyShaderProperty_CreateObject();

void CreateNS_BSSkyShaderProperty_Create(void)
{
    BSSkyShaderProperty_CreateObject();
    return;
}
}   // namespace f4m_14287c680

// @f4 0x14287c680
// BSSkyShaderProperty::`scalar deleting destructor'
namespace f4m_14287c690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSkyShaderProperty_dtor(void*, int);

void* BSSkyShaderProperty_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSkyShaderProperty_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14287c690

// @f4 0x14287c6e0
// BSSkyShaderProperty::GetBaseTexture   bsskyshaderproperty.h:65
namespace f4m_14287c6f0 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* BSSkyShaderProperty_GetBaseTexture(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14287c6f0

// @f4 0x14287c6f0
// BSSkyShaderProperty::GetRTTI   bsskyshaderproperty.h:30
namespace f4m_14287c700 {
class NiRTTI;
class BSSkyShaderProperty;
extern const NiRTTI BSSkyShaderProperty_ms_RTTI;

// src: RTTI identifies the receiver of BSSkyShaderProperty_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSSkyShaderProperty_GetRTTI(const BSSkyShaderProperty*)
{
    return &BSSkyShaderProperty_ms_RTTI;
}
}   // namespace f4m_14287c700

// @f4 0x14287c700
// BSSkyShaderProperty::GetVCOnly   bsskyshaderproperty.h:95
namespace f4m_14287c710 {
struct Object_14287c710 {
    char pad00[0xa8];
    uint32_t state;  // A8
};

// True when the state at +0xa8 is 2 or 4.
bool BSSkyShaderProperty_GetVCOnly(Object_14287c710* object)
{
    return ((object->state - 2) & ~2u) == 0;
}
}   // namespace f4m_14287c710

// @f4 0x142b4def0
// `dynamic initializer for 'BSSkyShaderProperty::ms_RTTI''   bsskyshaderproperty.cpp:71
namespace f4m_142b4df00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSkyShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkyShaderProperty type by name.  src: STRING "BSSkyShaderProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSSkyShaderProperty_ms_RTTI, "BSSkyShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace f4m_142b4df00
