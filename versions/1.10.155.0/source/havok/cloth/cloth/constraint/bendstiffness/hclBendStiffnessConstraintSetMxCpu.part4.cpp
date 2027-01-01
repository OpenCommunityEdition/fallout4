#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f7b8f0
// hclBendStiffnessConstraintSetMx::apply   hclbendstiffnessconstraintsetmxcpu.cpp:45
namespace f4m_141f7b900 {
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->m_time = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hclClothInstance;
class hclSimClothInstance {
public:
    hkVector4f* getPositions() { return m_positions; }

private:
    unsigned char m_instanceState[0x18];
    hkVector4f* m_positions;
};

template <class Batch> struct hclMxBatchReaderCpu;

class hclBendStiffnessConstraintSetMx {
public:
    virtual void apply(hclSimClothInstance* simCloth, const hclClothInstance* cloth, int step,
                       float stiffness, bool finalStep) const;

private:
    struct Batch;
    template <class Reader> void _solveBatches(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    template <class Reader> void _solveBatchesRestPoseConfig(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    void _solveSinglesRestPoseConfig(hkVector4f* positions, const hkSimdFloat32& stiffness) const;

    unsigned char m_batchState[0x38];
    bool m_useRestPoseConfig;
};

// src: PC_PDB_2019 0x141f7b900
void hclBendStiffnessConstraintSetMx::apply(hclSimClothInstance* simCloth, const hclClothInstance*, int,
                                           float stiffness, bool) const
{
    if (!(stiffness > 0.0f)) {
        return;
    }

    hkVector4f* positions = simCloth->getPositions();
    hkMonitorStream& monitor = hkMonitorStream::getInstance();
    monitor.addTimerCommand("TtBend Stiffness MX");

    typedef hclMxBatchReaderCpu<Batch> BatchReader;
    if (!m_useRestPoseConfig) {
        _solveBatches<BatchReader>(positions, hkSimdFloat32(stiffness));
        _solveSingles(positions, hkSimdFloat32(stiffness));
    } else {
        _solveBatchesRestPoseConfig<BatchReader>(positions, hkSimdFloat32(stiffness));
        _solveSinglesRestPoseConfig(positions, hkSimdFloat32(stiffness));
    }

    monitor.addTimerCommand("Et");
}
}   // namespace f4m_141f7b900
