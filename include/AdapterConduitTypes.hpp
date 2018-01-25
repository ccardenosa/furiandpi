#ifndef __ADAPTER_CONDUIT_TYPES__HPP__
#define __ADAPTER_CONDUIT_TYPES__HPP__

#include "ConduitTypesGenerators.hpp"

//////////////////////////////////////
// Your concrete adapters come here:
//////////////////////////////////////
#include "ApplicationAdapterConduit.hpp"
#include "NetworkAdapterConduit.hpp"

namespace furian_dpi::conduits {

using adapter_type = generate_type_from<NetworkAdapter, ApplicationAdapter>;

}
//////////////////////////////////////

#endif //__ADAPTER_CONDUIT_TYPES__HPP__
