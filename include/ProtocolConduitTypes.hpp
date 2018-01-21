#ifndef __PROTOCOL_CONDUIT_TYPES__HPP__
#define __PROTOCOL_CONDUIT_TYPES__HPP__

#include <variant>

namespace furian_dpi {

class IPProtocol;
class UDPProtocol;
class TCPProtocol;
class HTTPProtocol;

namespace conduits {

using protocol_type = std::variant<IPProtocol*, UDPProtocol*, TCPProtocol*, HTTPProtocol*>;

}

}

#include "IPProtocolConduit.hpp"
#include "UDPProtocolConduit.hpp"
#include "TCPProtocolConduit.hpp"
#include "HTTPProtocolConduit.hpp"

#endif //__PROTOCOL_CONDUIT_TYPES__HPP__
