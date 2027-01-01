#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>


// 1.10.163: 0x140dd3630
namespace f4m_140dd3630 {
struct RefrInteraction
{
    virtual ~RefrInteraction();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void Func28();
    long refs;
};

struct SmartPtr
{
    RefrInteraction* p;

    SmartPtr(const SmartPtr& other) : p(other.p)
    {
        if (p)
            _InterlockedIncrement(&p->refs);
    }

    ~SmartPtr()
    {
        if ((_InterlockedDecrement(&p->refs)) == 0)
            delete p;
    }

    RefrInteraction* operator->() const
    {
        return p;
    }
};

struct Lambda
{
    void operator()(SmartPtr refr) const
    {
        refr->Func28();
    }
};

struct IteratorState
{
    SmartPtr* volatile current;
};

class RefrInteractionArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t FUN_140dd3630(const Lambda& functor) const;
};

uint32_t RefrInteractionArray::FUN_140dd3630(const Lambda& functor) const
{
    uint32_t count = size;
    SmartPtr* first = 0;
    if (count != 0)
        first = (SmartPtr*)data;

    IteratorState S592;
    S592.current = first;

    SmartPtr* last = 0;
    if (count != 0)
        last = (SmartPtr*)data + count;

    if (first != last)
    {
        do
        {
            functor(*first);
            first = (SmartPtr*)((uint8_t*)S592.current + 8);
            S592.current = first;
        } while (first != last);
    }

    return 1;
}
}   // namespace f4m_140dd3630
