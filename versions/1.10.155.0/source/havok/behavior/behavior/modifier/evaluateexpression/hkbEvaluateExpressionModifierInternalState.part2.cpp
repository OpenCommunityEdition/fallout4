#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb520
// hkbEvaluateExpressionModifier::createInternalState   hkbevaluateexpressionmodifierinternalstate.cpp:16
namespace f4m_141fcb530 {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int size) = 0;
};
struct hkMemoryRouter {
    char stackAndTemp[0x58];
    hkMemoryAllocator* heap;
};
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    unsigned short referenceCount, memSizeAndFlags;
    hkReferencedObject() : referenceCount(1), memSizeAndFlags(0xffff) {}
};
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    virtual ~hkbEvaluateExpressionModifierInternalState();
    static void* operator new(size_t size) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap->blockAlloc(static_cast<int>(size));
    }
    struct ExpressionArray {
        void* data;
        int size;
        unsigned capacityAndFlags;
        ExpressionArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    } expressions;
};
class hkbEvaluateExpressionModifier {
public:
    virtual hkReferencedObject* createInternalState();
};
// src: PC_PDB_2019 0x141fcb530
hkReferencedObject* hkbEvaluateExpressionModifier::createInternalState() {
    return new hkbEvaluateExpressionModifierInternalState;
}
}   // namespace f4m_141fcb530

// @f4 0x141fcb580
// hkbEvaluateExpressionModifier::getInternalState   hkbevaluateexpressionmodifierinternalstate.cpp:21
namespace f4m_141fcb590 {
struct Elem16 { unsigned short v; };
// stand-in: internal state with one array of 16-bit values
class hkbInternalStateU16 : public hkReferencedObject {
public:
    hkArray<Elem16> m_values;
};
// stand-in: modifier with one array of 16-bit values
class hkbModifierU16 : public hkReferencedObject {
public:
    char pad[0x68 - sizeof(hkReferencedObject)];
    hkArray<Elem16> m_values;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
};

// src: PC_PDB_2019 0x141fcb590
void hkbModifierU16::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbInternalStateU16& state = static_cast<hkbInternalStateU16&>(internalStateOut);
    state.m_values = m_values;
}
}   // namespace f4m_141fcb590

// @f4 0x141fcb660
// hkbEvaluateExpressionModifier::setInternalState   hkbevaluateexpressionmodifierinternalstate.cpp:28
namespace f4m_141fcb670 {
class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (&t[i]) T(tcopy[i]);
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline hkArray& operator=(const hkArray& a)
    {
        _copyFromArray(Allocator::get(this), a);
        return *this;
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArray& a)
    {
        int oldSize = m_size;
        int size = a.getSize();
        int copiedSize = size > oldSize ? oldSize : size;
        if (getCapacity() < size)
        {
            int capacity2 = 2 * getCapacity();
            hkArrayUtil::_reserve(alloc, this, size < capacity2 ? capacity2 : size, sizeof(T));
        }
        hkArrayUtil::copy(m_data, a.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, size - copiedSize, a.m_data + copiedSize);
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned int m_memSizeAndRefCount;   // 08
};

class hkbVariableBindingSet;
class hkbBindable;
class hkbNodeInfo;
class hkbExpressionDataArray;
class hkbCompiledExpressionSet;

// src: Havok (hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet;   // 10
    hkArray<hkbBindable*> m_cachedBindables;       // 18
    bool m_areBindablesCached;                     // 28
    bool m_hasEnableChanged;                       // 29
};

// src: Havok (hkbNode)
class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;   // 30
    const char* m_name;            // 38
    short m_id;                    // 40
    char m_cloneState;             // 42
    char m_type;                   // 43
    hkbNodeInfo* m_nodeInfo;       // 48
};

// src: Havok (hkbModifier)
class hkbModifier : public hkbNode
{
public:
    bool m_enable;                 // 50
    bool m_padModifier[3];         // 51
};

// src: Havok (hkbEvaluateExpressionModifier)
class hkbEvaluateExpressionModifier : public hkbModifier
{
public:
    struct InternalExpressionData
    {
        char m_raisedEvent;
        char m_wasTrueInPreviousFrame;
    };

    virtual void setInternalState(const hkReferencedObject& internalStateIn);

    hkbExpressionDataArray* m_expressions;                      // 58
    hkbCompiledExpressionSet* m_compiledExpressionSet;          // 60
    hkArray<InternalExpressionData> m_internalExpressionsData;  // 68
};

// src: Havok (hkbEvaluateExpressionModifierInternalState)
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject
{
public:
    hkArray<hkbEvaluateExpressionModifier::InternalExpressionData> m_internalExpressionsData;   // 10
};

// src: PC_PDB_2019 0x141fcb670
void hkbEvaluateExpressionModifier::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbEvaluateExpressionModifierInternalState& internalState =
        static_cast<const hkbEvaluateExpressionModifierInternalState&>(internalStateIn);

    m_internalExpressionsData = internalState.m_internalExpressionsData;
}
}   // namespace f4m_141fcb670
