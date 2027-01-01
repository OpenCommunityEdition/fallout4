#pragma once
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class String; struct ArrayDefaultPolicy; template <class T, int U, class V> class Array; }
namespace Scaleform { namespace GFx { class DisplayContext; class DisplayObjectBase; class ExecuteTag; class LogState; struct Scale9Grid; }}
namespace Scaleform { namespace Render { template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

struct Scale9Grid : public Scaleform::NewOverrideBase<258> {
    Scale9Grid(const Scaleform::Render::Rect<float> & r) : Rect(r) { }
    Scale9Grid() {}
    Scaleform::GFx::Scale9Grid & operator=(const Scaleform::Render::Rect<float> & r) {
        Rect = r;
        return *this;
    }

    Scaleform::Render::Rect<float> Rect;  // 0x0
};

class CharacterDef : public Scaleform::GFx::Resource {
public:
    enum CharacterDefType {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite,
    };
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const = 0;
    virtual void Display(Scaleform::GFx::DisplayContext &, Scaleform::GFx::DisplayObjectBase *);
    virtual bool DefPointTestLocal(const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::DisplayObjectBase *) const {
        return false;
    }
    virtual Scaleform::Render::Rect<float> GetBoundsLocal(float morphRatio) const { return Render::Rect<float>(0); }
    virtual Scaleform::Render::Rect<float> GetRectBoundsLocal(float morphRatio) const { return Render::Rect<float>(0); }
    virtual unsigned int GetVersion() const { return 0; }
    CharacterDef() {}
    virtual ~CharacterDef() {}
    Scaleform::GFx::ResourceId GetId() const;
    void SetId(Scaleform::GFx::ResourceId aResourceId) { Id = aResourceId; }
private:
    Scaleform::GFx::ResourceId Id;  // 0x18
};

class TimelineDef : public Scaleform::GFx::CharacterDef {
public:
    struct Frame {
        Frame(const Scaleform::GFx::TimelineDef::Frame &arFrame) : pTagPtrList(arFrame.pTagPtrList), TagCount(arFrame.TagCount) {}
        Frame() : pTagPtrList(0), TagCount(0) {}
        Scaleform::GFx::TimelineDef::Frame & operator=(const Scaleform::GFx::TimelineDef::Frame & frame) {
            pTagPtrList = frame.pTagPtrList;
            TagCount = frame.TagCount;
            return *this;
        }
        void DestroyTags();
        unsigned int GetTagCount() const { return TagCount; }
        Scaleform::GFx::ExecuteTag *GetTag(unsigned int auiValue) const { return pTagPtrList[auiValue]; }
        Scaleform::GFx::ExecuteTag ** pTagPtrList;  // 0x0
        unsigned int TagCount;  // 0x8
    };
    virtual unsigned int GetFrameCount() const = 0;
    virtual const Scaleform::GFx::TimelineDef::Frame GetPlaylist(int) const = 0;
    virtual bool GetInitActions(Scaleform::GFx::TimelineDef::Frame *, int) const = 0;
    virtual bool GetLabeledFrame(const char *, unsigned int *, bool) const = 0;
    virtual const Scaleform::String * GetFrameLabel(unsigned int, unsigned int *) const = 0;
    virtual Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> * GetFrameLabels(unsigned int, Scaleform::Array<Scaleform::String, 2, Scaleform::ArrayDefaultPolicy> *) const = 0;
};

class TimelineIODef : public Scaleform::GFx::TimelineDef {
public:
    virtual void SetLoadingPlaylistFrame(const Scaleform::GFx::TimelineDef::Frame &, Scaleform::GFx::LogState *) = 0;
    virtual void AddFrameName(const Scaleform::String &, Scaleform::GFx::LogState *) = 0;
};

}  // namespace GFx

}  // namespace Scaleform
