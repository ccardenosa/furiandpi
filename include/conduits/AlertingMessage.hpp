#ifndef __ALERTING_MESSAGE_CONDUIT__HPP__
#define __ALERTING_MESSAGE_CONDUIT__HPP__

#include "EmbeddedMessage.hpp"

#include <iostream>
#include <type_traits>

namespace furian_dpi::conduits {

template<typename T>
class Alerting : public EmbeddedMessage<T>
{
public:

    explicit Alerting(T& m)
        : EmbeddedMessage<T>{ m } {}
};

}

#endif  // __ALERTING_MESSAGE_CONDUIT__HPP__
