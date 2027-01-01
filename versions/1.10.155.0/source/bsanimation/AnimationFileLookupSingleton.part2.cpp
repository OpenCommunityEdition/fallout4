#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1416e95f0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ConstructItems<char *>   bstarray.inl:1352
namespace f4m_1416e9600 {
class BSFixedString
{
public:
    const char* data;

    BSFixedString(const char* text);
};

struct FixedStringArray
{
    BSFixedString* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    void BSTArray_ConstructItems(uint32_t index, uint32_t count, const char* value);
};

void FixedStringArray::BSTArray_ConstructItems(uint32_t index, uint32_t count, const char* value)
{
    BSFixedString* item = data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (item) BSFixedString(value);
        ++item;
    }
}
}   // namespace f4m_1416e9600

// @f4 0x1416e9640
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::DirectoryForEachStream<<lambda_4e87f40f07d36020889ef49af0757252> >   bsresourceentrydb.h:1029
namespace f4m_1416e9650 {

struct RefCountedEntry_1416e9650
{
    virtual void DeleteThis(uint32_t flags);

    uint32_t unk08;
    long refCount;  // upper 20 bits count references

    void DecRef()
    {
        long oldValue = refCount;
        long expected;
        long newValue;
        do {
            expected = oldValue;
            newValue = expected - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCount, newValue, expected);
        } while (oldValue != expected);
        if ((newValue & 0xFFFFF000) == 0) {
            DeleteThis(1);
        }
    }
};

struct EntryPtr_1416e9650
{
    RefCountedEntry_1416e9650* ptr;

    EntryPtr_1416e9650() : ptr(0) {}
    ~EntryPtr_1416e9650()
    {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct QueryRange_1416e9650
{
    uint32_t begin;
    uint32_t end;
};

QueryRange_1416e9650* BSResource_FileID_ctor(QueryRange_1416e9650* range, uint32_t begin, uint32_t end);

struct QueryKey_1416e9650
{
    QueryRange_1416e9650 range;
    uint32_t type;

    QueryKey_1416e9650()
    {
        range.begin = 0;
        range.end = 0;
        type = 0;
    }

    explicit QueryKey_1416e9650(uint32_t a_type)
    {
        BSResource_FileID_ctor(&range, 0, 0);
        type = a_type;
    }
};

struct QueryData;

struct Query;
Query* BSResource_SDirectory2_GetReader(Query* query);
void SDirectory2_HandlePolicy_ReleaseReader(QueryData* data);

struct Query
{
    QueryData* data;

    Query() { BSResource_SDirectory2_GetReader(this); }
    ~Query() { SDirectory2_HandlePolicy_ReleaseReader(data); }
};


void BSResource_SDirectory2_Goto(QueryData* data, QueryKey_1416e9650* filter);
bool BSResource_SDirectory2_Next(QueryData* data, QueryKey_1416e9650* key, EntryPtr_1416e9650* entry);
void lambda_4e87f40f_op_call(void* target, QueryKey_1416e9650* key, EntryPtr_1416e9650* entry);

uint32_t BSResource_EntryDBBase_DirectoryForEachStream(void* self, uint32_t type, void* target)
{
    QueryKey_1416e9650 key;
    EntryPtr_1416e9650 entry;
    Query query;
    uint32_t none = 1;
    QueryKey_1416e9650 filter(type);
    BSResource_SDirectory2_Goto(query.data, &filter);

    while (BSResource_SDirectory2_Next(query.data, &key, &entry) && key.type == type) {
        lambda_4e87f40f_op_call(target, &key, &entry);
        none = 0;
    }
    return none;
}




}   // namespace f4m_1416e9650
