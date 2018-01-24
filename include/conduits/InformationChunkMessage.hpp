#ifndef __INFORMATION_CHUNK_MESSAGE_CONDUIT__HPP__
#define __INFORMATION_CHUNK_MESSAGE_CONDUIT__HPP__

#include "EmbeddedMessage.hpp"

#include <iostream>
#include <any>

namespace furian_dpi::conduits {

template<typename T>
class InformationChunk : public EmbeddedMessage<T>
{
public:

    explicit InformationChunk(T& m)
        : EmbeddedMessage<T>{ m } {}
};

}

#endif  // __INFORMATION_CHUNK_MESSAGE_CONDUIT__HPP__
