#pragma once
#include "bspathfinding/bspathingrequest.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class PathingRequest;

class PathingRequest : public BSPathingRequest {
public:
    PathingRequest(const PathingRequest & aRequest);
    PathingRequest();
    virtual ~PathingRequest();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
private:
    const PathingRequest & operator=(const PathingRequest &);
};
