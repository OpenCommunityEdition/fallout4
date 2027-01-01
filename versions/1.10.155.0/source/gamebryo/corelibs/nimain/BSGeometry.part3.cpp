#include "f4_common.h"
#include <intrin.h>

// @f4 0x141bb0c90
// BSGeometry::~BSGeometry   bsgeometry.cpp:75
namespace f4m_141bb0ca0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();

    char avObjectState[0x110];
};

class NiProperty : public NiRefObject
{
};

class BSGeometry : public NiAVObject
{
public:
    virtual ~BSGeometry();

    float kModelBound[4];
    NiPointer<NiProperty> spProperties[2];
    NiPointer<NiRefObject> spSkinInstance;
};

// src: PC_PDB_2019 0x141bb0ca0
BSGeometry::~BSGeometry()
{
}
}   // namespace f4m_141bb0ca0
