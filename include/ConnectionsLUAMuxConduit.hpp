#ifndef __CONNECTIONS_LUA_MUX_CONDUIT__HPP__
#define __CONNECTIONS_LUA_MUX_CONDUIT__HPP__

#include "ConnectionsMuxConduit.hpp"

//3rd parties
#include "sol.hpp"

namespace furian_dpi {

class ConnectionsLUAMux : public ConnectionsMux
{
public:

    constexpr auto accept(auto&& msg)
    {
        SPDLOG_DEBUG(getLogger(), "ConnectionsLUAMux [{:p}] accepts a new message.", static_cast<void*>(this));
        auto& emsg = msg.get();
        lua.set_function("getId", [ & ]{ emsg.append( "ConnectionsLUAMux" ); });
        lua.script("getId()");
        if( emsg.isSecondMux() ) return conduits::NextSide::a;
        emsg.setSecondMux();
        return conduits::NextSide::b;
    }

private:

    sol::state lua;
};

}

#endif  // __CONNECTIONS_LUA_MUX_CONDUIT__HPP__
