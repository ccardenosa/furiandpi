#ifndef __UDPCONNECTION_CONDUIT__HPP__
#define __UDPCONNECTION_CONDUIT__HPP__

#include "Message.hpp"
#include "SetupMessage.hpp"

#include <iostream>

namespace furian_dpi {

namespace conduits { class Conduit; }

class UDPConnectionFactory
{
public:

    constexpr conduits::Conduit* accept(auto&& msg, conduits::Conduit* a, conduits::Conduit* b)
    {
        std::cout << "UDPConnection.-  [" << this << "] " << __func__ << std::endl;
        using T = std::decay_t<decltype(msg)>;
        if constexpr (std::is_same_v<T, conduits::Setup<Message>>) return create(msg, a, b);
        return nullptr;
    }

private:

    conduits::Conduit* create(conduits::Setup<Message>& msg, conduits::Conduit* a, conduits::Conduit* b);
};

}

#endif  // __UDPCONNECTION_CONDUIT__HPP__
