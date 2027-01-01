#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/internal/collide/mopp/code/hkpmoppcode.h"

class hkpMoppTreeNode;

class hkpMoppAssemblerRescaleCommand {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAssemblerRescaleCommand);
    hkpMoppAssemblerRescaleCommand();
    hkBool m_doRescale;
    int m_scaleCommand;
    int m_moppOffset[3];
};

class hkpMoppAssemblerCutCommand {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAssemblerCutCommand);
    hkpMoppAssemblerCutCommand();
    hkBool m_doCut;
    int m_cutCommand;
    int m_cutPlanes[2];
};

class hkpMoppAssemblerNodeInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAssemblerNodeInfo);
protected:
    void updateOffsetAndSpread(const hkpMoppTreeNode *);
    void updateExtents(const hkpMoppTreeNode *, const hkpMoppCode::CodeInfo &);
public:
    hkpMoppAssemblerNodeInfo(const hkpMoppTreeNode *, const hkpMoppCode::CodeInfo &);
    hkpMoppAssemblerNodeInfo(const hkpMoppAssemblerNodeInfo &, const hkpMoppTreeNode *, const hkpMoppCode::CodeInfo &);
protected:
    hkpMoppAssemblerNodeInfo();
public:
    int getMaxExtentFixedPoint() {
        int iValue = m_extents[0][1] - m_extents[0][0];
        int iValue2 = m_extents[1][1] - m_extents[1][0];
        int iValue3 = iValue > iValue2 ? iValue : iValue2;
        int iValue4 = m_extents[2][1] - m_extents[2][0];
        return iValue3 > iValue4 ? iValue3 : iValue4;
    }
    int calcSignificantBits(unsigned int);
    void calcMaxExtentsSignificantBits();
    int m_level;
    hkBool m_ignoreBandControlCode;
    int m_maxExtentsSignificantBits;
    int m_extents[3][2];
    int m_currentBitsResolution;
    int m_accumOffset[3];
    unsigned int m_terminalOffset;
    unsigned int m_terminalSpread;
    int m_numProperties;
    unsigned int m_propertiesOffset[1];
    unsigned int m_propertiesSpread[1];
};

class hkpMoppAssemblerCutInfo : public hkpMoppAssemblerNodeInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAssemblerCutInfo);
    hkpMoppAssemblerCutInfo();
    hkpMoppAssemblerCutInfo(const hkpMoppTreeNode *, const hkpMoppCode::CodeInfo &);
    hkpMoppAssemblerCutInfo(const hkpMoppAssemblerCutInfo &, const hkpMoppTreeNode *, const hkpMoppCode::CodeInfo &);
    void calcPossibleCutPlanes();
    int m_lowCutPlanePosition[3];
    int m_highCutPlanePosition[3];
};
