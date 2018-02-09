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

GENERATE_PROTOCOL_CONDUITS( furian_dpi::IPProtocol, furian_dpi::UDPProtocol, furian_dpi::TCPProtocol, furian_dpi::HTTPProtocol );
//////////////////////////////////////

#endif //__PROTOCOL_CONDUIT_TYPES__HPP__
