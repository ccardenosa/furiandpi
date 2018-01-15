#include "TCPConnectionFactoryConduit.hpp"
#include "ConduitTypes.hpp"

namespace furian_dpi::conduits {

void TCPConnectionFactory::create(Conduit* a, Conduit* b)
{
    static Conduit p2{ Protocol{ TCPProtocol{} } }, p3{ Protocol{ HTTPProtocol{} } };

    p2.setSideA( *a );
    p2.setSideB( p3 );

    p3.setSideA( p2 );
    p3.setSideB( *b );

    if( is_next_side_a_ )
        next_conduit_ = a->install_b( &p2 ) && b->install_b( &p3 ) ? &p2 : nullptr;
    else
        next_conduit_ = a->install_b( &p2 ) && b->install_b( &p3 ) ? &p3 : nullptr;
}

}
