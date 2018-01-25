#ifndef __PROTOCOL_CONDUIT_TYPES__HPP__
#define __PROTOCOL_CONDUIT_TYPES__HPP__

#include "ConduitTypesGenerators.hpp"

//////////////////////////////////////
// Your concrete protocols come here:
//////////////////////////////////////
#include "IPProtocolConduit.hpp"
#include "UDPProtocolConduit.hpp"
#include "TCPProtocolConduit.hpp"
#include "HTTPProtocolConduit.hpp"

namespace furian_dpi::conduits {

using protocol_type = generate_type_from<IPProtocol, UDPProtocol, TCPProtocol, HTTPProtocol>;

}
//////////////////////////////////////

#endif //__PROTOCOL_CONDUIT_TYPES__HPP__
