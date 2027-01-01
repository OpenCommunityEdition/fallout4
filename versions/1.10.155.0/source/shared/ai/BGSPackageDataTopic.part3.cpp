#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1406b23a0
// BGSPackageDataTopic::Copy   bgspackagedatatopic.cpp:46
namespace f4m_1406b23b0 {
extern "C" void* DAT_1437365a0;
extern "C" void* DAT_143734e60;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);
extern "C" void BGSTopicSubtypeUnion_Copy(void* dst, void* src);

extern "C" void BGSPackageDataTopic_Copy(void* self, void* obj)
{
    void* result = RTDynamicCast(obj, nullptr, &DAT_143734e60, &DAT_1437365a0, 0);
    if (result != nullptr) {
        BGSTopicSubtypeUnion_Copy(reinterpret_cast<uint8_t*>(self) + 0x10, reinterpret_cast<uint8_t*>(result) + 0x10);
    }
}
}   // namespace f4m_1406b23b0

// @f4 0x1406b23f0
// BGSPackageDataTopic::Compare   bgspackagedatatopic.cpp:57
namespace f4m_1406b2400 {
// src: PC_PDB_2019 (BSFixedString: one pool entry pointer; equal when the entries match, the low two bits aside)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return (((uintptr_t)pData ^ (uintptr_t)arRhs.pData) & ~(uintptr_t)3) == 0; }

    void* pData;
};

// src: PC_PDB_2019 (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 (BGSNamedPackageData<T>: the name at 0x8)
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual bool Compare(const IPackageData* apCompare) const
    {
        const BGSNamedPackageData* pNamed = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        if (pNamed && pNamed->sName == sName)
            return false;
        return true;
    }

    BSFixedString sName;
};

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    bool Compare(const BGSTopicSubtypeUnion* apCompare) const;

    void* pData;
};

// src: PC_PDB_2019 (BGSPackageDataTopic: Data at 0x10, 24 bytes)
class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    BGSTopicSubtypeUnion Data;
};

// Whether the other package data differs from this one (in name, type or topic).
// src: PC_PDB_2019 0x1406b2400
bool BGSPackageDataTopic::Compare(const IPackageData* apCompare) const
{
    const bool bNameDiffers = BGSNamedPackageData<IPackageData>::Compare(apCompare);
    bool bDiffers = bNameDiffers;
    if (!bNameDiffers)
    {
        const BGSPackageDataTopic* pOther = dynamic_cast<const BGSPackageDataTopic*>(apCompare);
        bDiffers = pOther == 0;
        if (pOther)
            bDiffers = Data.Compare(&pOther->Data);
    }
    return bDiffers;
}
}   // namespace f4m_1406b2400

// @f4 0x1406b24a0
// BGSPackageDataTopic::Validate   bgspackagedatatopic.cpp:73
namespace f4m_1406b24b0 {
// Looks up the topic's package data.  src: traced callee
extern "C" void* BGSTopicSubtypeUnion_QTopicSpecific(void* pField);

// The topic package data object.  src: RTTI (BGSPackageDataTopic)
struct BGSPackageDataTopic {
    uint8_t m_pad00[0x10];
    int32_t m_iField10;   // +0x10
    int32_t m_iField14;   // +0x14
};

// Tells whether the topic is valid.  src: RTTI (BGSPackageDataTopic,
// virtual function slot 5)
//
// The goto form makes cl lay out the false block before the shared true
// block, which is the game's order.
bool BGSPackageDataTopic_Validate(BGSPackageDataTopic* self)
{
    int32_t* pField = &self->m_iField10;

    if (BGSTopicSubtypeUnion_QTopicSpecific(pField))
        goto true_;
    if (pField[0] != 1)
        goto false_;
    if (pField[1] < 0x7d)
        goto true_;

false_:
    return false;
true_:
    return true;
}
}   // namespace f4m_1406b24b0

// @f4 0x1406b2500
// BGSPackageDataTopic::Load   bgspackagedatatopic.cpp:118
namespace f4m_1406b2510 {
uint64_t BGSNamedPackageData_Load();
uint64_t TESFile_GetTESChunk(uint64_t);
uint64_t BGSTopicSubtypeUnion_Load(uint64_t, uint64_t);
uint64_t TESFile_NextChunk(uint64_t);
uint64_t TESFile_GetChunkData(uint64_t, uint64_t, uint32_t);
uint64_t BGSTopicSubtypeUnion_SetTopic(uint64_t, uint32_t);

uint64_t BGSPackageDataTopic_Load(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    BGSNamedPackageData_Load();
    const uint64_t callResult2 = TESFile_GetTESChunk(arg2);
    if (!(static_cast<uint32_t>(callResult2) != 0x43495054)) {
        outputValue1 = 0;
        const uint64_t callResult3 = TESFile_GetChunkData(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 4);
        const uint64_t callResult4 = TESFile_NextChunk(arg2);
        const uint32_t value6 = outputValue1;
        const uint64_t callResult5 = BGSTopicSubtypeUnion_SetTopic(arg1 + 0x10, value6);
        return callResult5;
    }
    if (!(static_cast<uint32_t>(callResult2) != 0x4f544450)) {
        const uint64_t callResult3 = BGSTopicSubtypeUnion_Load(arg1 + 0x10, arg2);
        const uint64_t callResult4 = TESFile_NextChunk(arg2);
        return callResult4;
    }
    return callResult2;
}
}   // namespace f4m_1406b2510

// @f4 0x1406b25a0
// BGSPackageDataTopic::InitSDM   bgspackagedatatopic.cpp:35
namespace f4m_1406b25b0 {
class BGSPackageDataTopic; // src: RTTI
class IPackageData;        // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct PackageDataFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_op_assign( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt(
    PackageDataFactoryTable* table,
    void*                    entries,
    uint32_t                 hash,
    const BSFixedString*     key,
    void* const*             value,
    bool*                    existingOut );
extern "C" void BSTScatterTableBase_Rehash( PackageDataFactoryTable* table );
extern "C" int  atexit_f( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_op_assign( this, BSFixedString_ctor( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct PackageDataFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t                headerWord00;
    PackageDataFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IPackageData, 256> PackageDataFactoryManager;
typedef BSTDerivedCreator<BGSPackageDataTopic, IPackageData>      PackageDataTopicCreator;

extern "C" PackageDataFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSPackageDataTopic_Type;
extern "C" uint64_t      autoRegBGSPackageDataTopic_f;
extern "C" uint32_t      DAT_145a03040;
extern "C" void          InitSDM_2_destroy_autoRegBGSPackageDataTopic();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IPackageData>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterPackageDataTopicFactory() // src: RTTI
{
    BGSPackageDataTopic_Type.Assign( "Topic" );

    if ( ( DAT_145a03040 & 1 ) == 0 )
    {
        DAT_145a03040 |= 1;
        void* self = new ( &autoRegBGSPackageDataTopic_f )
            AutoRegisterFactory<PackageDataTopicCreator, PackageDataFactoryManager>();
        PackageDataFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t                 crc;
        BSCRC32_GenerateCRC( &crc, BGSPackageDataTopic_Type.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSPackageDataTopic_Type, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSPackageDataTopic_f ) AutoRegisterCreator<BGSPackageDataTopic, PackageDataFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSPackageDataTopic );
    }
}
}   // namespace f4m_1406b25b0

// @f4 0x142a56db0
// `dynamic initializer for 'BGSPackageDataTopic::Type''   bgspackagedatatopic.cpp:28
namespace f4m_142a56dc0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_Type();
extern uint64_t BGSPackageDataTopic_Type;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_Type() {
    BSFixedString_ctor_2(&BGSPackageDataTopic_Type);
    atexit_f(destroy_Type);
}
}   // namespace f4m_142a56dc0

// @f4 0x142bb87c0
// `dynamic atexit destructor for 'BGSPackageDataTopic::Type''
namespace f4m_142bb87d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSPackageDataTopic_Type;
void BSFixedString_dtor(void *object);

void destroy_Type_2() { BSFixedString_dtor(&BGSPackageDataTopic_Type); }
}   // namespace f4m_142bb87d0

// @f4 0x142bb87d0
// `BGSPackageDataTopic::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSPackageDataTopic''
namespace f4m_142bb87e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* autoRegBGSPackageDataTopic_f;

void InitSDM_2_destroy_autoRegBGSPackageDataTopic_2()
{
    autoRegBGSPackageDataTopic_f = &DAT_142ceec90;
}
}   // namespace f4m_142bb87e0
