#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141b00d80
// CXAPOParametersBase::GetParameters   xapobase.cpp:1007
namespace f4m_141b00d90 {
struct XAPOParameterState
{
    void* vftable;                                // 0x00
    unsigned char* m_pParameterBlocks;            // 0x08
    void* volatile m_pCurrentParameters;          // 0x10
    unsigned char* m_pCurrentParametersInternal;  // 0x18
    unsigned int m_uCurrentParametersIndex;       // 0x20
    unsigned int m_uParameterBlockByteSize;       // 0x24
    int m_fNewerResultsReady;                     // 0x28
    void GetParameters(void* pParameters, unsigned int ParameterByteSize);
};

// src: PC_PDB_2019 0x141b00d90
void XAPOParameterState::GetParameters(void* pParameters, unsigned int ParameterByteSize)
{
    if (m_fNewerResultsReady == 1)
    {
        void* prev;
        do
        {
            unsigned char* oldp = m_pParameterBlocks + m_uCurrentParametersIndex * m_uParameterBlockByteSize;
            unsigned char* newp = m_pParameterBlocks + (m_uCurrentParametersIndex ^ 1) * m_uParameterBlockByteSize;
            prev = _InterlockedCompareExchangePointer(&m_pCurrentParameters, newp, oldp);
            if (prev == (void*)-1)
                _mm_pause();
        } while (prev == (void*)-1);
        m_uCurrentParametersIndex ^= 1;
        m_fNewerResultsReady = 0;
    }
    memcpy(pParameters, m_pParameterBlocks + (m_uCurrentParametersIndex ^ 1) * m_uParameterBlockByteSize, ParameterByteSize);
}
}   // namespace f4m_141b00d90

// @f4 0x141b00e10
// CXAPOParametersBase::SetParameters   xapobase.cpp:964
namespace f4m_141b00e20 {
class CXAPOBase
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void OnSetParameters(const void* pParameters, unsigned int ParameterByteSize);  // 78
	uint8_t unk08[0x28];
};

struct IXAPOParameters
{
	virtual void SetParameters(const void* pParameters, unsigned int ParameterByteSize) = 0;
};

class CXAPOParametersBase : public CXAPOBase, public IXAPOParameters
{
public:
	virtual void SetParameters(const void* pParameters, unsigned int ParameterByteSize);

	unsigned char* m_pParameterBlocks;            // 38
	void* m_pCurrentParameters;             // 40
	unsigned char* m_pCurrentParametersInternal;  // 48
	unsigned int m_uCurrentParametersIndex;       // 50
	unsigned int m_uParameterBlockByteSize;       // 54
};

// src: PC_PDB_2019 0x141b00e20
void CXAPOParametersBase::SetParameters(const void* pParameters, unsigned int ParameterByteSize)
{
	OnSetParameters(pParameters, ParameterByteSize);
	if (m_pCurrentParametersInternal == 0)
		m_pCurrentParametersInternal = (unsigned char*)_InterlockedExchangePointer(&m_pCurrentParameters, (void*)-1);
	memcpy(m_pCurrentParametersInternal, pParameters, ParameterByteSize);
	memcpy(m_pParameterBlocks + m_uParameterBlockByteSize * 2, pParameters, ParameterByteSize);
}
}   // namespace f4m_141b00e20

// @f4 0x141b00d00
// CXAPOParametersBase::EndProcess, CXAPOParametersBase::BeginProcess   xapobase.cpp
struct XAPO_REGISTRATION_PROPERTIES;

struct __declspec(novtable) IXAPO {
    virtual long __stdcall QueryInterface(const struct _GUID &riid, void **ppvObject) = 0;
};

struct __declspec(novtable) IXAPOParameters {
    virtual long __stdcall QueryInterface(const struct _GUID &riid, void **ppvObject) = 0;
};

class __declspec(novtable) CXAPOBase : public IXAPO {
public:
    CXAPOBase(const XAPO_REGISTRATION_PROPERTIES *pRegistrationProperties)
        : m_pRegistrationProperties(pRegistrationProperties), m_pfnMatrixMixFunction(NULL), m_pfl32MatrixCoefficients(NULL), m_nSrcFormatType(7),
          m_fIsScalarMatrix(1), m_fIsLocked(0), m_lReferenceCount(1) {
    }

private:
    const XAPO_REGISTRATION_PROPERTIES *m_pRegistrationProperties;
    void *m_pfnMatrixMixFunction;
    float *m_pfl32MatrixCoefficients;
    unsigned int m_nSrcFormatType;
    int m_fIsScalarMatrix;
    int m_fIsLocked;
    long m_lReferenceCount;
};

class __declspec(novtable) CXAPOParametersBase : public CXAPOBase, public IXAPOParameters {
public:
    CXAPOParametersBase(const XAPO_REGISTRATION_PROPERTIES *pRegistrationProperties, unsigned char *pParameterBlocks, unsigned int uParameterBlockByteSize,
                        int fProducer);
    unsigned char *BeginProcess();
    void EndProcess();

private:
    unsigned char *m_pParameterBlocks;
    unsigned char *m_pCurrentParameters;
    unsigned char *m_pCurrentParametersInternal;
    unsigned int m_uCurrentParametersIndex;
    unsigned int m_uParameterBlockByteSize;
    int m_fNewerResultsReady;
    int m_fProducer;
};

void CXAPOParametersBase::EndProcess() {
    if (m_fProducer) {
        __faststorefence();
        *(unsigned char *volatile *)&m_pCurrentParameters = m_pCurrentParametersInternal;
        m_pCurrentParametersInternal = NULL;
        m_fNewerResultsReady = 1;
    }
}

unsigned char *CXAPOParametersBase::BeginProcess() {
    if (m_fProducer) {
        m_pCurrentParametersInternal = (unsigned char *)_InterlockedExchangePointer((void *volatile *)&m_pCurrentParameters, (void *)-1);
        return m_pCurrentParametersInternal;
    }
    if (m_pCurrentParametersInternal) {
        __faststorefence();
        *(unsigned char *volatile *)&m_pCurrentParameters = m_pCurrentParametersInternal;
        m_fNewerResultsReady = 1;
        m_pCurrentParametersInternal = NULL;
    }
    return m_pParameterBlocks + m_uParameterBlockByteSize * 2;
}

// @f4 0x141b02000
// CXAPOParametersBase::CXAPOParametersBase   xapobase.cpp
CXAPOParametersBase::CXAPOParametersBase(const XAPO_REGISTRATION_PROPERTIES *pRegistrationProperties, unsigned char *pParameterBlocks,
                                         unsigned int uParameterBlockByteSize, int fProducer)
    : CXAPOBase(pRegistrationProperties), m_pParameterBlocks(pParameterBlocks), m_pCurrentParameters(pParameterBlocks), m_pCurrentParametersInternal(NULL),
      m_uCurrentParametersIndex(0), m_uParameterBlockByteSize(uParameterBlockByteSize), m_fNewerResultsReady(0), m_fProducer(fProducer) {
}
