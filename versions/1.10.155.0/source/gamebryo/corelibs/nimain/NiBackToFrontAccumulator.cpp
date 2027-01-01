#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/nibacktofrontaccumulator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "NiBackToFrontAccumulator.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiBackToFrontAccumulator::NiBackToFrontAccumulator() : m_iNumItems(0), m_iMaxItems(0), m_ppkItems(0), m_pfDepths(0), m_iCurrItem(0) {
}

NiBackToFrontAccumulator::~NiBackToFrontAccumulator() {
    _NiFree(m_ppkItems);
    _NiFree(m_pfDepths);
    while (m_kItems.GetSize())
        m_kItems.RemoveHead();
}

void NiBackToFrontAccumulator::FinishAccumulating() {
}

void NiBackToFrontAccumulator::SortObjectsByDepth(int l, int r) {
    while (r > l) {
        int j = l - 1;
        int i = r + 1;
        int m = r + l >> 1;
        float fPivot;
        if (m_pfDepths[l] < m_pfDepths[m]) {
            if (m_pfDepths[m] < m_pfDepths[r]) {
                fPivot = m_pfDepths[m];
            } else if (m_pfDepths[l] < m_pfDepths[r])
                fPivot = m_pfDepths[r];
            else
                fPivot = m_pfDepths[l];
        } else if (m_pfDepths[l] < m_pfDepths[r]) {
            fPivot = m_pfDepths[l];
        } else if (m_pfDepths[m] < m_pfDepths[r])
            fPivot = m_pfDepths[r];
        else
            fPivot = m_pfDepths[m];
        for (;;) {
            do {
                --i;
            } while (fPivot < m_pfDepths[i]);
            do {
                ++j;
            } while (fPivot > m_pfDepths[j]);
            if (j >= i)
                break;
            BSGeometry *pkObjTemp = m_ppkItems[j];
            m_ppkItems[j] = m_ppkItems[i];
            m_ppkItems[i] = pkObjTemp;
            float fTemp = m_pfDepths[j];
            m_pfDepths[j] = m_pfDepths[i];
            m_pfDepths[i] = fTemp;
        }
        if (i == r) {
            r = i - 1;
        } else {
            SortObjectsByDepth(l, i);
            l = i + 1;
        }
    }
}

NiObject *NiBackToFrontAccumulator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_SYSTEM, true, __FILE__, __LINE__);
    NiBackToFrontAccumulator *pBackToFrontAccumulator = new NiBackToFrontAccumulator;
    NiAccumulator::CopyMembers(pBackToFrontAccumulator, kCloning);
    return pBackToFrontAccumulator;
}

void NiBackToFrontAccumulator::CopyMembers(NiBackToFrontAccumulator *pkDest, NiCloningProcess &kCloning) {
    NiAccumulator::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiBackToFrontAccumulator {

NiObject *Create() {
    return NiBackToFrontAccumulator::CreateObject();
}

}  // namespace CreateNS_NiBackToFrontAccumulator

NiObject *NiBackToFrontAccumulator::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 165);
    return new NiBackToFrontAccumulator;
}

void NiBackToFrontAccumulator::LoadBinary(NiStream &kStream) {
    NiAccumulator::LoadBinary(kStream);
}

void NiBackToFrontAccumulator::LinkObject(NiStream &kStream) {
    NiAccumulator::LinkObject(kStream);
}

bool NiBackToFrontAccumulator::RegisterStreamables(NiStream &kStream) {
    return NiAccumulator::RegisterStreamables(kStream);
}

void NiBackToFrontAccumulator::SaveBinary(NiStream &kStream) {
    NiAccumulator::SaveBinary(kStream);
}

bool NiBackToFrontAccumulator::IsEqual(NiObject *pkObject) {
    bool bResult = NiAccumulator::IsEqual(pkObject);
    return bResult != false;
}
