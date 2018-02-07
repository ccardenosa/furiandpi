#ifndef __CONNECTIONS_MUX_CONDUIT__HPP__
#define __CONNECTIONS_MUX_CONDUIT__HPP__

#include "Message.hpp"
#include "SetupMessage.hpp"
#include "Logger.hpp"

#include <unordered_map>
#include <tuple>
#include <type_traits>
#include <iostream>

namespace furian_dpi {

namespace conduits { class Conduit; }

class ConnectionsMux
{
public:

    using key_type   = int;
    using value_type = conduits::Conduit*;

    constexpr auto accept(auto&& msg)
    {
        SPDLOG_DEBUG(getLogger(), "ConnectionsMux [{:p}] accepts a new message.", static_cast<void*>(this));
        auto& emsg = msg.get();
        current_id_ = emsg.getId();

        emsg.append( "ConnectionsMux" );
        if( emsg.isSecondMux() ) return conduits::NextSide::a;
        emsg.setSecondMux();
        return conduits::NextSide::b;
    }

    key_type getKey() const noexcept { return current_id_; }

    auto find() const
    {
        auto it = mux_table_.find( current_id_ );
        bool found = it != mux_table_.cend();
        SPDLOG_DEBUG(getLogger(), "ConnectionsMux [{0:p}] has{1}found key {2}.", static_cast<const void*>(this), (found ? " ":" NOT "), current_id_);
        return std::pair{(found ? it->second : nullptr), found};
    }

    auto insert(auto&& key, conduits::Conduit& c)
    {
        SPDLOG_DEBUG(getLogger(), "ConnectionsMux [{:p}] is going to connect new conduits.", static_cast<void*>(this));
        auto [it, inserted] = mux_table_.emplace(key, &c);
        if( inserted ) return it->second;
        else {
            getLogger()->warn("The new connection for key {} was not possible.", key);
            return static_cast<conduits::Conduit*>( nullptr );
        }
    }

    auto create(conduits::Conduit* conduit_origin, auto&& msg) const
    {
        SPDLOG_DEBUG(getLogger(), "ConnectionsMux [{:p}] is going to create new conduits.", static_cast<const void*>(this));
        auto& emsg = msg.get();
        return conduits::Setup<conduits::embedded_t<decltype(msg)>>{emsg, conduit_origin};
    }

private:

    key_type current_id_ = 0;
    using mux_table_type = std::unordered_map<key_type, conduits::Conduit*>;
    mux_table_type mux_table_;
};

}

#endif  // __CONNECTIONS_MUX_CONDUIT__HPP__
