#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141cf9aa0
// BSNiNodeUtils::ReparentSkinInstances   bsninodeutils.cpp:59
namespace f4m_141cf9ab0 {
void BSVisit_TraverseScenegraphAVObjects(void* object, void** item);

// src: reasoned; BSVisit_TraverseScenegraphAVObjects with the address of a copy of the item, when there is one. Name unknown.
void BSNiNodeUtils_ReparentSkinInstances(void* object, void* item)
{
    if (item) {
        void* local = item;
        BSVisit_TraverseScenegraphAVObjects(object, &local);
    }
}
}   // namespace f4m_141cf9ab0

// @f4 0x141cf9ac0
// BSVisit::TraverseScenegraphAVObjects<BSNiNodeUtils::ReparentSkinInstanceFunctor>   bsnodevisitation.h:394
namespace f4m_141cf9ad0 {
struct Node_141cf9ad0;
struct Leaf_141cf9ad0;

class Object_141cf9ad0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_141cf9ad0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_141cf9ad0* unk40();
};

struct Leaf_141cf9ad0 {
    uint8_t field00[0x140];
    void* target;                   
};

struct Node_141cf9ad0 {
    uint8_t field00[0x128];
    Object_141cf9ad0** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

int BSVisit_TraverseScenegraphAVObjects(Object_141cf9ad0* object, void** visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_141cf9ad0* leaf = object->unk40()) {
            if (leaf->target)
                *(void**)((uint8_t*)leaf->target + 0x48) = *visitor;
        }
        if (Node_141cf9ad0* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141cf9ad0* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_141cf9ad0
