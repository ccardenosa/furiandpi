#ifndef __FACTORY_CONDUIT_TYPES__HPP__
#define __FACTORY_CONDUIT_TYPES__HPP__

#include "ConduitTypesGenerators.hpp"

//////////////////////////////////////
// Your concrete factories come here:
//////////////////////////////////////
#include "TCPConnectionFactoryConduit.hpp"
#include "UDPConnectionFactoryConduit.hpp"

namespace furian_dpi::conduits {

using factory_type = generate_type_from<TCPConnectionFactory, UDPConnectionFactory>;

}
//////////////////////////////////////

#endif //__FACTORY_CONDUIT_TYPES__HPP__
