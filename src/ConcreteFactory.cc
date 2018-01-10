#include "ConcreteFactory.hpp"
#include "ConduitTypes.hpp"

namespace furian_dpi::conduits {

std::pair<Conduit*, Conduit*> ConcreteFactory::clone()
{
    static Conduit p2{ Protocol{} }, p3{ Protocol{} };
    p2.setSideB( p3 );
    p3.setSideA( p2 );

    return std::pair{&p2, &p3};
}

}
