#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141da54b0
// hknpWorld::clearAllPropertiesFromBody   hknpworld.inl:468
namespace f4m_141da54c0 {
// src: PC_PDB_2019 0x141da54c0

struct hknpBodyIdBaseDiscriminant;

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hknpBodyManager
{
public:
    unsigned char m_pad[0xc8];
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

class hknpThreadSafetyCheck
{
public:
    unsigned char m_pad[0x40];
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;
    hknpWriteAccessGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireWriteAccess();
    }
    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

void hknpWorld::clearAllPropertiesFromBody(hknpBodyId bodyId)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    m_bodyManager.clearAllPropertiesFromBody(bodyId);
}
}   // namespace f4m_141da54c0
