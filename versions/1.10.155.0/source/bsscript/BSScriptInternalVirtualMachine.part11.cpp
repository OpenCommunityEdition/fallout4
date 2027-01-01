#include "f4_common.h"
#include <intrin.h>

// @f4 0x142730660
// BSScript::Internal::FunctionMessage::WriteMessage   bsscriptinternalvirtualmachine.cpp:1426
namespace f4m_142730670 {
struct Interface_142730670;

struct StreamBuffer_142730670
{
    uint8_t unk00[0x10];               
    uint8_t* current;                  
};

struct Storage_142730670
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint32_t unk28(size_t size, const void* data);

    uint64_t field08;                    
    StreamBuffer_142730670* buffer;    
    uint8_t flags;                     
};

uint32_t BSStorage_PrepareStreamBuffer(Storage_142730670* storage, size_t size);

template <typename T>
static inline bool writeValue_142730670(Storage_142730670* storage, T value)
{
    if (storage->flags != 0 && storage->buffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(storage, sizeof(T)) != 0)
            return false;
        StreamBuffer_142730670* buf = storage->buffer;
        *reinterpret_cast<T*>(buf->current) = value;
        buf->current += sizeof(T);
        return true;
    }
    if (storage->unk28(sizeof(T), &value) != 0)
        return false;
    return true;
}

static inline bool writeValue_142730670(Storage_142730670* storage, bool value)
{
    uint8_t local = value != 0;
    if (storage->flags != 0 && storage->buffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(storage, 1) == 0)
        {
            StreamBuffer_142730670* buf = storage->buffer;
            *buf->current = local;
            ++buf->current;
            return true;
        }
    }
    else
    {
        if (storage->unk28(1, &local) == 0)
            return true;
    }
    return false;
}

struct QueryObject_142730670;

bool Internal_IFuncCallQuery_WriteQuery(QueryObject_142730670* query, Storage_142730670& storage, const Interface_142730670& interface);

struct MemberObject_142730670
{
    uint8_t unk00[0x80];               
    uint32_t value;                    
};

struct FunctionMessage_142730670
{
    uint8_t firstByte;                 
    uint8_t unk01[7];                  
    MemberObject_142730670* member;    
    QueryObject_142730670* query;      
};

bool Internal_FunctionMessage_WriteMessage(const FunctionMessage_142730670* function, Storage_142730670& storage, const Interface_142730670& interface)
{
    bool ok = writeValue_142730670(&storage, function->firstByte)
           && writeValue_142730670(&storage, function->member->value);

    bool hasQuery = function->query != 0;
    bool result;
    if (ok)
        result = writeValue_142730670(&storage, hasQuery);
    else
        result = false;
    if (hasQuery && result)
        result = Internal_IFuncCallQuery_WriteQuery(function->query, storage, interface);
    return result;
}
}   // namespace f4m_142730670
