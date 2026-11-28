#include "NetworkOrder.hpp"
#include <vector>

#include <unistd.h>
#include <cstring>
#include <arpa/inet.h>

//Compile and run with:
//
// clang++ -std=c++17 -O2 -pthread main.cpp parse_data.cpp -o run_tests
// ./run_tests

constexpr size_t BUFFER_CAPACITY = 4096;

/**
 * @brief This function will parse all data from the network stream and
 *        reconstruct all orders sent over the network
 * 
 * @param orders The vector of orders that have been parsed from the network
 *               stream
 * @param socket The socket number that indicates where the data is arriving
 */
void parse_data(std::vector<NetworkOrder>& orders, int socket) {
    // create 4096-byte circular buffer
    std::array<uint8_t, BUFFER_CAPACITY> buffer;
    std::size_t head = 0;
    std::size_t tail = 0;
    std::size_t unprocessed = 0;

    while (true) {
        // specify the amount of bytes we can read left in our buffer
        // FIXME: we only read one section (to the end of the buffer) for now, can switch to 2 later
        std::size_t to_read = BUFFER_CAPACITY - tail;
        std::size_t bytes = read(socket, buffer.data() + tail, to_read);

        // error handling or end of stream
        if (bytes < 0) throw std::runtime_error("fail");
        else if (bytes == 0) break;
        
        // increment our unprocessed byte count and our tail location
        unprocessed += bytes;
        tail = (tail + bytes) % BUFFER_CAPACITY;

        // determine the amount of full orders we can process right now
        // with integer division (optimal or not optimal??)
        std::size_t full_orders = unprocessed / 64;

        for (std::size_t i = 0; i < full_orders; ++i) {
            NetworkOrder out;
            std::uint64_t sum = 0;

            // read all the raw bytes to compare to the checksum
            for (std::size_t j = head; j < head + 53; ++j) {
                sum += buffer[j];
            }
            std::uint64_t checksum;
            std::memcpy(&checksum, buffer.data() + head + 53, sizeof(checksum));
            checksum = ntohll(checksum);
            
            // verify checksum before building order
            if ((sum % UINT64_MAX) != checksum) {
                // skip past this set of 64 (full order) if checksum is corrupted
                head += 64;
                unprocessed -= 64;
                continue;
            }

            out.checksum = checksum;
            
            // create counter to read from our buffer consistently
            std::size_t read_so_far = 0;
            // read into each data member of network order
            std::memcpy(&out.order_id, buffer.data() + head, sizeof(out.order_id));
            out.order_id = ntohll(out.order_id);
            read_so_far += sizeof(out.order_id);

            std::memcpy(out.username, buffer.data() + head + read_so_far, USERNAME_LEN);
            read_so_far += USERNAME_LEN;

            std::memcpy(out.symbol, buffer.data() + head + read_so_far, SYMBOL_LEN);
            read_so_far += SYMBOL_LEN;

            std::memcpy(&out.side, buffer.data() + head + read_so_far, sizeof(out.side));
            read_so_far += sizeof(out.side);

            std::memcpy(&out.price, buffer.data() + head + read_so_far, sizeof(out.price));
            out.price = ntohll(out.price);
            read_so_far += sizeof(out.price);

            std::memcpy(&out.quantity, buffer.data() + head + read_so_far, sizeof(out.quantity));
            out.quantity = ntohl(out.quantity);
            read_so_far += sizeof(out.quantity);

            std::memcpy(&out.timestamp, buffer.data() + head + read_so_far, sizeof(out.timestamp));
            out.timestamp = ntohll(out.timestamp);
            read_so_far += sizeof(out.timestamp);
            
            // add to orders vector
            orders.push_back(out);

            // move head by 64 and decrease the unprocessed count by 64
            head += 64;
            unprocessed -= 64;
        }
    }

    return;
}
