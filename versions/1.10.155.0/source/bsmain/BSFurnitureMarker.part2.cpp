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

// @f4 0x141cc6f40
// BSFurnitureMarkerNode::BSFurnitureMarkerNode   bsfurnituremarker.cpp:78
namespace f4m_141cc6f50 {
// src: PC_PDB_2019 0x141cc6f50

void BSTArrayBase_ctor(void* arrayBase);
void BSTArrayHeapAllocator_ctor(void* allocator);
void NiExtraData_SetName(void* extraData, const void* name);

extern const char BSFurnitureMarkerNode_TagS;

class NiExtraData : public NiObject
{
public:
    NiExtraData();
    virtual ~NiExtraData();

private:
    void* m_name;  // 0x10
};

class BSFurnitureMarker;

// The dynamic array a furniture marker node keeps its markers in.
struct BSFurnitureMarkerArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10

    BSFurnitureMarkerArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class BSFurnitureMarkerNode : public NiExtraData
{
public:
    BSFurnitureMarkerNode();
    virtual ~BSFurnitureMarkerNode();

    BSFurnitureMarkerArray MarkersA;  // 0x18
};

BSFurnitureMarkerNode::BSFurnitureMarkerNode()
    : MarkersA()
{
    NiExtraData_SetName(this, &BSFurnitureMarkerNode_TagS);
}
}   // namespace f4m_141cc6f50

// @f4 0x141cc6f90
// BSFurnitureMarkerNode::~BSFurnitureMarkerNode   bsfurnituremarker.cpp:85
namespace f4m_141cc6fa0 {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: PC_PDB_2019 (class name; destructor bound)
class NiExtraData {
public:
    virtual ~NiExtraData();
    uint8_t pad08[0x10];
};

// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class BSFurnitureMarkerNode : public NiExtraData {
public:
    ~BSFurnitureMarkerNode();
    HeapArray unk18;  // BSTArray  src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x141cc6fa0
BSFurnitureMarkerNode::~BSFurnitureMarkerNode()
{
}
}   // namespace f4m_141cc6fa0
