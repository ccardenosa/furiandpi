#ifndef __FACTORY_CONDUIT_TYPES__HPP__
#define __FACTORY_CONDUIT_TYPES__HPP__

#include "ConduitTypesGenerators.hpp"

//////////////////////////////////////
// Your concrete factories come here:
//////////////////////////////////////
#include "TCPConnectionFactoryConduit.hpp"
#include "UDPConnectionFactoryConduit.hpp"

namespace conduits {

using factory_type = generate_type_from<furian_dpi::TCPConnectionFactory, furian_dpi::UDPConnectionFactory>;

}
//////////////////////////////////////

#endif //__FACTORY_CONDUIT_TYPES__HPP__
