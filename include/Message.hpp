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
    
    bool isFromA2B() const { return fromA2B_ < 2; }
    void setFromB2A() { fromA2B_++; }

private:

    int fromA2B_ = 0;
};

}

#endif // __CONDUIT_MESSAGE__HPP__
