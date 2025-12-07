#ifndef USRPDRIVER_H
#define USRPDRIVER_H

#include <uhd/usrp/multi_usrp.hpp>
#include <memory>
#include <vector>
#include <string>

class usrpDriver {
public:
    static usrpDriver& getInstance();
    
    usrpDriver(const usrpDriver&) = delete;
    usrpDriver& operator=(const usrpDriver&) = delete;
    
    bool configureUsrpRx();
    bool getTimedData(float* bufferReal, float* bufferImag, size_t* size, unsigned int durationMS);
    
    std::string rx_antenna;
    double rx_rate;
    double rx_freq;
    double rx_gain;
    bool rx_dc_offset;
    bool rx_iq_balance;
    std::string channel_list;
    uhd::stream_args_t rx_stream_args;

private:
    usrpDriver();
    ~usrpDriver() = default;
    
    uhd::usrp::multi_usrp::sptr usrp;
    uhd::rx_streamer::sptr rx_stream;
};

#endif // USRPDRIVER_H