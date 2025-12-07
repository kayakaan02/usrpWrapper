#include "usrpdriver.h"
#include <memory>

usrpDriver::usrpDriver() {
    uhd::device_addr_t arguments("");
    usrp = uhd::usrp::multi_usrp::make(arguments);
}

usrpDriver& usrpObj(){
    static usrpDriver usrpDriverObject;
    return usrpDriverObject;
}