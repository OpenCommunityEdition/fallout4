#pragma once
#include "bscore/bstsingleton.h"

template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSResource { class CacheDrive; class Location; class LooseFileLocation; }

namespace BSResource {

namespace `anonymous-namespace' {

class DefaultLocationData : public BSTSingletonSDM<DefaultLocationData, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~DefaultLocationData();
    DefaultLocationData();
    BSResource::Location * QLocation() const;
    BSResource::Location * QWorkingDirLocation() const;
    BSResource::CacheDrive * QCacheDrive() const;
private:
    BSResource::LooseFileLocation * pExeLocation;  // 0x10
    BSResource::LooseFileLocation * pWorkingDirLocation;  // 0x18
    BSResource::CacheDrive * pCacheDriveLocation;  // 0x20
};

}  // namespace `anonymous-namespace'

}  // namespace BSResource
