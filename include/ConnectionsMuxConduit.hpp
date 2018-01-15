#ifndef __CONNECTIONS_MUX_CONDUIT__HPP__
#define __CONNECTIONS_MUX_CONDUIT__HPP__

#include <unordered_map>
#include <iostream>

namespace furian_dpi::conduits {

class Conduit;

class ConnectionsMux
{
public:

    using key_type   = int;
    using value_type = Conduit*;

    constexpr auto accept(auto&& msg)
    {
        std::cout << "ConnectionsMux.-  [" << this << "] " << __func__ << std::endl;
        current_id_ = 10;

        msg.append( "ConnectionsMux" );
        return msg.isUpLink() ? NextSide::b : NextSide::a;
    }

    key_type getKey() const { return current_id_; }

    auto find()
    {
        auto it = mux_table_.find( current_id_ );
        bool found = it != mux_table_.cend();
        return std::pair{(found ? it->second : nullptr), found};
    }

    auto insert(Conduit* c)
    {
        std::cout << "Mux.-  [" << current_id_ << ", " << c << "] " << __func__ << std::endl;
        auto [it, inserted] = mux_table_.emplace(current_id_, c);
        return inserted ? it->second : nullptr;
    }

private:

    key_type current_id_ = 0;
    using mux_table_type = std::unordered_map<key_type, Conduit*>;
    mux_table_type mux_table_;
};

}

#endif  // __CONNECTIONS_MUX_CONDUIT__HPP__
