#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>
#include "Setting.h"

// @f4 0x141ba07a0
// BSFlattenedBoneTree::CreateClone   bsflattenedbonetree.cpp:41
namespace f4m_141ba07b0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiNode : public NiObject
{
public:
    NiNode(unsigned int);

protected:
    char nodeData[304];
};

class NiCloningProcess;
extern char DAT_143827bd4[];

class BSFlattenedBoneTree : public NiNode
{
public:
    BSFlattenedBoneTree() : NiNode(0)
    {
        iBoneCount = 0;
        iExpandedBoneCount = 0;
        pBoneA = nullptr;
        f348a = 0;
        f348b = 0;
        f356 = 0;
        ((void**)this)[0x168 / 8] = DAT_143827bd4;
        f376 = nullptr;
    }

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSFlattenedBoneTree* clone, NiCloningProcess& kCloning);

private:
    int iBoneCount;
    int iExpandedBoneCount;
    void* pBoneA;
    char pad336[12];
    int f348a;
    int f348b;
    int f356;
    void* f360;
    char pad368[8];
    void* f376;
};

// src: PC_PDB_2019 0x141ba07b0
NiObject* BSFlattenedBoneTree::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSFlattenedBoneTree* clone = new BSFlattenedBoneTree;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_141ba07b0

// @f4 0x141ba2370
// BSFlattenedBoneTree::FlattenedBone::Clear   bsflattenedbonetree.cpp:47
namespace f4m_141ba2380 {
class NiNode : public NiRefObject {};
template<class T>
class NiPointer {
    T* object;
public:
    NiPointer& operator=(T* next) {
        if (next != object) {
            if (next) next->IncRefCount();
            T* old = object;
            object = next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};
class NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};
class BSFixedString {
    const char* data;
public:
    BSFixedString(const char*);
    BSFixedString& operator=(const BSFixedString&);
};

class BSFlattenedBoneTree {
public:
    struct FlattenedBone {
        NiTransform Local, World;
        short iParent, iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        void Clear();
    };
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void QEmptyString_2_destroy_empty();

// src: PC_PDB_2019 0x141ba2380
void BSFlattenedBoneTree::FlattenedBone::Clear()
{
    spGBNode = nullptr;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    Name = DAT_1458d4170;
    uiChildCount = 0;
    bDeferredAttach = false;
    iParent = -1;
    iFirstChild = -1;
}
}   // namespace f4m_141ba2380

// @f4 0x142aeebb0
// `dynamic initializer for 'bUseFlattenedBoneTree''   bsflattenedbonetree.cpp:36
namespace f4m_142aeebc0 {
// src: PC_PDB_2019 0x142aeebc0: bUseFlattenedBoneTree. One definition, two functions: its dynamic initializer 0x142aeebc0 and its atexit
// destructor 0x142bfdff0.
SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);
}   // namespace f4m_142aeebc0

// @f4 0x142bfdfe0
// `dynamic atexit destructor for 'bUseFlattenedBoneTree''
namespace f4m_142bfdff0 {
// src: PC_PDB_2019 0x142aeebc0: bUseFlattenedBoneTree. One definition, two functions: its dynamic initializer 0x142aeebc0 and its atexit
// destructor 0x142bfdff0.
SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);
}   // namespace f4m_142bfdff0
