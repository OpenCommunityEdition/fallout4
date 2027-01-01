#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <stddef.h>
#include <float.h>
#include <new>
#include "Setting.h"

// @f4 0x141294790
// nsInventory3DManager::NewInventoryMenuItemMaterialSwapTextureLoadTask::AddTexture   inventory3dmanager.h:315
namespace f4m_1412947a0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString constructors and destructor)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    BSFixedString(BSFixedString&& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412947a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A texture name and whether it is sRGB.  src: PC_PDB_2019 (BSTTuple<BSFixedString,bool>)
struct Unknown1412947a0Texture {
    Unknown1412947a0Texture(const BSFixedString& name, bool sRGB) : first(name), second(sRGB) {}
    Unknown1412947a0Texture(Unknown1412947a0Texture&& other)
        : first(static_cast<BSFixedString&&>(other.first)), second(other.second)
    {
    }

    BSFixedString first;
    bool second;
};

// A BSTArray<BSTTuple<BSFixedString,bool>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (TexturesToLoadA)
class Unknown1412947a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(Unknown1412947a0Texture&& item)
    {
        Unknown1412947a0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1412947a0Texture));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1412947a0Texture*>(data) + index) Unknown1412947a0Texture(static_cast<Unknown1412947a0Texture&&>(item));
        return index;
    }
};

// A BSTSmallArray of one resource handle entry.  src: PC_PDB_2019 (HandlesA)
struct Unknown1412947a0Handles {
    uint32_t capacityAndFlag;
    void* data;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t size;
};

namespace nsInventory3DManager {

// A queued load of the textures of a material swap.  src: PC_PDB_2019 0x1412947a0 (class layout)
class NewInventoryMenuItemMaterialSwapTextureLoadTask {
public:
    void AddTexture(const char* apTextureName, bool asRGB);

    // BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,1> (QueuedFile at 0x00)
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
    // BSResource::IEntryDB::PostFlushNotify at 0x60
    void* postFlushVtable;
    uint32_t State;
    void* pNext;
    uint32_t uiBusyCount;
    uint32_t ePreviousPriority;
    bool bWarnOnError;
    Unknown1412947a0Handles HandlesA;
    uint32_t BusyList;
    Unknown1412947a0Array TexturesToLoadA;
    void* spMaterialTask;
};

// src: PC_PDB_2019 0x1412947a0
void NewInventoryMenuItemMaterialSwapTextureLoadTask::AddTexture(const char* apTextureName, bool asRGB)
{
    TexturesToLoadA.Add(Unknown1412947a0Texture(BSFixedString(apTextureName), asRGB));
}

}
}   // namespace f4m_1412947a0
