#include "Conduit.hpp"

#include <iostream>


int main(int argc, char* argv[])
{
    using namespace furian_dpi::conduits;

    Conduit<Adapter> a1, a2;
    Conduit<Protocol> p;
    Conduit<int, Mux> m1, m2;
    Conduit<Factory> f;

    a1.setSideA( p );
    p.setSideA( a1 );
    p.setSideB( m1 );
    m1.setSideA( p );
    m1.setSideB(0, f);
    f.setSideA( m1 );
    f.setSideB( m2 );
    m2.setSideA( a2 );
    m2.setSideB(0, f);

    Message msg;
    a1.accept(msg);
    
    return 0;
}
