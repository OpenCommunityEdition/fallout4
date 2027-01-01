#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_listalloc.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_stringhash.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedNodeEntry; template <class T, int U, class V> class Array; }
namespace Scaleform { namespace GFx { class DisplayObjContainer; class DisplayObjectBase; class InteractiveObject; class LoadProcess; class LogState; class MovieDataDef; class ResourceId; class TimelineDef; struct Scale9Grid; }}
namespace Scaleform { namespace Render { template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class SpriteDef : public Scaleform::GFx::TimelineIODef {
public:
    virtual float GetWidth() const { return 1.0f; }
    virtual float GetHeight() const { return 1.0f; }
    virtual float GetFrameRate() const;
    virtual Scaleform::Render::Rect<float> GetFrameRect() const;
    virtual unsigned int GetLoadingFrame() const { return LoadingFrame; }
    virtual unsigned int GetSWFFlags() const { return pMovieDef->GetSWFFlags(); }
    virtual unsigned int GetTagCount() const { return 0; }
    virtual unsigned long GetFileBytes() const;
    virtual const char * GetFileURL() const;
    SpriteDef(Scaleform::GFx::MovieDataDef *);
    virtual ~SpriteDef();
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::Sprite; }
    void InitEmptyClipDef();
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::ResourceId);
    virtual bool DefPointTestLocal(const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::DisplayObjectBase *) const;
    virtual unsigned int GetFrameCount() const { return FrameCount; }
    virtual unsigned int GetVersion() const { return pMovieDef->GetVersion(); }
    virtual bool GetLabeledFrame(const char * pstr, unsigned int * pint, bool value) const {
        return Scaleform::GFx::MovieDataDef::TranslateFrameString(NamedFrames, pstr, pint, value);
    }
    virtual const Scaleform::String * GetFrameLabel(unsigned int index, unsigned int * pint) const {
        return Scaleform::GFx::MovieDataDef::TranslateNumberToFrameString(NamedFrames, index, pint);
    }
    virtual Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> * GetFrameLabels(unsigned int, Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> *) const;
    virtual void AddFrameName(const Scaleform::String &, Scaleform::GFx::LogState *);
    virtual void SetLoadingPlaylistFrame(const Scaleform::GFx::TimelineDef::Frame &, Scaleform::GFx::LogState *);
    virtual const Scaleform::GFx::TimelineDef::Frame GetPlaylist(int) const;
    virtual bool GetInitActions(Scaleform::GFx::TimelineDef::Frame *, int) const { return false; }
    virtual unsigned int GetResourceTypeCode() const { return 0x8400; }
    void SetScale9Grid(const Scaleform::Render::Rect<float> &);
    Scaleform::Render::Rect<float> GetScale9Grid() const;
    bool HasScale9Grid() const;
    bool HasSpecialFrames() const { return (Flags & 0x7) != 0; }
    bool HasFrame_up() const { return Flags & 1; }
    bool HasFrame_down() const { return (Flags >> 1) & 1; }
    bool HasFrame_over() const { return (Flags >> 2) & 1; }
private:
    Scaleform::GFx::MovieDataDef * pMovieDef;  // 0x20
    Scaleform::StringHashLH<unsigned int, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<unsigned int, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > NamedFrames;  // 0x28
    int FrameCount;  // 0x30
    int LoadingFrame;  // 0x34
    Scaleform::ArrayLH<Scaleform::GFx::TimelineDef::Frame, 264, Scaleform::ArrayDefaultPolicy> Playlist;  // 0x38
    Scaleform::GFx::Scale9Grid * pScale9Grid;  // 0x50
    unsigned char Flags;  // 0x58
};

class TimelineSnapshot {
public:
    enum PlaceType {
        Place_Add,
        Place_Move,
        Place_Replace,
        Place_Remove,
        Place_RemoveAndAdd,
        Place_Unknown = 255,
    };
    enum FlagsType {
        Flags_NoReplaceAllowed = 1,
        Flags_DeadOnArrival,
    };
    enum DirectionType {
        Direction_Forward,
        Direction_Backward,
    };
    struct SourceTags {
        SourceTags();
        bool HasMainTag() { return pMainTag != 0; }
        void Assign(Scaleform::GFx::GFxPlaceObjectBase * pclassNameTag) {
            pClassNameTag = pclassNameTag;
            pCharIdTag = pclassNameTag;
            pRatioTag = pclassNameTag;
            pClipDepthTag = pclassNameTag;
            pDepthTag = pclassNameTag;
            pBlendModeTag = pclassNameTag;
            pFiltersTag = pclassNameTag;
            pCxFormTag = pclassNameTag;
            pMatrixTag = pclassNameTag;
            pMainTag = pclassNameTag;
        }
        void Union(Scaleform::GFx::GFxPlaceObjectBase *);
        void Unpack(Scaleform::GFx::GFxPlaceObjectBase::UnpackedData &) const;
        Scaleform::GFx::GFxPlaceObjectBase * pMainTag;  // 0x0
        Scaleform::GFx::GFxPlaceObjectBase * pMatrixTag;  // 0x8
        Scaleform::GFx::GFxPlaceObjectBase * pCxFormTag;  // 0x10
        Scaleform::GFx::GFxPlaceObjectBase * pFiltersTag;  // 0x18
        Scaleform::GFx::GFxPlaceObjectBase * pBlendModeTag;  // 0x20
        Scaleform::GFx::GFxPlaceObjectBase * pDepthTag;  // 0x28
        Scaleform::GFx::GFxPlaceObjectBase * pClipDepthTag;  // 0x30
        Scaleform::GFx::GFxPlaceObjectBase * pRatioTag;  // 0x38
        Scaleform::GFx::GFxPlaceObjectBase * pCharIdTag;  // 0x40
        Scaleform::GFx::GFxPlaceObjectBase * pClassNameTag;  // 0x48
    };
    struct SnapshotElement : public Scaleform::ListNode<Scaleform::GFx::TimelineSnapshot::SnapshotElement> {
        SnapshotElement(int);
        SnapshotElement();
        ~SnapshotElement();
        unsigned int CreateFrame;  // 0x10
        int Depth;  // 0x14
        Scaleform::GFx::TimelineSnapshot::SourceTags Tags;  // 0x18
        unsigned char PlaceType;  // 0x68
        unsigned char Flags;  // 0x69
    };
    struct SnapshotElementComparator {
        int Compare(const Scaleform::GFx::TimelineSnapshot::SnapshotElement &, int) const;
    };
    Scaleform::GFx::TimelineSnapshot::SnapshotElement * FindDepth(int, unsigned __int64 *);
private:
    static int DepthLess(int value, const Scaleform::GFx::TimelineSnapshot::SnapshotElement * psnapshotElement) {
        return value < psnapshotElement->Depth;
    }
public:
    TimelineSnapshot(Scaleform::GFx::TimelineSnapshot::DirectionType, Scaleform::MemoryHeap *, Scaleform::GFx::InteractiveObject *);
    ~TimelineSnapshot();
    Scaleform::GFx::TimelineSnapshot::SnapshotElement * Add(int);
    void Remove(int);
    void RemoveAtIndex(unsigned __int64);
    void MakeSnapshot(Scaleform::GFx::TimelineDef *, unsigned int, unsigned int);
    void ExecuteSnapshot(Scaleform::GFx::DisplayObjContainer *);
    Scaleform::ListAllocDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement, 50, 2> SnapshotHeap;  // 0x0
    Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *, 2, Scaleform::ArrayDefaultPolicy> SnapshotSortedArray;  // 0x28
    Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement, Scaleform::GFx::TimelineSnapshot::SnapshotElement> SnapshotList;  // 0x48
    Scaleform::GFx::InteractiveObject * pOwnerSprite;  // 0x58
    Scaleform::GFx::TimelineSnapshot::DirectionType Direction;  // 0x60
};

}  // namespace GFx

}  // namespace Scaleform
