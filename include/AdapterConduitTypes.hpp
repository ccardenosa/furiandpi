#ifndef __ADAPTER_CONDUIT_TYPES__HPP__
#define __ADAPTER_CONDUIT_TYPES__HPP__

#include "ConduitTypesGenerators.hpp"

//////////////////////////////////////
// Your concrete adapters come here:
//////////////////////////////////////
#include "ApplicationAdapterConduit.hpp"
#include "NetworkAdapterConduit.hpp"

namespace conduits {

using adapter_type = generate_type_from<furian_dpi::NetworkAdapter, furian_dpi::ApplicationAdapter>;

}
//////////////////////////////////////

#endif //__ADAPTER_CONDUIT_TYPES__HPP__
