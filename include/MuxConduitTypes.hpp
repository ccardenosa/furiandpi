#ifndef __MUX_CONDUIT_TYPES__HPP__
#define __MUX_CONDUIT_TYPES__HPP__

#include <variant>
//#include <memory>

namespace furian_dpi::conduits {

class ConnectionsMux;

using mux_type = std::variant<ConnectionsMux*>;
//using mux_type = std::variant<std::unique_ptr<ConnectionsMux>>;

}

#include "ConnectionsMuxConduit.hpp"

#endif //__MUX_CONDUIT_TYPES__HPP__
