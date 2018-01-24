#ifndef __CONDUIT_TYPES__HPP__
#define __CONDUIT_TYPES__HPP__

#include "ConduitLogger.hpp"

#include <variant>

namespace furian_dpi::conduits {

class Protocol;
class Adapter;
class Mux;
class Factory;

using conduit_type = std::variant<Protocol*, Adapter*, Mux*, Factory*>;

}

#include "MessageTypes.hpp"
#include "ConduitDispacher.hpp"
#include "ProtocolConduit.hpp"
#include "MuxConduit.hpp"
#include "AdapterConduit.hpp"
#include "FactoryConduit.hpp"


#endif //__CONDUIT_TYPES__HPP__
