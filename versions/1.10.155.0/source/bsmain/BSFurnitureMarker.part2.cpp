#include "f4_common.h"
#include <intrin.h>
#include <cstdlib>
#include <new>
#include "BSTArray.h"
#include "NiObject.h"
#include <stdlib.h>

// @f4 0x141cc66c0
// BSFurnitureMarkerUtils::GetFurnitureAnimationFilterName   bsfurnituremarker.cpp:58
namespace f4m_141cc66d0 {
class BSFixedString
{
public:
    explicit BSFixedString(const char* text);

private:
    const void* entry;
};

enum FurnitureAnimationFilterTypes : unsigned int
{
    FirstFurnitureAnimationFilter = 1
};

extern BSFixedString DAT_1458d4170;
extern BSFixedString BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[];
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];

extern "C" void QEmptyString_2_destroy_empty();

namespace BSFurnitureMarkerUtils
{
// src: PC_PDB_2019 0x141cc66d0
const BSFixedString& GetFurnitureAnimationFilterName(FurnitureAnimationFilterTypes filterType)
{
    const unsigned int filterCount = 5;
    unsigned int index = 0;
    unsigned int filter = FirstFurnitureAnimationFilter;
    do
    {
        if (filter == filterType)
            break;
        filter = _rotl(filter, 1);
        ++index;
    } while (index < filterCount);

    if (index < filterCount)
        return BSFurnitureMarkerUtils_FurnitureAnimationFilterNames[index];

    const unsigned int initialized = DAT_1458d4178;
    if (!(initialized & 1))
    {
        DAT_1458d4178 = initialized | 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        std::atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}
}
}   // namespace f4m_141cc66d0

// @f4 0x141cc6be0
// BSFurnitureMarkerNode::CreateObject   bsfurnituremarker.cpp:207
namespace f4m_141cc6bf0 {
class BSFixedString {
public:
    BSFixedString(const char*);
    const char* data;
};
extern unsigned int DAT_1438cce00, DAT_1458d4178;
extern char DAT_1438cc980[];
extern BSFixedString BSFurnitureMarkerNode_TagS, DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty_2();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* GetInstance() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(uint64_t, unsigned int, bool);
};
class NiExtraData : public NiObject {
public:
    NiExtraData();
    const char* name;
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
class BSFurnitureMarkerNode;
void NiExtraData_SetName(BSFurnitureMarkerNode*, const BSFixedString&);
struct MarkerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    __forceinline MarkerArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class BSFurnitureMarkerNode : public NiExtraData {
public:
    MarkerArray markers;
    __forceinline BSFurnitureMarkerNode() { NiExtraData_SetName(this, BSFurnitureMarkerNode_TagS); }
    static NiObject* CreateObject();
};
// src: PC_PDB_2019 0x141cc6bf0
NiObject* BSFurnitureMarkerNode::CreateObject() {
    void* storage = MemoryManager::GetInstance()->Allocate(sizeof(BSFurnitureMarkerNode), 0, false);
    BSFurnitureMarkerNode* node = storage ? new(storage) BSFurnitureMarkerNode : 0;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new(&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty_2);
    }
    NiExtraData_SetName(node, DAT_1458d4170);
    return node;
}




}   // namespace f4m_141cc6bf0
