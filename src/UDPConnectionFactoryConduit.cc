#include "UDPConnectionFactoryConduit.hpp"

namespace furian_dpi::conduits {

Conduit* UDPConnectionFactory::create(const Command& cmd, Conduit* a, Conduit* b)
{
#if 0
    auto [conduit_to_side_a, conduit_to_side_b] = fact_->clone();

    conduit_to_side_a_->install_b( conduit_to_side_a );
    //conduit_to_side_b_->install_b( conduit_to_side_b );

    conduit_to_side_a->install_a( conduit_to_side_a_ );
    conduit_to_side_b->install_b( conduit_to_side_b_ );
#endif
    next_conduit_ = a;
}

}
