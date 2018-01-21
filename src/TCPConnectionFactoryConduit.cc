#include "TCPConnectionFactoryConduit.hpp"
#include "ConduitTypes.hpp"

namespace furian_dpi {

conduits::Conduit* TCPConnectionFactory::create(conduits::Setup<Message>& msg, conduits::Conduit* a, conduits::Conduit* b)
{
    using namespace conduits;
    static Conduit p2{ Protocol{ TCPProtocol{} } }, p3{ Protocol{ HTTPProtocol{} } };

    p2.setSideA( *a );
    p2.setSideB( p3 );

    p3.setSideA( p2 );
    p3.setSideB( *b );

    auto& emsg = msg.get();
    emsg.append( "TCPConnectionFactory" );

    auto key = emsg.getId();
    if( emsg.isUpLink() )
        return a->insertInSideB(key, &p2) && b->insertInSideB(key, &p3) ? &p2 : nullptr;
    else
        return a->insertInSideB(key, &p2) && b->insertInSideB(key, &p3) ? &p3 : nullptr;
}

}
