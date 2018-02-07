#ifndef __TCPCONNECTION_CONDUIT__HPP__
#define __TCPCONNECTION_CONDUIT__HPP__

#include "Message.hpp"
#include "SetupMessage.hpp"
#include "ConduitCommons.hpp"

namespace furian_dpi {

class TCPConnectionFactory
{
public:

    constexpr conduits::Conduit* accept(auto&& msg, conduits::Conduit* a, conduits::Conduit* b)
    {
        using T = std::decay_t<decltype(msg)>;
        if constexpr (std::is_same_v<T, conduits::Setup<Message>>) return create(msg, a, b);
        return nullptr;
    }

private:

    conduits::Conduit* create(conduits::Setup<Message>& msg, conduits::Conduit* a, conduits::Conduit* b);
};

}

#endif  // __TCPCONNECTION_CONDUIT__HPP__
