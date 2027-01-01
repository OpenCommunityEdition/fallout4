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
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSMultiIndexTriShape * pkDest, NiCloningProcess & kCloning);
    BSMultiIndexTriShape();
    BSMultiIndexTriShape(BSTriShape * apTriShape);
    virtual ~BSMultiIndexTriShape();
    void AddAdditionalTriList(unsigned int aiPrimitiveCount, BSGraphics::IndexBuffer * apIndexBuffer);
    void RemoveAdditionalTriList();
    void CloneAdditionalShaderProperty(BSShaderProperty * apSourceProperty);
    virtual BSMultiIndexTriShape * IsMultiIndexTriShape();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    BSGraphics::IndexBuffer * GetAddIB() const { return pAltIndexBuffer; }
    int GetAddPrimitiveCount() const { return uiAltPrimCount; }
    const NiPointer<BSShaderProperty> & QAdditionalShaderProperty() const { return spAdditionalShaderProperty; }
    void SetAdditionalShaderProperty(BSShaderProperty * apProperty);
    void SetUseAdditionalTriList(bool);
    bool QUseAdditionalTriList() const;
    const DirectX::XMFLOAT4X4 & QMaterialProjection() const { return MaterialProjection; }
    void SetMaterialProjection(const DirectX::XMFLOAT4X4 & arProj) { MaterialProjection = arProj; }
    const NiColorA & QMaterialParams() const { return fMaterialParams; }
    void SetMaterialParams(const NiColorA & arParams) {
        fMaterialParams.r = arParams.r;
        fMaterialParams.g = arParams.g;
        fMaterialParams.b = arParams.b;
        fMaterialParams.a = arParams.a;
    }
    float QMaterialScale() const { return fMaterialScale; }
    void SetMaterialScale(float afScale) { fMaterialScale = afScale < 0.0001f ? 0.0001f : afScale; }
    float QNormalDampener() const { return fNormalDampener; }
    void SetNormalDampener(float afDampen) { fNormalDampener = afDampen; }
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
