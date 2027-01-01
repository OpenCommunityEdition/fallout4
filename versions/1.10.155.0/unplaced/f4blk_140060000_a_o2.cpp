#include "f4_common.h"
#include <cstdint>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include <stdint.h>
#include <string.h>


// 1.10.163: 0x14006aa10
namespace f4m_14006aa10 {
struct ThunkPrimaryBase_14006aa10 {
    virtual ~ThunkPrimaryBase_14006aa10();
    virtual void FUN_14006ab20();
    char pad[0x60];
};

struct ThunkSecondaryBase_14006aa10 {
    virtual void FUN_14006ab20();
};

class AlchemyItem : public ThunkPrimaryBase_14006aa10, public ThunkSecondaryBase_14006aa10 {
public:
    // src: RTTI 0x14006aa10
    virtual void FUN_14006ab20();
};

template <class T>
void InstantiateVtable_14006aa10() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14006aa10<AlchemyItem>();
}   // namespace f4m_14006aa10

// 1.10.163: 0x14006aa1c
namespace f4m_14006aa1c {
// src: RTTI AlchemyItem bases and reasoned component layout
class TESBoundObject : public TESForm
{
public:
    struct Bounds
    {
        short xMin, yMin, zMin;
        short xMax, yMax, zMax;
    } bounds;

    struct ObjectTemplate
    {
        void* items;
        unsigned int capacity;
        unsigned int count;
        void* defaultInstance;
    } objectTemplate;

    struct PreviewTransform : BaseFormComponent
    {
        TESForm* transform;
    } previewTransform;

    struct SoundTag : BaseFormComponent
    {
        const char* tag;
    } soundTag;
};

class TESFullName : public BaseFormComponent
{
public:
    const char* fullName;
};

// src: RTTI AlchemyItem, slot zero represented by its deleting destructor signature
class AlchemyItem;
class MagicItem : public TESBoundObject
{
public:
    MagicItem();
    TESFullName name;
    virtual AlchemyItem* FUN_14006ab20(unsigned int flags);
};

class BGSKeywordForm
{
public:
    virtual AlchemyItem* FUN_14006ab20(unsigned int flags);
};

// src: PC_PDB_2019 0x14006aa1c
// The keyword form shares the deleting destructor with the primary base.
class AlchemyItem : public MagicItem, public BGSKeywordForm
{
public:
    AlchemyItem() {}
    virtual ~AlchemyItem();
    virtual AlchemyItem* FUN_14006ab20(unsigned int flags);
};

// src: reasoned form factory instantiation for the AlchemyItem virtual tables
template <class Form>
struct FormFactory
{
    static Form* Create() { return new Form; }
};

template struct FormFactory<AlchemyItem>;
}   // namespace f4m_14006aa1c
