#ifndef __MUX_CONDUIT_TYPES__HPP__
#define __MUX_CONDUIT_TYPES__HPP__

#include <variant>

namespace furian_dpi {

class ConnectionsMux;

namespace conduits {

using mux_type = std::variant<ConnectionsMux*>;

}

}

#include "ConnectionsMuxConduit.hpp"

#endif //__MUX_CONDUIT_TYPES__HPP__
