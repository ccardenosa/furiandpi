#include "TCPConnectionFactoryConduit.hpp"
#include "ConduitTypes.hpp"
#include "Message.hpp"

namespace furian_dpi::conduits {

Conduit* TCPConnectionFactory::create(const Command& cmd, Conduit* a, Conduit* b)
{
    static Conduit p2{ Protocol{ TCPProtocol{} } }, p3{ Protocol{ HTTPProtocol{} } };

    p2.setSideA( *a );
    p2.setSideB( p3 );

    p3.setSideA( p2 );
    p3.setSideB( *b );

    auto [ mux_ptr, mux_conduit_ptr, msg_ptr ] =  cmd.getCmd<const ConnectionsMux*, Conduit*, Message*>();

    accept( *msg_ptr );

    auto key = mux_ptr->getKey();
    if( msg_ptr->isUpLink() )
        return a->insertInSideB(key, &p2) && b->insertInSideB(key, &p3) ? &p2 : nullptr;
    else
        return a->insertInSideB(key, &p2) && b->insertInSideB(key, &p3) ? &p3 : nullptr;
}

}
