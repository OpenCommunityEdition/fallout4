#include "f4_common.h"


// @f4 0x141c26510
// NiTransformController::CreatePoseInterpolator   nitransformcontroller.cpp:34
namespace f4m_141c26520 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAlignedBlock);
    void Deallocate(void* pvMemory, bool bAlignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class names)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x, y, z;
};
class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

// src: PC_PDB_2019 (class and member names)
class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& kRot);

    float m_fW, m_fX, m_fY, m_fZ;
};

// src: PC_PDB_2019 (class and member names)
class NiQuatTransform {
public:
    NiQuatTransform(const NiPoint3& kTranslate, const NiQuaternion& kRotate, float fScale)
        : m_kTranslate(kTranslate), m_kRotate(kRotate), m_fScale(fScale)
    {
    }
    NiQuatTransform(const NiQuatTransform& kOther)
        : m_kTranslate(kOther.m_kTranslate), m_kRotate(kOther.m_kRotate), m_fScale(kOther.m_fScale)
    {
    }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// src: PC_PDB_2019 (class and member names)
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 (class and member names)
class NiAVObject {
public:
    const NiMatrix3& GetRotate() const { return m_kLocal.m_Rotate; }
    const NiPoint3& GetTranslate() const { return m_kLocal.m_Translate; }
    float GetScale() const { return m_kLocal.m_fScale; }

    uint8_t unk00[0x30];
    NiTransform m_kLocal;
};

// src: PC_PDB_2019 (class name)
class NiInterpolator {
public:
    virtual ~NiInterpolator();

    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    uint8_t unk08[0x18 - 0x08];
};

// src: PC_PDB_2019 (class and member names)
class NiTransformInterpolator : public NiInterpolator {
public:
    NiTransformInterpolator(NiQuatTransform kPoseValue);

    uint8_t unk18[0x48 - 0x18];
};

// src: PC_PDB_2019 (class and member names)
class NiTransformController {
public:
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);

    uint8_t unk08[0x38 - 0x08];
    void* m_pkTarget;
};

// src: PC_PDB_2019 0x141c26520
NiInterpolator* NiTransformController::CreatePoseInterpolator(unsigned short usIndex)
{
    NiAVObject* pkTarget = static_cast<NiAVObject*>(m_pkTarget);
    NiQuaternion kRotate;
    kRotate.FromRotation(pkTarget->GetRotate());
    NiQuatTransform kTransform(pkTarget->GetTranslate(), kRotate, pkTarget->GetScale());
    return new NiTransformInterpolator(kTransform);
}
}   // namespace f4m_141c26520
