#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1421ac570
// Scaleform::GFx::ASStringManager::FreeStringNode   gfx_asstring.h:761
namespace f4m_1421ac580 {
struct Node_1421ac580
{
    Node_1421ac580* unk00;   
    uint64_t unk08;          
    void* unk10;             
    uint32_t unk18;          
    uint32_t flags;          
    uint32_t unk20;          
    uint32_t unk24;          
};

struct Owner_1421ac580
{
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    void* unk20;             
    uint64_t unk28;          
    Node_1421ac580* unk30;   
};

struct FreeList_1421ac580
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* node);
};

extern FreeList_1421ac580* Scaleform_Memory_pGlobalHeap;

void GFx_ASStringManager_FreeStringNode(Owner_1421ac580* owner, Node_1421ac580* node)
{
    Node_1421ac580* old = node->unk00;
    if (old != 0)
    {
        if ((node->flags & 0x40000000) == 0)
        {
            if (node->unk20 < 0x10)
            {
                old->unk00 = owner->unk30;
                owner->unk30 = old;
            }
            else
            {
                FreeList_1421ac580* freeList = Scaleform_Memory_pGlobalHeap;
                freeList->unk60(old);
            }
        }
        node->unk00 = 0;
    }

    node->unk10 = owner->unk20;
    owner->unk20 = node;
}
}   // namespace f4m_1421ac580
