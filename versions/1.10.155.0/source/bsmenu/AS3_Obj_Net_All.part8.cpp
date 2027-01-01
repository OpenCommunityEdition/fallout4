#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1421c3600
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::~DefArgs3<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>
namespace f4m_1421c3610 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3610
{
    Target_1421c3610* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs3_dtor_2(Item_1421c3610* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3610* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3610

// @f4 0x1421c36a0
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool>::~DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::ASS
namespace f4m_1421c36b0 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct RefCounted_1421c36b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint32_t refCount;               
};

struct FlagObject_1421c36b0
{
    uint32_t flags;                  
};

struct Holder_1421c36b0
{
    RefCounted_1421c36b0* first;     
    RefCounted_1421c36b0* second;    
    FlagObject_1421c36b0 flags;      
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs4_dtor(Holder_1421c36b0* holder)
{
    FlagObject_1421c36b0* flagObject = &holder->flags;
    int32_t value = (int32_t)flagObject->flags;

    if ((value & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)value >> 9) & 1)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)flagObject);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)flagObject);
    }

    RefCounted_1421c36b0* second = holder->second;
    if (--second->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)second);

    RefCounted_1421c36b0* first = holder->first;
    if (--first->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)first);
}
}   // namespace f4m_1421c36b0

// @f4 0x1421c3700
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>::~DefArgs4<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long>
namespace f4m_1421c3710 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3710
{
    Target_1421c3710* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs4_dtor_2(Item_1421c3710* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3710* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3710

// @f4 0x1421c3750
// Scaleform::GFx::AS3::DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,long,bool>::~DefArgs5<Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::Value const &,bool,lo
namespace f4m_1421c3760 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct Target_1421c3760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;              
};

struct Item_1421c3760
{
    Target_1421c3760* target;      
    uint32_t flags;                
};
void AS3_Value_ReleaseWeakRef(FlagObject_1421c3580*);
void AS3_Value_ReleaseInternal(FlagObject_1421c3580*);
void GFx_ASStringNode_ReleaseNode(RefCounted_1421cb470*);

void AS3_DefArgs5_dtor(Item_1421c3760* item)
{
    uint32_t flags = item->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint8_t flagByte = static_cast<uint8_t>(flags >> 9);
        if ((flagByte & 1) != 0)
            AS3_Value_ReleaseWeakRef((FlagObject_1421c3580*)&item->flags);
        else
            AS3_Value_ReleaseInternal((FlagObject_1421c3580*)&item->flags);
    }
    Target_1421c3760* target = item->target;
    if (--target->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_1421cb470*)target);
}
}   // namespace f4m_1421c3760
