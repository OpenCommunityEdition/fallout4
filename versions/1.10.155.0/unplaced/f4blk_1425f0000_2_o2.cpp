#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>


// 1.10.163: 0x1425f2130
namespace f4m_1425f2130 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425f2130(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425f2130

// 1.10.163: 0x1425f2170
namespace f4m_1425f2170 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void FUN_1425f2170(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425f2170

// 1.10.163: 0x1425f2800
namespace f4m_1425f2800 {
struct Foo { int x; };

typedef std::shared_ptr<Foo> FooPtr;

FooPtr& FUN_1425f2800(FooPtr& left, FooPtr&& right)
{
    left = std::move(right);
    return left;
}
}   // namespace f4m_1425f2800
