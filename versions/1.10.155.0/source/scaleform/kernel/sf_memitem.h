#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class File; class StringBuffer; struct ArrayDefaultPolicy; struct MemItem; struct MemItemExtra; }

namespace Scaleform {

struct MemItemExtra : public Scaleform::RefCountBase<Scaleform::MemItemExtra, 2> {
    MemItemExtra(unsigned long);
    void Read(Scaleform::File &, unsigned long);
    void Write(Scaleform::File &, unsigned long) const;
    unsigned long ImageId;  // 0x10
    unsigned long AtlasId;  // 0x14
    long AtlasRectTop;  // 0x18
    long AtlasRectBottom;  // 0x1c
    long AtlasRectLeft;  // 0x20
    long AtlasRectRight;  // 0x24
};

struct MemItem : public Scaleform::RefCountBase<Scaleform::MemItem, 2> {
    MemItem(unsigned long);
    void SetValue(unsigned long);
    Scaleform::MemItem * AddChild(unsigned long, const char *, unsigned long);
    Scaleform::MemItem * AddChild(unsigned long, const char *);
    Scaleform::MemItem * SearchForName(const char *);
    unsigned long SumValues(const char *) const;
    unsigned long GetValue(const char *) const;
    unsigned long GetMaxId() const;
    Scaleform::MemItem & operator=(const Scaleform::MemItem &);
    Scaleform::MemItem & operator/=(unsigned int);
    Scaleform::MemItem & operator*=(unsigned int);
    bool Merge(const Scaleform::MemItem &);
    void Read(Scaleform::File &, unsigned long);
    void Write(Scaleform::File &, unsigned long) const;
    void ToString(Scaleform::StringBuffer *, unsigned char) const;
    void ToXml(Scaleform::StringBuffer *, unsigned char) const;
    Scaleform::StringLH Name;  // 0x10
    unsigned long Value;  // 0x18
    bool HasValue;  // 0x1c
    bool StartExpanded;  // 0x1d
    unsigned long ID;  // 0x20
    Scaleform::Ptr<Scaleform::MemItemExtra> ImageExtraData;  // 0x28
    Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::MemItem>, 2, Scaleform::ArrayDefaultPolicy> Children;  // 0x30
};

}  // namespace Scaleform
