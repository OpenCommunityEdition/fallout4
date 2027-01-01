#include "f4_common.h"
#include "Setting.h"

// @f4 0x14056c820
// BGSMovementType::~BGSMovementType   bgsmovementtype.cpp:54
namespace f4m_14056c830 {
// src: PC_PDB_2019 0x14056c830
// BGSMovementType::~BGSMovementType (Shared/TESForms/Character/BGSMovementType.cpp): takes the type out of the
// name -> movement type map before the form data is cleared.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void ClearData();

    char unk08[0x20 - 0x08];
};

class BGSMovementType;

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, BGSMovementType*>)
struct MovementTypeMapEntry
{
    BSFixedString key;
    BGSMovementType* value;
    MovementTypeMapEntry* next;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<BSFixedString, BGSMovementType*, ...>, reduced)
struct MovementTypeMap
{
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 (BSTScatterTableKernel::ConditionalRemoveAt<AlwaysMatchFunctor>)
    bool ConditionalRemoveAt_FUN_14056d040(MovementTypeMapEntry* entries, unsigned int hash, const BSFixedString& key,
                                           AlwaysMatchFunctor& functor);

    bool erase(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)key.data, 0);
        AlwaysMatchFunctor functor;
        return ConditionalRemoveAt_FUN_14056d040(entries, hash, key, functor);
    }

    char unk00[0x20];
    MovementTypeMapEntry* entries;
};

extern MovementTypeMap DAT_143713cb8;

namespace Movement
{
    // src: PC_PDB_2019 (Movement::TypeData, reduced)
    struct TypeData
    {
        BSFixedString typeName;
    };
}

class BGSMovementType : public TESForm
{
public:
    virtual ~BGSMovementType();

    Movement::TypeData MovementTypeData;
};

BGSMovementType::~BGSMovementType()
{
    DAT_143713cb8.erase(MovementTypeData.typeName);
    ClearData();
}
}   // namespace f4m_14056c830

// @f4 0x142b6d470
// `anonymous namespace'::`dynamic atexit destructor for 'sMovementTypeFactory''
namespace f4m_142b6d480 {
// Destroys the global ConcreteFormFactory<BGSMovementType, 131>: clears the factory slot of form type 131 (0x83), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d480 {
public:
    virtual ~FormFactoryBase_142b6d480() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSMovementType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d480 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSMovementType (form type 131).
extern ConcreteFormFactory<BGSMovementType, 131> sMovementTypeFactory_f;

// Destroys the global factory at shutdown.
void destroy_sMovementTypeFactory()
{
    sMovementTypeFactory_f.ConcreteFormFactory<BGSMovementType, 131>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d480
