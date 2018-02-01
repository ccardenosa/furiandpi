//#define SPDLOG_DEBUG_ON
#include "ConduitTypes.hpp"
#include "Message.hpp"
#include "spdlog/spdlog.h"

#include <iostream>

int main(int argc, char* argv[])
{
    using namespace furian_dpi;
    using namespace furian_dpi::conduits;

    //spdlog::set_level(spdlog::level::debug);
    auto logger = spdlog::stdout_color_mt("main");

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

    Message greeting{"Hello word!!!", true};
    logger->info( " -------------------------------- " );
    a1.accept( InformationChunk<Message>{ greeting } );
    logger->info( " -------------------------------- " );
    greeting();
    Message response{"Hi There!!!", false};
    logger->info( " -------------------------------- " );
    a2.accept( InformationChunk<Message>{ response } );
    logger->info( " -------------------------------- " );
    response();
    logger->info( " -------------------------------- " );

    return 0;
}
