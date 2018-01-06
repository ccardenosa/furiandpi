#ifndef __CONDUIT_MESSAGE__HPP__
#define __CONDUIT_MESSAGE__HPP__

#include <iostream>
#include <cstdint>

namespace furian_dpi::conduits {

class Message
{

public:

    void operator()() const
    {
        std::cout << "Message received!!!\n";
    }
    
};

}

#endif // __CONDUIT_MESSAGE__HPP__
