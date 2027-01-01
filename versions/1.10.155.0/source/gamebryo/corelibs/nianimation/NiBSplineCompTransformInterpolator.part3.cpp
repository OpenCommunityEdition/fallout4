#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>
#include <cfloat>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141c37ca0
// NiBSplineCompTransformInterpolator::CreateClone   nibsplinecomptransforminterpolator.cpp:185
namespace f4m_141c37cb0 {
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
class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineTransformInterpolator : public NiObject
{
public:
    NiBSplineTransformInterpolator(NiBSplineData* data, unsigned int c1, unsigned int c2,
                                   unsigned int c3, NiBSplineBasisData* basis);
    void CopyMembers(NiBSplineTransformInterpolator* clone, NiCloningProcess& kCloning);

private:
    char basePad[32];
    char m_kTransformValue[32];
    unsigned int m_kTransCPHandle;
    unsigned int m_kRotCPHandle;
    unsigned int m_kScaleCPHandle;
    char trailingPad[4];
};

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    NiBSplineCompTransformInterpolator()
        : NiBSplineTransformInterpolator(nullptr, 0xffff, 0xffff, 0xffff, nullptr)
    {
        for (int i = 0; i < 6; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float m_afCompScalars[6];
};

// src: PC_PDB_2019 0x141c37cb0
NiObject* NiBSplineCompTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);

    NiBSplineCompTransformInterpolator* clone = new NiBSplineCompTransformInterpolator;
    NiBSplineTransformInterpolator::CopyMembers(clone, kCloning);

    clone->m_afCompScalars[0] = m_afCompScalars[0];
    clone->m_afCompScalars[1] = m_afCompScalars[1];
    clone->m_afCompScalars[2] = m_afCompScalars[2];
    clone->m_afCompScalars[3] = m_afCompScalars[3];
    clone->m_afCompScalars[4] = m_afCompScalars[4];
    clone->m_afCompScalars[5] = m_afCompScalars[5];
    return clone;
}
}   // namespace f4m_141c37cb0

// @f4 0x141c37f40
// NiBSplineCompTransformInterpolator::CreateObject   nibsplinecomptransforminterpolator.cpp:203
namespace f4m_141c37f50 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t size,unsigned int alignment,bool aligned);
    static MemoryManager& GetInstance(){if(DAT_1438cce00!=2)UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00);return DAT_1438cc980;}
protected:static void UpdateInitState(char*,unsigned int*);
};
class ScopedMemoryContext {
    unsigned int saved;
public:
    ScopedMemoryContext(unsigned int context):saved(etMemContextS){etMemContextS=context;}
    ~ScopedMemoryContext(){etMemContextS=saved;}
};
class NiObject:public NiRefObject {
public:
    static void* operator new(size_t size){return MemoryManager::GetInstance().Allocate(size,0,false);}
};
class NiInterpolator:public NiObject {public:float m_fLastTime;};
class NiBSplineData;
class NiBSplineBasisData;
template<class T> class NiPointer {T* ptr;};
class NiBSplineInterpolator:public NiInterpolator {
public:
    float m_fStartTime,m_fEndTime;
    NiPointer<NiBSplineData> m_spData;
    NiPointer<NiBSplineBasisData> m_spBasisData;
};
struct NiQuaternion {float w,x,y,z;};
struct NiQuatTransform {NiPoint3 m_kTranslate;NiQuaternion m_kRotate;float m_fScale;};
class NiBSplineTransformInterpolator:public NiBSplineInterpolator {
public:
    NiQuatTransform m_kTransformValue;
    unsigned int m_kTransCPHandle,m_kRotCPHandle,m_kScaleCPHandle;
    NiBSplineTransformInterpolator(NiBSplineData*,unsigned int,unsigned int,unsigned int,NiBSplineBasisData*);
};
class NiBSplineCompTransformInterpolator:public NiBSplineTransformInterpolator {
public:
    float m_afCompScalars[6];
    NiBSplineCompTransformInterpolator():NiBSplineTransformInterpolator(0,0xffff,0xffff,0xffff,0){for(int i=0;i<6;++i)m_afCompScalars[i]=FLT_MAX;}
    static NiObject* CreateObject();
};
// src: PC_PDB_2019 0x141c37f50
NiObject* NiBSplineCompTransformInterpolator::CreateObject() {
    ScopedMemoryContext context(0x74);
    return new NiBSplineCompTransformInterpolator();
}
}   // namespace f4m_141c37f50
