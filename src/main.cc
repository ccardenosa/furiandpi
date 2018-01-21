
#include "ConduitTypes.hpp"
#include "Message.hpp"

#include <iostream>


int main(int argc, char* argv[])
{
    using namespace furian_dpi;
    using namespace furian_dpi::conduits;

    Conduit a1{ Adapter{ NetworkAdapter{} } }, a2{ Adapter{ ApplicationAdapter{} } };
    Conduit p1{ Protocol{ IPProtocol{} } };
    Conduit m1{ Mux{ ConnectionsMux{} } }, m2{ Mux{ ConnectionsMux{} } };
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
    std::cout << " --------------------------------\n";
    a1.accept( InformationChunk<Message>{ greeting } );
    std::cout << " --------------------------------\n";
    greeting();
    Message response{"Hi There!!!", false};
    std::cout << " --------------------------------\n";
    a2.accept( InformationChunk<Message>{ response } );
    std::cout << " --------------------------------\n";
    response();
    std::cout << " --------------------------------\n";

    return 0;
}
