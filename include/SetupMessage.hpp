#ifndef __SETUP_MESSAGE_CONDUIT__HPP__
#define __SETUP_MESSAGE_CONDUIT__HPP__

#include "EmbeddedMessage.hpp"

#include <iostream>
#include <type_traits>

namespace furian_dpi::conduits {

class Conduit;

template<typename T>
class Setup : public EmbeddedMessage<T>
{
public:

    explicit Setup(T& m, Conduit* c)
        : EmbeddedMessage<T>{ m }
        , conduit_origin_{ c }
    {}

    auto getOrigin() const { return conduit_origin_; }

private:

    Conduit* conduit_origin_;
};

}

#endif  // __SETUP_MESSAGE_CONDUIT__HPP__
