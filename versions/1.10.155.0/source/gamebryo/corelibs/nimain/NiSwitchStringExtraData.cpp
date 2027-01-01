#include "f4_common.h"
#include <cstdint>
#include <cstring>
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x141bd5470
// NiSwitchStringExtraData::CopyMembers   niswitchstringextradata.cpp:88
namespace f4m_141bd5480 {
void* NiMalloc_f(unsigned __int64 bytes);
struct StringData
{
    virtual void slot0();
    void* field08;
    void* field10;
    unsigned int count;
    char** strings;
    int selected;
    void NiExtraData_CopyMembers(StringData* destination,void* cloning);
    void NiSwitchStringExtraData_CopyMembers(StringData* destination,void* cloning);
};
void StringData::NiSwitchStringExtraData_CopyMembers(StringData* destination,void* cloning)
{
    unsigned int i;
    size_t length;
    NiExtraData_CopyMembers(destination,cloning);
    if(strings && count>0)
    {
        destination->count=count;
        if(selected>-1 && selected<static_cast<int>(count))
            destination->selected=selected;
        else destination->selected=-1;
        destination->strings=static_cast<char**>(NiMalloc_f(count*sizeof(char*)));
        for(i=0;i<count;++i)
        {
            if(strings[i])
            {
                length=strlen(strings[i])+1;
                destination->strings[i]=static_cast<char*>(NiMalloc_f(length));
                strcpy_s(destination->strings[i],length,strings[i]);
            }
            else destination->strings[i]=0;
        }
    }
    else
    {
        destination->strings=0;
        destination->count=0;
    }
}
}   // namespace f4m_141bd5480

// @f4 0x141bd5590
// NiSwitchStringExtraData::LoadBinary   niswitchstringextradata.cpp:136
namespace f4m_141bd55a0 {
// Reference: FNV niswitchstringextradata.cpp counted link-array load; target uses x64 virtual stream Read and position accounting.
struct BinaryStream {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual unsigned __int64 Read(void*,unsigned __int64);unsigned __int64 position;unsigned __int64 BinaryRead(void* p,unsigned __int64 bytes){unsigned __int64 read=Read(p,bytes);position+=read;return read;}};
template<class T>inline void Load(BinaryStream* stream,T* value,unsigned int n){stream->BinaryRead(value,n*sizeof(T));}
struct Stream {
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
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
void* field308;
void* field310;
void* field318;
void* field320;
void* field328;
void* field330;
void* field338;
void* field340;
void* field348;
void* field350;
void* field358;
void* field360;
void* field368;
void* field370;
void* field378;
void* field380;
void* field388;
void* field390;
BinaryStream* underlying;void NiStream_LoadCString(void**);};
extern void* NiMalloc_f(unsigned __int64);
struct Data {void* field0;void* field8;void* field10;unsigned int count;void** objects;unsigned int value;void NiExtraData_LoadBinary(Stream&);void NiSwitchStringExtraData_LoadBinary(Stream&);};
void Data::NiSwitchStringExtraData_LoadBinary(Stream& stream){NiExtraData_LoadBinary(stream);Load(stream.underlying,&count,1);if(count>0){objects=(void**)NiMalloc_f(count*sizeof(void*));for(unsigned int i=0;i<count;++i)stream.NiStream_LoadCString(&objects[i]);}else objects=0;Load(stream.underlying,&value,1);}
}   // namespace f4m_141bd55a0

// @f4 0x141bd5650
// NiSwitchStringExtraData::LinkObject   niswitchstringextradata.cpp:158
namespace f4m_141bd5660 {
void NiExtraData_LinkObject();

void NiSwitchStringExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141bd5660

// @f4 0x141bd5660
// NiSwitchStringExtraData::RegisterStreamables   niswitchstringextradata.cpp:163
namespace f4m_141bd5670 {
void NiExtraData_RegisterStreamables();

void NiSwitchStringExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd5670

// @f4 0x141bd5670
// NiSwitchStringExtraData::SaveBinary   niswitchstringextradata.cpp:168
namespace f4m_141bd5680 {
struct Writer{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual size_t Write(const void*,unsigned);size_t written;};struct Stream{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void SaveLink(void*);void NiStream_SaveCString(void*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;void* field398;Writer* writer;};struct Object{void* vtable;void* field08;void* field10;unsigned count,field1c;void** links;unsigned count28;void NiExtraData_SaveBinary(Stream*);void NiSwitchStringExtraData_SaveBinary(Stream*);};void Object::NiSwitchStringExtraData_SaveBinary(Stream* stream){NiExtraData_SaveBinary(stream);Writer* writer=stream->writer;writer->written+=writer->Write(&count,4);for(unsigned i=0;i<count;++i)stream->NiStream_SaveCString(links[i]);writer=stream->writer;writer->written+=writer->Write(&count28,4);}
}   // namespace f4m_141bd5680

// @f4 0x141bd5710
// NiSwitchStringExtraData::IsEqual   niswitchstringextradata.cpp:182
namespace f4m_141bd5720 {
// Reference: FNV niswitchstringextradata.cpp; reference type identity unconfirmed.
struct StringData {void* field00;void* field08;void* field10;unsigned int m_uiSize;char** m_ppcStrings;int m_iType;bool NiSwitchStringExtraData_IsEqual(StringData*);};
bool StringData::NiSwitchStringExtraData_IsEqual(StringData* pkOther)

{

    if (!pkOther)

        return false;

    if (m_uiSize != pkOther->m_uiSize)

        return false;

    if (m_iType != pkOther->m_iType)

        return false;

    if ((m_ppcStrings && !pkOther->m_ppcStrings) || (!m_ppcStrings && pkOther->m_ppcStrings))

        return false;

    if (m_ppcStrings)

    {

        for (unsigned int i = 0; i < m_uiSize; i++)

        {

            if ((m_ppcStrings[i] && !pkOther->m_ppcStrings[i]) || (!m_ppcStrings[i] && pkOther->m_ppcStrings[i]))

                return false;

            if (m_ppcStrings[i] && strcmp(m_ppcStrings[i], pkOther->m_ppcStrings[i]) != 0)

                return false;

        }

    }

    return true;

}
}   // namespace f4m_141bd5720

// @f4 0x141bd5800
// NiSwitchStringExtraData::CreateObject   niswitchstringextradata.cpp:133
namespace f4m_141bd5810 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

class NiSwitchStringExtraData;

void NiExtraData_ctor(NiSwitchStringExtraData* data) throw(); // base class constructor (NiExtraData)

// src: RTTI
class NiSwitchStringExtraData
{
public:
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable and members.
    NiSwitchStringExtraData()
    {
        strings = NULL;
        count = 0;
        index = -1;
    }
    virtual void unk00();

    uint8_t  unk08[0x10];
    uint32_t count;   // 0x18
    uint32_t unk1C;
    void*    strings; // 0x20
    int32_t  index;   // 0x28
    uint32_t unk2C;
};

// Creates an empty switch string extra data in memory context 0x3C.
NiSwitchStringExtraData* NiSwitchStringExtraData_CreateObject()
{
    MemoryContextScope scope(0x3C);
    NiSwitchStringExtraData* data =
        static_cast<NiSwitchStringExtraData*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(NiSwitchStringExtraData), 0, false));
    if (data)
    {
        NiExtraData_ctor(data);
        data->NiSwitchStringExtraData::NiSwitchStringExtraData();
        return data;
    }
    return NULL;
}
}   // namespace f4m_141bd5810

// @f4 0x141bd58d0
// NiSwitchStringExtraData::NiSwitchStringExtraData   niswitchstringextradata.cpp:25
namespace f4m_141bd58e0 {
class NiExtraData_FUN_141b965e0 {
public:
    NiExtraData_FUN_141b965e0() throw();
    virtual ~NiExtraData_FUN_141b965e0();
    char pad[0x18];
};

class NiSwitchStringExtraData : public NiExtraData_FUN_141b965e0 {
public:
    NiSwitchStringExtraData(uint32_t count, char** strings, uint32_t flag) throw();
    virtual ~NiSwitchStringExtraData();
    void NiSwitchStringExtraData_SetValue(uint32_t count, char** strings, uint32_t flag) throw();

    char** stringArray;     // 0x20
};

NiSwitchStringExtraData::NiSwitchStringExtraData(uint32_t count, char** strings, uint32_t flag) throw()
{
    stringArray = 0;
    NiSwitchStringExtraData_SetValue(count, strings, flag);
}
}   // namespace f4m_141bd58e0

// @f4 0x141bd5940
// NiSwitchStringExtraData::SetValue   niswitchstringextradata.cpp:33
namespace f4m_141bd5950 {
// src: PC_PDB_2019 0x141bd5950

void* NiMalloc(size_t stSizeInBytes);
void NiFree(void* pvMem);

class NiSwitchStringExtraData {
public:
    uint64_t f00[3];      // +0x00..+0x17
    unsigned int m_uiSize; // +0x18
    uint32_t pad1C;        // +0x1C
    char** m_ppcData;      // +0x20
    int m_iIndex;          // +0x28

    void SetValue(unsigned int uiSize, const char** ppcData, int iIndex);
};

// src: PC_PDB_2019 0x141bd5950
void NiSwitchStringExtraData::SetValue(unsigned int uiSize, const char** ppcData, int iIndex)
{
    for (unsigned int i = 0; i < m_uiSize; ++i) {
        NiFree(m_ppcData[i]);
    }
    NiFree(m_ppcData);

    if (ppcData && uiSize) {
        m_uiSize = uiSize;
        if (iIndex > -1 && iIndex < static_cast<int>(uiSize)) {
            m_iIndex = iIndex;
        } else {
            m_iIndex = -1;
        }
        m_ppcData = static_cast<char**>(NiMalloc(sizeof(char*) * uiSize));
        for (unsigned int i = 0; i < uiSize; ++i) {
            if (ppcData[i]) {
                size_t stLen = strlen(ppcData[i]) + 1;
                m_ppcData[i] = static_cast<char*>(NiMalloc(stLen));
                strcpy_s(m_ppcData[i], stLen, ppcData[i]);
            } else {
                m_ppcData[i] = 0;
            }
        }
    } else {
        m_uiSize = 0;
        m_ppcData = 0;
        m_iIndex = -1;
    }
}
}   // namespace f4m_141bd5950

// @f4 0x141bd5a70
// NiSwitchStringExtraData::NiSwitchStringExtraData   niswitchstringextradata.inl:18
namespace f4m_141bd5a80 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
};
extern void* DAT_142e1aba8[];
void NiExtraData_ctor(Object* apThis);

Object* NiSwitchStringExtraData_ctor(Object* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = DAT_142e1aba8;
	apThis->u28 = 0xffffffff;
	apThis->u20 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141bd5a80

// @f4 0x141bd5ab0
// NiSwitchStringExtraData::~NiSwitchStringExtraData   niswitchstringextradata.inl:25
namespace f4m_141bd5ac0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
extern int DAT_142e1aba8;
void __cdecl NiFree_f(void*);
struct NiStringsExtraData
{
    void* m_vtbl;
    void* m_data;
    void* m_auiShapeKeys;
    unsigned int m_uiItemCount;
    void** m_ppData;
    void __thiscall NiSwitchStringExtraData_dtor();
    void __thiscall NiExtraData_dtor();
};

void __thiscall NiStringsExtraData::NiSwitchStringExtraData_dtor()
{
    m_vtbl = &DAT_142e1aba8;
    for (unsigned int i = 0; i < m_uiItemCount; ++i)
        NiFree_f(m_ppData[i]);
    NiFree_f(m_ppData);
    m_ppData = 0;
    NiExtraData_dtor();
}
}   // namespace f4m_141bd5ac0

// @f4 0x141bd5b10
// NiSwitchStringExtraData::`scalar deleting destructor'
namespace f4m_141bd5b20 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class NiExtraData;

void NiFree_f(void* memory);
void NiExtraData_dtor(NiExtraData* data);

// Named data attached to a scene-graph object (base of the extra-data types).
class NiExtraData
{
public:
    virtual void Slot00();

    uint8_t unk08[0x10];
};

// Extra data holding a list of strings selected by index.  src: RTTI
class NiSwitchStringExtraData : public NiExtraData
{
public:
    // Frees every string and the list, then runs the NiExtraData teardown (NiExtraData_dtor).
    virtual ~NiSwitchStringExtraData()
    {
        for (uint32_t i = 0; i < stringCount; ++i)
            NiFree_f(strings[i]);
        NiFree_f(strings);
        strings = 0;
        NiExtraData_dtor(this);
    }

    NiSwitchStringExtraData* NiSwitchStringExtraData_scalar_deleting_destructor(uint32_t flags);

    uint32_t stringCount;  // 0x18
    char** strings;        // 0x20
};

// Deleting destructor.
NiSwitchStringExtraData* NiSwitchStringExtraData::NiSwitchStringExtraData_scalar_deleting_destructor(uint32_t flags)
{
    this->NiSwitchStringExtraData::~NiSwitchStringExtraData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141bd5b20

// @f4 0x141bd5bc0
// NiSwitchStringExtraData::GetRTTI   niswitchstringextradata.h:23
namespace f4m_141bd5bd0 {
struct NiRTTI;
extern const NiRTTI NiSwitchStringExtraData_ms_RTTI;

class NiSwitchStringExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSwitchStringExtraData::GetRTTI() const
{
    return &NiSwitchStringExtraData_ms_RTTI;
}
}   // namespace f4m_141bd5bd0

// @f4 0x142af0140
// `dynamic initializer for 'NiSwitchStringExtraData::ms_RTTI''   niswitchstringextradata.cpp:19
namespace f4m_142af0150 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSwitchStringExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSwitchStringExtraData type by name.  src: STRING "NiSwitchStringExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiSwitchStringExtraData_ms_RTTI, "NiSwitchStringExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af0150
