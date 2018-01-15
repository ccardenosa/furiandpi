#if 0
nclude "ConnectionFactoty.hpp"
#include "ConduitTypes.hpp"

namespace furian_dpi::conduits {

class ConnectionFactoty : public ConcreteFactory
{
    static Conduit p2{ Protocol{ TCPProtocol{} } }, p3{ Protocol{ HTTPProtocol{} } };
    p2.setSideB( p3 );
    p3.setSideA( p2 );

    return std::pair{&p2, &p3};
}

}
#endif
