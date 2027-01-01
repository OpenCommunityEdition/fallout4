#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1414aa2c0
// BSTSmallArray<LoadedBehavior,1>::~BSTSmallArray<LoadedBehavior,1>
namespace f4m_1414aa2d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void BSTArray_Clear_2(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);

void BSTSmallArray_dtor_2(Object* object)
{
    BSTArray_Clear_2(object, true);
    BSTArrayBase_dtor(&object->unknown010);
}
}   // namespace f4m_1414aa2d0

// @f4 0x1414aa760
// BShkbHkxDB::StreamAdaptor::~StreamAdaptor   bshkbhkxdb.cpp:150
namespace f4m_1414aa770 {
// A Havok reference-counted object: the refcount sits at +0x0C and its low bits
// carry the access lock.  src: modding community (Havok)
struct HkObject
{
    virtual void DeleteThis(int flag);
    virtual void Lock();
    virtual void Unlock();

    uint32_t m_uFlags08;          // 0x08
    volatile long m_iRefCount;    // 0x0C
};

// The adaptor's reference to one such object.  src: modding community (Havok)
struct HkRefPtr
{
    HkObject* m_pObject;  // 0x00

    ~HkRefPtr() throw()
    {
        HkObject* object = m_pObject;
        if (object != NULL)
        {
            long oldValue = object->m_iRefCount;
            long expected;
            long newValue;
            do
            {
                expected = oldValue;
                newValue = oldValue - 0x1000;
            } while ((oldValue = _InterlockedCompareExchange(&object->m_iRefCount, newValue, oldValue)) != expected);

            if ((newValue & 0xfffff000) == 0)
                object->DeleteThis(1);
        }
    }
};

extern "C" uint8_t DAT_142db9c28[];  // src: RTTI - ??_7StreamAdaptor@BShkbHkxDB@@6B@
extern "C" uint8_t DAT_142c4a7c0[];  // src: RTTI - ??_7hkBaseObject@@6B@

// The base object whose destructor restores the base vtable.  src: modding community (Havok)
struct HkBaseObject
{
    void* m_pVtable;  // 0x00

    ~HkBaseObject() throw()
    {
        m_pVtable = DAT_142c4a7c0;
    }
};

// The animation database stream adaptor.  src: RTTI (??_7StreamAdaptor@BShkbHkxDB@@6B@)
struct StreamAdaptor : HkBaseObject
{
    uint32_t m_uFlags08;      // 0x08
    uint32_t m_uGap0C;        // 0x0C
    HkRefPtr m_kObject;       // 0x10
    void* m_pField18;         // 0x18

    ~StreamAdaptor() throw();
};

// Unlocks the referenced object and releases it.  src: RTTI (StreamAdaptor)
StreamAdaptor::~StreamAdaptor() throw()
{
    this->m_pVtable = DAT_142db9c28;

    HkObject* object = this->m_kObject.m_pObject;
    long oldValue;
    do
    {
        oldValue = object->m_iRefCount;
    } while (_InterlockedCompareExchange(&object->m_iRefCount, oldValue & 0xfffffff1, oldValue) != oldValue);

    object->Unlock();
}
}   // namespace f4m_1414aa770
