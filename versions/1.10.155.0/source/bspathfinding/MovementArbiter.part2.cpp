#include "f4_common.h"
#include <new>

// @f4 0x14253aa90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned char,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned char>,BSTStaticHashMapBase<unsigned char,BSFixedString   bstscattertable.h:209
namespace f4m_14253aaa0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    void* data;
};

struct NamedEntry_14253aaa0 {
    uint8_t kind;
    BSFixedString name;
    void* value;

    NamedEntry_14253aaa0(const uint8_t& entryKind, const BSFixedString& entryName, void* entryValue)
        : kind(entryKind), name(entryName), value(entryValue)
    {
    }
};

// Constructs a named entry (kind, a copy of the name, value) in the storage it is given, unless the storage is null.
void BSTScatterTableKernel_ConstructEntry(void* storage, void* value, const uint8_t* kind, const BSFixedString* name)
{
    new (storage) NamedEntry_14253aaa0(*kind, *name, value);
}
}   // namespace f4m_14253aaa0
