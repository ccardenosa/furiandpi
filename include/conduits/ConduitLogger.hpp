#ifndef __CONDUIT_LOGGER__HPP__
#define __CONDUIT_LOGGER__HPP__

//#define SPDLOG_DEBUG_ON

#include "spdlog/spdlog.h"

#include <string>

namespace furian_dpi::conduits {

inline auto getLogger(std::string logger_name = "conduits")
{
    static auto logger{ spdlog::stdout_color_mt( logger_name ) };
    return logger;
}

}

#endif //__CONDUIT_LOGGER__HPP__
