#include "usrpdriver.h"
#include <memory>
#include <iostream>
#include <cmath>
#include <stdexcept>

usrpDriver::usrpDriver() 
    : rx_antenna("RX2"),
      rx_rate(10e6),           // Default 10 MHz sample rate
      rx_freq(100e6),          // Default 100 MHz center frequency
      rx_gain(30.0),           // Default 30 dB gain
      rx_dc_offset(true),
      rx_iq_balance(true),
      channel_list("0"),
      rx_stream_args("fc32", "sc16")
{
    try {
        // Initialize USRP device
        usrp = uhd::usrp::multi_usrp::make("");
        
        // Set up channel list
        rx_stream_args.channels = {std::stoi(channel_list)};
        
        std::cout << "USRP initialized successfully" << std::endl;
        std::cout << "Device: " << usrp->get_pp_string() << std::endl;
        
    } catch(const std::exception& e) {
        std::cerr << "Error initializing USRP: " << e.what() << std::endl;
        throw;
    }
}

usrpDriver& usrpDriver::getInstance() {
    static usrpDriver instance;
    return instance;
}

bool usrpDriver::configureUsrpRx() {
    try {
        // Set RX rate (sample rate)
        usrp->set_rx_rate(rx_rate);
        double actual_rate = usrp->get_rx_rate();
        
        // Set RX frequency
        uhd::tune_request_t tune_request(rx_freq);
        usrp->set_rx_freq(tune_request);
        double actual_freq = usrp->get_rx_freq();
        
        // Set RX gain
        usrp->set_rx_gain(rx_gain);
        double actual_gain = usrp->get_rx_gain();
        
        // Set RX antenna
        usrp->set_rx_antenna(rx_antenna);
        
        // Set DC offset correction
        usrp->set_rx_dc_offset(rx_dc_offset);
        
        // Set IQ balance correction
        usrp->set_rx_iq_balance(rx_iq_balance);
        
        // Get RX stream
        rx_stream = usrp->get_rx_stream(rx_stream_args);
        
        std::cout << "USRP RX configured:" << std::endl;
        std::cout << "  Sample rate: " << actual_rate/1e6 << " MHz" << std::endl;
        std::cout << "  Center freq: " << actual_freq/1e6 << " MHz" << std::endl;
        std::cout << "  Gain: " << actual_gain << " dB" << std::endl;
        std::cout << "  Antenna: " << usrp->get_rx_antenna() << std::endl;
        
        // Allow time for settling
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        return true;
        
    } catch(const std::exception& e) {
        std::cerr << "Error configuring USRP RX: " << e.what() << std::endl;
        return false;
    }
}

bool usrpDriver::getTimedData(float* bufferReal, float* bufferImag, size_t* size, unsigned int durationMS) {
    if (!rx_stream || size == nullptr || *size == 0) {
        return false;
    }

    double seconds = static_cast<double>(durationMS) / 1000.0;
    size_t total_requested = static_cast<size_t>(std::ceil(rx_rate * seconds));
    size_t samps_per_buffer = rx_stream->get_max_num_samps();

    if (total_requested > *size) {
        total_requested = *size;
    }

    std::vector<std::complex<float>> temp(samps_per_buffer);
    uhd::rx_metadata_t md;

    double now = usrp->get_time_now().get_real_secs();
    double start_time = now + 0.05;

    uhd::stream_cmd_t cmd(uhd::stream_cmd_t::STREAM_MODE_NUM_SAMPS_AND_DONE);
    cmd.stream_now = false;
    cmd.time_spec = uhd::time_spec_t(start_time);
    cmd.num_samps = total_requested;
    rx_stream->issue_stream_cmd(cmd);

    size_t total_received = 0;
    double timeout = seconds + 1.0;

    while (total_received < total_requested) {
        size_t samps_to_recv = std::min(samps_per_buffer, total_requested - total_received);
        
        size_t samps = rx_stream->recv(
            temp.data(),
            samps_to_recv,
            md,
            timeout
        );

        if (md.error_code == uhd::rx_metadata_t::ERROR_CODE_TIMEOUT) {
            std::cerr << "Timeout receiving samples" << std::endl;
            break;
        }

        if (md.error_code == uhd::rx_metadata_t::ERROR_CODE_OVERFLOW) {
            std::cerr << "Overflow detected" << std::endl;
            continue;
        }

        if (md.error_code != uhd::rx_metadata_t::ERROR_CODE_NONE) {
            std::cerr << "Error receiving samples: " << md.strerror() << std::endl;
            break;
        }

        for (size_t i = 0; i < samps && total_received < total_requested; i++) {
            bufferReal[total_received] = temp[i].real();
            bufferImag[total_received] = temp[i].imag();
            total_received++;
        }
    }

    *size = total_received;
    
    cmd.stream_mode = uhd::stream_cmd_t::STREAM_MODE_STOP_CONTINUOUS;
    rx_stream->issue_stream_cmd(cmd);

    return (total_received > 0);
}