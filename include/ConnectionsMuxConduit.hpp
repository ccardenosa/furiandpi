#ifndef __CONNECTIONS_MUX_CONDUIT__HPP__
#define __CONNECTIONS_MUX_CONDUIT__HPP__

#include "Message.hpp"
#include "SetupMessage.hpp"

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
        std::cout << "ConnectionsMux.-  [" << this << "] " << __func__ << std::endl;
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
        std::cout << "ConnectionsMux.- ["<< this <<"] Id => [" << current_id_ << "] " << __func__ << std::endl;
        auto it = mux_table_.find( current_id_ );
        bool found = it != mux_table_.cend();
        std::cout << "ConnectionsMux.- ["<< this <<"]  mux_table_.size(" << mux_table_.size() << ") found("<< (found?"true":"false") <<") " <<  __func__ << std::endl;
        return std::pair{(found ? it->second : nullptr), found};
    }

    auto insert(auto&& key, conduits::Conduit* c)
    {
        std::cout << "ConnectionsMux.- ["<< this <<"]  mux_table_.size(" << mux_table_.size() << ") " <<  __func__ << std::endl;
        auto [it, inserted] = mux_table_.emplace(key, c);
        std::cout << "ConnectionsMux.- ["<< this <<"]  [" << key << ", " << c << "] "<< (inserted?"inserted ":"NO inserted ") << __func__ << std::endl;
        std::cout << "ConnectionsMux.- ["<< this <<"]  mux_table_.size(" << mux_table_.size() << ") " <<  __func__ << std::endl;
        return inserted ? it->second : nullptr;
    }

    auto create(conduits::Conduit* conduit_origin, auto&& msg) const
    {
        std::cout << "ConnectionsMux.-  [" << this << "] " << __func__ << std::endl;
        auto& emsg = msg.get();
        return conduits::Setup<conduits::embedded_t<decltype(msg)>>{emsg, conduit_origin};
        //return Command{ std::tuple{this, conduit_origin, static_cast<std::decay_t<decltype(msg)>*>( &msg )} };
    }

private:

    key_type current_id_ = 0;
    using mux_table_type = std::unordered_map<key_type, conduits::Conduit*>;
    mux_table_type mux_table_;
};

}

#endif  // __CONNECTIONS_MUX_CONDUIT__HPP__
