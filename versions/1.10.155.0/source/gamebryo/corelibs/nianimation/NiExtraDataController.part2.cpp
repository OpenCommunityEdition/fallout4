#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141c55090
// NiExtraDataController::~NiExtraDataController   niextradatacontroller.cpp:35
namespace f4m_141c550a0 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            held->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name; destructor bound)
class NiTimeController {
public:
    virtual ~NiTimeController();
    uint8_t pad08[0x40];
};

// src: PC_PDB_2019 (class name; destructor bound)
class BSFixedString {
public:
    ~BSFixedString();
    uint8_t pad00[0x8];
};

// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class NiExtraDataController : public NiTimeController {
public:
    ~NiExtraDataController();
    NiPointer<NiRefObject> unk48;  // src: reasoned (offset)
    BSFixedString unk50;  // src: reasoned (offset)
    NiPointer<NiRefObject> unk58;  // src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x141c550a0
NiExtraDataController::~NiExtraDataController()
{
}
}   // namespace f4m_141c550a0
