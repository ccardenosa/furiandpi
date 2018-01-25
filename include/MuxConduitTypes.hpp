#ifndef __MUX_CONDUIT_TYPES__HPP__
#define __MUX_CONDUIT_TYPES__HPP__

#include <variant>

namespace furian_dpi {

class ConnectionsMux;
class ConnectionsLUAMux;

namespace conduits {

using mux_type = std::variant<ConnectionsMux*, ConnectionsLUAMux*>;

}

}

#include "ConnectionsMuxConduit.hpp"
#include "ConnectionsLUAMuxConduit.hpp"

#endif //__MUX_CONDUIT_TYPES__HPP__
