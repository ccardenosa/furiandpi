#include "UDPConnectionFactoryConduit.hpp"

namespace furian_dpi {

conduits::Conduit* UDPConnectionFactory::create(conduits::Conduit* a, conduits::Conduit* b)
{
#if 0
    auto [conduit_to_side_a, conduit_to_side_b] = fact_->clone();

    conduit_to_side_a_->install_b( conduit_to_side_a );
    //conduit_to_side_b_->install_b( conduit_to_side_b );

    conduit_to_side_a->install_a( conduit_to_side_a_ );
    conduit_to_side_b->install_b( conduit_to_side_b_ );
#else
    return nullptr;
#endif
}

}
