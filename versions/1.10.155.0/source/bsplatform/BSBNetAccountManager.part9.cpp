#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>

// @f4 0x1425b2780
// BSPlatform::BSBNetAccountManager::BSBNetAccountManager   bsbnetaccountmanager.cpp:47
namespace f4m_1425b2790 {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10And18_1425b2790(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace f4m_1425b2790

// @f4 0x1425b27a0
// BSPlatform::BSBNetAccountManager::~BSBNetAccountManager   bsbnetaccountmanager.cpp:54
namespace f4m_1425b27b0 {
namespace bnet
{
class User;

template <typename T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr()
    {
        reset();
    }

    void reset()
    {
        if (m_deleter)
        {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};
}

namespace BSPlatform
{
class BSBethesdaPlatform;

class BSBNetAccountManager
{
public:
    ~BSBNetAccountManager();

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

// src: PC_PDB_2019 0x1425b27b0
BSBNetAccountManager::~BSBNetAccountManager()
{
    iEntitlementsProductId = 0;
    upUser.reset();
}
}
}   // namespace f4m_1425b27b0
