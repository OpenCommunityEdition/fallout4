#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141881c40
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_141881c50 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 linearLimit_f;
extern __m128 coeff4_f;
extern __m128 coeff3_f;
extern __m128 coeff2_f;
extern __m128 coeff1_f;
extern __m128 coeff0_f;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 hkMath_quadAsin(const __m128* input) {
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, *input);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, *input);

    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_f);

    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(coeff4_f, z);
    zz = _mm_add_ps(coeff3_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace f4m_141881c50

// @f4 0x141881d40
// hkMath::quadAcos   hkssemathfuncs.inl:2043
namespace f4m_141881d50 {
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 coeff4_f;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_f;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 coeff3_f;
extern const __m128 coeff2_f;
extern const __m128 coeff1_f;
extern const __m128 coeff0_f;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 hkMath_quadAcos(__m128 value)
{
    __m128 magnitude = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, value));
    __m128 sign = _mm_and_ps(value, hkMath_hkSse_signMask);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, magnitude), hkMath_hkSse_floatHalf);
    __m128 isSmall = _mm_cmplt_ps(magnitude, linearLimit_f);
    __m128 isLarge = _mm_cmplt_ps(hkMath_hkSse_floatHalf, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(coeff4_f, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_f), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_f), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_f), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_f), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(hkMath_hkSse_piOver2, _mm_xor_ps(selected, sign));
}
}   // namespace f4m_141881d50

// @f4 0x141881e60
// hkMath::acos   hkssemathfuncs.inl:2156
namespace f4m_141881e70 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_f;   // linearLimit: below it hkMath_acos(x) == pi/2 - x
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0
}

namespace hkMath {
__m128 hkMath_acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_f);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_f);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // hkMath_acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_141881e70

// @f4 0x1418821b0
// hkbUtils::collectNodesLeafFirst   hkbutils.cpp:128
namespace f4m_1418821c0 {
uint64_t hkbUtils_collectNodesLeafFirstInternal(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t hkMapBase_clearAndDeallocate(uint64_t, uint64_t);
uint64_t hkMapBase_dtor(uint64_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkbUtils_collectNodesLeafFirst(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = 0xffffffffu;
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = 0;
    hkbUtils_collectNodesLeafFirstInternal(arg1, arg2, arg3, arg4, reinterpret_cast<uintptr_t>(&localState1));
    hkMapBase_clearAndDeallocate(reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc));
    const uint64_t callResult3 = hkMapBase_dtor(reinterpret_cast<uintptr_t>(&localState1));
    return callResult3;
}
}   // namespace f4m_1418821c0

// @f4 0x141882200
// hkbUtils::collectActiveNodes   hkbutils.cpp:137
namespace f4m_141882210 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern "C" char DAT_142c630d0[];

struct ProfileEvent {
    const char* name;
    unsigned int ticks;
};

struct ProfileLog {
    unsigned __int64 unk00;
    ProfileEvent* current;
    unsigned __int64 unk10;
    ProfileEvent* end;
};

struct hkContainerHeapAllocator {};
struct hkbNodeInfo {
    unsigned char m_data[0x3a];
    unsigned char m_flags3a;
    unsigned char m_pad3b;
    unsigned char m_flags3c;
    unsigned char m_pad[3];
};

template <class T, class A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

class hkbNode;

struct hkbCharacter {
    unsigned char m_pad[0x80];
    class hkbBehaviorGraph* m_behaviorGraph;
};

class hkbBehaviorGraph {
public:
    unsigned char m_pad[0xc0];
    hkbNode* m_rootNode;
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

struct hkbUtils {
    static void collectActiveNodes(hkbContext const& context, hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& nodeClonesOut);
private:
    static void collectActiveNodesInternal(hkbContext const& context, hkbNode* node, hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& nodeClonesOut);
};

// src: PC_PDB_2019 0x141882210
void hkbUtils::collectActiveNodes(hkbContext const& context, hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& nodeClonesOut)
{
    ProfileLog* log = (ProfileLog*)TlsGetValue(hkMonitorStream_m_instance);
    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->name = "TtcollectActiveNodes";
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }

    hkbBehaviorGraph* graph = context.m_rootBehavior;
    if (!graph)
        graph = context.m_character->m_behaviorGraph;
    hkbNode* clone = graph->getNodeClone(graph->m_rootNode);
    collectActiveNodesInternal(context, clone, nodeClonesOut);

    hkbNodeInfo* last = nodeClonesOut.m_data[nodeClonesOut.m_size - 1];
    last->m_flags3c &= ~0x08;
    last->m_flags3a = 1;

    int size = nodeClonesOut.m_size;
    last = nodeClonesOut.m_data[size - 1];
    last->m_flags3c &= ~0x20;

    for (int i = size - 2; i >= 0; --i)
        nodeClonesOut.m_data[i]->m_flags3c &= ~0x20;

    log = (ProfileLog*)TlsGetValue(hkMonitorStream_m_instance);
    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->name = DAT_142c630d0;
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }
}
}   // namespace f4m_141882210

// @f4 0x141882fa0
// hkbUtils::applyIdMap   hkbutils.cpp:823
namespace f4m_141882fb0 {
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internal) const;
    virtual int getInternal(int external) const;
};

class hkbUtils
{
public:
    static void applyIdMap(const hkbSymbolIdMap* idMap, const hkPointerMap<int, bool>& symbolsIn, hkPointerMap<int, bool>& symbolsOut, bool externalToInternal);
};

// src: PC_PDB_2019 0x141882fb0
void hkbUtils::applyIdMap(const hkbSymbolIdMap* idMap, const hkPointerMap<int, bool>& symbolsIn, hkPointerMap<int, bool>& symbolsOut, bool externalToInternal)
{
    hkPointerMap<int, bool>::Iterator it = symbolsIn.getIterator();
    while (symbolsIn.isValid(it))
    {
        int id = symbolsIn.getKey(it);
        if (idMap)
        {
            id = externalToInternal ? idMap->getInternal(id) : idMap->getExternal(id);
        }
        if (!idMap || id >= 0)
        {
            symbolsOut.insert(id, true);
        }
        it = symbolsIn.getNext(it);
    }
}
}   // namespace f4m_141882fb0

// @f4 0x1418830a0
// hkbUtils::copyMapToArray   hkbutils.cpp:813
namespace f4m_1418830b0 {
class hkbUtils
{
public:
    static void copyMapToArray(const hkPointerMap<int, bool>& symbolsIn, hkArray<hkInt16>& symbolsOut);
};

// src: PC_PDB_2019 0x1418830b0
void hkbUtils::copyMapToArray(const hkPointerMap<int, bool>& symbolsIn, hkArray<hkInt16>& symbolsOut)
{
    symbolsOut.reserveExactly(symbolsIn.getSize());
    hkPointerMap<int, bool>::Iterator it = symbolsIn.getIterator();
    while (symbolsIn.isValid(it))
    {
        symbolsOut.pushBack((hkInt16)symbolsIn.getKey(it));
        it = symbolsIn.getNext(it);
    }
}
}   // namespace f4m_1418830b0

// @f4 0x141883460
// hkbUtils::collectActiveNodesInternal   hkbutils.cpp:332
namespace f4m_141883470 {
struct hkbNodeInfo;

struct Object : hkArray<hkbNodeInfo*, hkContainerHeapAllocator>
{
};

struct ParentSlot
{
    __int64 parent;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);
void hkStringPtr_ctor(void*);
void hkStringPtr_dtor(void*);

extern "C" void hkbUtils_collectActiveNodesInternal(__int64 context, __int64 nodeClone, __int64 nodeClones)
{
    __int64 info = *(__int64*)((char*)nodeClone + 72);
    __int64 clones = nodeClones;
    __int64 node = nodeClone;
    __int64 count = (__int64)*(int*)((char*)info + 48);
    __int64 activeContext = context;
    __int64 savedCount = count;

    if (count > (__int64)0)
    {
        __int64 remaining = count;
        __int64 offset = (unsigned int)0;
        do
        {
            unsigned char parentActive =
                (unsigned char)(*(unsigned char*)((char*)info + 60) & (unsigned char)1);
            __int64 children = *(__int64*)((char*)info + 40);
            __int64 child = *(__int64*)((char*)children + offset + 8);
            __int64 childInfo = *(__int64*)((char*)child + 72);

            if (parentActive == (unsigned char)0)
            {
                if (*(unsigned char*)((char*)children + offset + 16) == (unsigned char)0)
                {
                    *(unsigned char*)((char*)childInfo + 60) &= (unsigned char)254;
                    goto CollectChild;
                }
            }

            {
                unsigned int flags = (unsigned int)*(signed char*)((char*)childInfo + 60);
                unsigned int shifted = flags >> (unsigned char)5;
                unsigned char collected = (unsigned char)((unsigned char)shifted & (unsigned char)1);
                if (collected == (unsigned char)0)
                {
                    unsigned char updated = (unsigned char)((unsigned char)flags | (unsigned char)1);
                    *(unsigned char*)((char*)childInfo + 60) = updated;
                }
            }

        CollectChild:
            __int64 childClones = clones;
            __int64 childContext = activeContext;
            hkbUtils_collectActiveNodesInternal(childContext, child, childClones);

            unsigned int parentFlags = (unsigned int)*(signed char*)((char*)info + 60);
            unsigned int parentShifted = parentFlags >> (unsigned char)5;
            unsigned char parentCollected =
                (unsigned char)((unsigned char)parentShifted & (unsigned char)1);
            if (parentCollected == (unsigned char)0)
            {
                unsigned int flags = (unsigned int)*(signed char*)((char*)childInfo + 60);
                unsigned int copiedFlags = flags;
                *(unsigned char*)((char*)childInfo + 58) += (unsigned char)1;
                unsigned int shifted = copiedFlags >> (unsigned char)3;
                unsigned char enabled = (unsigned char)((unsigned char)shifted & (unsigned char)1);
                unsigned char keepBit;

                if (enabled != (unsigned char)0)
                {
                    if (*(unsigned char*)((char*)children + offset + 19) != (unsigned char)0)
                    {
                        keepBit = (unsigned char)1;
                        goto UpdateChildFlags;
                    }
                }
                keepBit = (unsigned char)0;

            UpdateChildFlags:
                unsigned char inverseBit = (unsigned char)(keepBit - (unsigned char)1);
                unsigned char mask = (unsigned char)~inverseBit;
                unsigned char changed = (unsigned char)(mask ^ (unsigned char)flags);
                unsigned char selected = (unsigned char)(changed & (unsigned char)8);
                unsigned char updated = (unsigned char)(selected ^ (unsigned char)flags);
                *(unsigned char*)((char*)childInfo + 60) = updated;
            }

            clones = nodeClones;
            activeContext = context;
            offset = offset + (__int64)24;
            remaining = remaining - (__int64)1;
        } while (remaining != (__int64)0);

        node = nodeClone;
        count = savedCount;
    }

    unsigned int flags = (unsigned int)*(signed char*)((char*)info + 60);
    unsigned int shifted = flags >> (unsigned char)5;
    unsigned char collected = (unsigned char)((unsigned char)shifted & (unsigned char)1);
    if (collected == (unsigned char)0)
    {
        if (count > (__int64)0)
        {
            __int64 offset = (unsigned int)0;
            do
            {
                __int64 children = *(__int64*)((char*)info + 40);
                __int64 child = *(__int64*)((char*)children + offset + 8);
                __int64 childInfo = *(__int64*)((char*)child + 72);

                if (*(unsigned char*)((char*)children + offset + 18) != (unsigned char)0)
                {
                    ParentSlot* slot = (ParentSlot*)((char*)childInfo + 32);
                    (&slot->parent)[0] = node;
                    *(unsigned char*)((char*)childInfo + 60) |= (unsigned char)4;
                }
                if (*(__int64*)((char*)childInfo + 32) == (__int64)0)
                {
                    *(__int64*)((char*)childInfo + 32) = node;
                }

                offset = offset + (__int64)24;
                count = count - (__int64)1;
            } while (count != (__int64)0);
        }

        *(unsigned char*)((char*)info + 60) &= (unsigned char)83;
        {
            __int64& currentInfo = info;
            *(unsigned char*)((char*)currentInfo + 60) |= (unsigned char)40;
            *(unsigned char*)((char*)currentInfo + 58) = (unsigned char)0;
        }
        *(__int64*)((char*)info + 32) = (__int64)0;
        unsigned int index = (unsigned int)*(unsigned short*)((char*)clones + 8);
        *(unsigned short*)((char*)info + 56) = (unsigned short)index;

        unsigned int capacityAndFlags = (unsigned int)*(int*)((char*)clones + 12);
        unsigned int capacity = capacityAndFlags & (unsigned int)1073741823;
        if (*(int*)((char*)clones + 8) == (int)capacity)
        {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, (Object*)clones, 8);
            clones = nodeClones;
        }

        __int64 size = (__int64)*(int*)((char*)clones + 8);
        __int64 data = *(__int64*)((char*)clones);
        *(__int64*)((char*)data + size * 8) = info;
        *(int*)((char*)clones + 8) += (int)1;

        unsigned int appendedFlags = (unsigned int)*(signed char*)((char*)info + 60);
        unsigned int appendedShifted = appendedFlags >> (int)1;
        unsigned char visit = (unsigned char)((unsigned char)appendedShifted & (unsigned char)1);
        if (visit != (unsigned char)0)
        {
            hkStringPtr* errorString = reinterpret_cast<hkStringPtr*>(&nodeClone);
            hkStringPtr_ctor(errorString);

            __int64 savedContext = context;
            __int64 behavior = *(__int64*)((char*)savedContext + 8);
            if (behavior == (__int64)0)
            {
                __int64 character = *(__int64*)((char*)savedContext);
                behavior = *(__int64*)((char*)character + 128);
            }

            if (*(unsigned char*)((char*)behavior + 430) != (unsigned char)0)
            {
                __int64 table = *(__int64*)((char*)node);
                __int64 character = *(__int64*)((char*)savedContext);
                __int64 error = (__int64)errorString;
                __int64 currentNode = node;
                unsigned char valid =
                    ((unsigned char (*)(__int64, __int64, __int64))
                        (*(__int64*)((char*)table + 104)))(currentNode, character, error);
                if (valid == (unsigned char)0)
                    goto DestroyErrorString;
            }

            {
                __int64 table = *(__int64*)((char*)node);
                __int64 children = info + (__int64)40;
                __int64 visitContext = savedContext;
                __int64 currentNode = node;
                ((void (*)(__int64, __int64, __int64))
                    (*(__int64*)((char*)table + 232)))(currentNode, children, visitContext);
            }

        DestroyErrorString:
            hkStringPtr_dtor(errorString);
        }
    }
    return;
}
}   // namespace f4m_141883470
