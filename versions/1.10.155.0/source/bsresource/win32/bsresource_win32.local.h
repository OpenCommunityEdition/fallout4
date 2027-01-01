#pragma once
#include "bscore/bstsingleton.h"

template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSResource { class CacheDrive; class Location; class LooseFileLocation; }

namespace BSResource {

namespace {

class DefaultLocationData : public BSTSingletonSDM<DefaultLocationData, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~DefaultLocationData();
    DefaultLocationData();
    BSResource::Location *QLocation() const;
    BSResource::Location *QWorkingDirLocation() const;
    BSResource::CacheDrive *QCacheDrive() const;
private:
    BSResource::LooseFileLocation *pExeLocation;
    BSResource::LooseFileLocation *pWorkingDirLocation;
    BSResource::CacheDrive *pCacheDriveLocation;
};

}  // namespace

}  // namespace BSResource
