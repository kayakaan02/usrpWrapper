set(BOOST_SEARCH_PATHS
    "C:/libs/boost"
    "$ENV{BOOST_ROOT}"
)

find_path(BOOST_INCLUDE_DIR
    NAMES boost/version.hpp
    PATHS ${BOOST_SEARCH_PATHS}
)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(BOOST REQUIRED_VARS BOOST_INCLUDE_DIR)

if(BOOST_FOUND)
    message(STATUS "BOOST include: ${BOOST_INCLUDE_DIR}")
    set(BOOST_INCLUDE_DIRS ${BOOST_INCLUDE_DIR})
endif()
