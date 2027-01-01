#include "f4_common.h"


// 1.10.163: 0x1428abff0
namespace f4m_1428abff0 {
namespace Umbra
{
class ImpOcclusionBuffer;
void FUN_1428fee30(ImpOcclusionBuffer* self, const ImpOcclusionBuffer& other);
ImpOcclusionBuffer& FUN_1428a8d70(ImpOcclusionBuffer* self, const ImpOcclusionBuffer& other);

class ImpOcclusionBuffer
{
public:
    void combine(const ImpOcclusionBuffer& other)
    {
        if (!other.m_valid)
            return;
        if (!m_valid)
            FUN_1428a8d70(this, other);
        else
            FUN_1428fee30(this, other);
    }

private:
    unsigned char m_data[0x598];
    bool m_valid;
};

class OcclusionBuffer
{
public:
    void combine(const OcclusionBuffer& other);

private:
    ImpOcclusionBuffer* getImp() const
    {
        return !this ? 0 : (ImpOcclusionBuffer*)(((uintptr_t)this + 15) & ~(uintptr_t)15);
    }

    unsigned char m_mem[0x5b0];
};

// src: PDB 1.10.155 0x1428abff0 (Umbra::OcclusionBuffer::combine)
void OcclusionBuffer::combine(const OcclusionBuffer& other)
{
    ImpOcclusionBuffer* imp = getImp();
    imp->combine(*other.getImp());
}
}
}   // namespace f4m_1428abff0
