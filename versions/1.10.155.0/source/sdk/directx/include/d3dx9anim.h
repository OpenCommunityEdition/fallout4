#pragma once
#include <windows.h>
#include <objidl.h>
#include "sdk/directx/include/d3dx9math.h"

struct D3DXMATRIX;
struct D3DXQUATERNION;
struct D3DXVECTOR3;
struct ID3DXAnimationCallbackHandler;
struct ID3DXAnimationController;
struct ID3DXAnimationSet;
struct ID3DXBuffer;
struct ID3DXFile;
struct ID3DXFileData;
struct ID3DXFileSaveData;
struct ID3DXFileSaveObject;
struct ID3DXMesh;
struct ID3DXPMesh;
struct ID3DXPatchMesh;
struct ID3DXSkinInfo;
struct _D3DXEFFECTINSTANCE;
struct _D3DXEVENT_DESC;
struct _D3DXFRAME;
struct _D3DXKEY_CALLBACK;
struct _D3DXKEY_QUATERNION;
struct _D3DXKEY_VECTOR3;
struct _D3DXMATERIAL;
struct _D3DXMESHCONTAINER;
struct _D3DXMESHDATA;
struct _D3DXTRACK_DESC;

enum _D3DXMESHDATATYPE {
    D3DXMESHTYPE_MESH = 1,
    D3DXMESHTYPE_PMESH,
    D3DXMESHTYPE_PATCHMESH,
    D3DXMESHTYPE_FORCE_DWORD = 0x7fffffff,
};

struct _D3DXMESHDATA {
    _D3DXMESHDATATYPE Type;  // 0x0
    union {
        ID3DXMesh * pMesh;  // 0x8
        ID3DXPMesh * pPMesh;  // 0x8
        ID3DXPatchMesh * pPatchMesh;  // 0x8
    };
};

struct _D3DXMESHCONTAINER {
    char * Name;  // 0x0
    _D3DXMESHDATA MeshData;  // 0x8
    _D3DXMATERIAL * pMaterials;  // 0x18
    _D3DXEFFECTINSTANCE * pEffects;  // 0x20
    unsigned long NumMaterials;  // 0x28
    unsigned long * pAdjacency;  // 0x30
    ID3DXSkinInfo * pSkinInfo;  // 0x38
    _D3DXMESHCONTAINER * pNextMeshContainer;  // 0x40
};

struct _D3DXFRAME {
    char * Name;  // 0x0
    D3DXMATRIX TransformationMatrix;  // 0x8
    _D3DXMESHCONTAINER * pMeshContainer;  // 0x48
    _D3DXFRAME * pFrameSibling;  // 0x50
    _D3DXFRAME * pFrameFirstChild;  // 0x58
};

struct ID3DXAllocateHierarchy {
    virtual long CreateFrame(const char *, _D3DXFRAME **) = 0;
    virtual long CreateMeshContainer(const char *, const _D3DXMESHDATA *, const _D3DXMATERIAL *, const _D3DXEFFECTINSTANCE *, unsigned long, const unsigned long *, ID3DXSkinInfo *, _D3DXMESHCONTAINER **) = 0;
    virtual long DestroyFrame(_D3DXFRAME *) = 0;
    virtual long DestroyMeshContainer(_D3DXMESHCONTAINER *) = 0;
};

struct ID3DXLoadUserData {
    virtual long LoadTopLevelData(ID3DXFileData *) = 0;
    virtual long LoadFrameChildData(_D3DXFRAME *, ID3DXFileData *) = 0;
    virtual long LoadMeshChildData(_D3DXMESHCONTAINER *, ID3DXFileData *) = 0;
};

struct ID3DXSaveUserData {
    virtual long AddFrameChildData(const _D3DXFRAME *, ID3DXFileSaveObject *, ID3DXFileSaveData *) = 0;
    virtual long AddMeshChildData(const _D3DXMESHCONTAINER *, ID3DXFileSaveObject *, ID3DXFileSaveData *) = 0;
    virtual long AddTopLevelDataObjectsPre(ID3DXFileSaveObject *) = 0;
    virtual long AddTopLevelDataObjectsPost(ID3DXFileSaveObject *) = 0;
    virtual long RegisterTemplates(ID3DXFile *) = 0;
    virtual long SaveTemplates(ID3DXFileSaveObject *) = 0;
};

enum _D3DXCALLBACK_SEARCH_FLAGS {
    D3DXCALLBACK_SEARCH_EXCLUDING_INITIAL_POSITION = 1,
    D3DXCALLBACK_SEARCH_BEHIND_INITIAL_POSITION,
    D3DXCALLBACK_SEARCH_FORCE_DWORD = 0x7fffffff,
};

struct ID3DXAnimationSet : public IUnknown {
    virtual const char * GetName() = 0;
    virtual double GetPeriod() = 0;
    virtual double GetPeriodicPosition(double) = 0;
    virtual unsigned int GetNumAnimations() = 0;
    virtual long GetAnimationNameByIndex(unsigned int, const char **) = 0;
    virtual long GetAnimationIndexByName(const char *, unsigned int *) = 0;
    virtual long GetSRT(double, unsigned int, D3DXVECTOR3 *, D3DXQUATERNION *, D3DXVECTOR3 *) = 0;
    virtual long GetCallback(double, unsigned long, double *, void **) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

enum _D3DXPLAYBACK_TYPE {
    D3DXPLAY_LOOP,
    D3DXPLAY_ONCE,
    D3DXPLAY_PINGPONG,
    D3DXPLAY_FORCE_DWORD = 0x7fffffff,
};

struct _D3DXKEY_VECTOR3 {
    float Time;  // 0x0
    D3DXVECTOR3 Value;  // 0x4
};

struct _D3DXKEY_QUATERNION {
    float Time;  // 0x0
    D3DXQUATERNION Value;  // 0x4
};

struct _D3DXKEY_CALLBACK {
    float Time;  // 0x0
    void * pCallbackData;  // 0x8
};

enum _D3DXCOMPRESSION_FLAGS {
    D3DXCOMPRESS_DEFAULT,
    D3DXCOMPRESS_FORCE_DWORD = 0x7fffffff,
};

struct ID3DXKeyframedAnimationSet : public ID3DXAnimationSet {
    virtual _D3DXPLAYBACK_TYPE GetPlaybackType() = 0;
    virtual double GetSourceTicksPerSecond() = 0;
    virtual unsigned int GetNumScaleKeys(unsigned int) = 0;
    virtual long GetScaleKeys(unsigned int, _D3DXKEY_VECTOR3 *) = 0;
    virtual long GetScaleKey(unsigned int, unsigned int, _D3DXKEY_VECTOR3 *) = 0;
    virtual long SetScaleKey(unsigned int, unsigned int, _D3DXKEY_VECTOR3 *) = 0;
    virtual unsigned int GetNumRotationKeys(unsigned int) = 0;
    virtual long GetRotationKeys(unsigned int, _D3DXKEY_QUATERNION *) = 0;
    virtual long GetRotationKey(unsigned int, unsigned int, _D3DXKEY_QUATERNION *) = 0;
    virtual long SetRotationKey(unsigned int, unsigned int, _D3DXKEY_QUATERNION *) = 0;
    virtual unsigned int GetNumTranslationKeys(unsigned int) = 0;
    virtual long GetTranslationKeys(unsigned int, _D3DXKEY_VECTOR3 *) = 0;
    virtual long GetTranslationKey(unsigned int, unsigned int, _D3DXKEY_VECTOR3 *) = 0;
    virtual long SetTranslationKey(unsigned int, unsigned int, _D3DXKEY_VECTOR3 *) = 0;
    virtual unsigned int GetNumCallbackKeys() = 0;
    virtual long GetCallbackKeys(_D3DXKEY_CALLBACK *) = 0;
    virtual long GetCallbackKey(unsigned int, _D3DXKEY_CALLBACK *) = 0;
    virtual long SetCallbackKey(unsigned int, _D3DXKEY_CALLBACK *) = 0;
    virtual long UnregisterScaleKey(unsigned int, unsigned int) = 0;
    virtual long UnregisterRotationKey(unsigned int, unsigned int) = 0;
    virtual long UnregisterTranslationKey(unsigned int, unsigned int) = 0;
    virtual long RegisterAnimationSRTKeys(const char *, unsigned int, unsigned int, unsigned int, const _D3DXKEY_VECTOR3 *, const _D3DXKEY_QUATERNION *, const _D3DXKEY_VECTOR3 *, unsigned long *) = 0;
    virtual long Compress(unsigned long, float, _D3DXFRAME *, ID3DXBuffer **) = 0;
    virtual long UnregisterAnimation(unsigned int) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual const char * GetName() = 0;
    virtual double GetPeriod() = 0;
    virtual double GetPeriodicPosition(double) = 0;
    virtual unsigned int GetNumAnimations() = 0;
    virtual long GetAnimationNameByIndex(unsigned int, const char **) = 0;
    virtual long GetAnimationIndexByName(const char *, unsigned int *) = 0;
    virtual long GetSRT(double, unsigned int, D3DXVECTOR3 *, D3DXQUATERNION *, D3DXVECTOR3 *) = 0;
    virtual long GetCallback(double, unsigned long, double *, void **) = 0;
};

struct ID3DXCompressedAnimationSet : public ID3DXAnimationSet {
    virtual _D3DXPLAYBACK_TYPE GetPlaybackType() = 0;
    virtual double GetSourceTicksPerSecond() = 0;
    virtual long GetCompressedData(ID3DXBuffer **) = 0;
    virtual unsigned int GetNumCallbackKeys() = 0;
    virtual long GetCallbackKeys(_D3DXKEY_CALLBACK *) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual const char * GetName() = 0;
    virtual double GetPeriod() = 0;
    virtual double GetPeriodicPosition(double) = 0;
    virtual unsigned int GetNumAnimations() = 0;
    virtual long GetAnimationNameByIndex(unsigned int, const char **) = 0;
    virtual long GetAnimationIndexByName(const char *, unsigned int *) = 0;
    virtual long GetSRT(double, unsigned int, D3DXVECTOR3 *, D3DXQUATERNION *, D3DXVECTOR3 *) = 0;
    virtual long GetCallback(double, unsigned long, double *, void **) = 0;
};

enum _D3DXPRIORITY_TYPE {
    D3DXPRIORITY_LOW,
    D3DXPRIORITY_HIGH,
    D3DXPRIORITY_FORCE_DWORD = 0x7fffffff,
};

struct _D3DXTRACK_DESC {
    _D3DXPRIORITY_TYPE Priority;  // 0x0
    float Weight;  // 0x4
    float Speed;  // 0x8
    double Position;  // 0x10
    int Enable;  // 0x18
};

enum _D3DXEVENT_TYPE {
    D3DXEVENT_TRACKSPEED,
    D3DXEVENT_TRACKWEIGHT,
    D3DXEVENT_TRACKPOSITION,
    D3DXEVENT_TRACKENABLE,
    D3DXEVENT_PRIORITYBLEND,
    D3DXEVENT_FORCE_DWORD = 0x7fffffff,
};

enum _D3DXTRANSITION_TYPE {
    D3DXTRANSITION_LINEAR,
    D3DXTRANSITION_EASEINEASEOUT,
    D3DXTRANSITION_FORCE_DWORD = 0x7fffffff,
};

struct _D3DXEVENT_DESC {
    _D3DXEVENT_TYPE Type;  // 0x0
    unsigned int Track;  // 0x4
    double StartTime;  // 0x8
    double Duration;  // 0x10
    _D3DXTRANSITION_TYPE Transition;  // 0x18
    union {
        float Weight;  // 0x20
        float Speed;  // 0x20
        double Position;  // 0x20
        int Enable;  // 0x20
    };
};

struct ID3DXAnimationCallbackHandler {
    virtual long HandleCallback(unsigned int, void *) = 0;
};

struct ID3DXAnimationController : public IUnknown {
    virtual unsigned int GetMaxNumAnimationOutputs() = 0;
    virtual unsigned int GetMaxNumAnimationSets() = 0;
    virtual unsigned int GetMaxNumTracks() = 0;
    virtual unsigned int GetMaxNumEvents() = 0;
    virtual long RegisterAnimationOutput(const char *, D3DXMATRIX *, D3DXVECTOR3 *, D3DXQUATERNION *, D3DXVECTOR3 *) = 0;
    virtual long RegisterAnimationSet(ID3DXAnimationSet *) = 0;
    virtual long UnregisterAnimationSet(ID3DXAnimationSet *) = 0;
    virtual unsigned int GetNumAnimationSets() = 0;
    virtual long GetAnimationSet(unsigned int, ID3DXAnimationSet **) = 0;
    virtual long GetAnimationSetByName(const char *, ID3DXAnimationSet **) = 0;
    virtual long AdvanceTime(double, ID3DXAnimationCallbackHandler *) = 0;
    virtual long ResetTime() = 0;
    virtual double GetTime() = 0;
    virtual long SetTrackAnimationSet(unsigned int, ID3DXAnimationSet *) = 0;
    virtual long GetTrackAnimationSet(unsigned int, ID3DXAnimationSet **) = 0;
    virtual long SetTrackPriority(unsigned int, _D3DXPRIORITY_TYPE) = 0;
    virtual long SetTrackSpeed(unsigned int, float) = 0;
    virtual long SetTrackWeight(unsigned int, float) = 0;
    virtual long SetTrackPosition(unsigned int, double) = 0;
    virtual long SetTrackEnable(unsigned int, int) = 0;
    virtual long SetTrackDesc(unsigned int, _D3DXTRACK_DESC *) = 0;
    virtual long GetTrackDesc(unsigned int, _D3DXTRACK_DESC *) = 0;
    virtual long SetPriorityBlend(float) = 0;
    virtual float GetPriorityBlend() = 0;
    virtual unsigned long KeyTrackSpeed(unsigned int, float, double, double, _D3DXTRANSITION_TYPE) = 0;
    virtual unsigned long KeyTrackWeight(unsigned int, float, double, double, _D3DXTRANSITION_TYPE) = 0;
    virtual unsigned long KeyTrackPosition(unsigned int, double, double) = 0;
    virtual unsigned long KeyTrackEnable(unsigned int, int, double) = 0;
    virtual unsigned long KeyPriorityBlend(float, double, double, _D3DXTRANSITION_TYPE) = 0;
    virtual long UnkeyEvent(unsigned long) = 0;
    virtual long UnkeyAllTrackEvents(unsigned int) = 0;
    virtual long UnkeyAllPriorityBlends() = 0;
    virtual unsigned long GetCurrentTrackEvent(unsigned int, _D3DXEVENT_TYPE) = 0;
    virtual unsigned long GetCurrentPriorityBlend() = 0;
    virtual unsigned long GetUpcomingTrackEvent(unsigned int, unsigned long) = 0;
    virtual unsigned long GetUpcomingPriorityBlend(unsigned long) = 0;
    virtual long ValidateEvent(unsigned long) = 0;
    virtual long GetEventDesc(unsigned long, _D3DXEVENT_DESC *) = 0;
    virtual long CloneAnimationController(unsigned int, unsigned int, unsigned int, unsigned int, ID3DXAnimationController **) = 0;
    virtual long QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};
