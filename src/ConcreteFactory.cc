#include "ConcreteFactory.hpp"
#include "ConduitTypes.hpp"

namespace furian_dpi::conduits {

std::pair<Conduit*, Conduit*> ConcreteFactory::clone()
{
    //return create();
    static Conduit p2{ Protocol{ TCPProtocol{} } }, p3{ Protocol{ HTTPProtocol{} } };
    p2.setSideB( p3 );
    p3.setSideA( p2 );

    return std::pair{&p2, &p3};
}

}
