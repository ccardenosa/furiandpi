#ifndef __FURIAN_DPI_LOGGER__HPP__
#define __FURIAN_DPI_LOGGER__HPP__

#include "spdlog/spdlog.h"

#include <string>

namespace furian_dpi {

inline auto getLogger(std::string logger_name = "furian_dpi")
{
    static auto logger{ spdlog::stdout_color_mt( logger_name ) };
    return logger;
}

}

#endif //__FURIAN_DPI_LOGGER__HPP__
