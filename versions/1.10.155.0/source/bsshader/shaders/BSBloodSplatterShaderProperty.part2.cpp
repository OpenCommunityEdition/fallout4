#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x1428325d0
// BSBloodSplatterShaderProperty::CreateClone   bsbloodsplattershaderproperty.cpp:53
namespace f4m_1428325e0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
extern __declspec(thread) unsigned etMemContextS;
struct TagScope{unsigned old;TagScope(unsigned tag):old(etMemContextS){etMemContextS=tag;}~TagScope(){etMemContextS=old;}};
struct Clone;
struct __declspec(novtable) Base_FUN_1427bb950 {virtual void slot0();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;Base_FUN_1427bb950() throw();};
struct BSBloodSplatterShaderProperty:Base_FUN_1427bb950{void* field70;void* field78;void* field80;unsigned field88;void* field90;BSBloodSplatterShaderProperty() throw():field70(0),field78(0),field80(0),field88(0),field90(0){}void BSBloodSplatterShaderProperty_CopyMembers(BSBloodSplatterShaderProperty*,Clone*);BSBloodSplatterShaderProperty* BSBloodSplatterShaderProperty_CreateClone(Clone*);};
BSBloodSplatterShaderProperty* BSBloodSplatterShaderProperty::BSBloodSplatterShaderProperty_CreateClone(Clone* context){TagScope tag(0x1c);if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);void* storage=DAT_1438cc980.Allocate(sizeof(BSBloodSplatterShaderProperty),0,false);BSBloodSplatterShaderProperty* clone=storage?new(storage)BSBloodSplatterShaderProperty:0;BSBloodSplatterShaderProperty_CopyMembers(clone,context);return clone;}
}   // namespace f4m_1428325e0

// @f4 0x1428327a0
// BSBloodSplatterShaderProperty::~BSBloodSplatterShaderProperty   bsbloodsplattershaderproperty.cpp:93
namespace f4m_1428327b0 {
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

    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiTexture : public NiRefObject
{
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    char propertyState[0x68];
};

class BSBloodSplatterShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSBloodSplatterShaderProperty();

    NiPointer<NiTexture> spTexture[3];
    int eTextureClampMode;
    float* pfFadeAlpha;
};

// src: PC_PDB_2019 0x1428327b0
BSBloodSplatterShaderProperty::~BSBloodSplatterShaderProperty()
{
    for (unsigned int i = 0; i < 3; ++i)
        spTexture[i] = 0;
}
}   // namespace f4m_1428327b0
