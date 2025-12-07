set(UHD_SEARCH_PATHS
    "C:/libs/UHD"
    "$ENV{UHD_ROOT}"
)

find_path(UHD_INCLUDE_DIR
    NAMES uhd/version.hpp
    PATH_SUFFIXES include
    PATHS ${UHD_SEARCH_PATHS}
)

find_library(UHD_LIBRARY
    NAMES uhd
    PATH_SUFFIXES lib
    PATHS ${UHD_SEARCH_PATHS}
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(UHD REQUIRED_VARS UHD_INCLUDE_DIR UHD_LIBRARY)

if(UHD_FOUND)
    message(STATUS "UHD include: ${UHD_INCLUDE_DIR}")
    message(STATUS "UHD library: ${UHD_LIBRARY}")

    set(UHD_INCLUDE_DIRS ${UHD_INCLUDE_DIR})
    set(UHD_LIBRARIES ${UHD_LIBRARY})
endif()