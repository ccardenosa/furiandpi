#include "UDPConnectionFactoryConduit.hpp"

namespace furian_dpi {

conduits::Conduit* UDPConnectionFactory::create(conduits::Setup<Message>& msg, conduits::Conduit* a, conduits::Conduit* b)
{
    auto& emsg = msg.get();
    emsg.append( "UDPConnectionFactory" );
    return nullptr;
}

}
