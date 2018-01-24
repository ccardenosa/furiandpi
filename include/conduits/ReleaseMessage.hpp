#ifndef __RELEASE_MESSAGE_CONDUIT__HPP__
#define __RELEASE_MESSAGE_CONDUIT__HPP__

#include "EmbeddedMessage.hpp"

#include <iostream>
#include <type_traits>

namespace furian_dpi::conduits {

template<typename T>
class Release : public EmbeddedMessage<T>
{
public:

    explicit Release(T& m)
        : EmbeddedMessage<T>{ m } {}
};

}

#endif  // __RELEASE_MESSAGE_CONDUIT__HPP__
