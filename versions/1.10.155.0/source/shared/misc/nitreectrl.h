#pragma once
#include <windows.h>
#include <commctrl.h>
#include "gamebryo/corelibs/nimain/nitmap.h"

class NiAVObject;
class NiAVObjectPalette;
class NiBlendTransformInterpolator;
class NiCollisionObject;
class NiControllerManager;
class NiControllerSequence;
class NiMultiTargetTransformController;
class hknpConstraint;
class hknpShape;
struct hknpShapeInstance;

class NiTreeCtrl {
public:
    enum CALLBACKFUNCTION {
        CB_SELECTING,
        CB_UNSELECTING,
        CB_RCLICK,
        CB_KEY,
    };
    NiTreeCtrl(HINSTANCE__ *hInstance, HWND__ *hParentWnd, NiAVObject *pObject, char *pName, int iXPos, int iYPos, int iWidth, int iHeight);
    ~NiTreeCtrl();
    void CreateTree(NiAVObject *pRoot, char *pName);
    void OpenNode(NiAVObject *pNode);
    void OnIdle();
    static void SetCallback(int (*pFunc)(void *, int, unsigned int, unsigned int));
    static int Callback(void *pObject, int iFlag, unsigned int uiParam1, unsigned int uiParam2);
    void DestroyTree();
    static bool QAnyTreeCtrlWindowsOpen() { return byNumTreeCtrlWindows > 0; }
    void CreateCharacterControllerTree(NiCollisionObject *apCol) { CreateHavokTree(m_hTreeRoot, apCol, "Character Controller"); }
protected:
    void CreateWindows(int iXPos, int iYPos, int iWidth, int iHeight);
    void CreateImageList();
    void CreateTreeRecursive(_TREEITEM *hParent, NiAVObject *pObject);
    void CreateParticleTree(_TREEITEM *ahParent, NiAVObject *apObject);
    void CreateHavokTree(_TREEITEM *ahParent, NiCollisionObject *apCol, const char *apName);
    void CreateHavokShapeTree(_TREEITEM *ahParent, const hknpShapeInstance &arShape);
    void CreateHavokShapeTree(_TREEITEM *ahParent, const hknpShape &arShape);
    void CreateHavokConstraint(_TREEITEM *ahParent, const hknpConstraint &arConstraint);
    void CreateContManTree(_TREEITEM *ahParent, NiControllerManager *apCon);
    void CreateMultiTargetTree(_TREEITEM *ahParent, NiMultiTargetTransformController *apCon);
    void AddControllerSequence(_TREEITEM *ahParent, NiControllerSequence *apSeq);
    void AddObjectPalette(_TREEITEM *ahParent, NiAVObjectPalette *apObjPal);
    void AddBlendInterpolator(_TREEITEM *ahParent, NiBlendTransformInterpolator *apInt);
    void DestroyWindows();
    void DestroyImageList();
    static void ExpandChildNodes(HWND__ *hwnd, _TREEITEM *hItem, int flag);
    static __int64 WindowProcedure(HWND__ *hWnd, unsigned int uiMsg, unsigned __int64 wParam, __int64 lParam);
    static char ms_pWindowClassName[0];
    static int (*stpCallback)(void *, int, unsigned int, unsigned int);
    static unsigned char byNumTreeCtrlWindows;
    HINSTANCE__ *m_hInstance;
    HWND__ *m_hParentWnd;
    HWND__ *m_hTreeWnd;
    HWND__ *m_hTreeView;
    HWND__ *m_hCommands;
    _TREEITEM *m_hTreeRoot;
    _IMAGELIST *m_hImageList;
    NiTMap<NiAVObject *, _TREEITEM *> TreeItemMap;
    NiAVObject *m_pObject;
    char *m_pName;
};
