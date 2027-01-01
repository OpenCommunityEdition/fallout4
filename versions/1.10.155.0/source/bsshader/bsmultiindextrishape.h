#pragma once
#include <directxmath.h>
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFadeNode;
class BSMultiIndexTriShape;
class BSShaderProperty;
class NiCloningProcess;
class NiObject;
class NiRTTI;
namespace BSGraphics { class IndexBuffer; }

class BSMultiIndexTriShape : public BSTriShape {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSMultiIndexTriShape * pkDest, NiCloningProcess & kCloning);
    BSMultiIndexTriShape();
    BSMultiIndexTriShape(BSTriShape * apTriShape);
    virtual ~BSMultiIndexTriShape();
    void AddAdditionalTriList(unsigned int aiPrimitiveCount, BSGraphics::IndexBuffer * apIndexBuffer);
    void RemoveAdditionalTriList();
    void CloneAdditionalShaderProperty(BSShaderProperty * apSourceProperty);
    virtual BSMultiIndexTriShape * IsMultiIndexTriShape();
    BSGraphics::IndexBuffer * GetAddIB() const;
    int GetAddPrimitiveCount() const;
    const NiPointer<BSShaderProperty> & QAdditionalShaderProperty() const;
    void SetAdditionalShaderProperty(BSShaderProperty * apProperty);
    void SetUseAdditionalTriList(bool);
    bool QUseAdditionalTriList() const;
    const DirectX::XMFLOAT4X4 & QMaterialProjection() const;
    void SetMaterialProjection(const DirectX::XMFLOAT4X4 & arProj);
    const NiColorA & QMaterialParams() const;
    void SetMaterialParams(const NiColorA & arParams);
    float QMaterialScale() const;
    void SetMaterialScale(float afScale);
    float QNormalDampener() const;
    void SetNormalDampener(float afDampen);
    void SetFadeNode(BSFadeNode * apFadeNode);
    static const NiRTTI ms_RTTI;
protected:
    BSGraphics::IndexBuffer * pAltIndexBuffer;  // 0x170
    unsigned int uiAltPrimCount;  // 0x178
    DirectX::XMFLOAT4X4 MaterialProjection;  // 0x17c
    NiPointer<BSShaderProperty> spAdditionalShaderProperty;  // 0x1c0
    bool bUseAdditionalTriList;  // 0x1c8
    NiColorA fMaterialParams;  // 0x1cc
    float fMaterialScale;  // 0x1dc
    float fNormalDampener;  // 0x1e0
};
