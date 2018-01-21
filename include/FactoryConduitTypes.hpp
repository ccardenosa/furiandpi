#ifndef __FACTORY_CONDUIT_TYPES__HPP__
#define __FACTORY_CONDUIT_TYPES__HPP__

#include <variant>

namespace furian_dpi {

class TCPConnectionFactory;
class UDPConnectionFactory;

namespace conduits {

using factory_type = std::variant<TCPConnectionFactory*, UDPConnectionFactory*>;

}

}

#include "TCPConnectionFactoryConduit.hpp"
#include "UDPConnectionFactoryConduit.hpp"

#endif //__FACTORY_CONDUIT_TYPES__HPP__
