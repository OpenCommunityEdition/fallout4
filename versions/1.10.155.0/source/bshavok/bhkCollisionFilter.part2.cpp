#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141d88d00
// bhkCollisionFilter::bhkCollisionFilter   bhkcollisionfilter.cpp:118
namespace f4m_141d88d10 {
// Private types: not yet in the shared headers.
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* str);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& other);

private:
    const char* data;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    enum Type {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type type) : m_type(type) {}
    virtual ~hknpCollisionFilter();

    hkEnum<Type, hkUint8> m_type;
};

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Op = BSTSingletonSDMOpStaticBuffer>
class BSTSingletonSDM {
public:
    BSTSingletonSDM();

private:
    unsigned int pad;
};

class bhkCollisionFilter : public hknpCollisionFilter, public BSTSingletonSDM<bhkCollisionFilter> {
public:
    bhkCollisionFilter();

protected:
    void InitFlags();

    unsigned int uiNextGroup;
    unsigned int uiPartFlagA[32];
    unsigned int uiLayerGroupA[64];
    unsigned __int64 iLayerFlagA[64];
    unsigned __int64 ulTriggerVolume;
    unsigned __int64 ulSensor;
    BSFixedString LayerNameA[64];
    unsigned int uiLayerDebugColorA[64];
    BSFixedString BipPartNameA[32];
};

// pinstanceS
extern bhkCollisionFilter* DAT_1458e0ad8;
// pLayerNameAS
extern const char* DAT_143852da0[47];
// pBipPartNameAS
extern const char* DAT_143852f20[29];

template <>
inline BSTSingletonSDM<bhkCollisionFilter>::BSTSingletonSDM()
{
    DAT_1458e0ad8 = static_cast<bhkCollisionFilter*>(this);
}

// src: PC_PDB_2019 0x141d88d10
bhkCollisionFilter::bhkCollisionFilter()
    : hknpCollisionFilter(TYPE_USER), uiNextGroup(10), ulTriggerVolume(0), ulSensor(0)
{
    for (int i = 0; i < 47; i++)
        LayerNameA[i] = BSFixedString(DAT_143852da0[i]);
    for (int i = 0; i < 29; i++)
        BipPartNameA[i] = BSFixedString(DAT_143852f20[i]);
    InitFlags();
}
}   // namespace f4m_141d88d10
