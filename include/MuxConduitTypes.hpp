#ifndef __MUX_CONDUIT_TYPES__HPP__
#define __MUX_CONDUIT_TYPES__HPP__

#include "ConduitTypesGenerators.hpp"

//////////////////////////////////////
// Your concrete muxes come here:
//////////////////////////////////////
#include "ConnectionsMuxConduit.hpp"
#include "ConnectionsLUAMuxConduit.hpp"

namespace conduits {

using mux_type = generate_type_from<furian_dpi::ConnectionsMux, furian_dpi::ConnectionsLUAMux>;

}
//////////////////////////////////////

#endif //__MUX_CONDUIT_TYPES__HPP__
