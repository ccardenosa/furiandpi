#ifndef __MUX_CONDUIT__HPP__
#define __MUX_CONDUIT__HPP__

#include <iostream>
//#include "ConduitCommon.hpp"

#include <unordered_map>

namespace furian_dpi::conduits {

class Conduit;

class MuxTable
{
public:

    using key_type = int;

    constexpr auto find(auto&& id)
    {
        auto it = mux_table_.find( id );
        bool found = it != mux_table_.cend();
        return std::pair{(found ? it->second : nullptr), found};
    }

    constexpr auto insert(auto&& id, Conduit* c)
    {
        std::cout << "Mux.-  [" << id << ", " << c << "] " << __func__ << std::endl;
        auto [it, inserted] = mux_table_.emplace(id, c);
        return inserted ? it->second : nullptr;
    }

private:

    using mux_table_type = std::unordered_map<key_type, Conduit*>;
    mux_table_type mux_table_;
};

class Mux
{
public:

    using key_type = typename MuxTable::key_type;

    constexpr void setSideA(auto&& a)  { conduit_to_side_a_   = &a; }
    constexpr void setSideB(auto&& b0) { conduit_to_side_b0_ = &b0; }

    constexpr auto install_a(Conduit*  ) { return nullptr; }
    constexpr auto install_b(Conduit* b)
    {
        return mux_table_.insert(current_id_, b);
    }

    constexpr auto accept(auto&& msg)
    {
        current_id_ = 10;

        std::cout << "Mux.- [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << msg.isFromA2B() << "] <- msg.isFromA2B " << __func__ << std::endl;
        if( msg.isFromA2B() ) {
            msg.setFromB2A();
        } else {
            return conduit_to_side_a_;
        }

        auto [next_conduit, found] = mux_table_.find( current_id_ );
        if( found ) {
            std::cout << "Mux.- [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << next_conduit << "] FOUND " << __func__ << std::endl;
            return next_conduit;
        } else {
            std::cout << "Mux.- [" << this << "] conduit_to_ -> [" << conduit_to_side_a_ << ", " << conduit_to_side_b0_ << "] " << __func__ << std::endl;
            return conduit_to_side_b0_;
        }
    }

private:

    Conduit* conduit_to_side_a_  = nullptr;
    Conduit* conduit_to_side_b0_ = nullptr;
    MuxTable mux_table_;
    key_type current_id_ = 0;
};

}

#endif  // __MUX_CONDUIT__HPP__
