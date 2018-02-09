#include "gtest/gtest.h"
#include "Logger.hpp"
#include "ConduitTypesGenerators.hpp"

#include "sol.hpp"

#include <unordered_map>
#include <type_traits>
#include <iostream>

//////////////////////////////////////
// Actual Message
//////////////////////////////////////

class Message
{
public:

    Message(int id, const std::string& msg, bool uplink)
        : msg_{ msg }
        , id_{ id }
        , uplink_{ uplink }
        , second_mux_{ false }
    {}

    void operator()() const
    {
        std::cout << (uplink_ ? "Uplink message: " : "Downlink message: " ) << msg_ << std::endl;
    }

    constexpr auto getId() const noexcept { return id_; }
    constexpr bool isUpLink() const noexcept { return uplink_; }
    constexpr bool isSecondMux() const noexcept { return second_mux_; }
    constexpr void setSecondMux() noexcept { second_mux_ = true; }

    void append(const std::string& s)
    {
        msg_ += "\n\t" + s;
    }

private:

    std::string msg_;
    int id_;
    bool uplink_;
    bool second_mux_;
};

//////////////////////////////////////
// Adaptors
//////////////////////////////////////

class NetworkAdapter
{
public:

    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "NetworkAdapter" );
        return emsg.isUpLink() ? conduits::NextSide::a : conduits::NextSide::done;
    }
};

struct ApplicationAdapter
{
    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "ApplicationAdapter" );
        return ! emsg.isUpLink() ? conduits::NextSide::a : conduits::NextSide::done;
    }
};

//////////////////////////////////////
// Factories
//////////////////////////////////////

class TCPConnectionFactory
{
public:

    constexpr conduits::Conduit* accept(auto&& msg, conduits::Conduit* a, conduits::Conduit* b)
    {
        using T = std::decay_t<decltype(msg)>;
        if constexpr (std::is_same_v<T, conduits::Setup<Message>>) return create(msg, a, b);
        return nullptr;
    }

private:

    conduits::Conduit* create(conduits::Setup<Message>& msg, conduits::Conduit* a, conduits::Conduit* b);
};

//////////////////////////////////////
// Muxes
//////////////////////////////////////

class ConnectionsMux
{
public:

    using key_type   = int;
    using value_type = conduits::Conduit*;

    constexpr auto accept(auto&& msg)
    {
        SPDLOG_DEBUG(furian_dpi::getLogger(), "ConnectionsMux [{:p}] accepts a new message.", static_cast<void*>(this));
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
        SPDLOG_DEBUG(furian_dpi::getLogger(), "ConnectionsMux [{0:p}] has{1}found key {2}.", static_cast<const void*>(this), (found ? " ":" NOT "), current_id_);
        return std::pair{(found ? it->second : nullptr), found};
    }

    auto insert(auto&& key, conduits::Conduit& c)
    {
        SPDLOG_DEBUG(furian_dpi::getLogger(), "ConnectionsMux [{:p}] is going to connect new conduits.", static_cast<void*>(this));
        auto [it, inserted] = mux_table_.emplace(key, &c);
        if( inserted ) return it->second;
        else {
            furian_dpi::getLogger()->warn("The new connection for key {} was not possible.", key);
            return static_cast<conduits::Conduit*>( nullptr );
        }
    }

    auto create(conduits::Conduit* conduit_origin, auto&& msg) const
    {
        SPDLOG_DEBUG(furian_dpi::getLogger(), "ConnectionsMux [{:p}] is going to create new conduits.", static_cast<const void*>(this));
        auto& emsg = msg.get();
        return conduits::Setup<conduits::embedded_t<decltype(msg)>>{emsg, conduit_origin};
    }

protected:

    key_type current_id_ = 0;
    using mux_table_type = std::unordered_map<key_type, conduits::Conduit*>;
    mux_table_type mux_table_;
};

class ConnectionsLUAMux : public ConnectionsMux
{
public:
    constexpr auto accept(auto&& msg)
    {
        SPDLOG_DEBUG(furian_dpi::getLogger(), "ConnectionsLUAMux [{:p}] accepts a new message.", static_cast<void*>(this));
        auto& emsg = msg.get();
        lua.set_function("getId", [ & ]{ this->current_id_ = emsg.getId(); });
        lua.script("getId()");

        emsg.append( "ConnectionsLUAMux" );
        if( emsg.isSecondMux() ) return conduits::NextSide::a;
        emsg.setSecondMux();
        return conduits::NextSide::b;
    }

private:
    sol::state lua;
};

//////////////////////////////////////
// Protocols
//////////////////////////////////////

struct IPProtocol
{
    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "IPProtocol" );
        return emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }
};

struct TCPProtocol
{
    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "TCPProtocol" );
        return emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }
};

struct HTTPProtocol
{
    constexpr auto accept(auto&& msg)
    {
        auto& emsg = msg.get();
        emsg.append( "HTTPProtocol" );
        return emsg.isUpLink() ? conduits::NextSide::b : conduits::NextSide::a;
    }
};

//////////////////////////////////////
// Conduit Types
//////////////////////////////////////

namespace conduits {

using adapter_type  = generate_type_from<NetworkAdapter, ApplicationAdapter>;
using factory_type  = generate_type_from<TCPConnectionFactory>;
using mux_type      = generate_type_from<ConnectionsMux, ConnectionsLUAMux>;
using protocol_type = generate_type_from<IPProtocol, TCPProtocol, HTTPProtocol>;

}

#include "ConduitTypes.hpp"

//////////////////////////////////////
// Inline definitions
//////////////////////////////////////

inline conduits::Conduit* TCPConnectionFactory::create(conduits::Setup<Message>& msg, conduits::Conduit* a, conduits::Conduit* b)
{
    using namespace conduits;
    auto& p2 = *new ( getFromPool<sizeof(Conduit)>() ) Conduit{ Protocol{ TCPProtocol{} } };
    auto& p3 = *new ( getFromPool<sizeof(Conduit)>() ) Conduit{ Protocol{ HTTPProtocol{} } };

    p2.setSideA( *a );
    p2.setSideB( p3 );

    p3.setSideA( p2 );
    p3.setSideB( *b );

    auto& emsg = msg.get();
    emsg.append( "TCPConnectionFactory" );

    auto key = emsg.getId();
    if( emsg.isUpLink() )
        return a->insertInSideB(key, p2) && b->insertInSideB(key, p3) ? &p2 : nullptr;
    else
        return a->insertInSideB(key, p2) && b->insertInSideB(key, p3) ? &p3 : nullptr;
}

//////////////////////////////////////
// Tests
//////////////////////////////////////

TEST(ConduitTest, SimpleMessages) {

    using namespace conduits;

    //spdlog::set_level(spdlog::level::debug);
    auto logger = spdlog::stdout_color_mt("conduits_test");

    Conduit a1{ Adapter{ NetworkAdapter{} } }, a2{ Adapter{ ApplicationAdapter{} } };
    Conduit p1{ Protocol{ IPProtocol{} } };
    Conduit m1{ Mux{ ConnectionsLUAMux{} } }, m2{ Mux{ ConnectionsMux{} } };
    Conduit f{ Factory{ TCPConnectionFactory{} } };

    a1.setSideA( p1 );

    p1.setSideA( a1 );
    p1.setSideB( m1 );

    m1.setSideA( p1 );
    m1.setSideB( f );

    f.setSideA( m1 );
    f.setSideB( m2 );

    m2.setSideA( a2 );
    m2.setSideB( f );

    a2.setSideA( m2 );

    for( auto msg_cnt = 0; msg_cnt < 10; ++msg_cnt) {
        Message greeting{msg_cnt, "Hello word!!!", true};
        logger->info( " -------------- {} ------------------ ", msg_cnt );
        a1.accept( InformationChunk<Message>{ greeting } );
        greeting();
        Message response{msg_cnt, "Hi There!!!", false};
        logger->info( " -------------- {} ------------------ ", msg_cnt );
        a2.accept( InformationChunk<Message>{ response } );
        response();
    }
}
