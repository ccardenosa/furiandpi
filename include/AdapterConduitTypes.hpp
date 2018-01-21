#ifndef __ADAPTER_CONDUIT_TYPES__HPP__
#define __ADAPTER_CONDUIT_TYPES__HPP__

#include <variant>

namespace furian_dpi {

class NetworkAdapter;
class ApplicationAdapter;

namespace conduits {

using adapter_type = std::variant<NetworkAdapter*, ApplicationAdapter*>;

}

}

#include "NetworkAdapterConduit.hpp"
#include "ApplicationAdapterConduit.hpp"

#endif //__ADAPTER_CONDUIT_TYPES__HPP__
