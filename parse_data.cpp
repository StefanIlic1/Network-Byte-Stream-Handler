#include "NetworkOrder.hpp"
#include <vector>

//Compile and run with:
//
// clang++ -std=c++17 -O2 -pthread main.cpp parse_data.cpp -o run_tests
// ./run_tests

/**
 * @brief This function will parse all data from the network stream and
 *        reconstruct all orders sent over the network
 * 
 * @param orders The vector of orders that have been parsed from the network
 *               stream
 * @param socket The socket number that indicates where the data is arriving
 */
void parse_data(std::vector<NetworkOrder>& orders, int socket) {
    // TODO
    // create 4096 byte circular buffer
    std::array<uint8_t, 4096> buffer;
    std::size_t head = 0;
    std::size_t tail = 0;
    std::size_t unprocessed = 0;

    // while true: {
    // read data from socket into buffer - size = 4096 - (tail)
    // // one issue this creates is that our read sizes do get very small
    // // as we approach the end of our buffer, but we can read into the buffer in 
    // // 2 parts eventually
    // handle end of stream or error
    // increase the unprocessed count by the number of bytes read + move tail
    // for i in range of (unprocessed / 64) {
    // 
    // read into each data member of network order
    // check order validity
    // add to orders vector
    // move head by 64
    // decrease the unprocessed count by 64
    // 
    // }
    // }
    return;
}
