#ifndef __CONDUIT_MESSAGE__HPP__
#define __CONDUIT_MESSAGE__HPP__

#include <iostream>
#include <cstdint>
#include <string>

namespace furian_dpi::conduits {

class Message
{

public:

    Message(const std::string& msg, bool uplink)
        : msg_{ msg }
        , uplink_{ uplink }
    {}

    void operator()() const
    {
        std::cout << (uplink_ ? "Uplink message: " : "Downlink message: " ) << msg_ << std::endl;
    }

    constexpr bool isUpLink() const noexcept { return uplink_; }

    void append(const std::string& s)
    {
        msg_ += "\n\t" + s;
    }

private:

    std::string msg_;
    bool uplink_;
};

}

#endif // __CONDUIT_MESSAGE__HPP__
