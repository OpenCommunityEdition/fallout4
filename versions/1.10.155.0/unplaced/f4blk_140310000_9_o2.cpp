#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"


// 1.10.163: 0x140319190
namespace f4m_140319190 {
// src: modding community, bound object components preceding the full name
class TESBoundObject : public TESForm
{
public:
    struct Bounds
    {
        short x, y, z;
    };

    Bounds minimum;
    Bounds maximum;
    struct ObjectTemplate
    {
        void* items;
        unsigned int capacity;
        unsigned int count;
        void* defaultInstance;
        void* combinations;
    } objectTemplate;
    struct Preview
    {
        const void* componentTable;
        TESForm* transform;
    } preview;
    const void* soundTagTable;
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString* name;
};

static_assert(sizeof(TESBoundObject) == 0x68, "Furniture full name offset");

// src: RTTI TESFurniture
class TESFurniture : public TESBoundObject, public TESFullName
{
public:
    virtual ~TESFurniture();
};

// src: reasoned from the secondary virtual destructor of TESFurniture
TESFurniture::~TESFurniture()
{
}
}   // namespace f4m_140319190

// 1.10.163: 0x14031919c
namespace f4m_14031919c {
struct TESFurniturePrimaryBase_14031919c {
    virtual ~TESFurniturePrimaryBase_14031919c();
    char pad[0x70];
};

struct TESFurnitureSecondaryBase_14031919c {
    virtual ~TESFurnitureSecondaryBase_14031919c();
};

class TESFurniture : public TESFurniturePrimaryBase_14031919c, public TESFurnitureSecondaryBase_14031919c {
public:
    // src: RTTI 0x14031919c
    virtual ~TESFurniture();
};


template <class T>
void InstantiateVtable_14031919c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14031919c<TESFurniture>();
}   // namespace f4m_14031919c
