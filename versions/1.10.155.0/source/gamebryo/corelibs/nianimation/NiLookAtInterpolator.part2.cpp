#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiObject.h"
#include <new>
#include <stdlib.h>

// @f4 0x141c3dfd0
// NiLookAtInterpolator::CreateClone   nilookatinterpolator.cpp:311
namespace f4m_141c3dfe0 {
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
    kAnimationController = 0x74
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

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;
class NiAVObject;

class NiLookAtInterpolator : public NiObject
{
public:
    enum Axis
    {
        AXIS_X = 0,
        AXIS_Y,
        AXIS_Z
    };

    __declspec(nothrow) NiLookAtInterpolator(NiAVObject* target = 0, Axis axis = AXIS_X, bool look = false);
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiLookAtInterpolator* clone, NiCloningProcess& kCloning);

private:
    char interpolatorData[0x58];
};

// src: PC_PDB_2019 0x141c3dfe0
NiObject* NiLookAtInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiLookAtInterpolator* clone = new NiLookAtInterpolator;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_141c3dfe0

// @f4 0x141c3e4b0
// NiLookAtInterpolator::CreateObject   nilookatinterpolator.cpp:359
namespace f4m_141c3e4c0 {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};

class NiAVObject;
class NiInterpolator : public NiObject {
public:
    char pad1[8];
};

class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };
    NiLookAtInterpolator(NiAVObject* apLookAt, Axis aeAxis, bool abFlip) throw();
    static NiObject* CreateObject();
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    char pad2[0x68 - 24];
};

// src: PC_PDB_2019 0x141c3e4c0
NiObject* NiLookAtInterpolator::CreateObject()
{
    MemoryContextScope scope(0x74);
    return new NiLookAtInterpolator(0, X, false);
}
}   // namespace f4m_141c3e4c0

// @f4 0x141c3e550
// NiLookAtInterpolator::NiLookAtInterpolator   nilookatinterpolator.cpp:28
namespace f4m_141c3e560 {
class NiAVObject;
class BSFixedString {
    const char* text;
public:
    BSFixedString();
    ~BSFixedString();
};
class NiInterpolator {
public:
protected:
    NiInterpolator();
public:
    virtual ~NiInterpolator();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
    char state[12];
};
template<class T> class NiPointer {
    T* m_pObject;
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void operator=(T* value) {
        if (value != m_pObject) {
            T* previous = m_pObject;
            m_pObject = value;
            if (value) _InterlockedIncrement(&value->m_uiRefCount);
            if (previous) previous->DecRefCount();
        }
    }
};
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; return *this;
    }
};
struct NiQuaternion { float w, x, y, z; };
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiQuatTransform {
    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;
    NiQuatTransform() {
        translation = NiQuatTransform_INVALID_TRANSLATE;
        rotation = NiQuatTransform_INVALID_ROTATE;
        scale = NiQuatTransform_INVALID_SCALE;
    }
};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
};
class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };
    virtual ~NiLookAtInterpolator();
    NiTFlags<unsigned short, NiLookAtInterpolator> m_uFlags;
    NiAVObject* m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
    NiLookAtInterpolator(NiAVObject*, Axis, bool);
};

// src: PC_PDB_2019 0x141c3e560
NiLookAtInterpolator::NiLookAtInterpolator(NiAVObject* pkLookAt, Axis eAxis, bool bFlip)
    : m_uFlags(0), m_pkLookAt(pkLookAt)
{
    if (bFlip) m_uFlags.flags |= 1;
    else m_uFlags.flags &= ~1;
    m_uFlags.flags = static_cast<unsigned short>((m_uFlags.flags & ~6) | (eAxis << 1));
    m_aspInterpolators[0] = 0;
    m_aspInterpolators[1] = 0;
    m_aspInterpolators[2] = 0;
}
}   // namespace f4m_141c3e560

// @f4 0x141c3e690
// NiLookAtInterpolator::~NiLookAtInterpolator   nilookatinterpolator.cpp:39
namespace f4m_141c3e6a0 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
};
extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty();
class NiInterpolator : public NiObject {
public:
    float m_fLastTime;
    virtual ~NiInterpolator();
};
template<class T> class NiPointer {
public:
    T* pObject;
    ~NiPointer() { T* object = pObject; if(object) object->DecRefCount(); }
};
class NiAVObject;
struct NiQuatTransform { float rotation[4]; float translation[3]; float scale; };
class NiLookAtInterpolator : public NiInterpolator {
public:
    unsigned short m_uFlags;
    NiAVObject* m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
    virtual ~NiLookAtInterpolator();
};
// src: PC_PDB_2019 0x141c3e6a0
NiLookAtInterpolator::~NiLookAtInterpolator()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new(&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    m_kLookAtName = DAT_1458d4170;
}


}   // namespace f4m_141c3e6a0

// @f4 0x141c3f1c0
// NiLookAtInterpolator::SetUpDependencies   nilookatinterpolator.cpp:287
namespace f4m_141c3f1d0 {
// src: modding community, interned string wrapper.
class BSFixedString
{
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    const char* data;
};

// src: RTTI and modding community, reference-counted object base.
// src: modding community, interpolation time cached by the base class.
struct NiInterpolator : NiObject
{
    float lastTime;
};

// src: modding community, named scene object.
struct NiAVObject : NiObject
{
    BSFixedString name;
};

// src: RTTI, interpolator that tracks a named scene object.
struct NiLookAtInterpolator : NiInterpolator
{
    uint16_t flags;
    NiAVObject* lookAt;
    BSFixedString lookAtName;
    bool ResolveLookAtName();
};

extern const char* BSFixedString_QString(const BSFixedString* name);
extern BSFixedString* BSFixedString_op_assign(BSFixedString* destination, const BSFixedString* source);

extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty_2();
extern int atexit_f(void (*cleanup)());

// src: reasoned name, stores the tracked object's name before clearing its pointer.
bool NiLookAtInterpolator::ResolveLookAtName()
{
    const char* name = BSFixedString_QString(&lookAt->name);
    if (name)
    {
        BSFixedString_op_assign(&lookAtName, &BSFixedString(name));
        lookAt = 0;
        return true;
    }
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    BSFixedString_op_assign(&lookAtName, &DAT_1458d4170);
    return false;
}
}   // namespace f4m_141c3f1d0
