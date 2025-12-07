#include <uhd/usrp/multi_usrp.hpp>
#include <memory>

class usrpDriver {
public:
    usrpDriver();
    ~usrpDriver();

    bool initialize();
    bool get_data(float* bufferReal, float* bufferImag, size_t* size);
    bool configure();

    std::string antenna;
    double rate;
    double freq;
    double gain;
private:
    uhd::usrp::multi_usrp::sptr usrp;
    uhd::rx_streamer::sptr rx_stream;
    uhd::device_addr_t device_args;
};

usrpDriver& usrpObj();